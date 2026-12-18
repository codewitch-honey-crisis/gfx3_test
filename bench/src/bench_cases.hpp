// Shared by the desktop bench (src/main.cpp) and the ESP32 bench (esp32/).
// gfx 2.x: aa_ distance-field routines vs the canvas (plutovg FreeType-derived
// cell rasterizer + stroker), same shapes, same 320x240 rgb565 destination.
#ifndef GFX_BENCH_CASES_HPP
#define GFX_BENCH_CASES_HPP
#include <gfx.hpp>

#include <math.h>
#include <stdint.h>
#include <stdio.h>

// the device build routes output to its serial port
#ifndef BENCH_PRINTF
#define BENCH_PRINTF printf
#endif

namespace bench {
using namespace gfx;
using px_t = rgb_pixel<16>;
using bmp_t = bitmap<px_t>;
static constexpr float k_pi = 3.14159265358979f;
static const size16 k_dim(320, 240);

struct bench_case {
    const char* name;
    // draws with aa_; cache may be null
    void (*aa)(bmp_t& bmp, mask_draw_cache* cache);
    // builds a path on the canvas and renders it
    void (*cv)(canvas& cvs);
};

static const px_t k_ink = color<px_t>::royal_blue;
static const vector_pixel k_vink = color<vector_pixel>::royal_blue;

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

static const bench_case k_cases[] = {
    {"line w1 (290x190)",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(10, 10, 300, 200), k_ink, 1, line_cap::butt, c); },
     [](canvas& v) { cv_stroke(v, 1, line_cap::butt, line_join::miter); v.move_to({10, 10}); v.line_to({300, 200}); v.render(); }},
    {"line w5 (290x190)",
     [](bmp_t& b, mask_draw_cache* c) { draw::aa_line(b, srect16(10, 10, 300, 200), k_ink, 5, line_cap::butt, c); },
     [](canvas& v) { cv_stroke(v, 5, line_cap::butt, line_join::miter); v.move_to({10, 10}); v.line_to({300, 200}); v.render(); }},
    {"line w3 short (20x6)",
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
static constexpr size_t k_case_count = sizeof(k_cases) / sizeof(k_cases[0]);

// Times fn adaptively: one warm-up call, then calls in doubling batches until
// at least budget_ns has passed (and at least 3 calls). NowNs returns a
// monotonic time in nanoseconds. Returns ns per call; *out_calls gets the count.
template <typename NowNs, typename Fn>
static double time_ns_per_call(NowNs now_ns, int64_t budget_ns, Fn fn, long* out_calls = nullptr) {
    fn();
    long calls = 0, batch = 1;
    const int64_t t0 = now_ns();
    int64_t t1 = t0;
    while (calls < 3 || (t1 - t0) < budget_ns) {
        for (long i = 0; i < batch; ++i) fn();
        calls += batch;
        if (batch < 4096) batch *= 2;
        t1 = now_ns();
    }
    if (out_calls) *out_calls = calls;
    return (double)(t1 - t0) / (double)calls;
}

// Runs every case and prints the table. Between cases, idle() is called so a
// device can yield to its scheduler. on_case runs after each case; the desktop
// build uses it to dump images, the device build passes a no-op.
template <typename NowNs, typename Idle, typename OnCase>
static void run_all(bmp_t& bmp, canvas& cvs, NowNs now_ns, int64_t budget_ns, Idle idle, OnCase on_case) {
    static mask_draw_cache cache;
    BENCH_PRINTF("gfx 2.x, %dx%d rgb565, ns per call (lower is better)\n\n", k_dim.width, k_dim.height);
    BENCH_PRINTF("%-30s %12s %12s %12s %11s\n", "case", "aa", "aa+cache", "canvas", "canvas/aa+c");
    for (size_t i = 0; i < k_case_count; ++i) {
        const bench_case& bc = k_cases[i];
        bmp.fill(bmp.bounds(), color<px_t>::white);
        const double t_aa = time_ns_per_call(now_ns, budget_ns, [&] { bc.aa(bmp, nullptr); });
        idle();
        bmp.fill(bmp.bounds(), color<px_t>::white);
        const double t_aac = time_ns_per_call(now_ns, budget_ns, [&] { bc.aa(bmp, &cache); });
        idle();
        bmp.fill(bmp.bounds(), color<px_t>::white);
        const double t_cv = time_ns_per_call(now_ns, budget_ns, [&] { bc.cv(cvs); });
        idle();
        BENCH_PRINTF("%-30s %12.0f %12.0f %12.0f %10.2fx\n", bc.name, t_aa, t_aac, t_cv, t_cv / t_aac);
        on_case(bc);
        idle();
    }
}
}  // namespace bench
#endif
