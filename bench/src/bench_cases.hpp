// gfx 2.x bench cases, shared by the desktop runner (src/main.cpp) and the
// ESP32 runner (embedded_bench/src/main.cpp, gfx2-* envs).
//
// Groups (the collate key is group + case + variant):
//   sram  : the same kinds of draw into a 320x48 rgb565 strip (30 KiB): the
//           size of a uix back buffer, which on a classic ESP32 lives in
//           internal RAM, where PSRAM bandwidth doesn't cap it
//   draw  : the aliased draws, head to head with gfx3's fast_*: the same kind of
//           shape at the same size, same names, same 320x240 rgb565
//           destination (gfx3/src/bench_cases.hpp). Like for like, not pixel
//           for pixel: corner math and arc conventions differ a little.
//   fmt   : the same draws into 1-bit and 24-bit bitmaps
//   pixel : pixel conversion and bitmap fill
//   text  : draw::text with a .fon (1 bit), a .vlw (8 bits) and 16 pixel .ttf and
//           .otf, with no caches and with a font_draw_cache and font_measure_cache ("cached"); the
//           strip's are in sram. gfx3 writes the same text in the same fonts
//           with fast_text.
//   image : draw::image of a photo (jpg and png, 320x240) and a sprite with
//           alpha. Each call opens the file too. gfx3 draws the same files with
//           fast_image
//   aa    : 2.x only: the aa_ distance-field routines (with and without a
//           mask_draw_cache) against the canvas, on the same shapes
#ifndef GFX_BENCH_CASES_HPP
#define GFX_BENCH_CASES_HPP
#include <gfx.hpp>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "bench_report.hpp"
#ifndef BENCH_SRAM_ONLY  // (no RAM to spare for the fonts on an ESP8266)
#include "bench_text.hpp"
#include "bench_photo.hpp"
#include "../../test_images/test_images.hpp"
#endif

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
static constexpr const char* k_description = "gfx 2.11.10, 320x240 rgb565";
static constexpr float k_pi = 3.14159265358979f;
static const size16 k_dim(320, 240);
// one block serves every bitmap in the run: the 320x240 rgb565 one is the largest
inline size_t buffer_bytes() { return bmp_t::sizeof_buffer(k_dim); }
// the sram group's strip: 320x48 rgb565, 30720 bytes (internal RAM on a device)
static const size16 k_sram_dim(320, 48);
inline size_t sram_buffer_bytes() { return bmp_t::sizeof_buffer(k_sram_dim); }

static const px_t k_ink = color<px_t>::royal_blue;
static const vector_pixel k_vink = color<vector_pixel>::royal_blue;
static const rgba_pixel<32> k_half_ink(65, 105, 225, 128);

// zigzag polyline, 32 points, and a 10 point star
static spoint16 g_zig[32];
static spoint16 g_graph[101];  // espmon's graph (see init_geometry)
static pointf g_graphf[101];
static pointf g_zigf[32];
static spoint16 g_star[10];
static pointf g_starf[10];
static spoint16 g_star_s[10];  // the star, small enough for the 48-row strip
static spoint16 g_zig_s[32];   // the zigzag, in the strip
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
            g_graphf[j] = pointf(g_graph[j].x, g_graph[j].y);
        }
    }
    for (int i = 0; i < 32; ++i) {
        g_zigf[i] = pointf(10.f + i * 9.5f, (i & 1) ? 60.f : 180.f);
        g_zig[i] = spoint16((int16_t)g_zigf[i].x, (int16_t)g_zigf[i].y);
        g_zig_s[i] = spoint16((int16_t)(10.f + i * 9.5f), (int16_t)((i & 1) ? 6.f : 42.f));
    }
    for (int i = 0; i < 10; ++i) {
        const float r = (i & 1) ? 45.f : 110.f;
        const float a = -k_pi / 2 + i * k_pi / 5;
        g_starf[i] = pointf(160.f + r * cosf(a), 120.f + r * sinf(a));
        g_star[i] = spoint16((int16_t)lroundf(g_starf[i].x), (int16_t)lroundf(g_starf[i].y));
        const float rs = (i & 1) ? 9.f : 22.f;
        g_star_s[i] = spoint16((int16_t)lroundf(160.f + rs * cosf(a)), (int16_t)lroundf(24.f + rs * sinf(a)));
    }
}

