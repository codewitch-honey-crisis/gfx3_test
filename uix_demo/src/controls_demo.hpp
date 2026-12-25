// Every control there is, on one long page that scrolls, at any size of display. It's a fair example of
// how uix is used.
#ifndef CONTROLS_DEMO_HPP
#define CONTROLS_DEMO_HPP
#include <stdio.h>

#include <gfx.hpp>
#include <monoxbold_data.hpp>
#include <uix.hpp>

template <typename PixelType>
class controls_demo final {
   public:
    using display_type = uix::display<PixelType>;

   private:
    using surface_type = typename display_type::surface_type;
    using srect16 = uix::srect16;
    static constexpr int k_samples = 61;

    gfx::const_buffer_stream m_font_stream;
    gfx::ttf_font_decoder m_decoder;
    gfx::vector_font m_font;
    gfx::const_buffer_stream m_picture_stream;
    gfx::svg_image_decoder m_picture_decoder;
    gfx::vector_image m_picture_image;
    gfx::static_bitmap<gfx::alpha_pixel<8>, 20, 20> m_star;
    gfx::draw_cache m_cache;
    gfx::font_glyph_cache m_glyphs;

    display_type& m_display;
    uix::graph_line m_line1, m_line2;
    uix::panel<surface_type> m_root;
    uix::scroll_panel<surface_type> m_scroll, m_strip;
    uix::panel<surface_type> m_pages[3];
    uix::label<surface_type> m_titles[3], m_status, m_up, m_down;
    uix::button<surface_type> m_next[3], m_chips[8], m_press, m_icon_button, m_tall_button, m_disabled;
    uix::slider<surface_type> m_slider, m_tall_slider;
    uix::progress_bar<surface_type> m_progress, m_tall_progress;
    uix::knob<surface_type> m_knob;
    uix::gauge<surface_type> m_gauge;
    uix::switch_control<surface_type> m_switch, m_tall_switch;
    uix::battery<surface_type> m_battery, m_tall_battery;
    uix::graph<surface_type> m_graph;
    uix::qr_code<surface_type> m_qr;
    uix::barcode<surface_type> m_bars, m_tall_bars;
    uix::image_box<surface_type> m_picture;
    uix::icon_box<surface_type> m_icon;
    uix::painter<surface_type> m_painter;
    uix::list<surface_type> m_list;
    uix::drop_down<surface_type> m_choice, m_choice2;
    char m_row_text[24], m_chip_text[8][12];
    int m_clicks;
    char m_status_text[32];
    uint32_t m_last, m_seed;
    uint32_t m_touched, m_sampled;
    int m_at;

