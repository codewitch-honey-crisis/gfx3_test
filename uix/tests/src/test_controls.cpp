// Controls, panels and labels: what's drawn is what a whole redraw would draw, whatever changed
#include <uix.hpp>

#include <string.h>

#include "test_harness.hpp"
#include "../../../espmon_bench/common/monoxbold_data.hpp"

namespace {
using namespace uix;
using px = gfx::rgb_pixel<16>;
using display_type = display<px>;
using surface_type = display_type::surface_type;
using color = gfx::rgba_pixel<32>;
constexpr int W = 90, H = 70;

struct counter final : public control<surface_type> {
    int paints = 0;
    bool solid = true;
    px ink = gfx::color<px>::red;
    bool opaque() const override { return solid; }
    void on_paint(surface_type& to, const paint_context& context) override {
        ++paints;
        const ssize16 d = dimensions();
        CHECK(srect16(0, 0, int16_t(d.width - 1), int16_t(d.height - 1)).contains(context.clip));
        // (over all there is, so that it's uix that keeps it inside)
        (void)gfx::draw::fast_filled_rectangle(to, srect16(-200, -200, 200, 200), ink);
    }
};
struct rig {
    display_type disp{size16(W, H)};
    uint16_t glass[W * H];
    alignas(4) uint8_t buffer[W * 7 * 2];
    int flushed = 0;
    rig() {
        memset(glass, 0, sizeof(glass));
        disp.on_flush_callback([](const flush_info& i, void* s) {
            rig& r = *(rig*)s;
            for (int y = i.bounds.y1; y <= i.bounds.y2; ++y) memcpy(r.glass + y * W + i.bounds.x1, (const uint8_t*)i.data + size_t(y - i.bounds.y1) * i.bounds.width() * 2u, i.bounds.width() * 2u);
            r.flushed += int(i.bounds.width()) * i.bounds.height();
            r.disp.flush_complete();
        }, this);
        CHECK(disp.buffers(update_mode::partial, sizeof(buffer), buffer) == uix_result::success);
    }
    int update() {
        flushed = 0;
        while (disp.dirty()) (void)disp.update();
        return flushed;
    }
    // whether what's shown is what drawing all of it again gives
    bool right() {
        (void)update();
        static uint16_t was[W * H];
        memcpy(was, glass, sizeof(was));
        disp.invalidate();
        (void)update();
        return memcmp(was, glass, sizeof(was)) == 0;
    }
    uint16_t at(int x, int y) const { return glass[y * W + x]; }
};
uint16_t raw(px p) { return uint16_t(p.value); }

gfx::vector_font& font() {
    static gfx::const_buffer_stream stream(monoxbold_data, sizeof(monoxbold_data));
    static gfx::ttf_font_decoder decoder(stream);
    static const bool ready = decoder.initialize() == gfx::gfx_result::success;
    static gfx::vector_font f(decoder);
    CHECK(ready);
    return f;
}
}  // namespace

