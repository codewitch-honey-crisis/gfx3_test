// gfx3 bench cases, shared by the desktop runner (gfx3/src/main.cpp) and the
// ESP32 runner (embedded_bench/src/main.cpp, gfx3-* envs). gfx3 comes from this
// repository's gfx/ folder.
//
// Groups (the collate key is group + case + variant):
//   sram  : the same kinds of draw into a 320x48 rgb565 strip (30 KiB): the
//           size of a uix back buffer, which on a classic ESP32 lives in
//           internal RAM, where PSRAM bandwidth doesn't cap it
//   draw  : fast_*, head to head with 2.x's aliased draws: the same kind of
//           shape at the same size, same names, same 320x240 rgb565
//           destination (../../src/bench_cases.hpp). Like for like, not pixel
//           for pixel.
//   fmt   : the same draws into 1-bit and 24-bit bitmaps
//   pixel : pixel conversion and bitmap fill
//   text  : fast_text with a .fon (1 bit), a .vlw (8 bits) and 16 pixel .ttf and
//           .otf, with no caches and with a font_glyph_cache and text_layout_cache ("cached"), head
//           to head with 2.x's draw::text; the strip's are in sram
//   image : draw::fast_image of a photo (jpg and png, 320x240) and a sprite
//           with alpha, head to head with 2.x's draw::image, then what only
//           gfx3 does: any scale, turns, transforms, clip shapes, dithering.
//           Each call opens the file too
//   ("aa" in the aa and shadow groups is a draw given no cache, which takes scratch
//   memory from the heap. In sram it's one kept off the heap: draw_cache_none.)
//   shadow: gfx3 only: draw::shadow() of boxes, an ellipse and a path, with no
//           cache ("aa") and with one ("aa+cache"); the strip's are in sram
//   gfx3  : gfx3 only: text wrapped, turned, resized and painted, arcs, polyline, an indexed target, a surface, gfx::math
//
// BENCH_NO_IMAGES leaves the image and dither groups out, and BENCH_IMAGES_ONLY everything
// else: a Teensy 4.1 runs code from RAM, and all of it at once doesn't fit.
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
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "bench_report.hpp"
#ifndef BENCH_SRAM_ONLY  // (no RAM to spare for the fonts on an ESP8266)
#include "bench_text.hpp"
#include "bench_photo.hpp"
#include "../../../test_images/test_images.hpp"
#endif

namespace bench {
using namespace gfx;
using px_t = rgb_pixel<16>;
using bmp_t = bitmap<px_t>;
static constexpr const char* k_lib = "gfx3";
static constexpr const char* k_description = "gfx 3.0 (in development), 320x240 rgb565";
// every cache in the cases takes its memory here, so each case's can be counted
inline stats_allocator& heap() {
    static stats_allocator h(default_allocator());
    return h;
}
inline allocator& draw_heap() { return heap(); }
static constexpr float k_pi = 3.14159265358979f;
static const size16 k_dim(320, 240);
// one block serves every bitmap in the run: the 320x240 rgb565 one is the largest
inline size_t buffer_bytes() { return bmp_t::sizeof_buffer(k_dim); }
// the sram group's strip: 320x48 rgb565, 30720 bytes (internal RAM on a device)
static const size16 k_sram_dim(320, 48);
inline size_t sram_buffer_bytes() { return bmp_t::sizeof_buffer(k_sram_dim); }

static const px_t k_ink = color<px_t>::royal_blue;
static const rgba_pixel<32> k_half_ink(65, 105, 225, 128);

// zigzag polyline, 32 points, and a 10 point star: the same points as 2.x's
static spoint16 g_zig[32];
static spoint16 g_graph[101];  // espmon's graph (see init_geometry)
static spoint16 g_star[10];
static spoint16 g_star_s[10];  // the star, small enough for the 48-row strip
static spoint16 g_zig_s[32];   // the zigzag, in the strip
// the paint cases' texture: 32x32 rgb565, every pixel different
static uint8_t g_tex_buf[32 * 32 * 2];
static inline bitmap<px_t> paint_texture() {
    bitmap<px_t> t(size16(32, 32), g_tex_buf);
    static bool done = false;
    if (!done) {
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 32; ++x) (void)t.point(point16(uint16_t(x), uint16_t(y)), px_t(uint8_t(x), uint8_t(y * 2), uint8_t((x + y) & 31)));
        done = true;
    }
    return t;
}
// the paint cases' stops: rgba, as 2.x's canvas takes them
static const gradient_stop<rgba_pixel<32>> g_lin_stops[] = {{0, rgba_pixel<32>(255, 0, 0, 255)}, {ufixed16_16::from_raw(32768), rgba_pixel<32>(0, 255, 0, 255)}, {1, rgba_pixel<32>(0, 0, 255, 255)}};
static const gradient_stop<rgba_pixel<32>> g_rad_stops[] = {{0, rgba_pixel<32>(255, 255, 255, 255)}, {1, rgba_pixel<32>(65, 105, 225, 255)}};
static const gradient_stop<rgba_pixel<32>> g_five_stops[] = {{0, rgba_pixel<32>(255, 0, 0, 255)},
                                                             {ufixed16_16::from_raw(16384), rgba_pixel<32>(255, 255, 0, 255)},
                                                             {ufixed16_16::from_raw(32768), rgba_pixel<32>(0, 255, 0, 255)},
                                                             {ufixed16_16::from_raw(49152), rgba_pixel<32>(0, 255, 255, 255)},
                                                             {1, rgba_pixel<32>(0, 0, 255, 255)}};
static const gradient_stop<rgba_pixel<32>> g_alpha_stops[] = {{0, rgba_pixel<32>(255, 0, 0, 255)}, {1, rgba_pixel<32>(0, 0, 255, 64)}};
// copy sources: 64x40 sprites in three formats. They share one buffer (in
// internal RAM on a device), filled just before the cases that use each one,
// so a small-RAM board (ESP8266) has room for the strip too.
static const size16 k_sprite_dim(64, 40);
static uint8_t g_spr_buf[64 * 40 * 4];
// calls f(x, y, r, g, b, a) for each sprite pixel
template <typename F>
static inline void sprite_each(F f) {
    for (uint16_t y = 0; y < 40; ++y) {
        for (uint16_t x = 0; x < 64; ++x) {
            const uint8_t r = uint8_t(x * 4), g = uint8_t(y * 6), b = uint8_t((x + y) * 2);
            // alpha: transparent border, opaque core, a ramp between
            const int edge = (x < y ? x : y) < (63 - x < 39 - y ? 63 - x : 39 - y) ? (x < y ? x : y) : (63 - x < 39 - y ? 63 - x : 39 - y);
            const uint8_t a = uint8_t(edge < 2 ? 0 : edge > 12 ? 255 : edge * 20);
            f(x, y, r, g, b, a);
        }
    }
}
static inline bitmap<rgb_pixel<16>> sprite565() {
    bitmap<rgb_pixel<16>> s(k_sprite_dim, g_spr_buf);
    sprite_each([&](uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b, uint8_t) {
        s.point(point16(x, y), rgb_pixel<16>(uint8_t(r >> 3), uint8_t(g >> 2), uint8_t(b >> 3)));
    });
    return s;
}
static inline bitmap<rgb_pixel<24>> sprite888() {
    bitmap<rgb_pixel<24>> s(k_sprite_dim, g_spr_buf);
    sprite_each([&](uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b, uint8_t) { s.point(point16(x, y), rgb_pixel<24>(r, g, b)); });
    return s;
}
static inline bitmap<rgba_pixel<32>> sprite8888() {
    bitmap<rgba_pixel<32>> s(k_sprite_dim, g_spr_buf);
    sprite_each([&](uint16_t x, uint16_t y, uint8_t r, uint8_t g, uint8_t b, uint8_t a) { s.point(point16(x, y), rgba_pixel<32>(r, g, b, a)); });
    return s;
}
static inline void init_geometry() {
    {
        // espmon's graph: 101 samples of a random walk, 3 px apart, in a
        // 303x100 control at (8, 70) (area inset by 1)
        uint32_t seed = 12345;
        int v = 128;
        for (int j = 0; j < 101; ++j) {
            seed = seed * 1103515245u + 12345u;
            v += int((seed >> 16) % 61) - 30;
            if (v < 0) v = 0;
            if (v > 255) v = 255;
            g_graph[j] = spoint16((int16_t)(9 + 3 * j), (int16_t)(71 + ((255 - v) * 97 + 254) / 255));
        }
    }
    for (int i = 0; i < 32; ++i) {
        g_zig[i] = spoint16((int16_t)(10.f + i * 9.5f), (int16_t)((i & 1) ? 60.f : 180.f));
        g_zig_s[i] = spoint16((int16_t)(10.f + i * 9.5f), (int16_t)((i & 1) ? 6.f : 42.f));
    }
    for (int i = 0; i < 10; ++i) {
        const float r = (i & 1) ? 45.f : 110.f;
        const float a = -k_pi / 2 + i * k_pi / 5;
        g_star[i] = spoint16((int16_t)lroundf(160.f + r * cosf(a)), (int16_t)lroundf(120.f + r * sinf(a)));
        const float rs = (i & 1) ? 9.f : 22.f;
        g_star_s[i] = spoint16((int16_t)lroundf(160.f + rs * cosf(a)), (int16_t)lroundf(24.f + rs * sinf(a)));
    }
}