// ---- draw: head to head with gfx3 fast_* ------------------------------------
struct draw_case {
    const char* name;
    void (*fn)(bmp_t& b);
};
// 200x150 at (60,45); 2.x rounded corners are a ratio of the size: .12 is 24x18
static const draw_case k_draw_cases[] = {
    {"point x1000", [](bmp_t& b) { for (int i = 0; i < 1000; ++i) draw::point(b, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 240)), k_ink); }},
    {"line horizontal 300", [](bmp_t& b) { draw::line(b, srect16(10, 120, 309, 120), k_ink); }},
    {"line vertical 220", [](bmp_t& b) { draw::line(b, srect16(160, 10, 160, 229), k_ink); }},
    {"line diagonal 290x190", [](bmp_t& b) { draw::line(b, srect16(10, 10, 300, 200), k_ink); }},
    {"line short 20x6", [](bmp_t& b) { draw::line(b, srect16(50, 50, 70, 56), k_ink); }},
    {"line mostly offscreen", [](bmp_t& b) { draw::line(b, srect16(-30000, -20000, 30000, 20000), k_ink); }},
    {"rectangle 200x150", [](bmp_t& b) { draw::rectangle(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled rectangle 200x150", [](bmp_t& b) { draw::filled_rectangle(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled rectangle 4x4 (per-call cost)", [](bmp_t& b) { draw::filled_rectangle(b, srect16(100, 100, 103, 103), k_ink); }},
    {"filled rectangle 320x240", [](bmp_t& b) { draw::filled_rectangle(b, srect16(0, 0, 319, 239), k_ink); }},
    {"filled rectangle 200x150 alpha", [](bmp_t& b) { draw::filled_rectangle(b, srect16(60, 45, 259, 194), k_half_ink); }},
    {"ellipse 200x150", [](bmp_t& b) { draw::ellipse(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled ellipse 200x150", [](bmp_t& b) { draw::filled_ellipse(b, srect16(60, 45, 259, 194), k_ink); }},
    {"filled ellipse 16x16", [](bmp_t& b) { draw::filled_ellipse(b, srect16(50, 50, 65, 65), k_ink); }},
    {"filled ellipse 200x150 clipped", [](bmp_t& b) { const srect16 c(110, 80, 209, 159); draw::filled_ellipse(b, srect16(60, 45, 259, 194), k_ink, &c); }},
    {"filled ellipse 200x150 alpha", [](bmp_t& b) { draw::filled_ellipse(b, srect16(60, 45, 259, 194), k_half_ink); }},
    {"rounded rectangle 200x150 r24x18", [](bmp_t& b) { draw::rounded_rectangle(b, srect16(60, 45, 259, 194), .12f, k_ink); }},
    {"filled rounded rect 200x150 r24x18", [](bmp_t& b) { draw::filled_rounded_rectangle(b, srect16(60, 45, 259, 194), .12f, k_ink); }},
    // 2.x arcs are quarter ellipses filling their rect: a quarter of a 200x150 ellipse
    {"arc quarter 100x75", [](bmp_t& b) { draw::arc(b, srect16(60, 45, 159, 119), k_ink); }},
    {"filled arc quarter 100x75", [](bmp_t& b) { draw::filled_arc(b, srect16(60, 45, 159, 119), k_ink); }},
    {"polygon star 10pt", [](bmp_t& b) { draw::polygon(b, spath16(10, g_star), k_ink); }},
    {"filled polygon star 10pt evenodd", [](bmp_t& b) { draw::filled_polygon(b, spath16(10, g_star), k_ink, fill_rule::even_odd); }},
};

// ---- sram: the same kinds of draw into a 320x48 strip ------------------------
// 2.x rounded corners: ratio .1 of 200x40 is 20x4. A 2.x arc is a quarter
// ellipse: a 60x20 quarter of a 120x40 ellipse.
static const draw_case k_sram_cases[] = {
    {"bitmap fill 320x48", [](bmp_t& b) { b.fill(b.bounds(), k_ink); }},
    {"point x1000", [](bmp_t& b) { for (int i = 0; i < 1000; ++i) draw::point(b, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 48)), k_ink); }},
    {"line vertical 40", [](bmp_t& b) { draw::line(b, srect16(160, 4, 160, 43), k_ink); }},
    {"line diagonal 300x40", [](bmp_t& b) { draw::line(b, srect16(10, 4, 309, 43), k_ink); }},
    {"rectangle 200x40", [](bmp_t& b) { draw::rectangle(b, srect16(60, 4, 259, 43), k_ink); }},
    {"filled rectangle 200x40", [](bmp_t& b) { draw::filled_rectangle(b, srect16(60, 4, 259, 43), k_ink); }},
    {"filled rectangle 200x40 alpha", [](bmp_t& b) { draw::filled_rectangle(b, srect16(60, 4, 259, 43), k_half_ink); }},
    {"ellipse 120x40", [](bmp_t& b) { draw::ellipse(b, srect16(100, 4, 219, 43), k_ink); }},
    {"filled ellipse 120x40", [](bmp_t& b) { draw::filled_ellipse(b, srect16(100, 4, 219, 43), k_ink); }},
    {"filled ellipse 120x40 alpha", [](bmp_t& b) { draw::filled_ellipse(b, srect16(100, 4, 219, 43), k_half_ink); }},
    {"rounded rectangle 200x40 r20x4", [](bmp_t& b) { draw::rounded_rectangle(b, srect16(60, 4, 259, 43), .1f, k_ink); }},
    {"filled rounded rect 200x40 r20x4", [](bmp_t& b) { draw::filled_rounded_rectangle(b, srect16(60, 4, 259, 43), .1f, k_ink); }},
    {"arc quarter 60x20", [](bmp_t& b) { draw::arc(b, srect16(100, 4, 159, 23), k_ink); }},
    {"filled arc quarter 60x20", [](bmp_t& b) { draw::filled_arc(b, srect16(100, 4, 159, 23), k_ink); }},
    {"polygon star 10pt small", [](bmp_t& b) { draw::polygon(b, spath16(10, g_star_s), k_ink); }},
    {"filled polygon star 10pt small evenodd", [](bmp_t& b) { draw::filled_polygon(b, spath16(10, g_star_s), k_ink, fill_rule::even_odd); }},
};


// ---- sram aa: anti-aliased draws into the strip ------------------------------
// The way UI code draws on SPI panels: into an internal-RAM back buffer. gfx3
// draws the same shapes under the same names (its "aa+cache" is a draw_cache
// over a static internal buffer; 2.x's is its own mask_draw_cache).
struct sram_aa_case {
    const char* name;
    void (*fn)(bmp_t& b, mask_draw_cache* c);
};
static const sram_aa_case k_sram_aa_cases[] = {
    {"aa line w1 300x40", [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(10, 4, 309, 43), k_ink, 1, line_cap::butt, c); }},
    {"aa line w3 short 20x6", [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(50, 20, 70, 26), k_ink, 3, line_cap::round, c); }},
    {"aa polyline 32pt w3 round", [](bmp_t& b, mask_draw_cache* c) { draw::aa_polyline(b, spath16(32, g_zig_s), k_ink, 3, line_cap::round, line_join::round, 4, c); }},
    {"aa polygon star small w2 miter", [](bmp_t& b, mask_draw_cache* c) { draw::aa_polygon(b, spath16(10, g_star_s), k_ink, 2, line_join::miter, 4, c); }},
    {"aa rrect stroke 200x40 r12 w3", [](bmp_t& b, mask_draw_cache* c) { draw::aa_rounded_rectangle(b, srect16(60, 4, 259, 43), k_ink, 12, 3, c); }},
    {"aa arc 270deg r20 w4", [](bmp_t& b, mask_draw_cache* c) { draw::aa_arc(b, srect16(140, 4, 179, 43), k_ink, 0, 270, 4, line_cap::butt, c); }},
    {"aa filled circle r8", [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_arc(b, srect16(50, 16, 65, 31), k_ink, 0, 360, c); }},
    {"aa filled rrect 200x40 r12", [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_rounded_rectangle(b, srect16(60, 4, 259, 43), k_ink, 12, c); }},
};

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
template <size_t N, typename Ctx, typename OnImage>
void run_text(const text_case (&cases)[N], const char* group, const char* image_variant, bmp_t& bmp, Ctx& ctx, OnImage& on_image) {
    const_buffer_stream fon_stream(test_fonts::fixed_fon, sizeof(test_fonts::fixed_fon));
    const_buffer_stream vlw_stream(test_fonts::noto_sans_bold_15_vlw, sizeof(test_fonts::noto_sans_bold_15_vlw));
    win_font fon(fon_stream, 0, true);
    vlw_font vlw(vlw_stream, true);
    const_buffer_stream ttf_stream(test_fonts::poppins_ttf, sizeof(test_fonts::poppins_ttf));
    const_buffer_stream otf_stream(test_fonts::inter_otf, sizeof(test_fonts::inter_otf));
    tt_font ttf(ttf_stream, 16, font_size_units::em, true), otf(otf_stream, 16, font_size_units::em, true);
    const font* const faces[] = {&fon, &vlw, &ttf, &otf};
    const srect16 middle(110, 90, 209, 149);
    for (const text_case& tc : cases) {
        const font& f = *faces[int(tc.font_face)];
        const rgba_pixel<32> ink(65, 105, 225, uint8_t(tc.alpha));
        text_info info(tc.text, f);
        const auto once = [&] {
            const srect16* const clip = tc.clip ? &middle : nullptr;
            if (tc.alpha == 255) draw::text(bmp, tc.bounds, info, k_ink, clip);
            else draw::text(bmp, tc.bounds, info, ink, clip);
        };
        bmp.fill(bmp.bounds(), color<px_t>::white);
        ctx.run(group, tc.name, "", once);
        {
            font_draw_cache glyphs;
            font_measure_cache measures;
            if (glyphs.initialize() == gfx_result::success && measures.initialize() == gfx_result::success) {
                info.draw_cache = &glyphs;
                info.measure_cache = &measures;
                const ram_kept kept([&] { glyphs.clear(); measures.clear(); });
                bmp.fill(bmp.bounds(), color<px_t>::white);
                ctx.run(group, tc.name, "cached", once);
                info.draw_cache = nullptr;
                info.measure_cache = nullptr;
            }
        }
        bmp.fill(bmp.bounds(), color<px_t>::white);
        once();
        on_image(tc.name, image_variant, bmp);
    }
}
// ---- strips: the same draws, whole and as 5 clipped strips ----
// How uix paints with a back buffer: everything a strip touches is drawn again,
// clipped to it, with the caches kept. "whole" is the same draw with no clip (a
// direct mode frame), so the pair says what drawing in strips adds.
template <typename Ctx>
void run_strips(bmp_t& bmp, Ctx& ctx) {
    mask_draw_cache cache;
    font_draw_cache glyphs;
    font_measure_cache measures;
    if (glyphs.initialize() != gfx_result::success || measures.initialize() != gfx_result::success) return;
    const ram_kept kept([&] { cache = mask_draw_cache(); glyphs.clear(); measures.clear(); });
    const_buffer_stream stream(test_fonts::poppins_ttf, sizeof(test_fonts::poppins_ttf));
    tt_font ttf(stream, 16, font_size_units::em, true);
    text_info info(k_paragraph, ttf);
    info.draw_cache = &glyphs;
    info.measure_cache = &measures;
    const auto pair = [&](const char* name, auto fn) {
        bmp.fill(bmp.bounds(), color<px_t>::white);
        ctx.run("strips", name, "whole", [&] { fn(srect16(0, 0, 319, 239)); });
        ctx.run("strips", name, "strips", [&] {
            for (int i = 0; i < 5; ++i) fn(srect16(0, int16_t(i * 48), 319, int16_t(i * 48 + 47)));
        });
    };
    pair("text ttf paragraph", [&](const srect16& c) { draw::text(bmp, srect16(5, 5, 314, 234), info, k_ink, &c); });
    pair("filled rrect 200x150 r24", [&](const srect16& c) { draw::aa_filled_rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, 24, &cache, &c); });
    pair("rrect stroke 200x150 r24 w3", [&](const srect16& c) { draw::aa_rounded_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, 24, 3, &cache, &c); });
    pair("graph 101pt w4 bevel alpha", [&](const srect16& c) {
        draw::aa_polyline(bmp, spath16(101, g_graph), rgba_pixel<32>(0, 255, 128, 192), 4, line_cap::butt, line_join::bevel, 4, &cache, &c);
    });
    pair("filled rectangle 200x150", [&](const srect16& c) { draw::filled_rectangle(bmp, srect16(60, 45, 259, 194), k_ink, &c); });
}
#endif  // BENCH_SRAM_ONLY