    static const char* svg() {
        return "<svg width='100' height='100' xmlns='http://www.w3.org/2000/svg'><defs><linearGradient id='s' x1='0' y1='0' x2='0' y2='1'>"
               "<stop offset='0' stop-color='#4fc3f7'/><stop offset='1' stop-color='#e1f5fe'/></linearGradient></defs>"
               "<rect width='100' height='100' rx='12' fill='url(#s)'/><circle cx='72' cy='28' r='13' fill='#ffd54f'/>"
               "<path d='M0 78 L32 40 L55 66 L70 50 L100 80 L100 88 Q100 100 88 100 L12 100 Q0 100 0 88 Z' fill='#2e7d32'/></svg>";
    }
    void status() {
        snprintf(m_status_text, sizeof(m_status_text), "%d clicks, %d%%", m_clicks, int(m_slider.value()));
        m_status.text(m_status_text);
    }
    // light_theme, with gradients, shadows, and square handles
    static const uix::control_theme& glossy() {
        static constexpr uix::uix_stop face[] = {{0, uix::uix_pixel(255, 255, 255, 255)}, {1, uix::uix_pixel(206, 216, 230, 255)}};
        static constexpr uix::uix_stop held[] = {{0, uix::uix_pixel(120, 176, 236, 255)}, {1, uix::uix_pixel(180, 214, 248, 255)}};
        static constexpr uix::uix_stop bright[] = {{0, uix::uix_pixel(255, 145, 0, 255)}, {1, uix::uix_pixel(245, 0, 87, 255)}};
        static uix::control_theme t = [] {
            uix::control_theme r = uix::light_theme;
            for (uix::control_style* s : {&r.normal, &r.pressed, &r.focused, &r.hovered}) {
                s->background = face;
                s->accent = {bright, uix::gradient_fit::across};
                s->shadow_color = uix::uix_pixel(20, 40, 80, 90);
                s->shadow = uix::shadow_style({0, 2}, 4);
                s->handle.radius = 4;
                s->track_radius = 6;
                s->handle.background = {bright, uix::gradient_fit::diagonal};
                s->handle.border = uix::uix_pixel(255, 255, 255, 255);
            }
            // pressed in, rather than standing out
            r.pressed.background = held;
            r.pressed.shadow = uix::shadow_style({0, 2}, 5).as_inset();
            return r;
        }();
        return t;
    }
    void look(int which) {
        const bool light = which != 0;
        m_scroll.theme(which == 0 ? nullptr : which == 1 ? &uix::light_theme : &glossy());
        for (int i = 0; i < 3; ++i) m_pages[i].background(light ? (i & 1 ? uix::uix_pixel(236, 240, 245, 255) : uix::uix_pixel(250, 251, 253, 255)) : i & 1 ? uix::uix_pixel(26, 30, 38, 255) : uix::uix_pixel(16, 18, 22, 255));
        m_picture.background_color(m_pages[1].background().color());
        m_root.background(m_pages[0].background());
    }
    // a value from one control to the others that show it
    void follow(int32_t value) {
        m_slider.value(value);
        m_tall_slider.value(value);
        m_knob.value(value);
        m_gauge.value(value);
        m_progress.value(value);
        m_tall_progress.value(value);
        m_battery.level(uint8_t(value));
        m_tall_battery.level(uint8_t(value));
        status();
    }
    bool heard(const uix::event& e) {
        m_touched = e.time;
        // (keys that nothing has a use for move the focus, if nobody says that they've been handled)
        if (e.type == uix::event_type::key_press || e.type == uix::event_type::key_release) return false;
        if (e.type == uix::event_type::click) {
            for (int i = 0; i < 3; ++i)
                if (e.target == &m_next[i]) m_scroll.scroll_to(0, i == 2 ? 0 : m_pages[i + 1].bounds().y1);
            for (int i = 0; i < 8; ++i) m_clicks += e.target == &m_chips[i];
            if (e.target == &m_press || e.target == &m_icon_button || e.target == &m_tall_button) ++m_clicks;
            status();
        } else if (e.type == uix::event_type::value_changed) {
            if (e.target == &m_slider) follow(m_slider.value());
            else if (e.target == &m_tall_slider) follow(m_tall_slider.value());
            else if (e.target == &m_knob) follow(m_knob.value());
            else if (e.target == &m_choice) look(m_choice.selected());
            else if (e.target == &m_switch) m_disabled.enabled(m_switch.value());
            else if (e.target == &m_tall_switch) m_battery.charging(m_tall_switch.value()), m_tall_battery.charging(m_tall_switch.value());
        }
        return true;
    }