// ---- draw: head to head with 2.x --------------------------------------------
struct draw_case {
    const char* name;
    void (*fn)(bmp_t& b);
};
// 200x150 at (60,45). 2.x's rounded-corner ratio .12 is 24x18 corner radii.
static const draw_case k_draw_cases[] = {
    {"point x1000", [](bmp_t& b) { for (int i = 0; i < 1000; ++i) draw::fast_point(b, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 240)), k_ink); }},
    {"line horizontal 300", [](bmp_t& b) { draw::fast_line(b, srect16(10, 120, 309, 120), k_ink); }},
    {"line vertical 220", [](bmp_t& b) { draw::fast_line(b, srect16(160, 10, 160, 229), k_ink); }},
    {"line diagonal 290x190", [](bmp_t& b) { draw::fast_line(b, srect16(10, 10, 300, 200), k_ink); }},
    {"line short 20x6", [](bmp_t& b) { draw::fast_line(b, srect16(50, 50, 70, 56), k_ink); }},
    {"line mostly offscreen", [](bmp_t& b) { draw::fast_line(b, srect16(-30000, -20000, 30000, 20000), k_ink); }},
    {"rectangle 200x150", [](bmp_t& b) { draw::fast_rectangle(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled rectangle 200x150", [](bmp_t& b) { draw::fast_filled_rectangle(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled rectangle 4x4 (per-call cost)", [](bmp_t& b) { draw::fast_filled_rectangle(b, srect16(100, 100, 103, 103), k_ink); }},
    {"filled rectangle 320x240", [](bmp_t& b) { draw::fast_filled_rectangle(b, srect16(0, 0, 319, 239), k_ink); }},
    {"filled rectangle 200x150 alpha", [](bmp_t& b) { draw::fast_filled_rectangle(b, srect16(60, 45, 259, 194), k_half_ink); }},
    {"ellipse 200x150", [](bmp_t& b) { draw::fast_ellipse(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled ellipse 200x150", [](bmp_t& b) { draw::fast_filled_ellipse(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled ellipse 16x16", [](bmp_t& b) { draw::fast_filled_ellipse(b, srect16(50, 50, 65, 65), k_ink); }},
    {"filled ellipse 200x150 clipped", [](bmp_t& b) { const srect16 c(110, 80, 209, 159); draw::fast_filled_ellipse(b, srect16(60, 45, 259, 194), k_ink, c); }},
    {"filled ellipse 200x150 alpha", [](bmp_t& b) { draw::fast_filled_ellipse(b, srect16(60, 45, 259, 194), k_half_ink); }},
    {"rounded rectangle 200x150 r24x18", [](bmp_t& b) { draw::fast_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, ssize16(24, 18)); }},
    {"filled rounded rect 200x150 r24x18", [](bmp_t& b) { draw::fast_filled_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, ssize16(24, 18)); }},
    // 2.x arcs are quarter ellipses: here, 90 degrees of the 200x150 ellipse
    {"arc quarter 100x75", [](bmp_t& b) { draw::fast_arc(b, srect16(60, 45, 259, 194), k_ink, int16_t(180), int16_t(270)); }},
    {"filled arc quarter 100x75", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(60, 45, 259, 194), k_ink, int16_t(180), int16_t(270)); }},
    {"polygon star 10pt", [](bmp_t& b) { draw::fast_polygon(b, const_spath16(10, g_star), k_ink); }},
    {"filled polygon star 10pt evenodd", [](bmp_t& b) { draw::fast_filled_polygon(b, const_spath16(10, g_star), k_ink, fill_rule::even_odd); }},
};

// ---- sram: the same kinds of draw into a 320x48 strip ------------------------
// 2.x's corner ratio .1 of 200x40 is 20x4 radii. 2.x's quarter arc of a 60x20
// rect is 90 degrees of the 120x40 ellipse here.
static const draw_case k_sram_cases[] = {
    {"bitmap fill 320x48", [](bmp_t& b) { b.fill(b.bounds(), k_ink); }},
    {"point x1000", [](bmp_t& b) { for (int i = 0; i < 1000; ++i) draw::fast_point(b, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 48)), k_ink); }},
    {"line vertical 40", [](bmp_t& b) { draw::fast_line(b, srect16(160, 4, 160, 43), k_ink); }},
    {"line diagonal 300x40", [](bmp_t& b) { draw::fast_line(b, srect16(10, 4, 309, 43), k_ink); }},
    {"rectangle 200x40", [](bmp_t& b) { draw::fast_rectangle(b, srect16(60, 4, 259, 43), k_ink); }},
    {"filled rectangle 200x40", [](bmp_t& b) { draw::fast_filled_rectangle(b, srect16(60, 4, 259, 43), k_ink); }},
    {"filled rectangle 200x40 alpha", [](bmp_t& b) { draw::fast_filled_rectangle(b, srect16(60, 4, 259, 43), k_half_ink); }},
    {"ellipse 120x40", [](bmp_t& b) { draw::fast_ellipse(b, srect16(100, 4, 219, 43), k_ink); }},
    {"filled ellipse 120x40", [](bmp_t& b) { draw::fast_filled_ellipse(b, srect16(100, 4, 219, 43), k_ink); }},
    {"filled ellipse 120x40 alpha", [](bmp_t& b) { draw::fast_filled_ellipse(b, srect16(100, 4, 219, 43), k_half_ink); }},
    {"rounded rectangle 200x40 r20x4", [](bmp_t& b) { draw::fast_rounded_rectangle(b, srect16(60, 4, 259, 43), k_ink, ssize16(20, 4)); }},
    {"filled rounded rect 200x40 r20x4", [](bmp_t& b) { draw::fast_filled_rounded_rectangle(b, srect16(60, 4, 259, 43), k_ink, ssize16(20, 4)); }},
    {"arc quarter 60x20", [](bmp_t& b) { draw::fast_arc(b, srect16(100, 4, 219, 43), k_ink, int16_t(180), int16_t(270)); }},
    {"filled arc quarter 60x20", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(100, 4, 219, 43), k_ink, int16_t(180), int16_t(270)); }},
    {"polygon star 10pt small", [](bmp_t& b) { draw::fast_polygon(b, const_spath16(10, g_star_s), k_ink); }},
    {"filled polygon star 10pt small evenodd", [](bmp_t& b) { draw::fast_filled_polygon(b, const_spath16(10, g_star_s), k_ink, fill_rule::even_odd); }},
};

// ---- gfx3 only ----------------------------------------------------------------
static const draw_case k_gfx3_cases[] = {
    {"arc 270deg 200x150", [](bmp_t& b) { draw::fast_arc(b, srect16(60, 45, 259, 194), k_ink, int16_t(0), int16_t(270)); }},
    {"filled arc 270deg 200x150", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(60, 45, 259, 194), k_ink, int16_t(0), int16_t(270)); }},
    {"filled arc 30deg 200x150", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(60, 45, 259, 194), k_ink, int16_t(-15), int16_t(15)); }},
    {"polyline zigzag 32pt", [](bmp_t& b) { draw::fast_polyline(b, const_spath16(32, g_zig), k_ink); }},
    {"polygon star 10pt alpha", [](bmp_t& b) { draw::fast_polygon(b, const_spath16(10, g_star), k_half_ink); }},
    {"filled polygon star 10pt nonzero", [](bmp_t& b) { draw::fast_filled_polygon(b, const_spath16(10, g_star), k_ink, fill_rule::non_zero); }},
};


// ---- sram aa: anti-aliased draws into the strip ------------------------------
// The way UI code draws on SPI panels: into an internal-RAM back buffer, with
// its scratch in internal RAM too ("aa+cache": a draw_cache over a static
// buffer; "aa": the 512-byte stack buffer). gfx 2.x draws the same shapes
// with its aa_ routines under the same names.
#ifndef BENCH_SRAM_CACHE_BYTES
#ifdef BENCH_SRAM_ONLY
#define BENCH_SRAM_CACHE_BYTES 4096
#else
#define BENCH_SRAM_CACHE_BYTES 8192
#endif
#endif
static const rgba_pixel<32> k_shade(0, 0, 0, 96);  // what the shadows are drawn in
struct sram_aa_case {
    const char* name;
    gfx_result (*fn)(bmp_t& b, draw_cache& c);
};
static const sram_aa_case k_sram_aa_cases[] = {
    {"aa line w1 300x40", [](bmp_t& b, draw_cache& c) { return draw::line(b, srect16(10, 4, 309, 43), k_ink, 1, line_cap::butt, c); }},
    {"aa line w3 short 20x6", [](bmp_t& b, draw_cache& c) { return draw::line(b, srect16(50, 20, 70, 26), k_ink, 3, line_cap::round, c); }},
    {"aa polyline 32pt w3 round",
     [](bmp_t& b, draw_cache& c) { return draw::polyline(b, const_spath16(32, g_zig_s), k_ink, 3, line_cap::round, line_join::round, 4, c); }},
    {"aa polygon star small w2 miter", [](bmp_t& b, draw_cache& c) { return draw::polygon(b, const_spath16(10, g_star_s), k_ink, 2, line_join::miter, 4, c); }},
    {"aa rrect stroke 200x40 r12 w3", [](bmp_t& b, draw_cache& c) { return draw::rounded_rectangle(b, srect16(60, 4, 259, 43), k_ink, int16_t(12), 3, c); }},
    {"aa arc 270deg r20 w4", [](bmp_t& b, draw_cache& c) { return draw::arc(b, srect16(140, 4, 179, 43), k_ink, 0, 270, 4, line_cap::butt, c); }},
    {"aa filled circle r8", [](bmp_t& b, draw_cache& c) { return draw::filled_ellipse(b, srect16(50, 16, 65, 31), k_ink, c); }},
    {"aa filled rrect 200x40 r12", [](bmp_t& b, draw_cache& c) { return draw::filled_rounded_rectangle(b, srect16(60, 4, 259, 43), k_ink, int16_t(12), c); }},
    // gfx3 only: a button's shadow, and one pressed in
    {"aa shadow rrect 120x24 r6 b8", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, srect16(100, 10, 219, 33), k_shade, 6, shadow_style({0, 2}, 8), c); }},
    {"aa shadow inset rrect 120x40 r6 b8", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, srect16(100, 4, 219, 43), k_shade, 6, shadow_style({0, 2}, 8).as_inset(), c); }},
};
alignas(max_align) static uint8_t g_sram_cache_buf[BENCH_SRAM_CACHE_BYTES];

