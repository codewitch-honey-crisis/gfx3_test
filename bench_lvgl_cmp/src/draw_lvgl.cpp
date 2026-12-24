// The cases drawn by LVGL 9.6: its draw API (lv_draw_rect() and the rest), on its software
// renderer, the way its widgets call it. A draw is a task that's added to a layer and
// dispatched, so each case includes that, as every draw of a real screen does.
#include <lvgl.h>
#include <lvgl_private.h>
#include <string.h>

#include "cases.hpp"

extern "C" {
extern const lv_font_t noto_sans_bold_15_lv8;
extern const lv_font_t noto_sans_bold_15_lv4;
}
namespace cmp {
alignas(4) uint16_t g_sprite[64 * 40];
alignas(4) uint16_t g_square[32 * 32];
uint32_t g_alpha[64 * 40];
namespace {
lv_display_t* g_display;
lv_draw_buf_t g_buf;
lv_area_t g_window;
lv_image_dsc_t g_sprite_dsc, g_square_dsc, g_alpha_dsc;

lv_area_t area(const box& b) { return lv_area_t{b.x1, b.y1, b.x2, b.y2}; }
lv_color_t rgb(uint32_t c) { return lv_color_hex(c); }

// what lv_canvas_init_layer() and lv_canvas_finish_layer() do, without the widget
template <typename Fn>
void draw(Fn fn) {
    lv_layer_t layer;
    lv_layer_init(&layer);
    layer.draw_buf = &g_buf;
    layer.display = g_display;
    layer.color_format = LV_COLOR_FORMAT_RGB565;
    layer.buf_area = layer._clip_area = layer.phy_clip_area = g_window;
    fn(&layer);
    layer.all_tasks_added = true;
    while (layer.draw_task_head != nullptr) {
        lv_draw_dispatch_wait_for_request();
        if (!lv_draw_dispatch_layer(g_display, &layer)) {
            lv_draw_wait_for_finish();
            lv_draw_dispatch_request();
        }
    }
}
void set_image(lv_image_dsc_t* d, lv_color_format_t format, int w, int h, int size, const void* data) {
    memset(d, 0, sizeof(*d));
    d->header.magic = LV_IMAGE_HEADER_MAGIC;
    d->header.cf = format;
    d->header.w = uint16_t(w);
    d->header.h = uint16_t(h);
    d->header.stride = uint16_t(w * size);
    d->data_size = uint32_t(w * h * size);
    d->data = static_cast<const uint8_t*>(data);
}
void fill(const box& b, int radius, uint32_t color, uint8_t opa = 255) {
    draw([&](lv_layer_t* l) {
        lv_draw_fill_dsc_t d;
        lv_draw_fill_dsc_init(&d);
        d.color = rgb(color);
        d.radius = radius;
        d.opa = opa;
        const lv_area_t a = area(b);
        lv_draw_fill(l, &d, &a);
    });
}
void set_gradient(lv_grad_dsc_t* g, lv_grad_dir_t dir) {
    g->dir = dir;
    g->stops_count = 2;
    g->stops[0].color = rgb(k_light);
    g->stops[0].opa = 255;
    g->stops[0].frac = 0;
    g->stops[1].color = rgb(k_dark);
    g->stops[1].opa = 255;
    g->stops[1].frac = 255;
}
void gradient(const box& b, int radius, lv_grad_dir_t dir) {
    draw([&](lv_layer_t* l) {
        lv_draw_fill_dsc_t d;
        lv_draw_fill_dsc_init(&d);
        d.radius = radius;
        set_gradient(&d.grad, dir);
        const lv_area_t a = area(b);
        lv_draw_fill(l, &d, &a);
    });
}
void outline(const box& b, int radius, int width) {
    draw([&](lv_layer_t* l) {
        lv_draw_border_dsc_t d;
        lv_draw_border_dsc_init(&d);
        d.color = rgb(k_ink);
        d.radius = radius;
        d.width = width;
        const lv_area_t a = area(b);
        lv_draw_border(l, &d, &a);
    });
}
void line(const box& b, int width, bool round, int dash = 0, int gap = 0) {
    draw([&](lv_layer_t* l) {
        lv_draw_line_dsc_t d;
        lv_draw_line_dsc_init(&d);
        d.p1.x = b.x1;
        d.p1.y = b.y1;
        d.p2.x = b.x2;
        d.p2.y = b.y2;
        d.color = rgb(k_ink);
        d.width = width;
        d.round_start = d.round_end = round;
        d.dash_width = dash;
        d.dash_gap = gap;
        lv_draw_line(l, &d);
    });
}
void lines(lv_point_precise_t* points, int count, int width) {
    draw([&](lv_layer_t* l) {
        lv_draw_line_dsc_t d;
        lv_draw_line_dsc_init(&d);
        d.points = points;
        d.point_cnt = count;
        d.color = rgb(k_ink);
        d.width = width;
        d.round_start = d.round_end = 1;
        lv_draw_line(l, &d);
    });
}
void ring_arc(int radius, int width, bool round) {
    draw([&](lv_layer_t* l) {
        lv_draw_arc_dsc_t d;
        lv_draw_arc_dsc_init(&d);
        d.center.x = k_cx;
        d.center.y = k_cy;
        d.radius = uint16_t(radius);
        d.width = width;
        d.start_angle = 0;
        d.end_angle = 270;
        d.rounded = round;
        d.color = rgb(k_ink);
        lv_draw_arc(l, &d);
    });
}
void box_shadow(const box& b, int radius, int width, int down) {
    draw([&](lv_layer_t* l) {
        lv_draw_box_shadow_dsc_t d;
        lv_draw_box_shadow_dsc_init(&d);
        d.color = rgb(k_black);
        d.opa = k_shade;
        d.radius = radius;
        d.width = width;
        d.ofs_y = down;
        d.bg_cover = 1;  // (as under an opaque box: quicker, and what gfx3 does by default)
        const lv_area_t a = area(b);
        lv_draw_box_shadow(l, &d, &a);
    });
}
void picture(const lv_image_dsc_t* src, int x, int y, int turn = 0, int scale = 256) {
    draw([&](lv_layer_t* l) {
        lv_draw_image_dsc_t d;
        lv_draw_image_dsc_init(&d);
        d.src = src;
        d.rotation = turn;
        d.scale_x = d.scale_y = scale;
        d.antialias = 1;
        if (turn != 0) {
            d.pivot.x = src->header.w / 2;
            d.pivot.y = src->header.h / 2;
        }
        const lv_area_t a = {x, y, x + int(src->header.w) - 1, y + int(src->header.h) - 1};
        lv_draw_image(l, &d, &a);
    });
}
void text(lv_layer_t* l, const char* s, const lv_font_t* font, int x, int y, int w, int h, uint32_t color) {
    lv_draw_label_dsc_t d;
    lv_draw_label_dsc_init(&d);
    d.text = s;
    d.font = font;
    d.color = rgb(color);
    const lv_area_t a = {x, y, x + w - 1, y + h - 1};
    lv_draw_label(l, &d, &a);
}
}  // namespace

void lvgl_begin() {
    lv_init();
    g_display = lv_display_create(320, 240);
    lv_display_set_color_format(g_display, LV_COLOR_FORMAT_RGB565);
    for (int y = 0; y < 40; ++y) {
        for (int x = 0; x < 64; ++x) {
            uint8_t r, g, b, a;
            sprite_pixel(x, y, &r, &g, &b, &a);
            g_sprite[y * 64 + x] = sprite_565(x, y);
            g_alpha[y * 64 + x] = uint32_t(a) << 24 | uint32_t(r) << 16 | uint32_t(g) << 8 | b;
        }
    }
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) g_square[y * 32 + x] = sprite_565(x + 16, y + 4);
    set_image(&g_sprite_dsc, LV_COLOR_FORMAT_RGB565, 64, 40, 2, g_sprite);
    set_image(&g_square_dsc, LV_COLOR_FORMAT_RGB565, 32, 32, 2, g_square);
    set_image(&g_alpha_dsc, LV_COLOR_FORMAT_ARGB8888, 64, 40, 4, g_alpha);
}
void lvgl_window(const window& w) {
    g_window = lv_area_t{w.x, w.y, w.x + w.w - 1, w.y + w.h - 1};
    (void)lv_draw_buf_init(&g_buf, uint32_t(w.w), uint32_t(w.h), LV_COLOR_FORMAT_RGB565, uint32_t(w.w) * 2, w.pixels, uint32_t(w.w) * uint32_t(w.h) * 2);
}
// its pool counts for itself
size_t lvgl_live() { return LV_GLOBAL_DEFAULT()->tlsf_state.cur_used; }
size_t lvgl_peak() { return LV_GLOBAL_DEFAULT()->tlsf_state.max_used; }
void lvgl_reset_peak() { LV_GLOBAL_DEFAULT()->tlsf_state.max_used = LV_GLOBAL_DEFAULT()->tlsf_state.cur_used; }

