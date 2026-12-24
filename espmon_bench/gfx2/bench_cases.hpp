// Espmon's screen in gfx 2.x (../common/espmon_scene.hpp), for the desktop
// runner (../common/desktop_main.hpp) and the devices' (../../embedded_bench/src/main.cpp).
// The draws are the ones espmon.hpp makes. gfx 2.x stores rgb565 big endian,
// as SPI panels take it.
#ifndef GFX_BENCH_CASES_HPP
#define GFX_BENCH_CASES_HPP
#include <gfx.hpp>
#include <stdint.h>
#include <stdlib.h>

#include "bench_report.hpp"
#include "espmon_scene.hpp"
#include "monoxbold_data.hpp"

#ifdef BENCH_WRAP_MALLOC  // on a device: embedded_bench/src/heap_count.cpp
extern "C" {
size_t bench_heap_live(void);
size_t bench_heap_peak(void);
void bench_heap_reset_peak(void);
}
#endif

namespace bench {
using namespace gfx;
using px_t = rgb_pixel<16>;
using bmp_t = bitmap<px_t>;
static constexpr const char* k_lib = "gfx2";
static constexpr const char* k_description = "Espmon's screen in gfx 2.11.10, 320x240 rgb565";
inline size_t buffer_bytes() { return 320 * 240 * 2; }  // the graph's backing
inline size_t sram_buffer_bytes() { return espmon_bench::k_strip_bytes; }

class painter2 final {
   public:
    struct ink {
        rgba_pixel<32> c;
        px_t px;
    };

   private:
    struct readout {
        const_buffer_stream stream;
        tt_font font;
        font_draw_cache glyphs;
        font_measure_cache measures;
        text_info info;
        int x, y;
        readout() : stream(monoxbold_data, sizeof(monoxbold_data)), x(0), y(0) {
            glyphs.initialize();
            measures.initialize();
            info.text_font = &font;
            info.encoding = &text_encoding::utf8;
            info.draw_cache = &glyphs;
            info.measure_cache = &measures;
        }
    };
    struct label {
        const_buffer_stream stream;
        canvas_path path;
        rectf bounds;
        int w, h;
        const char* text;
        bool built;
        label() : stream(monoxbold_data, sizeof(monoxbold_data)), w(0), h(0), text(nullptr), built(false) {}
    };
    uint8_t* m_strip_mem;
    uint8_t* m_back_mem;
    bmp_t m_strip, m_back;
    mask_draw_cache m_cache;
    readout m_values[4];
    label m_sections[2];

    void build(label& l) {
        canvas_text_info ti(l.text, l.stream);
        ti.font_size = float(l.w);
        for (int pass = 0; pass < 2; ++pass) {
            if (!l.path.initialized()) l.path.initialize();
            l.path.clear();
            l.path.text({0.f, 0.f}, ti);
            l.bounds = l.path.bounds(false);
            const float along = l.bounds.x2 - l.bounds.x1 + 1.f;
            if (along <= l.h * .8f) break;
            ti.font_size *= l.h * .8f / along;
        }
        l.built = true;
    }