#ifndef BENCH_SRAM_ONLY
// ---- text -------------------------------------------------------------------
enum struct face : uint8_t { fon, vlw, ttf, otf };
struct text_case {
    const char* name;
    face font_face;
    const char* text;
    srect16 bounds;
    int alpha;  // 255: solid
    bool clip;  // to the middle of the bitmap
};
static const text_case k_text_cases[] = {
    {"text fon label", face::fon, k_label, srect16(100, 100, 309, 114), 255, false},
    {"text vlw label", face::vlw, k_label, srect16(100, 100, 309, 116), 255, false},
    {"text fon paragraph", face::fon, k_paragraph, srect16(5, 5, 314, 234), 255, false},
    {"text vlw paragraph", face::vlw, k_paragraph, srect16(5, 5, 314, 234), 255, false},
    {"text fon paragraph alpha", face::fon, k_paragraph, srect16(5, 5, 314, 234), 128, false},
    {"text vlw paragraph alpha", face::vlw, k_paragraph, srect16(5, 5, 314, 234), 128, false},
    {"text vlw paragraph clipped 100x60", face::vlw, k_paragraph, srect16(5, 5, 314, 234), 255, true},
    {"text ttf label", face::ttf, k_label, srect16(100, 100, 309, 125), 255, false},
    {"text otf label", face::otf, k_label, srect16(100, 100, 309, 125), 255, false},
    {"text ttf paragraph", face::ttf, k_paragraph, srect16(5, 5, 314, 234), 255, false},
    {"text otf paragraph", face::otf, k_paragraph, srect16(5, 5, 314, 234), 255, false},
};
static const text_case k_sram_text_cases[] = {
    {"text fon label", face::fon, k_label, srect16(100, 16, 309, 30), 255, false},
    {"text vlw label", face::vlw, k_label, srect16(100, 16, 309, 32), 255, false},
    {"text fon 3 lines", face::fon, k_lines, srect16(5, 1, 314, 47), 255, false},
    {"text vlw 3 lines", face::vlw, k_lines, srect16(5, 1, 314, 47), 255, false},
    {"text ttf label", face::ttf, k_label, srect16(100, 16, 309, 41), 255, false},
};
// the bench's fonts, over ordinary memory
struct text_fonts {
    const_buffer_stream fon_stream, vlw_stream;
    win_font_decoder fon_decoder;
    vlw_font_decoder vlw_decoder;
    bool ok;
    raster_font fon, vlw;
    const_buffer_stream ttf_stream, otf_stream;
    ttf_font_decoder ttf_decoder, otf_decoder;
    vector_font ttf, otf;
    text_fonts()
        : fon_stream(test_fonts::fixed_fon, sizeof(test_fonts::fixed_fon)), vlw_stream(test_fonts::noto_sans_bold_15_vlw, sizeof(test_fonts::noto_sans_bold_15_vlw)),
          fon_decoder(fon_stream), vlw_decoder(vlw_stream), ok(fon_decoder.initialize() == gfx_result::success && vlw_decoder.initialize() == gfx_result::success),
          fon(fon_decoder), vlw(vlw_decoder), ttf_stream(test_fonts::poppins_ttf, sizeof(test_fonts::poppins_ttf)),
          otf_stream(test_fonts::inter_otf, sizeof(test_fonts::inter_otf)), ttf_decoder(ttf_stream), otf_decoder(otf_stream), ttf(ttf_decoder), otf(otf_decoder) {
        ok = ok && ttf_decoder.initialize() == gfx_result::success && otf_decoder.initialize() == gfx_result::success;
    }
    const font& get(face f) const { return f == face::fon ? static_cast<const font&>(fon) : f == face::vlw ? static_cast<const font&>(vlw) : f == face::ttf ? ttf : otf; }
    // the size the file holds, or 16 pixels to the em
    fixed24_8 size(face f) const { return f == face::fon ? fixed24_8(13) : f == face::vlw ? fixed24_8(16) : f == face::ttf ? ttf.em_size(16) : otf.em_size(16); }
};
template <size_t N, typename Ctx, typename OnImage>
void run_text(const text_case (&cases)[N], const char* group, const char* image_variant, bmp_t& bmp, Ctx& ctx, OnImage& on_image) {
    const text_fonts fonts;
    if (!fonts.ok) return;
    const srect16 middle(110, 90, 209, 149);
    for (const text_case& tc : cases) {
        const font& f = fonts.get(tc.font_face);
        const rgba_pixel<32> ink(65, 105, 225, uint8_t(tc.alpha));
        const text_info info(tc.text, f, fonts.size(tc.font_face));
        // 2.x starts at the top left and breaks lines at characters
        default_text_layout layout(text_justify::top_left, text_wrap::character);
        const srect16 clip = tc.clip ? middle : (srect16)bmp.bounds();
        bmp.fill(bmp.bounds(), color<px_t>::white);
        ctx.run(group, tc.name, "", [&] {
            if (tc.alpha == 255) draw::fast_text(bmp, tc.bounds, info, layout, k_ink, clip);
            else draw::fast_text(bmp, tc.bounds, info, layout, ink, clip);
        });
        {
            font_glyph_cache glyphs(heap());
            text_layout_cache measures(128, heap());
            const ram_kept kept([&] { glyphs.clear(true); measures.clear(true); });
            layout.cache = &measures;
            bmp.fill(bmp.bounds(), color<px_t>::white);
            ctx.run(group, tc.name, "cached", [&] {
                if (tc.alpha == 255) draw::fast_text(bmp, tc.bounds, info, layout, k_ink, glyphs, clip);
                else draw::fast_text(bmp, tc.bounds, info, layout, ink, glyphs, clip);
            });
            layout.cache = nullptr;
        }
        bmp.fill(bmp.bounds(), color<px_t>::white);
        if (tc.alpha == 255) draw::fast_text(bmp, tc.bounds, info, layout, k_ink, clip);
        else draw::fast_text(bmp, tc.bounds, info, layout, ink, clip);
        on_image(tc.name, image_variant, bmp);
    }
}
// what 2.x can't do: its own wrapping, turned, resized and painted text
template <typename Ctx, typename OnImage>
void run_text_gfx3(bmp_t& bmp, Ctx& ctx, OnImage& on_image) {
    const text_fonts fonts;
    if (!fonts.ok) return;
    const srect16 r(5, 5, 314, 234);
    const struct {
        const char* name;
        bool vlw;
        const char* text;
        int size;
        default_text_layout layout;
        bool gradient;  // draw::text through a gradient, not fast_text
    } cases[] = {
        {"text fon paragraph no wrap", false, k_paragraph, 13, default_text_layout(text_justify::top_left, text_wrap::none), false},
        {"text vlw wrapped at words", true, k_flowing, 16, default_text_layout(), false},
        {"text vlw wrapped centered", true, k_flowing, 16, default_text_layout(text_justify::center), false},
        {"text vlw wrapped r90", true, k_flowing, 16, default_text_layout(text_justify::top_left, text_wrap::word, rotation::rotate90), false},
        {"text fon resized 13 to 18", false, k_flowing, 18, default_text_layout(), false},
        {"text vlw resized 16 to 12", true, k_flowing, 12, default_text_layout(), false},
        {"text vlw gradient", true, k_flowing, 16, default_text_layout(), true},
    };
    // draw::text rasterizing outlines, and their lines kept
    {
        const text_info info(k_flowing, fonts.ttf, fonts.size(face::ttf));
        const default_text_layout layout;
        // (a paragraph as one shape would take over 400 KB: too much for a Teensy)
        draw_cache scratch(heap(), 0, 32768);
        const ram_kept keep_scratch([&] { scratch.release(); });
        const auto image = [&](const char* name) {
            on_image(name, "", bmp);
            bmp.fill(bmp.bounds(), color<px_t>::white);
        };
        bmp.fill(bmp.bounds(), color<px_t>::white);
        ctx.run("gfx3", "text ttf outlines", "", [&] { draw::text(bmp, r, info, layout, k_ink); });
        ctx.run("gfx3", "text ttf outlines", "cached", [&] { draw::text(bmp, r, info, layout, k_ink, scratch); });
        image("text ttf outlines");
        const matrix tilt = matrix::create_rotate(-10, spoint16(160, 120));
        ctx.run("gfx3", "text ttf outlines rotated 10deg", "cached", [&] { draw::text(bmp, r, info, layout, k_ink, tilt, resample_mode::automatic, scratch); });
        image("text ttf outlines rotated 10deg");
        edge_list lines(default_allocator());
        const auto kept = flatten_edges(text_edges(r, info, layout), lines);
        ctx.run("gfx3", "text ttf text_edges", "cached", [&] { draw::rasterize(bmp, text_edges(r, info, layout), k_ink, fill_rule::non_zero, scratch); });
        ctx.run("gfx3", "text ttf text_edges flattened", "cached", [&] { draw::rasterize(bmp, kept, k_ink, fill_rule::non_zero, scratch); });
        image("text ttf text_edges flattened");
    }
    for (const auto& tc : cases) {
        const text_info info(tc.text, tc.vlw ? fonts.vlw : fonts.fon, tc.size);
        default_text_layout layout = tc.layout;
        const linear_gradient ramp(spoint16(5, 5), spoint16(315, 235), g_lin_stops);
        bmp.fill(bmp.bounds(), color<px_t>::white);
        ctx.run("gfx3", tc.name, "", [&] {
            if (tc.gradient) draw::text(bmp, r, info, layout, ramp);
            else draw::fast_text(bmp, r, info, layout, k_ink);
        });
        {
            font_glyph_cache glyphs(heap());
            text_layout_cache measures(128, heap());
            const ram_kept kept([&] { glyphs.clear(true); measures.clear(true); });
            layout.cache = &measures;
            draw_cache scratch(heap());
            const ram_kept kept_scratch([&] { scratch.release(); });
            bmp.fill(bmp.bounds(), color<px_t>::white);
            ctx.run("gfx3", tc.name, "cached", [&] {
                if (tc.gradient) draw::text(bmp, r, info, layout, ramp, glyphs, scratch);
                else draw::fast_text(bmp, r, info, layout, k_ink, glyphs);
            });
            bmp.fill(bmp.bounds(), color<px_t>::white);
            if (tc.gradient) draw::text(bmp, r, info, layout, ramp, glyphs, scratch);
            else draw::fast_text(bmp, r, info, layout, k_ink, glyphs);
        }
        on_image(tc.name, "", bmp);
    }
}
// ---- strips: the same draws, whole and as 5 clipped strips ----
// How uix paints with a back buffer: everything a strip touches is drawn again,
// clipped to it, with the caches kept. "whole" is the same draw with no clip (a
// direct mode frame), so the pair says what drawing in strips adds.
template <typename Ctx>
void run_strips(bmp_t& bmp, Ctx& ctx) {
    draw_cache cache(heap());
    font_glyph_cache glyphs(heap());
    text_layout_cache measures(128, heap());
    const ram_kept kept([&] { cache.release(); glyphs.clear(); measures.clear(true); });
    const_buffer_stream stream(test_fonts::poppins_ttf, sizeof(test_fonts::poppins_ttf));
    ttf_font_decoder decoder(stream);
    if (decoder.initialize() != gfx_result::success) return;
    vector_font ttf(decoder);
    default_text_layout layout;
    layout.cache = &measures;
    const text_info info(k_paragraph, ttf, ttf.em_size(16));
    const auto pair = [&](const char* name, auto fn) {
        bmp.fill(bmp.bounds(), color<px_t>::white);
        ctx.run("strips", name, "whole", [&] { fn(srect16(0, 0, 319, 239)); });
        ctx.run("strips", name, "strips", [&] {
            for (int i = 0; i < 5; ++i) fn(srect16(0, int16_t(i * 48), 319, int16_t(i * 48 + 47)));
        });
    };
    pair("text ttf paragraph", [&](const srect16& c) { draw::fast_text(bmp, srect16(5, 5, 314, 234), info, layout, k_ink, glyphs, c); });
    pair("filled rrect 200x150 r24", [&](const srect16& c) { draw::filled_rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, int16_t(24), cache, c); });
    pair("rrect stroke 200x150 r24 w3", [&](const srect16& c) { draw::rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, int16_t(24), 3, cache, c); });
    pair("graph 101pt w4 bevel alpha", [&](const srect16& c) {
        draw::polyline(bmp, const_spath16(101, g_graph), rgba_pixel<32>(0, 255, 128, 192), 4, line_cap::butt, line_join::bevel, 4, cache, c);
    });
    pair("filled rectangle 200x150", [&](const srect16& c) { draw::fast_filled_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, c); });
}
#endif  // BENCH_SRAM_ONLY

