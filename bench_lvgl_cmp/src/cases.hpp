// What's drawn, for both libraries: the list of cases, and the places, colors and points
// they share. draw_lvgl.cpp and draw_gfx3.cpp each draw every case on the list (it
// won't link otherwise). No gfx or LVGL dependency, so either can include it.
//
// Everything is in the coordinates of a 320x240 screen, and drawn through a window: the
// part of the screen the buffer holds, as on a display that's drawn a piece at a time.
// Both libraries get the whole shape and clip it to the window themselves.
#ifndef BENCH_LVGL_CASES_HPP
#define BENCH_LVGL_CASES_HPP
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

namespace cmp {
struct window {
    uint8_t* pixels;  // rgb565, native byte order, w * 2 bytes a row
    int16_t x, y, w, h;
};
// How gfx3 gets its scratch memory. LVGL always has its heap.
enum struct mode : uint8_t {
    plain,  // no caches: a draw takes up to 4 KB from the heap and gives it back
    cached  // a draw_cache (8 KB at most), and for text a glyph and a layout cache, kept
};

// small: in a 320x48 strip at y = 96, well inside it
// X(function, name)
#define CMP_SMALL_CASES(X)                            \
    X(rect, "rect 100x40")                            \
    X(rect_tiny, "rect 4x4 (per-call cost)")          \
    X(rect_alpha, "rect 100x40 50%")                  \
    X(rrect, "rrect 100x40 r8")                       \
    X(rrect_alpha, "rrect 100x40 r8 50%")             \
    X(pill, "pill 50x24")                             \
    X(circle8, "circle r8")                           \
    X(circle20, "circle r20")                         \
    X(border, "border 100x40 r8 w2")                  \
    X(ring, "ring r20 w3")                            \
    X(line_level, "line level 200 w1")                \
    X(line_w1, "line 100x30 w1")                      \
    X(line_w3, "line 100x30 w3")                      \
    X(line_w3_round, "line 100x30 w3 round")          \
    X(line_short, "line 20x6 w3 round")               \
    X(line_dashed, "line level 200 w2 dashed 8 4")    \
    X(polyline, "polyline 21pt w2 round")             \
    X(triangle, "triangle 40x36")                     \
    X(arc, "arc 270deg r20 w4")                       \
    X(arc_round, "arc 270deg r20 w4 round")           \
    X(grad_v, "rrect 100x40 r8 vertical gradient")    \
    X(grad_h, "rrect 100x40 r8 horizontal gradient")  \
    X(shadow, "shadow of 100x24 r8 width 12")          \
    X(image, "image rgb565 64x40")                    \
    X(image_alpha, "image argb8888 64x40")            \
    X(image_turned, "image rgb565 32x32 turned 30deg")\
    X(label, "label 14 chars 8bpp")                   \
    X(label4, "label 14 chars (LVGL 4bpp)")           \
    X(label_vector, "label 14 chars (gfx3 vector font)") \
    X(button, "button: shadow gradient border label")
// big: most of the screen, so it's drawn a strip or a tile at a time
#define CMP_BIG_CASES(X)                              \
    X(big_rect, "rect 200x150")                       \
    X(big_rrect, "rrect 200x150 r16")                 \
    X(big_rrect_alpha, "rrect 200x150 r16 50%")       \
    X(big_border, "border 200x150 r16 w2")            \
    X(big_grad, "rrect 200x150 r16 vertical gradient")\
    X(big_shadow, "shadow of 200x150 r16 width 24")    \
    X(big_circle, "circle r70")                       \
    X(big_gauge, "arc 270deg r70 w12 round")          \
    X(big_line, "line 200x150 w3")                    \
    X(big_graph, "polyline 101pt w3 round")           \
    X(big_image, "image rgb565 64x40 at 3x")          \
    X(big_text, "label 6 lines 8bpp")                 \
    X(big_text_vector, "label 6 lines (gfx3 vector font)") \
    X(big_card, "card: shadow fill border text bar")

// scroll: a frame of a list that's moving, 5 pixels a frame. All of the screen's redrawn, as
// LVGL does when it scrolls. A row that isn't in the window is skipped, by both
#define CMP_SCROLL_CASES(X)                                        \
    X(scroll_list, "settings list")                                \
    X(scroll_list_vector, "settings list (gfx3 vector font)")      \
    X(scroll_cards, "cards")                                       \
    X(scroll_cards_vector, "cards (gfx3 vector font)")

struct draw_case {
    const char* name;
    void (*lvgl)();
    void (*gfx3)(mode m);
};
#define CMP_DECLARE(fn, name) \
    void lvgl_##fn();         \
    void gfx3_##fn(mode m);
CMP_SMALL_CASES(CMP_DECLARE)
CMP_BIG_CASES(CMP_DECLARE)
CMP_SCROLL_CASES(CMP_DECLARE)
#undef CMP_DECLARE
#define CMP_ROW(fn, name) {name, lvgl_##fn, gfx3_##fn},
static const draw_case k_small[] = {CMP_SMALL_CASES(CMP_ROW)};
static const draw_case k_big[] = {CMP_BIG_CASES(CMP_ROW)};
static const draw_case k_scroll[] = {CMP_SCROLL_CASES(CMP_ROW)};
#undef CMP_ROW

// ---- what both libraries need setting up ----
void lvgl_begin();
void lvgl_window(const window& w);
size_t lvgl_live();
size_t lvgl_peak();
void lvgl_reset_peak();

void gfx3_begin();
void gfx3_window(const window& w);
size_t gfx3_live();
size_t gfx3_peak();
void gfx3_reset_peak();
// gives back what the caches hold, so a case's are counted from nothing
void gfx3_release();
// the runner's: internal RAM, where a small board's scratch memory is
void* scratch_alloc(size_t bytes);
void scratch_free(void* p);

// ---- places: corners are inclusive, as in both libraries ----
struct box {
    int16_t x1, y1, x2, y2;
};
static constexpr box k_rect = {110, 100, 209, 139};    // 100x40
static constexpr box k_tiny = {100, 110, 103, 113};    // 4x4
static constexpr box k_pill = {130, 108, 179, 131};    // 50x24
static constexpr box k_circle8 = {150, 110, 165, 125};
static constexpr box k_circle20 = {140, 100, 179, 139};
static constexpr box k_button = {110, 104, 209, 127};  // 100x24
static constexpr box k_line = {110, 104, 210, 134};
static constexpr box k_short = {150, 110, 170, 116};
static constexpr box k_level = {60, 120, 260, 120};
static constexpr box k_card = {60, 45, 259, 194};      // 200x150
static constexpr int k_cx = 160, k_cy = 120;           // the center, a pixel corner
static constexpr int k_text_x = 70, k_text_y = 82;     // the card's text
static constexpr const char* k_label = "Settings 12:45";
static constexpr const char* k_lines =
    "The quick brown fox is\n"
    "over the lazy dog. Pack\n"
    "my box with five dozen\n"
    "liquor jugs! 0123456789\n"
    "Heater: 72.5 F  Fan: 40%\n"
    "Pump: on (since 12:45)";

// ---- the scrolling lists ----
static constexpr int k_rows = 40, k_list_row = 32, k_card_row = 64;
static constexpr uint32_t k_page = 0xE8EBF0, k_rule = 0xC8CCD4;
inline int g_scroll = 0;  // how far down the list the top of the screen is
struct list_row {
    char title[20], detail[28];
    bool on;
};
inline const list_row& row_at(int i) {
    static list_row rows[k_rows];
    if (rows[0].title[0] == 0) {
        static const char* const names[] = {"Living room", "Kitchen", "Heat pump", "Water tank", "Greenhouse", "Workshop", "Garage door", "Solar array"};
        for (int k = 0; k < k_rows; ++k) {
            (void)snprintf(rows[k].title, sizeof(rows[k].title), "%s %d", names[k % 8], k / 8 + 1);
            (void)snprintf(rows[k].detail, sizeof(rows[k].detail), "%d.%d C, %d%%, %d W", 15 + k * 7 % 20, k * 3 % 10, 30 + k * 11 % 60, k * 137 % 2000);
            rows[k].on = k % 3 != 0;
        }
    }
    return rows[i];
}
// calls fn(i, y) for each row that's in the window, its top at y
template <typename Fn>
void each_row(int height, const window& w, Fn fn) {
    for (int i = 0; i < k_rows; ++i) {
        const int y = i * height - g_scroll;
        if (y <= w.y + w.h - 1 && y + height > w.y) fn(i, y);
    }
}

// ---- colors, 0xRRGGBB ----
static constexpr uint32_t k_ink = 0x4169E1, k_dark = 0x1E3264, k_light = 0xA0C0FF, k_white = 0xFFFFFF, k_black = 0x000000, k_gray = 0xD0D4DC;
static constexpr uint8_t k_half = 128, k_shade = 96;  // alphas

struct pt {
    int16_t x, y;
};
static constexpr int k_poly_count = 21, k_graph_count = 101;
// a chart's line in the strip: 21 points, 10 apart
inline pt poly_point(int i) {
    static const uint8_t y[k_poly_count] = {30, 22, 26, 12, 16, 8, 20, 14, 28, 34, 24, 27, 15, 10, 18, 6, 12, 25, 20, 31, 28};
    return pt{int16_t(60 + i * 10), int16_t(100 + y[i])};
}
// a graph across the screen: a random walk, 3 apart
inline const pt* graph_points() {
    static pt p[k_graph_count];
    if (p[0].x == 0) {
        uint32_t seed = 12345;
        int v = 60;
        for (int i = 0; i < k_graph_count; ++i) {
            seed = seed * 1103515245u + 12345u;
            v += int((seed >> 16) % 25) - 12;
            if (v < 0) v = 0;
            if (v > 140) v = 140;
            p[i] = pt{int16_t(10 + 3 * i), int16_t(50 + v)};
        }
    }
    return p;
}
// the sprites: 64x40 with a ramp of alpha at the edges, and the 32x32 at its middle
inline void sprite_pixel(int x, int y, uint8_t* r, uint8_t* g, uint8_t* b, uint8_t* a) {
    const int ex = x < 63 - x ? x : 63 - x, ey = y < 39 - y ? y : 39 - y, e = ex < ey ? ex : ey;
    *r = uint8_t(x * 4);
    *g = uint8_t(y * 6);
    *b = uint8_t((x + y) * 2);
    *a = uint8_t(e < 2 ? 0 : e > 12 ? 255 : e * 20);
}
inline uint16_t sprite_565(int x, int y) {
    uint8_t r, g, b, a;
    sprite_pixel(x, y, &r, &g, &b, &a);
    return uint16_t((r >> 3) << 11 | (g >> 2) << 5 | b >> 3);
}
// one copy, that both draw from (draw_lvgl.cpp's)
extern uint16_t g_sprite[64 * 40], g_square[32 * 32];
extern uint32_t g_alpha[64 * 40];
}  // namespace cmp
#endif