// ---- aa: 2.x aa_ vs canvas --------------------------------------------------
struct aa_case {
    const char* name;
    // draws with aa_; cache may be null
    void (*aa)(bmp_t& bmp, mask_draw_cache* cache);
    // builds a path on the canvas and renders it: the render's result
    gfx_result (*cv)(canvas& cvs);
};

static inline void cv_stroke(canvas& cvs, float width, line_cap cap, line_join join) {
    cvs.fill_paint_type(paint_type::none);
    cvs.stroke_paint_type(paint_type::solid);
    cvs.stroke_color(k_vink);
    cvs.stroke_width(width);
    cvs.stroke_line_cap(cap);
    cvs.stroke_line_join(join);
    cvs.stroke_miter_limit(4);
}
static inline void cv_fill(canvas& cvs) {
    cvs.fill_paint_type(paint_type::solid);
    cvs.stroke_paint_type(paint_type::none);
    cvs.fill_color(k_vink);
}

static const aa_case k_aa_cases[] = {
    {"line w1 290x190",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(10, 10, 300, 200), k_ink, 1, line_cap::butt, c); },
     [](canvas& v) { cv_stroke(v, 1, line_cap::butt, line_join::miter); v.move_to({10, 10}); v.line_to({300, 200}); return v.render(); }},
    {"line w5 290x190",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(10, 10, 300, 200), k_ink, 5, line_cap::butt, c); },
     [](canvas& v) { cv_stroke(v, 5, line_cap::butt, line_join::miter); v.move_to({10, 10}); v.line_to({300, 200}); return v.render(); }},
    {"line w3 short 20x6",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(50, 50, 70, 56), k_ink, 3, line_cap::round, c); },
     [](canvas& v) { cv_stroke(v, 3, line_cap::round, line_join::round); v.move_to({50, 50}); v.line_to({70, 56}); return v.render(); }},
    {"polyline 32pt w3 round",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_polyline(b, spath16(32, g_zig), k_ink, 3, line_cap::round, line_join::round, 4, c); },
     [](canvas& v) { cv_stroke(v, 3, line_cap::round, line_join::round); v.move_to(g_zigf[0]); for (int i = 1; i < 32; ++i) v.line_to(g_zigf[i]); return v.render(); }},
    // espmon's graph control: a full rebuild, and the tail it redraws per sample
    {"graph 101pt w4 bevel alpha",
     [](bmp_t& b, mask_draw_cache* c) {
         const srect16 clip(8, 70, 310, 169);
         draw::aa_polyline(b, spath16(101, g_graph), rgba_pixel<32>(0, 255, 128, 192), 4, line_cap::butt, line_join::bevel, 4, c, &clip);
     },
     [](canvas& v) { cv_stroke(v, 4, line_cap::butt, line_join::bevel); v.move_to(g_graphf[0]); for (int i = 1; i < 101; ++i) v.line_to(g_graphf[i]); return v.render(); }},
    {"graph tail 5pt clipped",
     [](bmp_t& b, mask_draw_cache* c) {
         const srect16 clip(304, 70, 310, 169);
         draw::aa_polyline(b, spath16(5, g_graph + 96), rgba_pixel<32>(0, 255, 128, 192), 4, line_cap::butt, line_join::bevel, 4, c, &clip);
     },
     [](canvas& v) { cv_stroke(v, 4, line_cap::butt, line_join::bevel); v.move_to(g_graphf[96]); for (int i = 97; i < 101; ++i) v.line_to(g_graphf[i]); return v.render(); }},
    {"polygon star w2 miter",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_polygon(b, spath16(10, g_star), k_ink, 2, line_join::miter, 4, c); },
     [](canvas& v) { cv_stroke(v, 2, line_cap::butt, line_join::miter); v.move_to(g_starf[0]); for (int i = 1; i < 10; ++i) v.line_to(g_starf[i]); v.close_path(); return v.render(); }},
    {"filled rrect 24x24 r6",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_rounded_rectangle(b, srect16(10, 10, 33, 33), k_ink, 6, c); },
     [](canvas& v) { cv_fill(v); v.rounded_rectangle(rectf(10, 10, 33, 33), sizef(6, 6)); return v.render(); }},
    {"filled rrect 200x150 r24",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, 24, c); },
     [](canvas& v) { cv_fill(v); v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24)); return v.render(); }},
    {"rrect stroke 200x150 r24 w3",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, 24, 3, c); },
     // aa_rounded_rectangle strokes inward from its bounds; inset the canvas path by w/2
     [](canvas& v) { cv_stroke(v, 3, line_cap::butt, line_join::miter); v.rounded_rectangle(rectf(61.5f, 46.5f, 257.5f, 192.5f), sizef(22.5f, 22.5f)); return v.render(); }},
    {"filled circle r8",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_arc(b, srect16(50, 50, 65, 65), k_ink, 0, 360, c); },
     [](canvas& v) { cv_fill(v); v.circle({58, 58}, 8); return v.render(); }},
    {"filled circle r100",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_arc(b, srect16(60, 20, 259, 219), k_ink, 0, 360, c); },
     [](canvas& v) { cv_fill(v); v.circle({160, 120}, 100); return v.render(); }},
    {"filled arc 270deg r60",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_arc(b, srect16(100, 60, 219, 179), k_ink, 0, 270, c); },
     [](canvas& v) { cv_fill(v); v.move_to({160, 120}); v.arc({160, 120}, 60, 0, 1.5f * k_pi, false); v.close_path(); return v.render(); }},
    {"arc 270deg r60 w4",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_arc(b, srect16(100, 60, 219, 179), k_ink, 0, 270, 4, line_cap::butt, c); },
     // aa_arc strokes inward from the bounding circle: centerline radius 60 - 2
     [](canvas& v) { cv_stroke(v, 4, line_cap::butt, line_join::miter); v.arc({160, 120}, 58, 0, 1.5f * k_pi, false); return v.render(); }},
};

