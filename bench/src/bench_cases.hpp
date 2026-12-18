// gfx 2.x bench cases, shared by the desktop runner (src/main.cpp) and the
// ESP32 runner (esp32/src/main.cpp, gfx2-* envs).
//
// Groups (the collate key is group + case + variant):
//   draw  : the aliased draws, head to head with gfx3's fast_*: the same kind of
//           shape at the same size, same names, same 320x240 rgb565
//           destination (gfx3/src/bench_cases.hpp). Like for like, not pixel
//           for pixel: corner math and arc conventions differ a little.
//   fmt   : the same draws into 1-bit and 24-bit bitmaps
//   pixel : pixel conversion and bitmap fill
//   aa    : 2.x only: the aa_ distance-field routines (with and without a
//           mask_draw_cache) against the canvas, on the same shapes
#ifndef GFX_BENCH_CASES_HPP
#define GFX_BENCH_CASES_HPP
#include <gfx.hpp>
#include <math.h>
#include <stdint.h>

#include "bench_report.hpp"

namespace bench {
using namespace gfx;
using px_t = rgb_pixel<16>;
using bmp_t = bitmap<px_t>;
static constexpr const char* k_lib = "gfx2";
static constexpr const char* k_description = "gfx 2.11.9, 320x240 rgb565";
static constexpr float k_pi = 3.14159265358979f;
static const size16 k_dim(320, 240);
// one block serves every bitmap in the run: the 320x240 rgb565 one is the largest
inline size_t buffer_bytes() { return bmp_t::sizeof_buffer(k_dim); }

static const px_t k_ink = color<px_t>::royal_blue;
static const vector_pixel k_vink = color<vector_pixel>::royal_blue;
static const rgba_pixel<32> k_half_ink(65, 105, 225, 128);

// zigzag polyline, 32 points, and a 10 point star
static spoint16 g_zig[32];
static pointf g_zigf[32];
static spoint16 g_star[10];
static pointf g_starf[10];
static inline void init_geometry() {
    for (int i = 0; i < 32; ++i) {
        g_zigf[i] = pointf(10.f + i * 9.5f, (i & 1) ? 60.f : 180.f);
        g_zig[i] = spoint16((int16_t)g_zigf[i].x, (int16_t)g_zigf[i].y);
    }
    for (int i = 0; i < 10; ++i) {
        const float r = (i & 1) ? 45.f : 110.f;
        const float a = -k_pi / 2 + i * k_pi / 5;
        g_starf[i] = pointf(160.f + r * cosf(a), 120.f + r * sinf(a));
        g_star[i] = spoint16((int16_t)lroundf(g_starf[i].x), (int16_t)lroundf(g_starf[i].y));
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

// ---- aa: 2.x aa_ vs canvas --------------------------------------------------
struct aa_case {
    const char* name;
    // draws with aa_; cache may be null
    void (*aa)(bmp_t& bmp, mask_draw_cache* cache);
    // builds a path on the canvas and renders it
    void (*cv)(canvas& cvs);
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
     [](canvas& v) { cv_stroke(v, 1, line_cap::butt, line_join::miter); v.move_to({10, 10}); v.line_to({300, 200}); v.render(); }},
    {"line w5 290x190",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(10, 10, 300, 200), k_ink, 5, line_cap::butt, c); },
     [](canvas& v) { cv_stroke(v, 5, line_cap::butt, line_join::miter); v.move_to({10, 10}); v.line_to({300, 200}); v.render(); }},
    {"line w3 short 20x6",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(50, 50, 70, 56), k_ink, 3, line_cap::round, c); },
     [](canvas& v) { cv_stroke(v, 3, line_cap::round, line_join::round); v.move_to({50, 50}); v.line_to({70, 56}); v.render(); }},
    {"polyline 32pt w3 round",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_polyline(b, spath16(32, g_zig), k_ink, 3, line_cap::round, line_join::round, 4, c); },
     [](canvas& v) { cv_stroke(v, 3, line_cap::round, line_join::round); v.move_to(g_zigf[0]); for (int i = 1; i < 32; ++i) v.line_to(g_zigf[i]); v.render(); }},
    {"polygon star w2 miter",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_polygon(b, spath16(10, g_star), k_ink, 2, line_join::miter, 4, c); },
     [](canvas& v) { cv_stroke(v, 2, line_cap::butt, line_join::miter); v.move_to(g_starf[0]); for (int i = 1; i < 10; ++i) v.line_to(g_starf[i]); v.close_path(); v.render(); }},
    {"filled rrect 24x24 r6",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_rounded_rectangle(b, srect16(10, 10, 33, 33), k_ink, 6, c); },
     [](canvas& v) { cv_fill(v); v.rounded_rectangle(rectf(10, 10, 33, 33), sizef(6, 6)); v.render(); }},
    {"filled rrect 200x150 r24",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, 24, c); },
     [](canvas& v) { cv_fill(v); v.rounded_rectangle(rectf(60, 45, 259, 194), sizef(24, 24)); v.render(); }},
    {"rrect stroke 200x150 r24 w3",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_rounded_rectangle(b, srect16(60, 45, 259, 194), k_ink, 24, 3, c); },
     // aa_rounded_rectangle strokes inward from its bounds; inset the canvas path by w/2
     [](canvas& v) { cv_stroke(v, 3, line_cap::butt, line_join::miter); v.rounded_rectangle(rectf(61.5f, 46.5f, 257.5f, 192.5f), sizef(22.5f, 22.5f)); v.render(); }},
    {"filled circle r8",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_arc(b, srect16(50, 50, 65, 65), k_ink, 0, 360, c); },
     [](canvas& v) { cv_fill(v); v.circle({58, 58}, 8); v.render(); }},
    {"filled circle r100",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_filled_arc(b, srect16(60, 20, 259, 219), k_ink, 0, 360, c); },
     [](canvas& v) { cv_fill(v); v.circle({160, 120}, 100); v.render(); }},
    {"arc 270deg r60 w4",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_arc(b, srect16(100, 60, 219, 179), k_ink, 0, 270, 4, line_cap::butt, c); },
     // aa_arc strokes inward from the bounding circle: centerline radius 60 - 2
     [](canvas& v) { cv_stroke(v, 4, line_cap::butt, line_join::miter); v.arc({160, 120}, 58, 0, 1.5f * k_pi, false); v.render(); }},
};

