// Runs the cases: each in turn by LVGL, by gfx3 with no caches, and by gfx3 with them,
// into the same memory. No gfx or LVGL dependency.
//
// Groups (the first column):
//   strip  : small shapes, whole, in a 320x48 strip (30 KB)
//   strips : big shapes over a 320x240 screen in 5 such strips: a full redraw
//   corner : the same shapes through one 48x48 window (4.6 KB) at the card's corner, most
//            of the shape outside it: what a small update costs
//   middle : the same, with the window well inside the card
//            (shapes that miss the window are left out of these two)
//   scroll : a frame of a moving list, over a 320x240 screen in 5 strips. The time of the
//            drawing alone: what sends it to the display isn't in it
//   scroll-screen : the same into a whole 320x240 bitmap
//   screen : the same shapes into a whole 320x240 bitmap, where there's memory for one
#ifndef BENCH_LVGL_RUNNER_HPP
#define BENCH_LVGL_RUNNER_HPP
#include <string.h>

#include "bench_report.hpp"
#include "cases.hpp"

namespace cmp {
static constexpr size_t k_strip_bytes = 320 * 48 * 2, k_screen_bytes = 320 * 240 * 2;

struct side {
    const char* lib;
    void (*window)(const cmp::window& w);
    void (*draw)(const draw_case& c);
    size_t (*live)();
    size_t (*peak)();
    void (*reset_peak)();
};
static const side k_sides[] = {
    {"lvgl", lvgl_window, [](const draw_case& c) { c.lvgl(); }, lvgl_live, lvgl_peak, lvgl_reset_peak},
    {"gfx3", gfx3_window, [](const draw_case& c) { c.gfx3(mode::plain); }, gfx3_live, gfx3_peak, gfx3_reset_peak},
    {"gfx3+cache", gfx3_window, [](const draw_case& c) { c.gfx3(mode::cached); }, gfx3_live, gfx3_peak, gfx3_reset_peak},
};
inline void clear(void* mem, size_t bytes) { memset(mem, 0xFF, bytes); }

// on_image(group, name, lib, window) gets each picture, drawn once
template <typename NowNs, typename Idle, typename OnImage>
void run_all(void* strip, void* screen, const char* target, NowNs now_ns, int64_t budget_ns, Idle idle, OnImage on_image, const char* filter = nullptr) {
    using namespace bench;
    lvgl_begin();
    gfx3_begin();
    static reporter reps[] = {reporter(k_sides[0].lib, target), reporter(k_sides[1].lib, target), reporter(k_sides[2].lib, target)};
    reps[0].begin("LVGL 9.6 and gfx3, rgb565");
    const ram_kept caches([] { gfx3_release(); });

    const auto group = [&](const char* name, const auto& cases, const window* windows, int count, size_t bytes, int scroll = 0) {
        for (const draw_case& c : cases) {
            if (count == 1) {
                // is any of it in the window?
                clear(windows[0].pixels, bytes);
                lvgl_window(windows[0]);
                c.lvgl();
                size_t i = 0;
                while (i < bytes && windows[0].pixels[i] == 0xFF) ++i;
                if (i == bytes) continue;
            }
            for (int i = 0; i < 3; ++i) {
                const side& s = k_sides[i];
                auto ctx = make_context(reps[i], now_ns, budget_ns, idle, filter);
                if (ctx.skips(name, c.name)) continue;
                ram_source() = ram_counter{s.live, s.peak, s.reset_peak};
                clear(windows[0].pixels, bytes);
                // (a single window is set up once, as for all the draws of a screen)
                if (count == 1) s.window(windows[0]);
                int at = 0;
                ctx.run(name, c.name, "", [&] {
                    if (scroll != 0) g_scroll = at = (at + 5) % scroll;
                    if (count == 1) {
                        s.draw(c);
                    } else {
                        for (int w = 0; w < count; ++w) {
                            s.window(windows[w]);
                            s.draw(c);
                        }
                    }
                });
                g_scroll = scroll != 0 ? 77 : 0;
                for (int w = 0; w < count; ++w) {
                    clear(windows[w].pixels, bytes);
                    s.window(windows[w]);
                    s.draw(c);
                    on_image(name, c.name, s.lib, windows[w]);
                }
            }
        }
    };
    uint8_t* const at = static_cast<uint8_t*>(strip);
    const window whole = {at, 0, 96, 320, 48};
    group("strip", k_small, &whole, 1, k_strip_bytes);
    window rows[5];
    for (int i = 0; i < 5; ++i) rows[i] = window{at, 0, int16_t(i * 48), 320, 48};
    group("strips", k_big, rows, 5, k_strip_bytes);
    const window corner = {at, 48, 32, 48, 48}, middle = {at, 96, 64, 48, 48};
    group("corner", k_big, &corner, 1, 48 * 48 * 2);
    group("middle", k_big, &middle, 1, 48 * 48 * 2);
    // (as far as the shorter list goes)
    const int far = k_rows * k_list_row - 240;
    group("scroll", k_scroll, rows, 5, k_strip_bytes, far);
    if (screen != nullptr) {
        const window full = {static_cast<uint8_t*>(screen), 0, 0, 320, 240};
        group("screen", k_big, &full, 1, k_screen_bytes);
        group("scroll-screen", k_scroll, &full, 1, k_screen_bytes, far);
    }
}
}  // namespace cmp
#endif