// Runs every case. mem holds buffer_bytes() (null runs the sram group only);
// sram_mem holds sram_buffer_bytes() (null skips the sram group). After each case drawn into
// an rgb565 bitmap, on_image(name, variant, bmp) gets a fresh single draw of
// it (the desktop runner saves it; the device passes a no-op). Returns false
// if setup failed.
template <typename Ctx, typename OnImage>
bool run_all(void* mem, void* sram_mem, Ctx& ctx, OnImage on_image) {
    init_geometry();
    const ram_counter heap_counter = {[] { return heap().live(); }, [] { return heap().peak(); }, [] { heap().reset_stats(); }};
    ram_source() = heap_counter;
    const px_t white = color<px_t>::white;

#ifndef BENCH_IMAGES_ONLY
    // sram: the strip, first
    if (sram_mem != nullptr) {
        bmp_t strip(k_sram_dim, sram_mem);
        for (const draw_case& dc : k_sram_cases) {
            strip.fill(strip.bounds(), white);
            ctx.run("sram", dc.name, "", [&] { dc.fn(strip); });
            strip.fill(strip.bounds(), white);
            dc.fn(strip);
            on_image(dc.name, "sram", strip);
        }
        // anti-aliased draws in the strip (gfx 2.x has the same cases)
        {
            // over the static buffer through an arena, so that what each draw takes of it counts
            static arena_allocator sram_arena(g_sram_cache_buf, sizeof(g_sram_cache_buf));
            static stats_allocator sram_stats(sram_arena);
            static draw_cache sram_cache(sram_stats, 0, BENCH_SRAM_CACHE_BYTES);
            const ram_kept kept([&] { sram_cache.release(); });
            // (the strip's draws use no other heap)
            ram_source() = ram_counter{[] { return sram_stats.live(); }, [] { return sram_stats.peak(); }, [] { sram_stats.reset_stats(); }};
            for (const sram_aa_case& ac : k_sram_aa_cases) {
                strip.fill(strip.bounds(), white);
                ctx.run("sram", ac.name, "aa", [&] { (void)ac.fn(strip, draw_cache_none); });
                strip.fill(strip.bounds(), white);
                ctx.run("sram", ac.name, "aa+cache", [&] { (void)ac.fn(strip, sram_cache); });
                strip.fill(strip.bounds(), white);
                (void)ac.fn(strip, draw_cache_none);
                on_image(ac.name, "sram", strip);
            }
        }
        ram_source() = heap_counter;
        // the per-pixel fallback: indexed (4-bit EGA, a nearest-color search per
        // call) and 1-bit strips, in the same internal memory
        using pal_t = ega_palette<rgb_pixel<24>>;
        static pal_t pal;
        bitmap<pal_t::pixel_type, pal_t> e(k_sram_dim, sram_mem, &pal);
        e.fill(e.bounds(), pal_t::pixel_type());
        const rgb_pixel<24> red = color<rgb_pixel<24>>::red;
        ctx.run("sram", "ega 4bpp point x1000", "", [&] { for (int i = 0; i < 1000; ++i) draw::fast_point(e, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 48)), red); });
        ctx.run("sram", "ega 4bpp ellipse 120x40", "", [&] { draw::fast_ellipse(e, srect16(100, 4, 219, 43), red); });
        ctx.run("sram", "ega 4bpp filled ellipse 120x40", "", [&] { draw::fast_filled_ellipse(e, srect16(100, 4, 219, 43), red); });
        bitmap<gsc_pixel<1>> m(k_sram_dim, sram_mem);
        m.fill(m.bounds(), gsc_pixel<1>(0));
        ctx.run("sram", "1bpp point x1000", "", [&] { for (int i = 0; i < 1000; ++i) draw::fast_point(m, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 48)), gsc_pixel<1>(1)); });
        // draw::copy (2.x: draw::bitmap, crop): same type, converted, blended, and a scroll within the strip
        bmp_t strip2(k_sram_dim, sram_mem);
        {
            bmp_t& strip = strip2;
            strip.fill(strip.bounds(), white);
            {
                const auto spr565 = sprite565();
                ctx.run("sram", "copy 565 to 565 64x40", "", [&] { draw::copy(strip, spoint16(128, 4), spr565); });
            }
            {
                const auto spr888 = sprite888();
                ctx.run("sram", "copy 888 to 565 64x40", "", [&] { draw::copy(strip, spoint16(128, 4), spr888); });
            }
            {
                const auto spr8888 = sprite8888();
                ctx.run("sram", "copy rgba8888 to 565 64x40 alpha", "", [&] { strip.fill(rect16(128, 4, 191, 43), white); draw::copy(strip, spoint16(128, 4), spr8888); });
            }
            strip.fill(strip.bounds(), white);
            ctx.run("sram", "copy scroll 300x40 within", "", [&] { draw::copy(strip, spoint16(2, 1), strip, rect16(0, 0, 299, 39)); });
        }
