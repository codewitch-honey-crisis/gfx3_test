// The cases drawn by gfx3. Shapes that are whole pixels (rectangles, level lines, images,
// text) use the fast_ draws, and everything else the anti-aliased ones: LVGL makes the
// same choice inside its draws.
#include <stdlib.h>
#include <string.h>

// (before gfx.hpp: where a draw that's given no cache takes its scratch memory from)
namespace gfx {
struct allocator;
}
namespace cmp {
gfx::allocator& gfx3_heap();
}
#define GFX_DRAW_ALLOCATOR ::cmp::gfx3_heap()
#include <gfx.hpp>

#include "../../test_fonts/test_fonts.hpp"
#include "cases.hpp"

namespace cmp {
using namespace gfx;
namespace {
using px_t = rgb_pixel<16>;
using bmp_t = bitmap<px_t>;
using target = surface<bmp_t>;

stats_allocator& heap() {
    static allocator base = {[](void*, size_t size, size_t) -> void* { return scratch_alloc(size); }, nullptr,
                             [](void*, void* p, size_t) { scratch_free(p); }, nullptr, allocator_caps::heap()};
    static stats_allocator h(base);
    return h;
}
draw_cache& cache() {
    static draw_cache c(heap(), 0, 8192);
    return c;
}
font_glyph_cache& glyphs() {
    static font_glyph_cache c(heap());
    return c;
}
text_layout_cache& measures() {
    static text_layout_cache c(64, heap());
    return c;
}
// the window's bitmap, and the screen that hangs off its edges
struct view {
    bmp_t bmp;
    target screen;
    explicit view(const window& w) : bmp(size16(uint16_t(w.w), uint16_t(w.h)), w.pixels), screen(bmp, srect16(int16_t(-w.x), int16_t(-w.y), int16_t(319 - w.x), int16_t(239 - w.y))) {}
};
alignas(view) uint8_t g_view_mem[sizeof(view)];
view* g_view;
target& screen() { return g_view->screen; }

const raster_font* g_font;
const vector_font* g_outlines;  // the same size of text, from outlines
window g_window;

constexpr rgb_pixel<24> rgb24(uint32_t c) { return rgb_pixel<24>(uint8_t(c >> 16), uint8_t(c >> 8), uint8_t(c)); }
px_t rgb(uint32_t c) {
    px_t r;
    (void)convert(rgb24(c), &r);
    return r;
}
rgba_pixel<32> rgba(uint32_t c, uint8_t a) { return rgba_pixel<32>(uint8_t(c >> 16), uint8_t(c >> 8), uint8_t(c), a); }
srect16 rect(const box& b) { return srect16(b.x1, b.y1, b.x2, b.y2); }

template <typename Paint>
void rounded(mode m, const box& b, int radius, Paint paint) {
    if (m == mode::cached) (void)draw::filled_rounded_rectangle(screen(), rect(b), paint, int16_t(radius), cache());
    else (void)draw::filled_rounded_rectangle(screen(), rect(b), paint, int16_t(radius));
}
void ellipse(mode m, const box& b) {
    if (m == mode::cached) (void)draw::filled_ellipse(screen(), rect(b), rgb(k_ink), cache());
    else (void)draw::filled_ellipse(screen(), rect(b), rgb(k_ink));
}
// LVGL's borders are inside the box; a stroke's middle is on the path it follows
fixed24_8 half(int width) { return fixed24_8::from_raw(width * 128 - 128); }
coord_rect inset(const box& b, int width) {
    const fixed24_8 i = half(width);
    return coord_rect(fixed24_8(b.x1) + i, fixed24_8(b.y1) + i, fixed24_8(b.x2) - i, fixed24_8(b.y2) - i);
}
void outline(mode m, const box& b, int radius, int width, uint32_t color) {
    const fixed24_8 r = fixed24_8(radius) - half(width);
    if (m == mode::cached) (void)draw::rounded_rectangle(screen(), inset(b, width), rgb(color), r, width, cache());
    else (void)draw::rounded_rectangle(screen(), inset(b, width), rgb(color), r, width);
}
void line(mode m, const box& b, int width, line_cap cap) {
    if (m == mode::cached) (void)draw::line(screen(), rect(b), rgb(k_ink), width, cap, cache());
    else (void)draw::line(screen(), rect(b), rgb(k_ink), width, cap);
}
void lines(mode m, const const_spath16& path, int width) {
    if (m == mode::cached) (void)draw::polyline(screen(), path, rgb(k_ink), width, line_cap::round, line_join::round, 4, cache());
    else (void)draw::polyline(screen(), path, rgb(k_ink), width, line_cap::round, line_join::round, 4);
}
void ring_arc(mode m, int radius, int width, line_cap cap) {
    const box b = {int16_t(k_cx - radius), int16_t(k_cy - radius), int16_t(k_cx + radius - 1), int16_t(k_cy + radius - 1)};
    if (m == mode::cached) (void)draw::arc(screen(), inset(b, width), rgb(k_ink), 0, 270, width, cap, cache());
    else (void)draw::arc(screen(), inset(b, width), rgb(k_ink), 0, 270, width, cap);
}
void box_shadow(mode m, const box& b, int radius, const shadow_style& style) {
    if (m == mode::cached) (void)draw::shadow(screen(), rect(b), rgba(k_black, k_shade), int16_t(radius), style, cache());
    else (void)draw::shadow(screen(), rect(b), rgba(k_black, k_shade), int16_t(radius), style);
}
void vertical(mode m, const box& b, int radius) {
    const gradient_stop<rgb_pixel<24>> stops[] = {{0, rgb24(k_light)}, {1, rgb24(k_dark)}};
    rounded(m, b, radius, linear_gradient(spoint16(0, b.y1), spoint16(0, int16_t(b.y2 + 1)), stops));
}
void text(mode m, const char* s, int x, int y, int w, int h, uint32_t color, bool vector = false) {
    const text_info info = vector ? text_info(s, *g_outlines, g_outlines->em_size(15)) : text_info(s, *g_font, 16);
    default_text_layout layout(text_justify::top_left, text_wrap::none);
    const srect16 r(int16_t(x), int16_t(y), int16_t(x + w - 1), int16_t(y + h - 1));
    if (m == mode::cached) {
        layout.cache = &measures();
        (void)draw::fast_text(screen(), r, info, layout, rgb(color), glyphs());
    } else {
        (void)draw::fast_text(screen(), r, info, layout, rgb(color));
    }
}
bitmap<px_t> sprite() { return bitmap<px_t>(size16(64, 40), reinterpret_cast<uint8_t*>(g_sprite)); }
// what looks the most like an LVGL shadow_width of w (see README.md)
shadow_style like_lvgl(int w, int down) { return shadow_style::like_lvgl(w, coord_point(0, down)); }
}  // namespace

allocator& gfx3_heap() { return heap(); }
void gfx3_begin() {
    static const_buffer_stream stream(test_fonts::noto_sans_bold_15_vlw, sizeof(test_fonts::noto_sans_bold_15_vlw));
    static vlw_font_decoder decoder(stream);
    (void)decoder.initialize();
    static const raster_font font(decoder);
    g_font = &font;
    static const_buffer_stream file(test_fonts::poppins_ttf, sizeof(test_fonts::poppins_ttf));
    static ttf_font_decoder outlines(file, 0, heap());
    (void)outlines.initialize();
    static const vector_font shapes(outlines);
    g_outlines = &shapes;
}
void gfx3_window(const window& w) {
    g_window = w;
    g_view = new (static_cast<void*>(g_view_mem)) view(w);
}
size_t gfx3_live() { return heap().live(); }
size_t gfx3_peak() { return heap().peak(); }
void gfx3_reset_peak() { heap().reset_stats(); }
void gfx3_release() {
    cache().release();
    glyphs().clear(true);
    measures().clear(true);
}

void gfx3_rect(mode) { (void)draw::fast_filled_rectangle(screen(), rect(k_rect), rgb(k_ink)); }
void gfx3_rect_tiny(mode) { (void)draw::fast_filled_rectangle(screen(), rect(k_tiny), rgb(k_ink)); }
void gfx3_rect_alpha(mode) { (void)draw::fast_filled_rectangle(screen(), rect(k_rect), rgba(k_ink, k_half)); }
void gfx3_rrect(mode m) { rounded(m, k_rect, 8, rgb(k_ink)); }
void gfx3_rrect_alpha(mode m) { rounded(m, k_rect, 8, rgba(k_ink, k_half)); }
void gfx3_pill(mode m) { rounded(m, k_pill, 12, rgb(k_ink)); }
void gfx3_circle8(mode m) { ellipse(m, k_circle8); }
void gfx3_circle20(mode m) { ellipse(m, k_circle20); }
void gfx3_border(mode m) { outline(m, k_rect, 8, 2, k_ink); }
void gfx3_ring(mode m) {
    if (m == mode::cached) (void)draw::ellipse(screen(), inset(k_circle20, 3), rgb(k_ink), 3, cache());
    else (void)draw::ellipse(screen(), inset(k_circle20, 3), rgb(k_ink), 3);
}
void gfx3_line_level(mode) { (void)draw::fast_line(screen(), srect16(k_level.x1, k_level.y1, int16_t(k_level.x2 - 1), k_level.y2), rgb(k_ink)); }
void gfx3_line_w1(mode m) { line(m, k_line, 1, line_cap::butt); }
void gfx3_line_w3(mode m) { line(m, k_line, 3, line_cap::butt); }
void gfx3_line_w3_round(mode m) { line(m, k_line, 3, line_cap::round); }
void gfx3_line_short(mode m) { line(m, k_short, 3, line_cap::round); }
void gfx3_line_dashed(mode m) {
    static const int16_t dash[] = {8, 4};
    // (two whole rows: LVGL's y and the one above it)
    const coord y = fixed24_8::from_raw(k_level.y1 * 256 - 128), left = fixed24_8::from_raw(k_level.x1 * 256 - 128), right = fixed24_8::from_raw(k_level.x2 * 256 - 128);
    const stroke_style style = stroke_style(2).dashed(dash);
    if (m == mode::cached) (void)draw::line(screen(), coord_rect(left, y, right, y), rgb(k_ink), style, cache());
    else (void)draw::line(screen(), coord_rect(left, y, right, y), rgb(k_ink), style);
}
void gfx3_polyline(mode m) {
    static spoint16 p[k_poly_count];
    if (p[0].x == 0)
        for (int i = 0; i < k_poly_count; ++i) p[i] = spoint16(poly_point(i).x, poly_point(i).y);
    lines(m, const_spath16(k_poly_count, p), 2);
}
void gfx3_triangle(mode m) {
    static const spoint16 p[] = {spoint16(160, 102), spoint16(180, 138), spoint16(140, 138)};
    if (m == mode::cached) (void)draw::filled_polygon(screen(), const_spath16(3, p), rgb(k_ink), fill_rule::non_zero, cache());
    else (void)draw::filled_polygon(screen(), const_spath16(3, p), rgb(k_ink), fill_rule::non_zero);
}
void gfx3_arc(mode m) { ring_arc(m, 20, 4, line_cap::butt); }
void gfx3_arc_round(mode m) { ring_arc(m, 20, 4, line_cap::round); }
void gfx3_grad_v(mode m) { vertical(m, k_rect, 8); }
void gfx3_grad_h(mode m) {
    const gradient_stop<rgb_pixel<24>> stops[] = {{0, rgb24(k_light)}, {1, rgb24(k_dark)}};
    rounded(m, k_rect, 8, linear_gradient(spoint16(k_rect.x1, 0), spoint16(int16_t(k_rect.x2 + 1), 0), stops));
}
void gfx3_shadow(mode m) { box_shadow(m, k_button, 8, like_lvgl(12, 3)); }
void gfx3_image(mode) { (void)draw::copy(screen(), spoint16(128, 100), sprite()); }
void gfx3_image_alpha(mode) {
    (void)draw::copy(screen(), spoint16(128, 100), bitmap<argb_pixel<32>>(size16(64, 40), reinterpret_cast<uint8_t*>(g_alpha)));
}
void gfx3_image_turned(mode m) {
    const bitmap<px_t> s(size16(32, 32), reinterpret_cast<uint8_t*>(g_square));
    const matrix turn = matrix::create_rotate(30, spoint16(160, 120));
    if (m == mode::cached) (void)draw::copy(screen(), spoint16(144, 104), s, copy_mode::blend, turn, resample_mode::bilinear, cache());
    else (void)draw::copy(screen(), spoint16(144, 104), s, copy_mode::blend, turn, resample_mode::bilinear);
}
void gfx3_label(mode m) { text(m, k_label, 110, 112, 200, 16, k_ink); }
void gfx3_label4(mode m) { gfx3_label(m); }  // (against LVGL's usual font: gfx3's is the same)
void gfx3_label_vector(mode m) { text(m, k_label, 110, 112, 200, 24, k_ink, true); }
void gfx3_button(mode m) {
    box_shadow(m, k_button, 8, like_lvgl(12, 3));
    vertical(m, k_button, 8);
    outline(m, k_button, 8, 1, k_dark);
    text(m, "Settings", 130, 108, 80, 16, k_white);
}

void gfx3_big_rect(mode) { (void)draw::fast_filled_rectangle(screen(), rect(k_card), rgb(k_ink)); }
void gfx3_big_rrect(mode m) { rounded(m, k_card, 16, rgb(k_ink)); }
void gfx3_big_rrect_alpha(mode m) { rounded(m, k_card, 16, rgba(k_ink, k_half)); }
void gfx3_big_border(mode m) { outline(m, k_card, 16, 2, k_ink); }
void gfx3_big_grad(mode m) { vertical(m, k_card, 16); }
void gfx3_big_shadow(mode m) { box_shadow(m, k_card, 16, like_lvgl(24, 6)); }
void gfx3_big_circle(mode m) { ellipse(m, box{k_cx - 70, k_cy - 70, k_cx + 69, k_cy + 69}); }
void gfx3_big_gauge(mode m) { ring_arc(m, 70, 12, line_cap::round); }
void gfx3_big_line(mode m) { line(m, k_card, 3, line_cap::butt); }
void gfx3_big_graph(mode m) {
    static spoint16 p[k_graph_count];
    if (p[0].x == 0)
        for (int i = 0; i < k_graph_count; ++i) p[i] = spoint16(graph_points()[i].x, graph_points()[i].y);
    lines(m, const_spath16(k_graph_count, p), 3);
}
void gfx3_big_image(mode m) {
    const matrix fit = matrix::create_fit_to(ssize16(64, 40), srect16(64, 60, 255, 179));
    if (m == mode::cached) (void)draw::copy(screen(), spoint16(0, 0), sprite(), copy_mode::blend, fit, resample_mode::bilinear, cache());
    else (void)draw::copy(screen(), spoint16(0, 0), sprite(), copy_mode::blend, fit, resample_mode::bilinear);
}
void gfx3_big_text(mode m) { text(m, k_lines, k_text_x, k_text_y, 240, 96, k_ink); }
void gfx3_big_text_vector(mode m) { text(m, k_lines, k_text_x, k_text_y, 240, 150, k_ink, true); }
namespace {
// (a line of the vector font is taller: up a little, for its letters to be where the others are)
void row_text(mode m, bool vector, const char* s, int x, int y, int w, uint32_t color) { text(m, s, x, vector ? y - 4 : y, w, vector ? 24 : 16, color, vector); }
void list(mode m, bool vector) {
    (void)draw::fast_filled_rectangle(screen(), srect16(0, 0, 319, 239), rgb(k_white));
    each_row(k_list_row, g_window, [&](int i, int y) {
        const list_row& r = row_at(i);
        row_text(m, vector, r.title, 12, y + 7, 130, k_dark);
        row_text(m, vector, r.detail, 146, y + 7, 170, k_ink);
        (void)draw::fast_filled_rectangle(screen(), srect16(12, int16_t(y + k_list_row - 1), 307, int16_t(y + k_list_row - 1)), rgb(k_rule));
    });
}
void cards(mode m, bool vector) {
    (void)draw::fast_filled_rectangle(screen(), srect16(0, 0, 319, 239), rgb(k_page));
    const bitmap<argb_pixel<32>> icon(size16(64, 40), reinterpret_cast<uint8_t*>(g_alpha));
    each_row(k_card_row, g_window, [&](int i, int y) {
        const list_row& r = row_at(i);
        const box card = {8, int16_t(y + 4), 311, int16_t(y + 59)};
        rounded(m, card, 8, rgb(k_white));
        outline(m, card, 8, 1, k_rule);
        (void)draw::copy(screen(), spoint16(16, int16_t(y + 12)), icon);
        row_text(m, vector, r.title, 88, y + 14, 160, k_dark);
        row_text(m, vector, r.detail, 88, y + 34, 160, k_ink);
        rounded(m, box{260, int16_t(y + 21), 299, int16_t(y + 42)}, 11, rgb(r.on ? k_ink : k_gray));
        const int16_t knob = int16_t(r.on ? 280 : 262);
        const srect16 k(knob, int16_t(y + 23), int16_t(knob + 17), int16_t(y + 40));
        if (m == mode::cached) (void)draw::filled_ellipse(screen(), k, rgb(k_white), cache());
        else (void)draw::filled_ellipse(screen(), k, rgb(k_white));
    });
}
}  // namespace
void gfx3_scroll_list(mode m) { list(m, false); }
void gfx3_scroll_list_vector(mode m) { list(m, true); }
void gfx3_scroll_cards(mode m) { cards(m, false); }
void gfx3_scroll_cards_vector(mode m) { cards(m, true); }
void gfx3_big_card(mode m) {
    box_shadow(m, k_card, 16, like_lvgl(24, 6));
    rounded(m, k_card, 16, rgb(k_white));
    outline(m, k_card, 16, 2, k_ink);
    text(m, k_lines, k_text_x, 60, 240, 96, k_dark);
    rounded(m, box{76, 170, 243, 179}, 5, rgb(k_gray));
    rounded(m, box{76, 170, 180, 179}, 5, rgb(k_ink));
}
}  // namespace cmp
