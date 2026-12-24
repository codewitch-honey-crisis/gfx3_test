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
#if defined(ARDUINO) && defined(ESP32)
#include <esp_heap_caps.h>
#endif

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
// a display's buffers: PSRAM, or internal RAM and nothing else
#if defined(ARDUINO) && defined(ESP32)
inline void* panel_alloc(size_t bytes, bool psram) { return heap_caps_malloc(bytes, psram ? MALLOC_CAP_SPIRAM : MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); }
#else
inline void* panel_alloc(size_t bytes, bool) { return malloc(bytes); }
#endif
inline void panel_free(void* p) { free(p); }

// Target: what it draws on. The bench's strips are bitmaps, and uix's display gives a surface
template <typename Pixel, typename Target = bitmap<Pixel>>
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
    Target* m_to;
    size_t m_stride;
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
        : m_strip_mem((uint8_t*)strip), m_back_mem((uint8_t*)back), m_to(nullptr), m_stride(0), m_stream(monoxbold_data, sizeof(monoxbold_data)), m_decoder(m_stream), m_font(m_decoder),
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
    void strip(int w, int h) {
        m_strip = bitmap_type(size16(uint16_t(w), uint16_t(h)), m_strip_mem);
        m_stride = size_t(w) * 2u;
        if constexpr (gfx::helpers::is_same_v<Target, bitmap_type>) m_to = &m_strip;
    }
    // draws on this from now on. clip: the part of it that's in memory
    void on(Target& to, const srect16& clip) {
        m_to = &to;
        uint8_t* const a = to.span(point16(uint16_t(clip.x1), uint16_t(clip.y1))).data;
        m_stride = clip.height() > 1 ? size_t(to.span(point16(uint16_t(clip.x1), uint16_t(clip.y1 + 1))).data - a) : 0;
        // (as if the memory began at the screen's corner. Only what's in clip is touched)
        m_strip_mem = (uint8_t*)(uintptr_t(a) - uintptr_t(clip.y1) * m_stride - uintptr_t(clip.x1) * 2u);
    }
    void backing(int w, int h) { m_back = bitmap_type(size16(uint16_t(w), uint16_t(h)), m_back_mem); }
    uint8_t* strip_data() { return m_strip_mem; }
    size_t strip_stride() const { return m_stride; }
    const bitmap_type& strip_bitmap() const { return m_strip; }
    static srect16 rect(int x1, int y1, int x2, int y2) { return srect16(int16_t(x1), int16_t(y1), int16_t(x2), int16_t(y2)); }
    void ring_fill(int x1, int y1, int x2, int y2) { (void)m_back.fill((rect16)rect(x1, y1, x2, y2), color<Pixel>::black); }
    void fill(int x1, int y1, int x2, int y2, const ink& i) { (void)draw::fast_filled_rectangle(*m_to, rect(x1, y1, x2, y2), i.px); }
    // a color a segment, as espmon.hpp draws it: a linear_gradient over a strip this thin
    // takes about 20% more of the whole scrolling frame than these few dozen fills
    void gradient(int x1, int y1, int x2, int y2, int end) {
        const int w = x2 - x1 + 1, range = 62, step = (w + range - 1) / range + 1;
        for (int c = 0, x = x1; c < range && x <= x2; ++c, x += step) {
            Pixel px;
            convert(hsv_pixel<24>(uint8_t(range - 1 - c), 255, 255), &px);
            if (x > end) px = px.blend8(color<Pixel>::black, 95);
            (void)draw::fast_filled_rectangle(*m_to, rect(x, y1, x + step, y2), px);
        }
    }
    void frame(int x1, int y1, int x2, int y2, const ink& i) { (void)draw::fast_rectangle(*m_to, rect(x1, y1, x2, y2), i.px); }
    void line(espmon_bench::pt* pts, int n, const ink& i, int w, int cx1, int cy1, int cx2, int cy2) {
        static_assert(sizeof(spoint16) == sizeof(espmon_bench::pt), "points are two int16_t");
        (void)draw::polyline(m_back, const_spath16(size_t(n), (const spoint16*)(void*)pts), i.c, w, line_cap::butt, line_join::bevel, 4, m_cache, rect(cx1, cy1, cx2, cy2));
    }
    void copy(int dx, int dy, int sx1, int sy1, int sx2, int sy2) {
        (void)draw::copy(*m_to, spoint16(int16_t(dx), int16_t(dy)), m_back, (rect16)rect(sx1, sy1, sx2, sy2));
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
        (void)draw::fast_text(*m_to, rect(x + r.x, y + r.y, x + r.x + 999, y + r.y + 999), r.info, m_layout, i.px, m_glyphs);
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
        (void)draw::rasterize(*m_to, l.edges, i.px, fill_rule::non_zero, matrix::create_translate(x, y), m_cache);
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

template <typename Pixel, typename Ctx, typename OnImage>
void run_panels(Ctx& ctx, bool direct, OnImage on_image) {
    using painter = painter3<Pixel>;
    void* buffer = nullptr;
    void* back = nullptr;
    alignas(painter) static uint8_t mem[sizeof(painter)];
    painter* made = nullptr;
    const auto done = [&] {
        if (made != nullptr) {
            made->release();
            made->~painter();
        }
        made = nullptr;
        panel_free(buffer);
        panel_free(back);
        buffer = back = nullptr;
    };
    espmon_bench::run_panels<painter>(
        ctx,
        [&](const espmon_bench::panel& d, size_t backing) -> painter* {
            done();
            if (d.direct != direct) return nullptr;
            buffer = panel_alloc(d.buffer_bytes(), d.direct);
            back = panel_alloc(backing, d.direct);
            BENCH_PRINTF("%s: %u bytes to draw in, %u for the graph%s\n", d.name, unsigned(d.buffer_bytes()), unsigned(backing),
                         buffer == nullptr || back == nullptr ? ": there isn't that much" : "");
            if (buffer == nullptr || back == nullptr) return nullptr;
            return made = new (static_cast<void*>(mem)) painter(buffer, back);
        },
        [&](painter& p, const espmon_bench::panel& d, auto paint) { espmon_bench::capture_panel(p, d, paint, on_image); });
    done();
}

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
    // the displays Espmon has to run on. The small ones are SPI, so big endian, and what
    // they need has to be in internal RAM. The others are RGB panels, in PSRAM
    run_panels<px_t>(ctx, false, on_image);
    run_panels<rgb_pixel<16>>(ctx, true, on_image);
    return true;
}
}  // namespace bench
#endif