// Runs every case. mem holds buffer_bytes() (null runs the sram group only);
// sram_mem holds sram_buffer_bytes() (null skips the sram group). After each case drawn into
// an rgb565 bitmap, on_image(name, variant, bmp) gets a fresh single draw of
// it (the desktop runner saves it; the device passes a no-op). Returns false
// if setup failed.
template <typename Ctx, typename OnImage>
bool run_all(void* mem, void* sram_mem, Ctx& ctx, OnImage on_image) {
    init_geometry();
#if defined(BENCH_COUNT_MALLOC) || defined(BENCH_WRAP_MALLOC)
    ram_source() = ram_counter{bench_heap_live, bench_heap_peak, bench_heap_reset_peak};
#endif
    const px_t white = color<px_t>::white;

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
        // anti-aliased draws in the strip (gfx3 has the same cases)
        {
            static mask_draw_cache sram_cache;
            const ram_kept kept([&] { sram_cache = mask_draw_cache(); });
            for (const sram_aa_case& ac : k_sram_aa_cases) {
                strip.fill(strip.bounds(), white);
                ctx.run("sram", ac.name, "aa", [&] { ac.fn(strip, nullptr); });
                strip.fill(strip.bounds(), white);
                ctx.run("sram", ac.name, "aa+cache", [&] { ac.fn(strip, &sram_cache); });
                strip.fill(strip.bounds(), white);
                ac.fn(strip, nullptr);
                on_image(ac.name, "sram", strip);
            }
        }
        // the per-pixel fallback: indexed (4-bit EGA, a nearest-color search per
        // call) and 1-bit strips, in the same internal memory
        using pal_t = ega_palette<rgb_pixel<24>>;
        static pal_t pal;
        bitmap<pal_t::pixel_type, pal_t> e(k_sram_dim, sram_mem, &pal);
        e.fill(e.bounds(), pal_t::pixel_type());
        const rgb_pixel<24> red = color<rgb_pixel<24>>::red;
        ctx.run("sram", "ega 4bpp point x1000", "", [&] { for (int i = 0; i < 1000; ++i) draw::point(e, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 48)), red); });
        ctx.run("sram", "ega 4bpp ellipse 120x40", "", [&] { draw::ellipse(e, srect16(100, 4, 219, 43), red); });
        ctx.run("sram", "ega 4bpp filled ellipse 120x40", "", [&] { draw::filled_ellipse(e, srect16(100, 4, 219, 43), red); });
        bitmap<gsc_pixel<1>> m(k_sram_dim, sram_mem);
        m.fill(m.bounds(), gsc_pixel<1>(0));
        ctx.run("sram", "1bpp point x1000", "", [&] { for (int i = 0; i < 1000; ++i) draw::point(m, spoint16(int16_t((i * 7) % 320), int16_t((i * 13) % 48)), gsc_pixel<1>(1)); });
        // draw::copy (2.x: draw::bitmap, crop): same type, converted, blended, and a scroll within the strip
        bmp_t strip2(k_sram_dim, sram_mem);
        {
            bmp_t& strip = strip2;
            strip.fill(strip.bounds(), white);
            {
                const auto spr565 = sprite565();
                ctx.run("sram", "copy 565 to 565 64x40", "", [&] { draw::bitmap(strip, srect16(spoint16(128, 4), ssize16(64, 40)), spr565, spr565.bounds()); });
            }
            {
                const auto spr888 = sprite888();
                ctx.run("sram", "copy 888 to 565 64x40", "", [&] { draw::bitmap(strip, srect16(spoint16(128, 4), ssize16(64, 40)), spr888, spr888.bounds()); });
            }
            {
                const auto spr8888 = sprite8888();
                ctx.run("sram", "copy rgba8888 to 565 64x40 alpha", "", [&] { strip.fill(rect16(128, 4, 191, 43), white); draw::bitmap(strip, srect16(spoint16(128, 4), ssize16(64, 40)), spr8888, spr8888.bounds()); });
            }
            strip.fill(strip.bounds(), white);
            ctx.run("sram", "copy scroll 300x40 within", "", [&] { draw::bitmap(strip, srect16(spoint16(2, 1), ssize16(300, 40)), strip, rect16(0, 0, 299, 39)); });
        }