#ifndef BENCH_SRAM_ONLY
        run_text(k_sram_text_cases, "sram", "sram", strip, ctx, on_image);
#endif
    }

#else
    (void)sram_mem;
#endif  // BENCH_IMAGES_ONLY

    if (mem == nullptr) return true;  // no room for the 320x240 bitmap: the sram group only
#ifndef BENCH_SRAM_ONLY  // boards that can never hold the 320x240 bitmap (ESP8266) leave the rest out
    bmp_t bmp(k_dim, mem);
    auto image = [&](const char* name, const char* variant, auto draw_once) {
        bmp.fill(bmp.bounds(), white);
        draw_once();
        on_image(name, variant, bmp);
    };

#ifndef BENCH_IMAGES_ONLY
    // draw: head to head
    for (const draw_case& dc : k_draw_cases) {
        bmp.fill(bmp.bounds(), white);
        ctx.run("draw", dc.name, "", [&] { dc.fn(bmp); });
        image(dc.name, "", [&] { dc.fn(bmp); });
    }

    // copies onto the 320x240 bitmap
    {
        bmp.fill(bmp.bounds(), white);
        {
            const auto spr565 = sprite565();
            ctx.run("draw", "copy 565 to 565 64x40", "", [&] { draw::copy(bmp, spoint16(128, 100), spr565); });
        }
        {
            const auto spr888 = sprite888();
            ctx.run("draw", "copy 888 to 565 64x40", "", [&] { draw::copy(bmp, spoint16(128, 100), spr888); });
        }
        {
            const auto spr8888 = sprite8888();
            ctx.run("draw", "copy rgba8888 to 565 64x40 alpha", "", [&] { bmp.fill(rect16(128, 100, 191, 139), white); draw::copy(bmp, spoint16(128, 100), spr8888); });
        }
        ctx.run("draw", "copy scroll 300x200 within", "", [&] { draw::copy(bmp, spoint16(2, 1), bmp, rect16(0, 0, 299, 199)); });
    }

    // pixel: conversion and fill
    {
        ctx.run("pixel", "convert rgb888 to rgb565 x1024", "", [] {
            uint32_t acc = 0;
            for (uint32_t i = 0; i < 1024; ++i) {
                const rgb_pixel<24> s(uint8_t(i * 7), uint8_t(i * 3), uint8_t(i));
                rgb_pixel<16> d;
                convert(s, &d);
                acc += d.channel<0>() + d.channel<1>() + d.channel<2>();
            }
            sink() = sink() + acc;
        });
        ctx.run("pixel", "convert rgba8888 over rgb565 x1024", "", [] {
            uint32_t acc = 0;
            const rgb_pixel<16> bg(10, 40, 20);
            for (uint32_t i = 0; i < 1024; ++i) {
                const rgba_pixel<32> s(uint8_t(i * 7), uint8_t(i * 3), uint8_t(i), uint8_t(i * 5 + 1));
                rgb_pixel<16> d;
                convert(s, &d, &bg);
                acc += d.channel<0>() + d.channel<1>() + d.channel<2>();
            }
            sink() = sink() + acc;
        });
        ctx.run("pixel", "bitmap fill 320x240", "", [&] { bmp.fill(bmp.bounds(), k_ink); });
        ctx.run("pixel", "bitmap clear 320x240", "", [&] { bmp.clear(bmp.bounds()); });
    }

    run_text(k_text_cases, "text", "", bmp, ctx, on_image);
    run_strips(bmp, ctx);
    run_text_gfx3(bmp, ctx, on_image);

    // gfx3 only: draws
    for (const draw_case& dc : k_gfx3_cases) {
        bmp.fill(bmp.bounds(), white);
        ctx.run("gfx3", dc.name, "", [&] { dc.fn(bmp); });
        image(dc.name, "", [&] { dc.fn(bmp); });
    }
    // aa: the cell rasterizer, under 2.x's case names and boxes (2.x times its
    // aa_ routines and its canvas). The star has no 2.x aa_ equivalent (2.x's
    // canvas fills it).
    {
        struct aa3_case {
            const char* name;
            gfx_result (*fn)(bmp_t& b, draw_cache& c);
        };
        static const aa3_case cases[] = {
            {"filled rrect 24x24 r6", [](bmp_t& b, draw_cache& c) { return draw::filled_rounded_rectangle(b, srect16(10, 10, 33, 33), k_ink, int16_t(6), c); }},
            {"filled rrect 200x150 r24", [](bmp_t& b, draw_cache& c) { return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, int16_t(24), c); }},
            {"filled circle r8", [](bmp_t& b, draw_cache& c) { return draw::filled_ellipse(b, srect16(50, 50, 65, 65), k_ink, c); }},
            {"filled circle r100", [](bmp_t& b, draw_cache& c) { return draw::filled_ellipse(b, srect16(60, 20, 259, 219), k_ink, c); }},
            {"filled arc 270deg r60", [](bmp_t& b, draw_cache& c) { return draw::filled_arc(b, srect16(100, 60, 219, 179), k_ink, int16_t(0), int16_t(270), c); }},
            {"filled polygon star 10pt", [](bmp_t& b, draw_cache& c) { return draw::filled_polygon(b, const_spath16(10, g_star), k_ink, fill_rule::non_zero, c); }},
            {"filled polygon star 10pt evenodd", [](bmp_t& b, draw_cache& c) { return draw::filled_polygon(b, const_spath16(10, g_star), k_ink, fill_rule::even_odd, c); }},
            // strokes (phase 5), under 2.x's names and boxes. 2.x's aa_ shapes
            // stroke inward from their bounds; gfx3's center line runs through
            // the edge pixels' centers, so the shapes are the same size within
            // half the width
            {"line w1 290x190", [](bmp_t& b, draw_cache& c) { return draw::line(b, srect16(10, 10, 300, 200), k_ink, 1, line_cap::butt, c); }},
            {"line w5 290x190", [](bmp_t& b, draw_cache& c) { return draw::line(b, srect16(10, 10, 300, 200), k_ink, 5, line_cap::butt, c); }},
            {"line w3 short 20x6", [](bmp_t& b, draw_cache& c) { return draw::line(b, srect16(50, 50, 70, 56), k_ink, 3, line_cap::round, c); }},
            {"polyline 32pt w3 round",
             [](bmp_t& b, draw_cache& c) { return draw::polyline(b, const_spath16(32, g_zig), k_ink, 3, line_cap::round, line_join::round, 4, c); }},
            // espmon's graph control: a full rebuild, and the tail it redraws per sample
            {"graph 101pt w4 bevel alpha",
             [](bmp_t& b, draw_cache& c) {
                 const srect16 clip(8, 70, 310, 169);
                 return draw::polyline(b, const_spath16(101, g_graph), rgba_pixel<32>(0, 255, 128, 192), 4, line_cap::butt, line_join::bevel, 4, c, clip);
             }},
            {"graph tail 5pt clipped",
             [](bmp_t& b, draw_cache& c) {
                 const srect16 clip(304, 70, 310, 169);
                 return draw::polyline(b, const_spath16(5, g_graph + 96), rgba_pixel<32>(0, 255, 128, 192), 4, line_cap::butt, line_join::bevel, 4, c, clip);
             }},
            {"polygon star w2 miter", [](bmp_t& b, draw_cache& c) { return draw::polygon(b, const_spath16(10, g_star), k_ink, 2, line_join::miter, 4, c); }},
            {"rrect stroke 200x150 r24 w3", [](bmp_t& b, draw_cache& c) { return draw::rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, int16_t(24), 3, c); }},
            {"arc 270deg r60 w4", [](bmp_t& b, draw_cache& c) { return draw::arc(b, srect16(100, 60, 219, 179), k_ink, 0, 270, 4, line_cap::butt, c); }},
            // paints (phase 7): 2.x fills these on its canvas (fill_gradient,
            // fill_texture) under the same names
            {"paint rrect 200x150 linear",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), linear_gradient(spoint16(60, 45), spoint16(260, 195), g_lin_stops), int16_t(24), c);
             }},
            {"paint rrect 200x150 radial",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), radial_gradient(spoint16(160, 120), 100, g_rad_stops), int16_t(24), c);
             }},
            {"paint rrect 200x150 texture",
             [](bmp_t& b, draw_cache& c) {
                 const bitmap<px_t> t = paint_texture();
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), texture(t), int16_t(24), c);
             }},
            // 2.x draws these on its canvas too (session 13), and the stretches
            // with its resizing draw::bitmap (in the aa column)
            {"paint rrect 200x150 radial focal",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), radial_gradient({160, 120}, 100, {120, 90}, 0, g_rad_stops, 2), int16_t(24), c);
             }},
            {"paint rrect 200x150 conic",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), conic_gradient(spoint16(160, 120), 0, g_lin_stops), int16_t(24), c);
             }},
            {"paint rrect 200x150 texture rotated 30deg bilinear",
             [](bmp_t& b, draw_cache& c) {
                 const bitmap<px_t> t = paint_texture();
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194),
                                                       texture(t, matrix::create_rotate(30, spoint16(16, 16)), spread_method::repeat, resample_mode::bilinear), int16_t(24), c);
             }},
            {"paint rrect 200x150 texture rotated 30deg nearest",
             [](bmp_t& b, draw_cache& c) {
                 const bitmap<px_t> t = paint_texture();
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194),
                                                       texture(t, matrix::create_rotate(30, spoint16(16, 16)), spread_method::repeat, resample_mode::nearest), int16_t(24), c);
             }},
            {"paint rrect 200x150 linear repeat 5 stops",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194),
                                                       linear_gradient(spoint16(60, 45), spoint16(110, 70), g_five_stops, spread_method::repeat), int16_t(24), c);
             }},
            {"paint circle r100 linear alpha",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_ellipse(b, srect16(60, 20, 259, 219), linear_gradient(spoint16(60, 20), spoint16(260, 220), g_alpha_stops), c);
             }},
            {"paint rrect 24x24 linear",
             [](bmp_t& b, draw_cache& c) {
                 return draw::filled_rounded_rectangle(b, srect16(100, 100, 123, 123), linear_gradient(spoint16(100, 100), spoint16(124, 124), g_lin_stops), int16_t(6), c);
             }},
            {"paint stroke rrect 200x150 w8 linear",
             [](bmp_t& b, draw_cache& c) {
                 return draw::rounded_rectangle(b, srect16(60, 45, 259, 194), linear_gradient(spoint16(60, 45), spoint16(260, 195), g_lin_stops), int16_t(24), 8, c);
             }},
            {"paint stretch 32x32 to 200x150 nearest",
             [](bmp_t& b, draw_cache& c) {
                 const bitmap<px_t> t = paint_texture();
                 return draw::copy(b, spoint16(0, 0), t, copy_mode::blend, matrix::create_fit_to(ssize16(32, 32), srect16(60, 45, 259, 194)), resample_mode::nearest, c);
             }},
            {"paint stretch 32x32 to 200x150 bicubic",
             [](bmp_t& b, draw_cache& c) {
                 const bitmap<px_t> t = paint_texture();
                 return draw::copy(b, spoint16(0, 0), t, copy_mode::blend, matrix::create_fit_to(ssize16(32, 32), srect16(60, 45, 259, 194)), resample_mode::bicubic, c);
             }},
            {"paint stretch 32x32 to 200x150 bilinear",
             [](bmp_t& b, draw_cache& c) {
                 const bitmap<px_t> t = paint_texture();
                 return draw::copy(b, spoint16(0, 0), t, copy_mode::blend, matrix::create_fit_to(ssize16(32, 32), srect16(60, 45, 259, 194)), resample_mode::bilinear, c);
             }},
            {"stroke circle r100 w3", [](bmp_t& b, draw_cache& c) { return draw::ellipse(b, srect16(60, 20, 259, 219), k_ink, 3, c); }},
            {"stroke polyline 32pt w3 dashed 8 4",
             [](bmp_t& b, draw_cache& c) {
                 static const int16_t dash[] = {8, 4};
                 return draw::polyline(b, const_spath16(32, g_zig), k_ink, stroke_style(3, line_cap::round, line_join::round).dashed(dash), c);
             }},
            {"stroke path heart 2 cubics w3",
             [](bmp_t& b, draw_cache& c) {
                 uint8_t buf[256];
                 geometry g(buf, sizeof(buf));
                 (void)g.move_to(160, 215);
                 (void)g.cubic_to(40, 140, 60, 30, 160, 85);
                 (void)g.cubic_to(260, 30, 280, 140, 160, 215);
                 (void)g.close();
                 return draw::path(b, g, k_ink, 3, line_cap::butt, line_join::round, 4, c);
             }},
            // geometry, recorded on each call (2.x builds the same paths on its canvas)
            {"filled path heart 2 cubics",
             [](bmp_t& b, draw_cache& c) {
                 uint8_t buf[256];
                 geometry g(buf, sizeof(buf));
                 (void)g.move_to(160, 215);
                 (void)g.cubic_to(40, 140, 60, 30, 160, 85);
                 (void)g.cubic_to(260, 30, 280, 140, 160, 215);
                 (void)g.close();
                 return draw::rasterize(b, g, k_ink, fill_rule::non_zero, c);
             }},
            {"filled path circle r100 2 arcs",
             [](bmp_t& b, draw_cache& c) {
                 uint8_t buf[256];
                 geometry g(buf, sizeof(buf));
                 (void)g.move_to(60, 120);
                 (void)g.arc_to(100, 100, 0, false, true, 260, 120);
                 (void)g.arc_to(100, 100, 0, false, true, 60, 120);
                 (void)g.close();
                 return draw::rasterize(b, g, k_ink, fill_rule::non_zero, c);
             }},
            {"filled path cloud 7 quads",
             [](bmp_t& b, draw_cache& c) {
                 uint8_t buf[256];
                 geometry g(buf, sizeof(buf));
                 (void)g.move_to(70, 170);
                 (void)g.quad_to(40, 170, 45, 140);
                 (void)g.quad_to(50, 110, 85, 115);
                 (void)g.quad_to(95, 70, 145, 75);
                 (void)g.quad_to(190, 60, 210, 100);
                 (void)g.quad_to(260, 95, 265, 135);
                 (void)g.quad_to(270, 170, 235, 170);
                 (void)g.close();
                 return draw::rasterize(b, g, k_ink, fill_rule::non_zero, c);
             }},
        };
        static draw_cache cache(heap());
        const ram_kept kept([&] { cache.release(); });
        for (const aa3_case& c : cases) {
            bmp.fill(bmp.bounds(), white);
            ctx.run("aa", c.name, "aa", [&] { { helpers::draw_scratch own(heap()); (void)c.fn(bmp, *static_cast<draw_cache*>(own)); } });
            bmp.fill(bmp.bounds(), white);
            ctx.run("aa", c.name, "aa+cache", [&] { (void)c.fn(bmp, cache); });
            image(c.name, "aa", [&] { { helpers::draw_scratch own(heap()); (void)c.fn(bmp, *static_cast<draw_cache*>(own)); } });
        }
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled polygon star 10pt alpha", "aa+cache", [&] { (void)draw::filled_polygon(bmp, const_spath16(10, g_star), k_half_ink, fill_rule::non_zero, cache); });
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled circle r100 alpha", "aa+cache", [&] { (void)draw::filled_ellipse(bmp, srect16(60, 20, 259, 219), k_half_ink, cache); });
#ifndef GFX_NO_FLOATING_POINT
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled path heart 2 cubics geometryr", "aa+cache", [&] {
            uint8_t buf[256];
            geometryr g(buf, sizeof(buf));
            (void)g.move_to(160.f, 215.f);
            (void)g.cubic_to(40.f, 140.f, 60.f, 30.f, 160.f, 85.f);
            (void)g.cubic_to(260.f, 30.f, 280.f, 140.f, 160.f, 215.f);
            (void)g.close();
            (void)draw::rasterize(bmp, g, k_ink, fill_rule::non_zero, cache);
        });
