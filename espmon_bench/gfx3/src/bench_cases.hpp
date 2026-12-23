// Espmon's screen in gfx3 (../../common/espmon_scene.hpp), for the desktop
// runner (../../common/desktop_main.hpp) and the devices'
// (../../../embedded_bench/src/main.cpp).
//
// The rows joined with gfx 2.x's are big endian rgb565, which is how 2.x
// always stores it and how SPI panels take it. "native" is gfx3's rgb565 in the
// machine's own byte order (an RGB panel's), and has no gfx 2.x row.
#ifndef GFX_BENCH_CASES_HPP
#define GFX_BENCH_CASES_HPP
// What draws take without a cache is counted too. (gfx.hpp can't have been included yet.)
#ifdef GFX_DRAW_ALLOCATOR
#error include bench_cases.hpp before gfx.hpp
#endif
namespace gfx {
struct allocator;
}
namespace bench {
gfx::allocator& draw_heap();
}
#define GFX_DRAW_ALLOCATOR ::bench::draw_heap()
#include <gfx.hpp>
#include <stdint.h>
#include <stdlib.h>

#include "bench_report.hpp"
#include "espmon_scene.hpp"
#include "monoxbold_data.hpp"

namespace bench {
using namespace gfx;
using px_t = rgb_pixel<16, endian::big>;
using bmp_t = bitmap<px_t>;
static constexpr const char* k_lib = "gfx3";
static constexpr const char* k_description = "Espmon's screen in gfx 3.0, 320x240 rgb565";
inline size_t buffer_bytes() { return 320 * 240 * 2; }  // the graph's backing
inline size_t sram_buffer_bytes() { return espmon_bench::k_strip_bytes; }
inline stats_allocator& heap() {
    static stats_allocator h(default_allocator());
    return h;
}
inline allocator& draw_heap() { return heap(); }

template <typename Pixel>
class painter3 final {
    using bitmap_type = bitmap<Pixel>;

   public:
    struct ink {
        rgba_pixel<32> c;
        Pixel px;
    };

   private:
    struct readout {
        text_info info;
        int x, y;
    };
    struct label {
        edge_list edges;
        int w, h;
        const char* text;
        bool built;
        label() : edges(heap()), w(0), h(0), text(nullptr), built(false) {}
    };
    uint8_t* m_strip_mem;
    uint8_t* m_back_mem;
    bitmap_type m_strip, m_back;
    const_buffer_stream m_stream;
    ttf_font_decoder m_decoder;
    vector_font m_font;
    draw_cache m_cache;
    font_glyph_cache m_glyphs;
    text_layout_cache m_measures;
    default_text_layout m_layout;
    readout m_values[4];
    label m_sections[2];

    void build(label& l) {
        default_text_layout up(text_justify::center, text_wrap::none, rotation::rotate270);
        text_info info(l.text, m_font, m_font.em_size(l.w));
        const srect16 r(0, 0, int16_t(l.w - 1), int16_t(l.h - 1));
        srect16 area;
        if (up.measure(info, r, &area) != gfx_result::success) return;
        if (area.height() * 10 > l.h * 8) info.set_font_size(m_font.em_size(coord(l.w * l.h * 8 / (area.height() * 10))));
        l.built = l.edges.flatten(text_edges(r, info, up)) == gfx_result::success;
    }