   public:
    explicit controls_demo(display_type& display, gfx::allocator& big = gfx::default_allocator(), gfx::allocator& small = gfx::default_allocator())
        : m_font_stream(monoxbold_data, sizeof(monoxbold_data)), m_decoder(m_font_stream), m_font(m_decoder), m_picture_stream((const uint8_t*)svg(), strlen(svg())), m_picture_decoder(m_picture_stream),
          m_picture_image(m_picture_decoder), m_star(), m_cache(small), m_glyphs(small, 32768), m_display(display), m_line1(k_samples, uix::uix_pixel(0, 200, 83, 255), small), m_line2(k_samples / 2 + 1, uix::uix_pixel(255, 171, 0, 255), small),
          m_qr(small), m_row_text(), m_chip_text(), m_clicks(0), m_status_text(), m_last(0), m_seed(7), m_touched(0), m_sampled(0), m_at(0) {
        (void)m_decoder.initialize();
        (void)m_picture_decoder.initialize();
        gfx::spoint16 star[10];
        for (int i = 0; i < 10; ++i) {
            const float a = float(i) * .628319f - 1.570796f, r = i % 2 == 0 ? 9.5f : 4.f;
            star[i] = gfx::spoint16(int16_t(lroundf(9.5f + cosf(a) * r)), int16_t(lroundf(10.f + sinf(a) * r)));
        }
        (void)gfx::draw::filled_polygon(m_star, gfx::const_spath16(star), gfx::alpha_pixel<8>(255));

        const int w = display.dimensions().width, h = display.dimensions().height;
        // in twelfths across, and sixteenths down
        const auto cell = [&](int x1, int y1, int x2, int y2) {
            const int g = w / 160 < 1 ? 1 : w / 160;
            return srect16(int16_t(x1 * w / 12 + g), int16_t(y1 * h / 16 + g), int16_t(x2 * w / 12 - 1 - g), int16_t(y2 * h / 16 - 1 - g));
        };
        const uix::uix_orientation upright = uix::uix_orientation::vertical;
        for (int i = 0; i < 3; ++i) {
            m_pages[i].bounds(srect16(0, int16_t(i * h), int16_t(w - 1), int16_t(i * h + h - 1)));
            m_titles[i].font(m_font);
            m_titles[i].text_justify(gfx::text_justify::center_left);
            m_titles[i].bounds(cell(0, 0, 8, 2));
            m_titles[i].icon(m_star, uix::icon_side::left, int16_t(w / 80));
            m_next[i].font(m_font);
            m_next[i].bounds(cell(9, 0, 12, 2));
        }
        m_titles[0].text("uix 2");
        m_titles[1].text("...and more");
        m_next[0].text("next");
        m_next[1].text("next");
        m_titles[2].text("Scroll it");
        m_next[2].text("top");
        // ---- page 1 ----
        m_press.font(m_font);
        m_press.text("Press");
        m_press.bounds(cell(0, 2, 3, 5));
        m_icon_button.font(m_font);
        m_icon_button.text("Star");
        m_icon_button.icon(m_star, uix::icon_side::top, 1);
        m_icon_button.bounds(cell(3, 2, 6, 7));
        m_disabled.font(m_font);
        m_disabled.text("Off");
        m_disabled.icon(m_star, uix::icon_side::right);
        m_disabled.enabled(false);
        m_disabled.bounds(cell(0, 5, 3, 7));
        m_tall_button.font(m_font);
        m_tall_button.text("Up");
        m_tall_button.text_orientation(uix::text_orientation::vertical_up);
        m_tall_button.icon(m_star, uix::icon_side::bottom, 2);
        m_tall_button.bounds(cell(6, 2, 7, 7));
        m_switch.bounds(cell(0, 7, 2, 9));
        m_tall_switch.orientation(upright);
        m_tall_switch.bounds(cell(7, 2, 8, 7));
        m_slider.bounds(cell(0, 11, 8, 13));
        m_progress.bounds(cell(0, 9, 5, 11));
        m_battery.bounds(cell(2, 7, 5, 9));
        m_knob.bounds(cell(5, 7, 8, 11));
        m_tall_slider.orientation(upright);
        m_tall_slider.bounds(cell(8, 2, 9, 13));
        m_tall_progress.orientation(upright);
        m_tall_progress.bounds(cell(9, 2, 10, 13));
        m_tall_battery.orientation(upright);
        m_tall_battery.bounds(cell(10, 7, 12, 13));
        m_gauge.pointer(uix::gauge_pointer::both);
        m_gauge.marks(6);
        m_gauge.bounds(cell(10, 2, 12, 7));
        m_status.font(m_font);
        m_status.bounds(cell(0, 13, 12, 16));
        m_pages[0].controls({&m_titles[0], &m_next[0], &m_press, &m_icon_button, &m_disabled, &m_tall_button, &m_switch, &m_tall_switch, &m_slider, &m_progress, &m_battery, &m_knob, &m_tall_slider, &m_tall_progress, &m_tall_battery, &m_gauge, &m_status});
        // ---- page 2 ----
        srect16 g = cell(0, 2, 7, 9);
        g.x2 = int16_t(g.x1 + uix::graph<surface_type>::best_width(g.width(), k_samples) - 1);
        m_graph.bounds(g);
        m_graph.lines({&m_line1, &m_line2});
        m_graph.grid(6, 4);
        m_graph.cache_allocator(&big);
        for (int i = 0; i < k_samples; ++i) sample();
        m_qr.bounds(cell(7, 2, 12, 11));
        (void)m_qr.text("https://github.com/codewitch-honey-crisis/uix");
        m_bars.bounds(cell(0, 13, 10, 16));
        (void)m_bars.text("UIX 2");
        m_tall_bars.orientation(upright);
        m_tall_bars.bounds(cell(10, 11, 12, 16));
        (void)m_tall_bars.text("12");
        m_picture.image(&m_picture_image);
        m_picture.cache_allocator(&big);
        m_picture.bounds(cell(0, 9, 3, 13));
        m_icon.icon(m_star);
        m_icon.color(uix::uix_pixel(255, 213, 79, 255));
        m_icon.bounds(cell(3, 9, 4, 11));
        m_painter.on_paint_callback([](surface_type& to, const uix::paint_context& context, void* s) {
            const uix::ssize16 d = ((controls_demo*)s)->m_painter.dimensions();
            static const gfx::gradient_stop<uix::uix_pixel> stops[] = {{0.f, uix::uix_pixel(255, 64, 129, 255)}, {1.f, uix::uix_pixel(64, 196, 255, 255)}};
            const gfx::linear_gradient<uix::uix_pixel> rainbow(uix::spoint16(0, 0), uix::spoint16(int16_t(d.width - 1), 0), stops);
            (void)gfx::draw::filled_ellipse(to, srect16(uix::spoint16(0, 0), d), rainbow, context.scratch());
        }, this);
        m_painter.bounds(cell(3, 11, 4, 13));
        m_up.font(m_font);
        m_up.text("up");
        m_up.text_orientation(uix::text_orientation::vertical_up);
        m_up.icon(m_star, uix::icon_side::top);
        m_up.bounds(cell(4, 9, 5, 13));
        m_down.font(m_font);
        m_down.text("down");
        m_down.text_orientation(uix::text_orientation::vertical_down);
        m_down.color(uix::uix_pixel(255, 138, 128, 255));
        m_down.bounds(cell(5, 9, 6, 13));
        m_pages[1].controls({&m_titles[1], &m_next[1], &m_graph, &m_qr, &m_bars, &m_tall_bars, &m_picture, &m_icon, &m_painter, &m_up, &m_down});

        follow(62);
        m_display.draw_cache(&m_cache);
        m_display.glyph_cache(&m_glyphs);
        // ---- page 3 ----
        const int size = h / 15 < 10 ? 10 : h / 15;
        m_list.font(m_font);
        m_list.font_size(size);
        m_list.selectable(true);
        m_list.items([](size_t index, void* s) -> const char* {
            char* const text = ((controls_demo*)s)->m_row_text;
            snprintf(text, sizeof(m_row_text), "Row %d of 1000", int(index) + 1);
            return text;
        }, 1000, this);
        m_list.bounds(cell(0, 2, 6, 12));
        static const char* const themes[] = {"Dark", "Light", "Glossy"};
        static const char* const fruit[] = {"Apple", "Banana", "Cherry", "Fig", "Grape", "Kiwi", "Lemon", "Mango", "Orange", "Pear"};
        m_choice.items().font(m_font);
        m_choice.items().font_size(size);
        m_choice.items().items(themes);
        m_choice.selected(0);
        m_choice.bounds(cell(6, 2, 12, 5));
        m_choice2.items().font(m_font);
        m_choice2.items().font_size(size);
        m_choice2.items().items(fruit);
        m_choice2.hint("Fruit");
        m_choice2.bounds(cell(6, 9, 12, 12));
        // buttons that go off the side
        m_strip.bounds(cell(0, 12, 12, 16));
        for (int i = 0; i < 8; ++i) {
            snprintf(m_chip_text[i], sizeof(m_chip_text[i]), "%d", i + 1);
            m_chips[i].font(m_font);
            m_chips[i].text(m_chip_text[i]);
            m_chips[i].icon(m_star, uix::icon_side::left);
            m_chips[i].bounds(srect16(int16_t(i * w / 4), 0, int16_t((i + 1) * w / 4 - 1 - w / 60), int16_t(m_strip.dimensions().height - 1 - h / 40)));
            m_strip.controls().push_back(m_chips[i]);
        }
        m_pages[2].controls({&m_titles[2], &m_next[2], &m_list, &m_choice, &m_choice2, &m_strip});

        look(0);
        m_root.on_event_callback([](const uix::event& e, uix::control_base&, void* s) { return ((controls_demo*)s)->heard(e); }, this);
        m_scroll.bounds(srect16(0, 0, int16_t(w - 1), int16_t(h - 1)));
        m_scroll.controls({&m_pages[0], &m_pages[1], &m_pages[2]});
        m_root.controls({&m_scroll});
        m_display.root(m_root);
    }
    // Call it before each update(). It feeds the graph, and scrolls by itself when nobody's touched it for a while
    void run() {
        const uint32_t now = m_display.now();
        if (now - m_sampled >= 100) {
            m_sampled = now;
            sample();
        }
        if (m_display.pointer_down()) m_touched = now;
        if (now - m_touched < 6000) return;
        m_touched = now - 2500;  // the next is in 3.5 seconds
        m_at = (m_at + 1) % 4;
        m_scroll.scroll_to(0, m_pages[m_at == 3 ? 1 : m_at].bounds().y1);
        if (m_at == 2) m_list.scroll_to(0, m_list.scroll_y() + 400);
        m_strip.scroll_to(m_at == 2 ? m_strip.scroll_dimensions().width : 0, 0);
    }
    // a sample for the graph
    void sample() {
        int16_t v[2];
        for (int i = 0; i < 2; ++i) {
            m_seed = m_seed * 1103515245u + 12345u;
            v[i] = int16_t(50 + 30 * sinf(float(m_last) * (i ? .11f : .17f)) + float((m_seed >> 16) % 12));
        }
        ++m_last;
        m_graph.add(v);
    }
    uix::scroll_panel<surface_type>& scroll() { return m_scroll; }
    uix::list<surface_type>& list() { return m_list; }
    uix::drop_down<surface_type>& choice(int i) { return i ? m_choice2 : m_choice; }
    uix::scroll_panel<surface_type>& strip() { return m_strip; }
    uix::slider<surface_type>& slider() { return m_slider; }
    uix::knob<surface_type>& knob() { return m_knob; }
    // 0 for dark, 1 for light and 2 for glossy
    void theme(int which) {
        m_choice.selected(which);
        look(which);
    }
    bool cached() const { return m_picture.cached() && m_graph.cache_size() != 0; }
};
#endif