#endif
        {
            // the circle as 2 arcs, recorded once: what the draw itself costs
            static uint8_t buf[256];
            static geometry g(buf, sizeof(buf));
            (void)g.move_to(60, 120);
            (void)g.arc_to(100, 100, 0, false, true, 260, 120);
            (void)g.arc_to(100, 100, 0, false, true, 60, 120);
            (void)g.close();
            bmp.fill(bmp.bounds(), white);
            ctx.run("aa", "filled path circle r100 2 arcs prerecorded", "aa+cache", [&] { (void)draw::rasterize(bmp, g, k_ink, fill_rule::non_zero, cache); });
        }
        // shape clips (gfx3 only): the same draws through a clip shape
        const auto panel = clip_to(rounded_rectangle_edges(srect16(80, 40, 239, 199), ssize16(24, 24)));
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled circle r100 clipped to rrect", "aa+cache", [&] { (void)draw::filled_ellipse(bmp, srect16(60, 20, 259, 219), k_ink, cache, panel); });
        image("filled circle r100 clipped to rrect", "aa", [&] { (void)draw::filled_ellipse(bmp, srect16(60, 20, 259, 219), k_ink, cache, panel); });
        // matrices (gfx3 only): a rotation about the center, fixed and float
        const matrix rot = matrix::create_rotate(30, spoint16(160, 120));
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled polygon star 10pt rotated 30deg", "aa+cache",
                [&] { (void)draw::filled_polygon(bmp, const_spath16(10, g_star), k_ink, fill_rule::non_zero, rot, cache); });
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled rrect 200x150 r24 rotated 30deg", "aa+cache",
                [&] { (void)draw::filled_rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, int16_t(24), rot, cache); });
