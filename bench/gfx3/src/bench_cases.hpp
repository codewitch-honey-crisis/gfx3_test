// gfx3 bench cases, shared by the desktop runner (gfx3/src/main.cpp) and the
// ESP32 runner (esp32/src/main.cpp, gfx3-* envs). gfx3 comes from this
// repository's gfx/ folder.
//
// Groups (the collate key is group + case + variant):
//   draw  : fast_*, head to head with 2.x's aliased draws: the same kind of
//           shape at the same size, same names, same 320x240 rgb565
//           destination (../../src/bench_cases.hpp). Like for like, not pixel
//           for pixel.
//   fmt   : the same draws into 1-bit and 24-bit bitmaps
//   pixel : pixel conversion and bitmap fill
//   gfx3  : gfx3 only: arcs, polyline, an indexed target, a surface, gfx::math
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
static constexpr const char* k_lib = "gfx3";
static constexpr const char* k_description = "gfx 3.0 (in development), 320x240 rgb565";
static constexpr float k_pi = 3.14159265358979f;
static const size16 k_dim(320, 240);
// one block serves every bitmap in the run: the 320x240 rgb565 one is the largest
inline size_t buffer_bytes() { return bmp_t::sizeof_buffer(k_dim); }

static const px_t k_ink = color<px_t>::royal_blue;
static const rgba_pixel<32> k_half_ink(65, 105, 225, 128);

// zigzag polyline, 32 points, and a 10 point star: the same points as 2.x's
static spoint16 g_zig[32];
static spoint16 g_star[10];
static inline void init_geometry() {
    for (int i = 0; i < 32; ++i) {
        g_zig[i] = spoint16((int16_t)(10.f + i * 9.5f), (int16_t)((i & 1) ? 60.f : 180.f));
    }
    for (int i = 0; i < 10; ++i) {
        const float r = (i & 1) ? 45.f : 110.f;
        const float a = -k_pi / 2 + i * k_pi / 5;
        g_star[i] = spoint16((int16_t)lroundf(160.f + r * cosf(a)), (int16_t)lroundf(120.f + r * sinf(a)));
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
    {"filled ellipse 200x150 clipped", [](bmp_t& b) { const srect16 c(110, 80, 209, 159); draw::fast_filled_ellipse(b, srect16(60, 45, 259, 194), k_ink, &c); }},
    {"filled ellipse 200x150 alpha", [](bmp_t& b) { draw::fast_filled_ellipse(b, srect16(60, 45, 259, 194), k_half_ink); }},
    {"rounded rectangle 200x150 r24x18", [](bmp_t& b) { draw::fast_rounded_rectangle(b, srect16(60, 45, 259, 194), ssize16(24, 18), k_ink); }},
    {"filled rounded rect 200x150 r24x18", [](bmp_t& b) { draw::fast_filled_rounded_rectangle(b, srect16(60, 45, 259, 194), ssize16(24, 18), k_ink); }},
    // 2.x arcs are quarter ellipses: here, 90 degrees of the 200x150 ellipse
    {"arc quarter 100x75", [](bmp_t& b) { draw::fast_arc(b, srect16(60, 45, 259, 194), int16_t(180), int16_t(270), k_ink); }},
    {"filled arc quarter 100x75", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(60, 45, 259, 194), int16_t(180), int16_t(270), k_ink); }},
    {"polygon star 10pt", [](bmp_t& b) { draw::fast_polygon(b, const_spath16(10, g_star), k_ink); }},
    {"filled polygon star 10pt evenodd", [](bmp_t& b) { draw::fast_filled_polygon(b, const_spath16(10, g_star), k_ink, fill_rule::even_odd); }},
};

// ---- gfx3 only ----------------------------------------------------------------
static const draw_case k_gfx3_cases[] = {
    {"arc 270deg 200x150", [](bmp_t& b) { draw::fast_arc(b, srect16(60, 45, 259, 194), int16_t(0), int16_t(270), k_ink); }},
    {"filled arc 270deg 200x150", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(60, 45, 259, 194), int16_t(0), int16_t(270), k_ink); }},
    {"filled arc 30deg 200x150", [](bmp_t& b) { draw::fast_filled_arc(b, srect16(60, 45, 259, 194), int16_t(-15), int16_t(15), k_ink); }},
    {"polyline zigzag 32pt", [](bmp_t& b) { draw::fast_polyline(b, const_spath16(32, g_zig), k_ink); }},
    {"polygon star 10pt alpha", [](bmp_t& b) { draw::fast_polygon(b, const_spath16(10, g_star), k_half_ink); }},
    {"filled polygon star 10pt nonzero", [](bmp_t& b) { draw::fast_filled_polygon(b, const_spath16(10, g_star), k_ink, fill_rule::non_zero); }},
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

    // gfx3 only: draws
    for (const draw_case& dc : k_gfx3_cases) {
        bmp.fill(bmp.bounds(), white);
        ctx.run("gfx3", dc.name, "", [&] { dc.fn(bmp); });
        image(dc.name, "", [&] { dc.fn(bmp); });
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

    // fmt: other pixel formats, over the same memory (last: they reuse it)
    {
        bitmap<gsc_pixel<1>> b1(k_dim, mem);
        const gsc_pixel<1> on(1);
        b1.fill(b1.bounds(), gsc_pixel<1>(0));
        ctx.run("fmt", "1bpp filled rectangle 200x150", "", [&] { draw::fast_filled_rectangle(b1, srect16(60, 45, 259, 194), on); });
        ctx.run("fmt", "1bpp filled ellipse 200x150", "", [&] { draw::fast_filled_ellipse(b1, srect16(60, 45, 259, 194), on); });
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
    return true;
}
}  // namespace bench
#endif