void lvgl_rect() { fill(k_rect, 0, k_ink); }
void lvgl_rect_tiny() { fill(k_tiny, 0, k_ink); }
void lvgl_rect_alpha() { fill(k_rect, 0, k_ink, k_half); }
void lvgl_rrect() { fill(k_rect, 8, k_ink); }
void lvgl_rrect_alpha() { fill(k_rect, 8, k_ink, k_half); }
void lvgl_pill() { fill(k_pill, LV_RADIUS_CIRCLE, k_ink); }
void lvgl_circle8() { fill(k_circle8, LV_RADIUS_CIRCLE, k_ink); }
void lvgl_circle20() { fill(k_circle20, LV_RADIUS_CIRCLE, k_ink); }
void lvgl_border() { outline(k_rect, 8, 2); }
void lvgl_ring() { outline(k_circle20, LV_RADIUS_CIRCLE, 3); }
void lvgl_line_level() { line(k_level, 1, false); }
void lvgl_line_w1() { line(k_line, 1, false); }
void lvgl_line_w3() { line(k_line, 3, false); }
void lvgl_line_w3_round() { line(k_line, 3, true); }
void lvgl_line_short() { line(k_short, 3, true); }
void lvgl_line_dashed() { line(k_level, 2, false, 8, 4); }
void lvgl_polyline() {
    static lv_point_precise_t p[k_poly_count];
    if (p[0].x == 0) {
        for (int i = 0; i < k_poly_count; ++i) {
            p[i].x = poly_point(i).x;
            p[i].y = poly_point(i).y;
        }
    }
    lines(p, k_poly_count, 2);
}
void lvgl_triangle() {
    draw([](lv_layer_t* l) {
        lv_draw_triangle_dsc_t d;
        lv_draw_triangle_dsc_init(&d);
        d.p[0].x = 160;
        d.p[0].y = 102;
        d.p[1].x = 180;
        d.p[1].y = 138;
        d.p[2].x = 140;
        d.p[2].y = 138;
        d.color = rgb(k_ink);
        lv_draw_triangle(l, &d);
    });
}
void lvgl_arc() { ring_arc(20, 4, false); }
void lvgl_arc_round() { ring_arc(20, 4, true); }
void lvgl_grad_v() { gradient(k_rect, 8, LV_GRAD_DIR_VER); }
void lvgl_grad_h() { gradient(k_rect, 8, LV_GRAD_DIR_HOR); }
void lvgl_shadow() { box_shadow(k_button, 8, 12, 3); }
void lvgl_image() { picture(&g_sprite_dsc, 128, 100); }
void lvgl_image_alpha() { picture(&g_alpha_dsc, 128, 100); }
void lvgl_image_turned() { picture(&g_square_dsc, 144, 104, 300); }
void lvgl_label() {
    draw([](lv_layer_t* l) { text(l, k_label, &noto_sans_bold_15_lv8, 110, 112, 200, 16, k_ink); });
}
void lvgl_label4() {
    draw([](lv_layer_t* l) { text(l, k_label, &noto_sans_bold_15_lv4, 110, 112, 200, 16, k_ink); });
}
void lvgl_label_vector() { lvgl_label(); }  // (LVGL's font is a raster one)
void lvgl_button() {
    draw([](lv_layer_t* l) {
        lv_draw_rect_dsc_t d;
        lv_draw_rect_dsc_init(&d);
        d.radius = 8;
        set_gradient(&d.bg_grad, LV_GRAD_DIR_VER);
        d.border_color = rgb(k_dark);
        d.border_width = 1;
        d.shadow_color = rgb(k_black);
        d.shadow_opa = k_shade;
        d.shadow_width = 12;
        d.shadow_offset_y = 3;
        const lv_area_t a = area(k_button);
        lv_draw_rect(l, &d, &a);
        text(l, "Settings", &noto_sans_bold_15_lv8, 130, 108, 80, 16, k_white);
    });
}