#ifndef GFX_NO_FLOATING_POINT
        const matrixr rotr = matrixr::create_rotate(30.5f * 0.017453292519943295f, pointr(160, 120));  // radians
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled rrect 200x150 r24 rotated 30.5deg matrixr", "aa+cache",
                [&] { (void)draw::filled_rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, int16_t(24), rotr, cache); });
#endif
        image("filled rrect 200x150 r24 rotated 30deg", "aa", [&] { (void)draw::filled_rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, int16_t(24), rot, cache); });
        const auto disc = clip_to(ellipse_edges(srect16(110, 70, 209, 169)));
        bmp.fill(bmp.bounds(), white);
        ctx.run("aa", "filled polygon star 10pt clipped to circle", "aa+cache",
                [&] { (void)draw::filled_polygon(bmp, const_spath16(10, g_star), k_ink, fill_rule::non_zero, cache, disc); });
    }
    // shadows (gfx3 only). The card in strips is drawn as a UI does it on a
    // panel with a 48 line buffer: the whole shadow, a clip at a time
    {
        static const srect16 button(100, 100, 219, 139), card(40, 40, 279, 199);
        const struct {
            const char* name;
            gfx_result (*fn)(bmp_t& b, draw_cache& c);
        } cases[] = {
            {"button 120x40 r8 b16", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, button, k_shade, 8, shadow_style({0, 4}, 16), c); }},
            {"button 120x40 r8 b16 cutout", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, button, k_shade, 8, shadow_style({0, 4}, 16, 0, shadow_edge::cutout), c); }},
            {"button 120x40 r8 b8 inset", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, button, k_shade, 8, shadow_style({0, 2}, 8).as_inset(), c); }},
            {"button 120x40 r8 b0 (hard)", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, button, k_shade, 8, shadow_style({4, 4}, 0), c); }},
            {"card 240x160 r12 b8", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, card, k_shade, 12, shadow_style({0, 2}, 8), c); }},
            {"card 240x160 r12 b24", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, card, k_shade, 12, shadow_style({0, 8}, 24), c); }},
            {"card 240x160 r12 b24 in 5 strips",
             [](bmp_t& b, draw_cache& c) {
                 for (int16_t y = 0; y < 240; y = int16_t(y + 48)) {
                     const gfx_result r = draw::shadow(b, card, k_shade, 12, shadow_style({0, 8}, 24), c, srect16(0, y, 319, int16_t(y + 47)));
                     if (r != gfx_result::success) return r;
                 }
                 return gfx_result::success;
             }},
            {"ellipse 120x120 b16", [](bmp_t& b, draw_cache& c) { return draw::shadow(b, ellipse_edges(srect16(100, 60, 219, 179)), k_shade, shadow_style({0, 4}, 16), c); }},
            {"path heart 2 cubics b16",
             [](bmp_t& b, draw_cache& c) {
                 uint8_t buf[256];
                 geometry g(buf, sizeof(buf));
                 (void)g.move_to(160, 215);
                 (void)g.cubic_to(40, 140, 60, 30, 160, 85);
                 (void)g.cubic_to(260, 30, 280, 140, 160, 215);
                 (void)g.close();
                 return draw::shadow(b, g, k_shade, shadow_style({0, 4}, 16), c);
             }},
        };
        static draw_cache cache(heap());
        const ram_kept kept([&] { cache.release(); });
        for (const auto& c : cases) {
            bmp.fill(bmp.bounds(), white);
            ctx.run("shadow", c.name, "aa", [&] { { helpers::draw_scratch own(heap()); (void)c.fn(bmp, *static_cast<draw_cache*>(own)); } });
            bmp.fill(bmp.bounds(), white);
            ctx.run("shadow", c.name, "aa+cache", [&] { (void)c.fn(bmp, cache); });
            image(c.name, "shadow", [&] { (void)c.fn(bmp, cache); });
        }
    }
    {
        // through a surface: offset and clipped to a 200x150 window
        surface<bmp_t> sv(bmp, srect16(60, 45, 259, 194));
        bmp.fill(bmp.bounds(), white);
        ctx.run("gfx3", "surface filled ellipse 200x150", "", [&] { draw::fast_filled_ellipse(sv, srect16(0, 0, 199, 149), k_ink); });
    }

    // gfx3 only: math, 1024 operations per call
    {
        ctx.run("gfx3", "math isqrt x1024", "", [] {
            uint32_t acc = 0;
            for (uint32_t i = 0; i < 1024; ++i) acc += math::isqrt(uint64_t(i * 4194301u));  // below 2^32, as geometry is
            sink() = sink() + acc;
        });
        ctx.run("gfx3", "math fx_mul 16.16 x1024", "", [] {
            int32_t acc = 0;
            for (int32_t i = 0; i < 1024; ++i) acc += math::fx_mul<16>(int32_t(i * 977 - 500000), int32_t(i * 31 + 70000));
            sink() = sink() + uint32_t(acc);
        });
        ctx.run("gfx3", "math fx_div 16.16 x1024", "", [] {
            int32_t acc = 0;
            for (int32_t i = 0; i < 1024; ++i) acc += math::fx_div<16>(int32_t(i * 977 - 500000), int32_t(i * 31 + 70000));
            sink() = sink() + uint32_t(acc);
        });
        ctx.run("gfx3", "math trunc_div int64 fits32 x1024", "", [] {
            int64_t acc = 0;
            for (int64_t i = 1; i <= 1024; ++i) acc += math::trunc_div<int64_t>(i * 1000003, i + 7);
            sink() = sink() + uint32_t(acc);
        });
        ctx.run("gfx3", "math trunc_div int64 wide x1024", "", [] {
            int64_t acc = 0;
            for (int64_t i = 1; i <= 1024; ++i) acc += math::trunc_div<int64_t>(i << 40, i + 7);
            sink() = sink() + uint32_t(acc);
        });
        ctx.run("gfx3", "math sin_deg x1024", "", [] {
            int32_t acc = 0;
            for (int i = 0; i < 1024; ++i) acc += math::sin_deg(i * 7 - 2000);
            sink() = sink() + uint32_t(acc);
        });
    }