// Runs every case. mem holds buffer_bytes(). After each case drawn into the
// rgb565 bitmap, on_image(name, variant, bmp) gets a fresh single draw of it
// (the desktop runner saves it; the device passes a no-op). Returns false if
// setup failed.
template <typename Ctx, typename OnImage>
bool run_all(void* mem, Ctx& ctx, OnImage on_image) {
    init_geometry();
    bmp_t bmp(k_dim, mem);
    const px_t white = color<px_t>::white;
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

    // aa: aa_ vs canvas (2.x only)
    {
        canvas cvs(k_dim);
        if (gfx_result::success != cvs.initialize() || gfx_result::success != draw::canvas(bmp, cvs)) {
            BENCH_PRINTF("canvas init failed; skipping the aa group\n");
        } else {
            static mask_draw_cache cache;
            for (const aa_case& ac : k_aa_cases) {
                bmp.fill(bmp.bounds(), white);
                ctx.run("aa", ac.name, "aa", [&] { ac.aa(bmp, nullptr); });
                bmp.fill(bmp.bounds(), white);
                ctx.run("aa", ac.name, "aa+cache", [&] { ac.aa(bmp, &cache); });
                bmp.fill(bmp.bounds(), white);
                ctx.run("aa", ac.name, "canvas", [&] { ac.cv(cvs); });
                image(ac.name, "aa", [&] { ac.aa(bmp, nullptr); });
                image(ac.name, "canvas", [&] { ac.cv(cvs); });
            }
        }
    }

    // fmt: other pixel formats, over the same memory (last: they reuse it)
    {
        bitmap<gsc_pixel<1>> b1(k_dim, mem);
        const gsc_pixel<1> on(1);
        b1.fill(b1.bounds(), gsc_pixel<1>(0));
        ctx.run("fmt", "1bpp filled rectangle 200x150", "", [&] { draw::filled_rectangle(b1, srect16(60, 45, 259, 194), on); });
        ctx.run("fmt", "1bpp filled ellipse 200x150", "", [&] { draw::filled_ellipse(b1, srect16(60, 45, 259, 194), on); });
        ctx.run("fmt", "1bpp line diagonal 290x190", "", [&] { draw::line(b1, srect16(10, 10, 300, 200), on); });
        bitmap<rgb_pixel<24>> b24(size16(240, 160), mem);
        const rgb_pixel<24> ink24 = color<rgb_pixel<24>>::royal_blue;
        b24.fill(b24.bounds(), color<rgb_pixel<24>>::white);
        ctx.run("fmt", "rgb888 filled rectangle 200x150", "", [&] { draw::filled_rectangle(b24, srect16(20, 5, 219, 154), ink24); });
        ctx.run("fmt", "rgb888 filled ellipse 200x150", "", [&] { draw::filled_ellipse(b24, srect16(20, 5, 219, 154), ink24); });
    }
    return true;
}
}  // namespace bench
#endif