#ifndef BENCH_SRAM_ONLY
        run_text(k_sram_text_cases, "sram", "sram", strip, ctx, on_image);
#endif
    }

    if (mem == nullptr) return true;  // no room for the 320x240 bitmap: the sram group only
#ifndef BENCH_SRAM_ONLY  // boards that can never hold the 320x240 bitmap (ESP8266) leave the rest out
    bmp_t bmp(k_dim, mem);
    auto image = [&](const char* name, const char* variant, auto draw_once) {
        bmp.fill(bmp.bounds(), white);
        draw_once();
        on_image(name, variant, bmp);
    };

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
            ctx.run("draw", "copy 565 to 565 64x40", "", [&] { draw::bitmap(bmp, srect16(spoint16(128, 100), ssize16(64, 40)), spr565, spr565.bounds()); });
        }
        {
            const auto spr888 = sprite888();
            ctx.run("draw", "copy 888 to 565 64x40", "", [&] { draw::bitmap(bmp, srect16(spoint16(128, 100), ssize16(64, 40)), spr888, spr888.bounds()); });
        }
        {
            const auto spr8888 = sprite8888();
            ctx.run("draw", "copy rgba8888 to 565 64x40 alpha", "", [&] { bmp.fill(rect16(128, 100, 191, 139), white); draw::bitmap(bmp, srect16(spoint16(128, 100), ssize16(64, 40)), spr8888, spr8888.bounds()); });
        }
        ctx.run("draw", "copy scroll 300x200 within", "", [&] { draw::bitmap(bmp, srect16(spoint16(2, 1), ssize16(300, 200)), bmp, rect16(0, 0, 299, 199)); });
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

    // aa: aa_ vs canvas (2.x only)
    {
        canvas cvs(k_dim);
        if (gfx_result::success != cvs.initialize() || gfx_result::success != draw::canvas(bmp, cvs)) {
            BENCH_PRINTF("canvas init failed; skipping the aa group\n");
        } else {
            static mask_draw_cache cache;
            const ram_kept kept([&] { cache = mask_draw_cache(); });
            // the canvas allocates as it draws, and a big path can need more than
            // the board has (the 32-point polyline's spans take 256 KB): try
            // each case once, and skip it rather than time a draw that failed
            auto run_canvas = [&](const char* name, auto fn) {
                if (ctx.skips("aa", name)) return;
                bmp.fill(bmp.bounds(), white);
                const gfx_result r = fn();
                if (r != gfx_result::success) {
                    BENCH_PRINTF("aa / %s / canvas: %s, skipped\n", name, r == gfx_result::out_of_memory ? "out of memory" : "failed");
                    // a new canvas gives back what the failed draw had taken
                    cvs.deinitialize();
                    if (gfx_result::success != cvs.initialize() || gfx_result::success != draw::canvas(bmp, cvs)) BENCH_PRINTF("canvas init failed\n");
                    return;
                }
                // the canvas and what it keeps between renders count as each canvas case's
                const ram_kept kept_canvas([&] { cvs.deinitialize(); },
                                           [&] { if (gfx_result::success != cvs.initialize() || gfx_result::success != draw::canvas(bmp, cvs)) BENCH_PRINTF("canvas init failed\n"); });
                ctx.run("aa", name, "canvas", fn);
                image(name, "canvas", fn);
            };
            for (const aa_case& ac : k_aa_cases) {
                bmp.fill(bmp.bounds(), white);
                ctx.run("aa", ac.name, "aa", [&] { ac.aa(bmp, nullptr); });
                bmp.fill(bmp.bounds(), white);
                ctx.run("aa", ac.name, "aa+cache", [&] { ac.aa(bmp, &cache); });
                image(ac.name, "aa", [&] { ac.aa(bmp, nullptr); });
                run_canvas(ac.name, [&] { return ac.cv(cvs); });
            }
            // filled polygons: 2.x has no aa_ polygon fill, so only its canvas
            // (gfx3 times draw::filled_polygon under the same names)
            const struct {
                const char* name;
                bool even_odd;
            } polys[] = {{"filled polygon star 10pt", false}, {"filled polygon star 10pt evenodd", true}};
            for (const auto& pc : polys) {
                auto fill_star = [&] {
                    cv_fill(cvs);
                    cvs.fill_rule(pc.even_odd ? fill_rule::even_odd : fill_rule::non_zero);
                    cvs.move_to(g_starf[0]);
                    for (int i = 1; i < 10; ++i) cvs.line_to(g_starf[i]);
                    cvs.close_path();
                    return cvs.render();
                };
                run_canvas(pc.name, fill_star);
            }
            // paints: 2.x fills with gradients and textures only on its canvas
            // (gfx3 draws them with its paints under the same names)
            {
                static gradient_stop lin_stops[3] = {{0.f, color<vector_pixel>::red}, {0.5f, color<vector_pixel>::lime}, {1.f, color<vector_pixel>::blue}};
                static gradient_stop rad_stops[2] = {{0.f, color<vector_pixel>::white}, {1.f, color<vector_pixel>::royal_blue}};
                static gradient_stop five_stops[5] = {{0.f, color<vector_pixel>::red},
                                                      {0.25f, color<vector_pixel>::yellow},
                                                      {0.5f, color<vector_pixel>::lime},
                                                      {0.75f, color<vector_pixel>::cyan},
                                                      {1.f, color<vector_pixel>::blue}};
                static gradient_stop alpha_stops[2] = {{0.f, vector_pixel(255, 0, 0, 255)}, {1.f, vector_pixel(0, 0, 255, 64)}};
                static uint8_t tex_buf[32 * 32 * 2];
                static bmp_t tex_bmp(size16(32, 32), tex_buf);
                for (int y = 0; y < 32; ++y)
                    for (int x = 0; x < 32; ++x) tex_bmp.point(point16(uint16_t(x), uint16_t(y)), px_t(uint8_t(x), uint8_t(y * 2), uint8_t((x + y) & 31)));
                static texture tex;
                texture::create_from(tex_bmp, &tex);
                tex.type = texture_type::tiled;
                const struct {
                    const char* name;
                    gfx_result (*fn)(canvas& v);
                } paints[] = {
                    {"paint rrect 200x150 linear",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::linear;
                         g.spread = spread_method::pad;
                         g.transform = matrix::create_identity();
                         g.linear.x1 = 60;
                         g.linear.y1 = 45;
                         g.linear.x2 = 260;
                         g.linear.y2 = 195;
                         g.stops = lin_stops;
                         g.stops_size = 3;
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::gradient);
                         v.fill_gradient(g);
                         v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24));
                         return v.render();
                     }},
                    {"paint rrect 200x150 radial",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::radial;
                         g.spread = spread_method::pad;
                         g.transform = matrix::create_identity();
                         g.radial.cx = g.radial.fx = 160;
                         g.radial.cy = g.radial.fy = 120;
                         g.radial.cr = 100;
                         g.radial.fr = 0;
                         g.stops = rad_stops;
                         g.stops_size = 2;
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::gradient);
                         v.fill_gradient(g);
                         v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24));
                         return v.render();
                     }},
                    {"paint rrect 200x150 texture",
                     [](canvas& v) {
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::texture);
                         v.fill_texture(tex);
                         v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24));
                         return v.render();
                     }},
                    // session 13: the rest of gfx3's paint cases, where the
                    // canvas can draw them
                    {"paint rrect 200x150 radial focal",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::radial;
                         g.spread = spread_method::pad;
                         g.transform = matrix::create_identity();
                         g.radial.cx = 160;
                         g.radial.cy = 120;
                         g.radial.cr = 100;
                         g.radial.fx = 120;
                         g.radial.fy = 90;
                         g.radial.fr = 0;
                         g.stops = rad_stops;
                         g.stops_size = 2;
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::gradient);
                         v.fill_gradient(g);
                         v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24));
                         return v.render();
                     }},
                    {"paint rrect 200x150 texture rotated 30deg nearest",
                     [](canvas& v) {
                         // the canvas samples textures nearest-neighbor (2.x
                         // has no choice of interpolation on a texture)
                         texture t = tex;
                         t.transform = matrix::create_translate(-16, -16) * matrix::create_rotate(30.f * 3.14159265f / 180.f) * matrix::create_translate(16, 16);
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::texture);
                         v.fill_texture(t);
                         v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24));
                         return v.render();
                     }},
                    {"paint rrect 200x150 linear repeat 5 stops",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::linear;
                         g.spread = spread_method::repeat;
                         g.transform = matrix::create_identity();
                         g.linear.x1 = 60;
                         g.linear.y1 = 45;
                         g.linear.x2 = 110;
                         g.linear.y2 = 70;
                         g.stops = five_stops;
                         g.stops_size = 5;
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::gradient);
                         v.fill_gradient(g);
                         v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24));
                         return v.render();
                     }},
                    {"paint circle r100 linear alpha",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::linear;
                         g.spread = spread_method::pad;
                         g.transform = matrix::create_identity();
                         g.linear.x1 = 60;
                         g.linear.y1 = 20;
                         g.linear.x2 = 260;
                         g.linear.y2 = 220;
                         g.stops = alpha_stops;
                         g.stops_size = 2;
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::gradient);
                         v.fill_gradient(g);
                         v.ellipse(pointf(160, 120), sizef(100, 100));
                         return v.render();
                     }},
                    {"paint rrect 24x24 linear",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::linear;
                         g.spread = spread_method::pad;
                         g.transform = matrix::create_identity();
                         g.linear.x1 = 100;
                         g.linear.y1 = 100;
                         g.linear.x2 = 124;
                         g.linear.y2 = 124;
                         g.stops = lin_stops;
                         g.stops_size = 3;
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::gradient);
                         v.fill_gradient(g);
                         v.rounded_rectangle(rectf(100, 100, 123, 123), sizef(6, 6));
                         return v.render();
                     }},
                    {"paint stroke rrect 200x150 w8 linear",
                     [](canvas& v) {
                         gradient g;
                         g.type = gradient_type::linear;
                         g.spread = spread_method::pad;
                         g.transform = matrix::create_identity();
                         g.linear.x1 = 60;
                         g.linear.y1 = 45;
                         g.linear.x2 = 260;
                         g.linear.y2 = 195;
                         g.stops = lin_stops;
                         g.stops_size = 3;
                         v.fill_paint_type(paint_type::none);
                         v.stroke_paint_type(paint_type::gradient);
                         v.stroke_gradient(g);
                         v.stroke_width(8);
                         v.rounded_rectangle(rectf(60.5f, 45.5f, 259.5f, 194.5f), sizef(23.5f, 23.5f));
                         return v.render();
                     }},
                    {"paint stretch 32x32 to 200x150 nearest",
                     [](canvas& v) {
                         // the canvas's texture through a fit matrix (sampled
                         // nearest-neighbor)
                         texture t = tex;
                         t.type = texture_type::plain;
                         t.transform = matrix::create_fit_to(sizef(32, 32), rectf(60, 45, 260, 195));
                         v.stroke_paint_type(paint_type::none);
                         v.fill_paint_type(paint_type::texture);
                         v.fill_texture(t);
                         v.rectangle(rectf(60, 45, 260, 195));
                         return v.render();
                     }},
                };
                for (const auto& pc : paints) {
                    run_canvas(pc.name, [&] { return pc.fn(cvs); });
                }
                // 2.x's resizing draw::bitmap (its direct routine, so the "aa"
                // column): gfx3 stretches with a copy through a fit matrix
                bmp.fill(bmp.bounds(), white);
                ctx.run("aa", "paint stretch 32x32 to 200x150 bilinear", "aa",
                        [&] { draw::bitmap(bmp, srect16(60, 45, 259, 194), tex_bmp, tex_bmp.bounds(), bitmap_resize::resize_bilinear); });
                image("paint stretch 32x32 to 200x150 bilinear", "aa",
                      [&] { draw::bitmap(bmp, srect16(60, 45, 259, 194), tex_bmp, tex_bmp.bounds(), bitmap_resize::resize_bilinear); });
                ctx.run("aa", "paint stretch 32x32 to 200x150 bicubic", "aa",
                        [&] { draw::bitmap(bmp, srect16(60, 45, 259, 194), tex_bmp, tex_bmp.bounds(), bitmap_resize::resize_bicubic); });
                image("paint stretch 32x32 to 200x150 bicubic", "aa",
                      [&] { draw::bitmap(bmp, srect16(60, 45, 259, 194), tex_bmp, tex_bmp.bounds(), bitmap_resize::resize_bicubic); });
                ctx.run("aa", "paint stretch 32x32 to 200x150 nearest", "aa",
                        [&] { draw::bitmap(bmp, srect16(60, 45, 259, 194), tex_bmp, tex_bmp.bounds(), bitmap_resize::resize_fast); });
                cv_fill(cvs);
            }
            // filled paths with curves: 2.x fills them only on its canvas
            // (gfx3 times a geometry, recorded on each call, under the same names)
            const struct {
                const char* name;
                gfx_result (*fn)(canvas& v);
            } paths[] = {
                {"filled path heart 2 cubics",
                 [](canvas& v) {
                     cv_fill(v);
                     v.fill_rule(fill_rule::non_zero);
                     v.move_to({160, 215});
                     v.cubic_to({40, 140}, {60, 30}, {160, 85});
                     v.cubic_to({260, 30}, {280, 140}, {160, 215});
                     v.close_path();
                     return v.render();
                 }},
                {"filled path circle r100 2 arcs",
                 [](canvas& v) {
                     cv_fill(v);
                     v.fill_rule(fill_rule::non_zero);
                     v.move_to({60, 120});
                     v.arc_to(sizef(100, 100), 0, false, true, {260, 120});
                     v.arc_to(sizef(100, 100), 0, false, true, {60, 120});
                     v.close_path();
                     return v.render();
                 }},
                {"filled path cloud 7 quads",
                 [](canvas& v) {
                     cv_fill(v);
                     v.fill_rule(fill_rule::non_zero);
                     v.move_to({70, 170});
                     v.quad_to({40, 170}, {45, 140});
                     v.quad_to({50, 110}, {85, 115});
                     v.quad_to({95, 70}, {145, 75});
                     v.quad_to({190, 60}, {210, 100});
                     v.quad_to({260, 95}, {265, 135});
                     v.quad_to({270, 170}, {235, 170});
                     v.close_path();
                     return v.render();
                 }},
            };
            for (const auto& pc : paths) {
                run_canvas(pc.name, [&] { return pc.fn(cvs); });
            }
        }
    }

    // image: a file in flash, opened and drawn by each call, so its memory is too
    {
        using namespace test_images;
        auto jpg = [](jpg_scale scale, auto draw_it) {
            const_buffer_stream in(photo_jpg, sizeof(photo_jpg));
            const jpg_image i(in, scale, true);
            draw_it(i);
        };
        auto png = [](const uint8_t* data, size_t size, auto draw_it) {
            const_buffer_stream in(data, size);
            const png_image i(in, true);
            draw_it(i);
        };
        const srect16 full(0, 0, 319, 239), middle(110, 90, 209, 149);
        auto run = [&](const char* name, auto fn) {
            bmp.fill(bmp.bounds(), white);
            ctx.run("image", name, "", fn);
            image(name, "", fn);
        };
        run("photo jpg 320x240", [&] { jpg(jpg_scale::scale_1_1, [&](const auto& i) { draw::image(bmp, full, i); }); });
        run("photo jpg at 1/2", [&] { jpg(jpg_scale::scale_1_2, [&](const auto& i) { draw::image(bmp, srect16(0, 0, 159, 119), i); }); });
        run("photo jpg at 1/8", [&] { jpg(jpg_scale::scale_1_8, [&](const auto& i) { draw::image(bmp, srect16(0, 0, 39, 29), i); }); });
        run("photo jpg clipped to 100x60", [&] { jpg(jpg_scale::scale_1_1, [&](const auto& i) { draw::image(bmp, full, i, i.bounds(), &middle); }); });
        run("photo jpg in 5 strips", [&] {
            jpg(jpg_scale::scale_1_1, [&](const auto& i) {
                for (int16_t y = 0; y < 240; y = int16_t(y + 48)) {
                    const srect16 clip(0, y, 319, int16_t(y + 47));
                    draw::image(bmp, full, i, i.bounds(), &clip);
                }
            });
        });
        run("photo png 320x240", [&] { png(photo_png, sizeof(photo_png), [&](const auto& i) { draw::image(bmp, full, i); }); });
        run("photo png clipped to 100x60", [&] { png(photo_png, sizeof(photo_png), [&](const auto& i) { draw::image(bmp, full, i, i.bounds(), &middle); }); });
        run("sprite png 64x64 alpha", [&] { png(sprite_png, sizeof(sprite_png), [&](const auto& i) { draw::image(bmp, srect16(100, 80, 163, 143), i); }); });
        // TinyVG, through the canvas (it's what draws them in 2.x)
        auto tvg = [&](const uint8_t* data, size_t size, float scale) {
            const_buffer_stream in(data, size);
            canvas cvs(k_dim);
            if (cvs.initialize() != gfx_result::success || draw::canvas(bmp, cvs) != gfx_result::success) return;
            (void)cvs.render_tvg(in, matrix::create_scale(scale, scale));
        };
        run("tvg shield 24x24", [&] { tvg(shield_16_tvg, sizeof(shield_16_tvg), 1); });
        run("tvg shield at 8x", [&] { tvg(shield_16_tvg, sizeof(shield_16_tvg), 8); });
        run("tvg everything at 0.3", [&] { tvg(everything_tvg, sizeof(everything_tvg), 0.3f); });
        auto svg = [&](const uint8_t* data, size_t size, float scale) {
            const_buffer_stream in(data, size);
            canvas cvs(k_dim);
            if (cvs.initialize() != gfx_result::success || draw::canvas(bmp, cvs) != gfx_result::success) return;
            (void)cvs.render_svg(in, matrix::create_scale(scale, scale));
        };
        run("svg dial 24x24", [&] { svg(dial_svg, sizeof(dial_svg), 1); });
        run("svg dial at 8x", [&] { svg(dial_svg, sizeof(dial_svg), 8); });
        run("svg harbor 320x240", [&] { svg(harbor_svg, sizeof(harbor_svg), 1); });
        ctx.run("image", "photo jpg dimensions", "", [&] { jpg(jpg_scale::scale_1_1, [](const auto& i) { sink() = sink() + i.dimensions().width; }); });
        ctx.run("image", "photo png dimensions", "", [&] { png(photo_png, sizeof(photo_png), [](const auto& i) { sink() = sink() + i.dimensions().width; }); });
    }

    // fmt: other pixel formats, over the same memory (last: they reuse it)
    {
        bitmap<gsc_pixel<1>> b1(k_dim, mem);
        const gsc_pixel<1> on(1);
        b1.fill(b1.bounds(), gsc_pixel<1>(0));
        ctx.run("fmt", "1bpp filled rectangle 200x150", "", [&] { draw::filled_rectangle(b1, srect16(60, 45, 259, 194), on); });
        ctx.run("fmt", "1bpp filled ellipse 200x150", "", [&] { draw::filled_ellipse(b1, srect16(60, 45, 259, 194), on); });
        {
            const_buffer_stream fon_stream(test_fonts::fixed_fon, sizeof(test_fonts::fixed_fon));
            const win_font fon(fon_stream, 0, true);
            const text_info info(k_paragraph, fon);
            ctx.run("fmt", "1bpp text fon paragraph", "", [&] { draw::text(b1, srect16(5, 5, 314, 234), info, on); });
        }
        ctx.run("fmt", "1bpp line diagonal 290x190", "", [&] { draw::line(b1, srect16(10, 10, 300, 200), on); });
        bitmap<rgb_pixel<24>> b24(size16(240, 160), mem);
        const rgb_pixel<24> ink24 = color<rgb_pixel<24>>::royal_blue;
        b24.fill(b24.bounds(), color<rgb_pixel<24>>::white);
        ctx.run("fmt", "rgb888 filled rectangle 200x150", "", [&] { draw::filled_rectangle(b24, srect16(20, 5, 219, 154), ink24); });
        ctx.run("fmt", "rgb888 filled ellipse 200x150", "", [&] { draw::filled_ellipse(b24, srect16(20, 5, 219, 154), ink24); });
    }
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
        static dither_pal pal;
        bitmap<dither_pal::pixel_type, dither_pal> ega(k_dim, mem, &pal);
        dither_cache errors;
        const ram_kept kept([&] { errors = dither_cache(); });
        ctx.run("dither", "photo 160x120 to ega floyd-steinberg", "", [&] { draw::dithered(ega, srect16(0, 0, 159, 119), photo, photo.bounds(), &errors); });
        free(photo_mem);
    }
#endif  // BENCH_SRAM_ONLY
    return true;
}
}  // namespace bench
#endif