#endif  // BENCH_IMAGES_ONLY
#ifndef BENCH_NO_IMAGES
    // image: a file in flash, opened and drawn by each call, so its memory is too
    {
        using namespace test_images;
        struct opened final {
            const_buffer_stream in;
            auto_raster_image_decoder decoder;
            raster_image img;
            opened(const uint8_t* data, size_t size) : in(data, size), decoder(in, heap()), img(decoder, heap()) { (void)decoder.initialize(); }
        };
        // (each names its decoder, so the time is that decoder's)
        auto jpg = [](auto draw_it) {
            const_buffer_stream in(photo_jpg, sizeof(photo_jpg));
            jpg_image_decoder d(in, heap());
            if (d.initialize() == gfx_result::success) draw_it(raster_image(d, heap()));
        };
        auto png = [](const uint8_t* data, size_t size, auto draw_it) {
            const_buffer_stream in(data, size);
            png_image_decoder d(in, heap());
            if (d.initialize() == gfx_result::success) draw_it(raster_image(d, heap()));
        };
        const spoint16 o(0, 0);
        const srect16 middle(110, 90, 209, 149);
        auto run = [&](const char* name, auto fn) {
            bmp.fill(bmp.bounds(), white);
            ctx.run("image", name, "", fn);
            image(name, "", fn);
        };
        run("photo jpg 320x240", [&] { jpg([&](const raster_image& i) { (void)draw::fast_image(bmp, o, i); }); });
        run("photo jpg at 1/2", [&] { jpg([&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 0.5f); }); });
        run("photo jpg at 1/8", [&] { jpg([&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 0.125f); }); });
        run("photo jpg clipped to 100x60", [&] { jpg([&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 1, rotation::none, middle); }); });
        run("photo jpg in 5 strips", [&] {
            jpg([&](const raster_image& i) {
                for (int16_t y = 0; y < 240; y = int16_t(y + 48)) (void)draw::fast_image(bmp, o, i, 1, rotation::none, srect16(0, y, 319, int16_t(y + 47)));
            });
        });
        run("photo png 320x240", [&] { png(photo_png, sizeof(photo_png), [&](const raster_image& i) { (void)draw::fast_image(bmp, o, i); }); });
        run("photo png clipped to 100x60", [&] { png(photo_png, sizeof(photo_png), [&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 1, rotation::none, middle); }); });
        run("sprite png 64x64 alpha", [&] { png(sprite_png, sizeof(sprite_png), [&](const raster_image& i) { (void)draw::fast_image(bmp, spoint16(100, 80), i); }); });
        auto tvg = [&](const uint8_t* data, size_t size, float scale) {
            const_buffer_stream in(data, size);
            tvg_image_decoder d(in, heap());
            if (d.initialize() == gfx_result::success) (void)draw::fast_image(bmp, o, vector_image(d, heap()), scale);
        };
        run("tvg shield 24x24", [&] { tvg(shield_16_tvg, sizeof(shield_16_tvg), 1); });
        run("tvg shield at 8x", [&] { tvg(shield_16_tvg, sizeof(shield_16_tvg), 8); });
        run("tvg everything at 0.3", [&] { tvg(everything_tvg, sizeof(everything_tvg), 0.3f); });
        auto svg = [&](const uint8_t* data, size_t size, float scale) {
            const_buffer_stream in(data, size);
            svg_image_decoder d(in, heap());
            if (d.initialize() == gfx_result::success) (void)draw::fast_image(bmp, o, vector_image(d, heap()), scale);
        };
        run("svg dial 24x24", [&] { svg(dial_svg, sizeof(dial_svg), 1); });
        run("svg dial at 8x", [&] { svg(dial_svg, sizeof(dial_svg), 8); });
        run("svg harbor 320x240", [&] { svg(harbor_svg, sizeof(harbor_svg), 1); });
        ctx.run("image", "photo jpg dimensions", "", [&] { jpg([](const raster_image& i) { sink() = sink() + i.dimensions().width; }); });
        ctx.run("image", "photo png dimensions", "", [&] { png(photo_png, sizeof(photo_png), [](const raster_image& i) { sink() = sink() + i.dimensions().width; }); });
        // gfx3 only
        run("photo jpg at 0.4", [&] { jpg([&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 0.4f); }); });
        run("photo png at 0.4", [&] { png(photo_png, sizeof(photo_png), [&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 0.4f); }); });
        run("photo jpg turned 90", [&] { jpg([&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 1, rotation::rotate90); }); });
        run("photo png turned 90", [&] { png(photo_png, sizeof(photo_png), [&](const raster_image& i) { (void)draw::fast_image(bmp, o, i, 1, rotation::rotate90); }); });
        const matrix fit = matrix::create_fit_preserve(ssize16(320, 240), srect16(0, 0, 199, 199)), side = matrix::create_scale(0.5f, 0.5f) * matrix::create_rotate(90) * matrix::create_translate(120, 0);
        run("photo jpg fit to 200x200", [&] { jpg([&](const raster_image& i) { (void)draw::image(bmp, o, i, fit); }); });
        run("photo jpg fit to 200x200 bilinear", [&] { jpg([&](const raster_image& i) { (void)draw::image(bmp, o, i, fit, resample_mode::bilinear); }); });
        run("photo png fit to 200x200", [&] { png(photo_png, sizeof(photo_png), [&](const raster_image& i) { (void)draw::image(bmp, o, i, fit); }); });
        run("photo jpg matrix 1/2 turned 90", [&] { jpg([&](const raster_image& i) { (void)draw::image(bmp, o, i, side); }); });
        const matrix tilt = matrix::create_rotate(10, spoint16(160, 120));
        run("photo jpg rotated 10deg", [&] { jpg([&](const raster_image& i) { (void)draw::image(bmp, o, i, tilt); }); });
        run("photo jpg rotated 10deg nearest", [&] { jpg([&](const raster_image& i) { (void)draw::image(bmp, o, i, tilt, resample_mode::nearest); }); });
        static draw_cache scratch(heap(), 0, 32768);
        const ram_kept kept([&] { scratch.release(); });
        run("photo jpg in an ellipse", [&] {
            jpg([&](const raster_image& i) {
                (void)draw::image(bmp, o, i, matrix::identity, resample_mode::automatic, scratch, clip_to(ellipse_edges(srect16(20, 10, 299, 229)), fill_rule::non_zero));
            });
        });
        run("photo jpg dithered bayer", [&] { jpg([&](const raster_image& i) { (void)draw::image(bmp, o, dither(i), matrix::identity, resample_mode::automatic, scratch); }); });
        run("photo jpg either kind", [&] {
            const opened f(photo_jpg, sizeof(photo_jpg));
            (void)draw::fast_image(bmp, o, f.img);
        });
    }

#endif  // BENCH_NO_IMAGES
#ifndef BENCH_IMAGES_ONLY
    // fmt: other pixel formats, over the same memory (last: they reuse it)
    {
        bitmap<gsc_pixel<1>> b1(k_dim, mem);
        const gsc_pixel<1> on(1);
        b1.fill(b1.bounds(), gsc_pixel<1>(0));
        ctx.run("fmt", "1bpp filled rectangle 200x150", "", [&] { draw::fast_filled_rectangle(b1, srect16(60, 45, 259, 194), on); });
        ctx.run("fmt", "1bpp filled ellipse 200x150", "", [&] { draw::fast_filled_ellipse(b1, srect16(60, 45, 259, 194), on); });
        {
            const text_fonts fonts;
            const text_info info(k_paragraph, fonts.fon, 13);
            const default_text_layout layout(text_justify::top_left, text_wrap::character);
            ctx.run("fmt", "1bpp text fon paragraph", "", [&] { draw::fast_text(b1, srect16(5, 5, 314, 234), info, layout, on); });
        }
        ctx.run("fmt", "1bpp line diagonal 290x190", "", [&] { draw::fast_line(b1, srect16(10, 10, 300, 200), on); });
        bitmap<rgb_pixel<24>> b24(size16(240, 160), mem);
        const rgb_pixel<24> ink24 = color<rgb_pixel<24>>::royal_blue;
        b24.fill(b24.bounds(), color<rgb_pixel<24>>::white);
        ctx.run("fmt", "rgb888 filled rectangle 200x150", "", [&] { draw::fast_filled_rectangle(b24, srect16(20, 5, 219, 154), ink24); });
        ctx.run("fmt", "rgb888 filled ellipse 200x150", "", [&] { draw::fast_filled_ellipse(b24, srect16(20, 5, 219, 154), ink24); });
        // gfx3 only: an indexed (EGA, 4-bit) target; the color maps to the palette once per call
        using pal_t = ega_palette<rgb_pixel<24>>;
        static const pal_t pal;
        bitmap<pal_t::pixel_type, pal_t> b4(k_dim, mem, &pal);
        b4.fill(b4.bounds(), pal_t::pixel_type(uint8_t(0)));
        ctx.run("gfx3", "ega 4bpp filled ellipse 200x150", "", [&] { draw::fast_filled_ellipse(b4, srect16(60, 45, 259, 194), color<rgb_pixel<24>>::red); });
    }
#endif  // BENCH_IMAGES_ONLY
#ifndef BENCH_NO_IMAGES
    // dither: a 160x120 rgb888 picture (58 KB, from the heap) onto an indexed
    // bitmap over the same memory
    if (uint8_t* const photo_mem = static_cast<uint8_t*>(malloc(160 * 120 * 3))) {
        for (int y = 0; y < 120; ++y) {
            for (int x = 0; x < 160; ++x) {
                const uint32_t c = photo_rgb(x * 2, y * 2);
                uint8_t* const p = photo_mem + (y * 160 + x) * 3;
                p[0] = uint8_t(c >> 16);
                p[1] = uint8_t(c >> 8);
                p[2] = uint8_t(c);
            }
        }
        bitmap<rgb_pixel<24>> photo(size16(160, 120), photo_mem);
        using dither_pal = ega_palette<rgb_pixel<24>>;
        static const dither_pal pal;
        bitmap<dither_pal::pixel_type, dither_pal> ega(k_dim, mem, &pal);
        bitmap<gsc_pixel<1>> mono(k_dim, mem);
        bitmap<px_t> hi(k_dim, mem);
        draw_cache scratch(heap(), 0, 32768);
        const ram_kept kept([&] { scratch.release(); });
        const spoint16 o(0, 0);
        ctx.run("dither", "photo 160x120 to ega floyd-steinberg", "", [&] { draw::copy(ega, o, dither<dither_mode::floyd_steinberg>(photo), scratch); });
        ctx.run("dither", "photo 160x120 to ega nearest", "", [&] { draw::copy(ega, o, photo); });
        ctx.run("dither", "photo 160x120 to ega bayer", "", [&] { draw::copy(ega, o, dither(photo), scratch); });
        ctx.run("dither", "photo 160x120 to 1bpp floyd-steinberg", "", [&] { draw::copy(mono, o, dither<dither_mode::floyd_steinberg>(photo), scratch); });
        ctx.run("dither", "photo 160x120 to 1bpp bayer", "", [&] { draw::copy(mono, o, dither(photo), scratch); });
        ctx.run("dither", "photo 160x120 to rgb565 bayer", "", [&] { draw::copy(hi, o, dither(photo), scratch); });
        const linear_gradient ramp(spoint16(60, 45), spoint16(260, 195), g_lin_stops);
        const srect16 r(60, 45, 259, 194);
        ctx.run("dither", "linear rrect 200x150 rgb565 plain", "", [&] { draw::filled_rounded_rectangle(hi, r, ramp, 24, scratch); });
        ctx.run("dither", "linear rrect 200x150 rgb565 bayer", "", [&] { draw::filled_rounded_rectangle(hi, r, dither(ramp), 24, scratch); });
        ctx.run("dither", "linear rrect 200x150 1bpp bayer", "", [&] { draw::filled_rounded_rectangle(mono, r, dither(ramp), 24, scratch); });
        ctx.run("dither", "linear rrect 200x150 ega bayer", "", [&] { draw::filled_rounded_rectangle(ega, r, dither(ramp), 24, scratch); });
        ctx.run("dither", "color rrect 200x150 ega bayer", "", [&] { draw::filled_rounded_rectangle(ega, r, dither(rgb_pixel<24>(200, 120, 40)), 24, scratch); });
        free(photo_mem);
    }
#endif  // BENCH_NO_IMAGES
#endif  // BENCH_SRAM_ONLY
    return true;
}
}  // namespace bench
#endif