   public:
    painter3(void* strip, void* back)
        : m_strip_mem((uint8_t*)strip), m_back_mem((uint8_t*)back), m_stream(monoxbold_data, sizeof(monoxbold_data)), m_decoder(m_stream), m_font(m_decoder),
          m_cache(heap()), m_glyphs(heap()), m_measures(64, heap()), m_layout(text_justify::top_left, text_wrap::none) {
        if (m_decoder.initialize() != gfx_result::success) BENCH_PRINTF("the font didn't open\n");
        m_layout.cache = &m_measures;
    }
    ink make(uint8_t r, uint8_t g, uint8_t b, uint8_t a) const {
        ink i;
        i.c = rgba_pixel<32>(r, g, b, a);
        convert(rgb_pixel<24>(r, g, b), &i.px);
        return i;
    }
    ink solid(const ink& i) const { return i; }
    uint16_t raw(const ink& i) const { return uint16_t(i.px.value); }
    void strip(int w, int h) { m_strip = bitmap_type(size16(uint16_t(w), uint16_t(h)), m_strip_mem); }
    void backing(int w, int h) { m_back = bitmap_type(size16(uint16_t(w), uint16_t(h)), m_back_mem); }
    uint8_t* strip_data() { return m_strip_mem; }
    size_t strip_stride() const { return m_strip.dimensions().width * 2u; }
    const bitmap_type& strip_bitmap() const { return m_strip; }
    static srect16 rect(int x1, int y1, int x2, int y2) { return srect16(int16_t(x1), int16_t(y1), int16_t(x2), int16_t(y2)); }
    void ring_fill(int x1, int y1, int x2, int y2) { (void)m_back.fill((rect16)rect(x1, y1, x2, y2), color<Pixel>::black); }
    void fill(int x1, int y1, int x2, int y2, const ink& i) { (void)draw::fast_filled_rectangle(m_strip, rect(x1, y1, x2, y2), i.px); }
    // a color a segment, as espmon.hpp draws it: a linear_gradient over a strip this thin
    // takes about 20% more of the whole scrolling frame than these few dozen fills
    void gradient(int x1, int y1, int x2, int y2, int end) {
        const int w = x2 - x1 + 1, range = 62, step = (w + range - 1) / range + 1;
        for (int c = 0, x = x1; c < range && x <= x2; ++c, x += step) {
            Pixel px;
            convert(hsv_pixel<24>(uint8_t(range - 1 - c), 255, 255), &px);
            if (x > end) px = px.blend8(color<Pixel>::black, 95);
            (void)draw::fast_filled_rectangle(m_strip, rect(x, y1, x + step, y2), px);
        }
    }
    void frame(int x1, int y1, int x2, int y2, const ink& i) { (void)draw::fast_rectangle(m_strip, rect(x1, y1, x2, y2), i.px); }
    void line(espmon_bench::pt* pts, int n, const ink& i, int w, int cx1, int cy1, int cx2, int cy2) {
        static_assert(sizeof(spoint16) == sizeof(espmon_bench::pt), "points are two int16_t");
        (void)draw::polyline(m_back, const_spath16(size_t(n), (const spoint16*)(void*)pts), i.c, w, line_cap::butt, line_join::bevel, 4, m_cache, rect(cx1, cy1, cx2, cy2));
    }
    void copy(int dx, int dy, int sx1, int sy1, int sx2, int sy2) {
        (void)draw::copy(m_strip, spoint16(int16_t(dx), int16_t(dy)), m_back, (rect16)rect(sx1, sy1, sx2, sy2));
    }
    void value(int n, const char* text, int w, int h) {
        readout& r = m_values[n];
        r.info = text_info(text, m_font, m_font.em_size(h));
        srect16 area;
        if (m_layout.measure(r.info, rect(0, 0, 999, 999), &area) != gfx_result::success) return;
        r.x = w - area.width() - w / 10;
        r.y = (h - area.height()) / 2;
    }
    void value(int n, int x, int y, const ink& i) {
        const readout& r = m_values[n];
        (void)draw::fast_text(m_strip, rect(x + r.x, y + r.y, x + r.x + 999, y + r.y + 999), r.info, m_layout, i.px, m_glyphs);
    }
    void section(int n, const char* text, int w, int h) {
        label& l = m_sections[n];
        if (l.built && l.text == text) return;
        l.text = text;
        l.w = w;
        l.h = h;
        build(l);
    }
    void section(int n, int x, int y, const ink& i) {
        label& l = m_sections[n];
        if (!l.built) build(l);
        (void)draw::rasterize(m_strip, l.edges, i.px, fill_rule::non_zero, matrix::create_translate(x, y), m_cache);
    }
    void release() {
        m_cache.release();
        m_glyphs.clear();
        m_measures.clear(true);
        for (label& l : m_sections) {
            l.edges.clear(true);
            l.built = false;
        }
    }
};

template <typename Ctx, typename OnImage>
bool run_all(void* mem, void* sram_mem, Ctx& ctx, OnImage on_image) {
    ram_source() = ram_counter{[] { return heap().live(); }, [] { return heap().peak(); }, [] { heap().reset_stats(); }};
    if (mem == nullptr || sram_mem == nullptr) {
        BENCH_PRINTF("Espmon's screen needs both of the bench's buffers\n");
        return false;
    }
    {
        painter3<px_t> p(sram_mem, mem);
        const ram_kept kept([&] { p.release(); });
        espmon_bench::run_cases(p, "", ctx, [&](const char* group, const char* name, const char* variant, auto paint) {
            espmon_bench::capture(p, group, name, variant, paint, on_image);
        });
    }
    {
        painter3<rgb_pixel<16>> p(sram_mem, mem);
        const ram_kept kept([&] { p.release(); });
        espmon_bench::run_cases(p, "native", ctx, [](const char*, const char*, const char*, auto) {});
    }
    return true;
}
}  // namespace bench
#endif