void lvgl_big_rect() { fill(k_card, 0, k_ink); }
void lvgl_big_rrect() { fill(k_card, 16, k_ink); }
void lvgl_big_rrect_alpha() { fill(k_card, 16, k_ink, k_half); }
void lvgl_big_border() { outline(k_card, 16, 2); }
void lvgl_big_grad() { gradient(k_card, 16, LV_GRAD_DIR_VER); }
void lvgl_big_shadow() { box_shadow(k_card, 16, 24, 6); }
void lvgl_big_circle() { fill(box{k_cx - 70, k_cy - 70, k_cx + 69, k_cy + 69}, LV_RADIUS_CIRCLE, k_ink); }
void lvgl_big_gauge() { ring_arc(70, 12, true); }
void lvgl_big_line() { line(k_card, 3, false); }
void lvgl_big_graph() {
    static lv_point_precise_t p[k_graph_count];
    if (p[0].x == 0) {
        for (int i = 0; i < k_graph_count; ++i) {
            p[i].x = graph_points()[i].x;
            p[i].y = graph_points()[i].y;
        }
    }
    lines(p, k_graph_count, 3);
}
void lvgl_big_image() { picture(&g_sprite_dsc, 64, 60, 0, 768); }
void lvgl_big_text() {
    draw([](lv_layer_t* l) { text(l, k_lines, &noto_sans_bold_15_lv8, k_text_x, k_text_y, 240, 96, k_ink); });
}
void lvgl_big_text_vector() { lvgl_big_text(); }
namespace {
void lay_fill(lv_layer_t* l, const box& b, int radius, uint32_t color) {
    lv_draw_fill_dsc_t d;
    lv_draw_fill_dsc_init(&d);
    d.color = rgb(color);
    d.radius = radius;
    const lv_area_t a = area(b);
    lv_draw_fill(l, &d, &a);
}
const window& seen() {
    static window w;
    w = window{nullptr, int16_t(g_window.x1), int16_t(g_window.y1), int16_t(lv_area_get_width(&g_window)), int16_t(lv_area_get_height(&g_window))};
    return w;
}
}  // namespace
void lvgl_scroll_list() {
    draw([](lv_layer_t* l) {
        lay_fill(l, box{0, 0, 319, 239}, 0, k_white);
        each_row(k_list_row, seen(), [&](int i, int y) {
            const list_row& r = row_at(i);
            text(l, r.title, &noto_sans_bold_15_lv8, 12, y + 7, 130, 16, k_dark);
            text(l, r.detail, &noto_sans_bold_15_lv8, 146, y + 7, 170, 16, k_ink);
            lay_fill(l, box{12, int16_t(y + k_list_row - 1), 307, int16_t(y + k_list_row - 1)}, 0, k_rule);
        });
    });
}
void lvgl_scroll_list_vector() { lvgl_scroll_list(); }
void lvgl_scroll_cards() {
    draw([](lv_layer_t* l) {
        lay_fill(l, box{0, 0, 319, 239}, 0, k_page);
        each_row(k_card_row, seen(), [&](int i, int y) {
            const list_row& r = row_at(i);
            // the card, its picture, its two lines, and a switch
            lv_draw_rect_dsc_t d;
            lv_draw_rect_dsc_init(&d);
            d.radius = 8;
            d.bg_color = rgb(k_white);
            d.border_color = rgb(k_rule);
            d.border_width = 1;
            lv_area_t a = {8, y + 4, 311, y + 59};
            lv_draw_rect(l, &d, &a);
            lv_draw_image_dsc_t m;
            lv_draw_image_dsc_init(&m);
            m.src = &g_alpha_dsc;
            a = lv_area_t{16, y + 12, 79, y + 51};
            lv_draw_image(l, &m, &a);
            text(l, r.title, &noto_sans_bold_15_lv8, 88, y + 14, 160, 16, k_dark);
            text(l, r.detail, &noto_sans_bold_15_lv8, 88, y + 34, 160, 16, k_ink);
            lay_fill(l, box{260, int16_t(y + 21), 299, int16_t(y + 42)}, LV_RADIUS_CIRCLE, r.on ? k_ink : k_gray);
            const int16_t knob = int16_t(r.on ? 280 : 262);
            lay_fill(l, box{knob, int16_t(y + 23), int16_t(knob + 17), int16_t(y + 40)}, LV_RADIUS_CIRCLE, k_white);
        });
    });
}
void lvgl_scroll_cards_vector() { lvgl_scroll_cards(); }
void lvgl_big_card() {
    draw([](lv_layer_t* l) {
        lv_draw_rect_dsc_t d;
        lv_draw_rect_dsc_init(&d);
        d.radius = 16;
        d.bg_color = rgb(k_white);
        d.border_color = rgb(k_ink);
        d.border_width = 2;
        d.shadow_color = rgb(k_black);
        d.shadow_opa = k_shade;
        d.shadow_width = 24;
        d.shadow_offset_y = 6;
        lv_area_t a = area(k_card);
        lv_draw_rect(l, &d, &a);
        text(l, k_lines, &noto_sans_bold_15_lv8, k_text_x, 60, 240, 96, k_dark);
        // a bar: its track, and how far along it is
        lv_draw_fill_dsc_t f;
        lv_draw_fill_dsc_init(&f);
        f.radius = LV_RADIUS_CIRCLE;
        f.color = rgb(k_gray);
        a = lv_area_t{76, 170, 243, 179};
        lv_draw_fill(l, &f, &a);
        f.color = rgb(k_ink);
        a.x2 = 180;
        lv_draw_fill(l, &f, &a);
    });
}
}  // namespace cmp