TEST(controls_are_linked_in_order) {
    panel<surface_type> p, other;
    counter a, b, c;
    p.controls({&a, &b});
    CHECK(p.first() == &a && a.next() == &b && b.next() == nullptr && a.parent() == &p);
    p.add(c);
    CHECK(b.next() == &c);
    other.add(a);  // one place at a time
    CHECK(a.parent() == &other && p.first() == &b && a.next() == nullptr);
    {
        counter gone;
        p.add(gone);
        CHECK(c.next() == &gone);
    }
    CHECK(c.next() == nullptr);
    p.remove(b);
    CHECK(p.first() == &c && b.parent() == nullptr);
    p.add(c);  // again: to the front
    CHECK(p.first() == &c && c.next() == nullptr);
    p.add(other);
    other.add(p);  // it's in there
    p.add(p);
    CHECK(p.parent() == nullptr && other.parent() == &p);
}
TEST(controls_draw_only_what_changed) {
    rig r;
    panel<surface_type> root, inner;
    counter a, b;
    root.background_color(color(0, 0, 255, 255));
    root.controls({&a, &inner});
    inner.controls({&b});
    a.bounds(srect16(2, 3, 21, 12));
    inner.bounds(srect16(40, 30, 69, 49));
    b.bounds(srect16(20, 10, 60, 60));  // it hangs off the panel
    b.ink = gfx::color<px>::white;
    CHECK(r.disp.root() == nullptr);
    r.disp.root(root);
    CHECK(root.dimensions().width == W && r.update() == W * H);
    CHECK_EQ(r.at(2, 3), raw(gfx::color<px>::red));
    CHECK_EQ(r.at(1, 3), raw(gfx::color<px>::blue));
    CHECK_EQ(r.at(60, 40), raw(gfx::color<px>::white));
    CHECK_EQ(r.at(69, 49), raw(gfx::color<px>::white));
    CHECK_EQ(r.at(70, 49), raw(gfx::color<px>::blue));  // cut off
    CHECK_EQ(r.at(69, 50), raw(gfx::color<px>::blue));
    // one control's area, and nobody else's paint
    a.ink = gfx::color<px>::green;
    a.invalidate();
    b.paints = 0;
    CHECK_EQ(r.update(), 20 * 10);
    CHECK_EQ(b.paints, 0);
    b.invalidate();
    CHECK_EQ(r.update(), 10 * 10);  // only what shows of it
    a.bounds(srect16(4, 3, 23, 12));
    CHECK(r.right());
    CHECK_EQ(r.at(2, 3), raw(gfx::color<px>::blue));
    a.visible(false);
    CHECK(r.right());
    CHECK_EQ(r.at(10, 5), raw(gfx::color<px>::blue));
    a.invalidate();
    CHECK(!r.disp.dirty());
    a.visible(true);
    inner.visible(false);
    CHECK(r.right());
    b.invalidate();
    CHECK(!r.disp.dirty());
}
TEST(controls_hide_what_is_under_them) {
    rig r;
    panel<surface_type> root;
    counter under, over;
    root.controls({&under, &over});
    under.bounds(srect16(0, 0, 49, 49));
    over.bounds(srect16(10, 10, 29, 29));
    over.ink = gfx::color<px>::white;
    root.background_color(color(0, 0, 0, 255));
    r.disp.root(root);
    (void)r.update();
    under.paints = 0;
    over.invalidate();
    (void)r.update();
    CHECK_EQ(under.paints, 0);
    over.solid = false;
    over.invalidate();
    (void)r.update();
    CHECK(under.paints > 0);
}
TEST(display_root_can_come_and_go) {
    rig r;
    panel<surface_type> one, two;
    one.background_color(color(255, 0, 0, 255));
    two.background_color(color(255, 255, 255, 255));
    r.disp.root(one);
    (void)r.disp.update(false);  // in the middle of a frame
    r.disp.root(two);
    CHECK(r.right());
    for (int i = 0; i < W * H; ++i) CHECK(r.glass[i] == raw(gfx::color<px>::white));
    one.background_color(color(0, 255, 0, 255));  // it isn't shown
    CHECK(!r.disp.dirty());
    {
        panel<surface_type> brief;
        r.disp.root(brief);
        CHECK(r.disp.root() == &brief);
    }
    CHECK(r.disp.root() == nullptr);
    {
        rig other;
        other.disp.root(two);
        r.disp.root(two);  // from one display to another
        CHECK(other.disp.root() == nullptr);
    }
    CHECK(r.disp.root() == &two);
    CHECK(r.disp.dimensions(size16(60, 40)) == uix_result::success);
    CHECK(two.dimensions().width == 60 && two.dimensions().height == 40);
}
TEST(label_text_fits_any_control) {
    rig r;
    gfx::font_glyph_cache glyphs;
    panel<surface_type> root;
    label<surface_type> l;
    r.disp.glyph_cache(&glyphs);
    root.background_color(color(0, 0, 0, 255));
    root.add(l);
    r.disp.root(root);
    l.font(font());
    l.color(color(255, 255, 255, 255));
    const text_orientation ways[] = {text_orientation::horizontal, text_orientation::vertical_up, text_orientation::vertical_down};
    const char* const texts[] = {"CPU", "Memory", "72.14%", "g", "\xC2\xB0""C"};
    for (const text_orientation way : ways) {
        l.text_orientation(way);
        for (const char* text : texts) {
            l.text(text);
            for (const ssize16 d : {ssize16(30, 60), ssize16(60, 30), ssize16(12, 60), ssize16(70, 12), ssize16(9, 9)}) {
                l.bounds(srect16(spoint16(10, 5), d));
                const ssize16 t = l.text_dimensions();
                CHECK(t.width > 0 && t.width <= d.width && t.height <= d.height);
                // a pixel bigger doesn't
                const gfx::fixed24_8 size = l.actual_font_size();
                l.font_size(gfx::fixed24_8(int32_t((size.raw >> 8) + 1)));
                const ssize16 u = l.text_dimensions();
                CHECK(u.width > d.width || u.height > d.height || (way == text_orientation::horizontal ? u.height : u.width) >= (way == text_orientation::horizontal ? d.height : d.width));
                l.font_size(0);
                CHECK(l.actual_font_size() == size);
                CHECK(r.right());
                // and there's something there
                int lit = 0;
                for (int i = 0; i < W * H; ++i) lit += r.glass[i] != 0;
                CHECK(lit > 0);
            }
        }
    }
    // up and down are the same, turned over
    l.bounds(srect16(0, 0, W - 1, H - 1));
    l.text("Lf");
    l.text_orientation(text_orientation::vertical_up);
    (void)r.update();
    static uint16_t up[W * H];
    memcpy(up, r.glass, sizeof(up));
    l.text_orientation(text_orientation::vertical_down);
    (void)r.update();
    int64_t a = 0, b = 0;
    for (int i = 0; i < W * H; ++i) a += up[i], b += r.glass[i];
    CHECK(a != 0 && memcmp(up, r.glass, sizeof(up)) != 0);
}
TEST(label_autosize_takes_its_texts_size) {
    rig r;
    panel<surface_type> root;
    label<surface_type> l;
    root.background_color(color(0, 0, 0, 255));
    root.add(l);
    r.disp.root(root);
    l.font(font());
    l.color(color(255, 255, 255, 255));
    l.bounds(srect16(5, 6, 14, 15));
    l.text("ab");
    l.autosize(true);
    CHECK(l.dimensions().width == 10 && l.dimensions().height == 10);  // with no size, the text fits it
    l.font_size(16);
    const ssize16 small = l.dimensions();
    CHECK(l.bounds().x1 == 5 && l.bounds().y1 == 6 && small.width != 10);
    CHECK(l.text_dimensions().width == small.width && l.text_dimensions().height == small.height);
    CHECK(r.right());
    l.text("abcd");
    CHECK(l.dimensions().width == small.width * 2 && l.dimensions().height == small.height);
    CHECK(r.right());
    l.text_orientation(text_orientation::vertical_up);
    CHECK(l.dimensions().height == small.width * 2 && l.dimensions().width == small.height);
    CHECK(r.right());
    l.margins(gfx::smargins16(1, 2, 3, 4));
    CHECK(l.dimensions().height == small.width * 2 + 6 && l.dimensions().width == small.height + 4);
    l.autosize(false);
    l.text("a");
    CHECK(l.dimensions().height == small.width * 2 + 6);
    l.text(nullptr);
    l.text("");
    CHECK(r.right());
}