   public:
    painter2(void* strip, void* back) : m_strip_mem((uint8_t*)strip), m_back_mem((uint8_t*)back) {}
    ink make(uint8_t r, uint8_t g, uint8_t b, uint8_t a) const {
        ink i;
        i.c = rgba_pixel<32>(r, g, b, a);
        convert(rgb_pixel<24>(r, g, b), &i.px);
        return i;
    }
    ink hue(uint8_t h) const {
        hsva_pixel<32> px = color<hsva_pixel<32>>::red;
        px.channel<channel_name::H>(h);
        ink i;
        convert(px, &i.px);
        return i;
    }
    ink dim(const ink& i, uint8_t a) const {
        ink r;
        r.px = i.px.blend(color<px_t>::black, a / 255.f);
        return r;
    }
    ink solid(const ink& i) const { return i; }
    uint16_t raw(const ink& i) const { return uint16_t(i.px.swapped()); }
    void strip(int w, int h) { m_strip = bmp_t(size16(w, h), m_strip_mem); }
    void backing(int w, int h) { m_back = bmp_t(size16(w, h), m_back_mem); }
    uint8_t* strip_data() { return m_strip_mem; }
    size_t strip_stride() const { return m_strip.dimensions().width * 2u; }
    const bmp_t& strip_bitmap() const { return m_strip; }
    void ring_fill(int x1, int y1, int x2, int y2) { m_back.fill(rect16(x1, y1, x2, y2), color<px_t>::black); }
    void fill(int x1, int y1, int x2, int y2, const ink& i) { draw::filled_rectangle(m_strip, srect16(x1, y1, x2, y2), i.px); }
    // (a color a segment, as espmon.hpp draws it)
    void gradient(int x1, int y1, int x2, int y2, int end) {
        const int w = x2 - x1 + 1, range = 62, step = (w + range - 1) / range + 1;
        for (int c = 0, x = x1; c < range && x <= x2; ++c, x += step) {
            const ink full = hue(uint8_t(range - 1 - c));
            fill(x, y1, x + step, y2, x > end ? dim(full, 95) : full);
        }
    }
    void frame(int x1, int y1, int x2, int y2, const ink& i) { draw::rectangle(m_strip, srect16(x1, y1, x2, y2), i.px); }
    void line(espmon_bench::pt* pts, int n, const ink& i, int w, int cx1, int cy1, int cx2, int cy2) {
        const srect16 clip(cx1, cy1, cx2, cy2);
        static_assert(sizeof(spoint16) == sizeof(espmon_bench::pt), "points are two int16_t");
        draw::aa_polyline(m_back, spath16(n, (spoint16*)(void*)pts), i.c, int16_t(w), line_cap::butt, line_join::bevel, 4, &m_cache, &clip);
    }
    void copy(int dx, int dy, int sx1, int sy1, int sx2, int sy2) {
        draw::bitmap(m_strip, srect16(dx, dy, dx + sx2 - sx1, dy + sy2 - sy1), m_back, rect16(sx1, sy1, sx2, sy2), bitmap_resize::crop);
    }
    void value(int n, const char* text, int w, int h) {
        readout& r = m_values[n];
        if (!r.font.initialized()) {
            r.font = tt_font(r.stream, float(h), font_size_units::em);
            r.font.initialize();
        }
        r.info.text_sz(text);
        size16 area;
        if (r.font.measure(uint16_t(-1), r.info, &area) != gfx_result::success) return;
        r.x = w - area.width - w / 10;
        r.y = (h - area.height) / 2;
    }
    void value(int n, int x, int y, const ink& i) {
        readout& r = m_values[n];
        draw::text(m_strip, srect16(x + r.x, y + r.y, x + r.x + 1000, y + r.y + 1000), r.info, i.c);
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
        canvas cvs(m_strip.dimensions());
        if (cvs.initialize() != gfx_result::success || draw::canvas(m_strip, cvs) != gfx_result::success) return;
        cvs.fill_paint_type(paint_type::solid);
        cvs.stroke_paint_type(paint_type::none);
        cvs.fill_color(vector_pixel(255, i.c.channel<0>(), i.c.channel<1>(), i.c.channel<2>()));
        // bottom to top, in the middle of the box
        matrix m = matrix::create_translate(x + (l.w + l.bounds.height()) * .5f, y + (l.h + l.bounds.width()) * .5f);
        cvs.transform(m.rotate(math::deg2rad(-90)).translate(-l.bounds.x1, -l.bounds.y2));
        cvs.path(l.path);
        cvs.render();
    }
    void release() {
        m_cache = mask_draw_cache();
        for (readout& r : m_values) {
            r.glyphs.clear();
            r.measures.clear();
        }
        for (label& l : m_sections) {
            l.path.deinitialize();
            l.built = false;
        }
    }
};

template <typename Ctx, typename OnImage>
bool run_all(void* mem, void* sram_mem, Ctx& ctx, OnImage on_image) {
#if defined(BENCH_COUNT_MALLOC) || defined(BENCH_WRAP_MALLOC)
    ram_source() = ram_counter{bench_heap_live, bench_heap_peak, bench_heap_reset_peak};
#endif
    if (mem == nullptr || sram_mem == nullptr) {
        BENCH_PRINTF("Espmon's screen needs both of the bench's buffers\n");
        return false;
    }
    static painter2 p(sram_mem, mem);
    const ram_kept kept([] { p.release(); });
    espmon_bench::run_cases(p, "", ctx, [&](const char* group, const char* name, const char* variant, auto paint) {
        espmon_bench::capture(p, group, name, variant, paint, on_image);
    });
    return true;
}
}  // namespace bench
#endif
