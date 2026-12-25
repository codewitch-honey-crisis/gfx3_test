// Espmon's app on uix 2 and gfx 3, from the one in ../espmon.zip (uix 1 and gfx 2). It
// takes the same packets and has the same screen and public functions, with these differences:
//
//   - It's espmon<PixelType>, and the sizes that a panel needs areas to be a multiple of are
//     display().alignment()'s.
//   - The flush callback is uix 2's, and there can be 3 buffers.
//   - refresh() never waits for the panel. Call it over and over. refresh(false) flushes once
//     at most.
//   - Text is uix::label's: the largest that fits, measured, where there was a search for 80%.
//   - It takes a gfx::allocator, for the graph, and for what's kept between draws.
#pragma once
#include <interface.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <gfx.hpp>
#include <monoxbold_data.hpp>
#include <uix.hpp>

enum struct espmon_hit {
    none = -1,
    top_label,
    top_value1,
    top_value1_bar,
    top_value2,
    top_value2_bar,
    bottom_label,
    bottom_value1,
    bottom_value1_bar,
    bottom_value2,
    bottom_value2_bar,
    graph
};

namespace espmon_ui {
using color_type = gfx::rgba_pixel<32>;
using uix::spoint16;
using uix::srect16;
static constexpr int k_samples = 101;

// adds a point to a line, leaving out the ones in the middle of a level run
inline int add_point(spoint16* points, int count, spoint16 p) {
    if (count > 0 && points[count - 1].x == p.x && points[count - 1].y == p.y) return count;
    if (count >= 2 && points[count - 1].y == p.y && points[count - 2].y == p.y) --count;
    points[count] = p;
    return count + 1;
}

// A bar, with a strip of green to red under it if it's a gradient, and the value's history over it if
// there's no graph.
template <typename SurfaceType>
class bar final : public uix::control<SurfaceType> {
    using pixel_type = typename SurfaceType::pixel_type;
    color_type m_color, m_back;
    bool m_gradient;
    float m_value;
    const uix::graph_line* m_history;
    spoint16* m_points;
    gfx::draw_cache* m_cache;

    // the history, from x1 to x2
    void history_line(SurfaceType& to, int x1, int x2, int bottom, color_type color, const srect16& clip) {
        const int w = this->dimensions().width, n = int(m_history->size());
        if (x2 <= x1 || n < 2) return;
        int count = 0;
        for (int i = 0; i < n; ++i)
            count = add_point(m_points, count, spoint16(int16_t((i * (w - 1) + (k_samples - 1) / 2) / (k_samples - 1)), int16_t(((255 - (*m_history)[size_t(i)]) * bottom + 127) / 255)));
        const srect16 half(int16_t(x1), 0, int16_t(x2), int16_t(bottom));
        if (count < 2 || !half.intersects(clip)) return;
        const int h = this->dimensions().height;
        const gfx::coord thickness = h < 20 ? 1.f : float(h) / 20.f;
        (void)gfx::draw::polyline(to, gfx::const_spath16(size_t(count), m_points), color, thickness, gfx::line_cap::butt, gfx::line_join::round, 4, *m_cache, half.crop(clip));
    }

   protected:
    void on_paint(SurfaceType& to, const uix::paint_context& context) override {
        const int w = this->dimensions().width, h = this->dimensions().height;
        const int end = int(lroundf(m_value * w)) - 1;  // the last filled column, or -1
        const int bottom = m_gradient ? h * 2 / 3 : h - 1;
        const auto fill = [&](int x1, int y1, int x2, int y2, pixel_type px) {
            if (x1 <= x2 && y1 <= y2) (void)gfx::draw::fast_filled_rectangle(to, srect16(int16_t(x1), int16_t(y1), int16_t(x2), int16_t(y2)), px);
        };
        fill(0, 0, end, bottom, gfx::convert<pixel_type>(m_color));
        fill(end + 1, 0, w - 1, bottom, gfx::convert<pixel_type>(m_back));
        if (m_gradient && bottom + 1 < h) {
            // a color a segment. It's quicker than a gradient for something this thin
            const int colors = 62;
            for (int i = 0; i < colors; ++i) {
                const int x1 = i * w / colors, x2 = (i + 1) * w / colors - 1;
                pixel_type px = gfx::convert<pixel_type>(gfx::hsv_pixel<24>(uint8_t(colors - 1 - i), 255, 255));
                const int split = x2 < end ? x2 : end;
                fill(x1, bottom + 1, split, h - 1, px);
                fill(split + 1 > x1 ? split + 1 : x1, bottom + 1, x2, h - 1, px.blend8(gfx::color<pixel_type>::black, 95));
            }
        }
        if (m_history != nullptr) {
            // black over the filled part, and the bar's color past it
            history_line(to, 0, end, bottom, color_type(0, 0, 0, 255), context.clip);
            history_line(to, end + 1, w - 1, bottom, m_color, context.clip);
        }
    }

   public:
    bar(spoint16* points, gfx::draw_cache& cache) : m_color(0, 128, 0, 255), m_back(0, 0, 0, 255), m_gradient(false), m_value(0), m_history(nullptr), m_points(points), m_cache(&cache) {}
    bool opaque() const override { return true; }
    void value(float value) {
        value = value < 0.f ? 0.f : value > 1.f ? 1.f : value;
        if (value == m_value) return;
        m_value = value;
        this->invalidate();
    }
    void gradient(bool value) {
        if (value == m_gradient) return;
        m_gradient = value;
        this->invalidate();
    }
    void color(color_type value) {
        if (value == m_color) return;
        m_color = value;
        this->invalidate();
    }
    void back_color(color_type value) {
        if (value == m_back) return;
        m_back = value;
        this->invalidate();
    }
    void line(const uix::graph_line* value) {
        if (value == m_history) return;
        m_history = value;
        this->invalidate();
    }
    bool has_line() const { return m_history != nullptr; }
};
}  // namespace espmon_ui

template <typename PixelType>
class espmon final {
   public:
    using display_type = uix::display<PixelType>;
    using pixel_type = PixelType;

   private:
    using surface_type = typename display_type::surface_type;
    using srect16 = uix::srect16;
    using color_type = espmon_ui::color_type;
    using label_type = uix::label<surface_type>;
    using bar_type = espmon_ui::bar<surface_type>;
    using panel_type = uix::panel<surface_type>;
    static constexpr size_t k_hits = size_t(espmon_hit::graph) + 1;
    static constexpr size_t k_glyph_bytes = 32768;

    struct value_entry {
        label_type label, unit;
        bar_type bar;
        char text[16], suffix[12];
        float shown;
        bool has_value;
        srect16 wide, narrow;  // the label's bounds, without the unit beside it and with it
        gfx::fixed24_8 size;   // the text's, which only gets smaller until there's a new screen
        value_entry(uix::spoint16* points, gfx::draw_cache& cache) : bar(points, cache), text(), suffix(), shown(-1), has_value(false), size() {}
    };
    struct section {
        label_type label;
        char text[12];
        value_entry value1, value2;
        section(uix::spoint16* points, gfx::draw_cache& cache) : text(), value1(points, cache), value2(points, cache) {}
    };

    gfx::const_buffer_stream m_font_stream;
    gfx::ttf_font_decoder m_decoder;
    gfx::vector_font m_font;
    gfx::draw_cache m_cache;
    gfx::font_glyph_cache m_glyphs;
    gfx::text_layout_cache m_layouts;
    uix::spoint16 m_points[espmon_ui::k_samples];
    display_type m_display;
    // (the controls come after what they use, so they go before it)
    panel_type m_main, m_disconnected;
    section m_top, m_bottom;
    int16_t m_samples[4][espmon_ui::k_samples];
    uix::graph_line m_lines[4];
    uix::graph<surface_type> m_graph;
    label_type m_message;
    srect16 m_hits[k_hits];
    uix::size16 m_size;
    int8_t m_screen_index;
    bool m_has_graph, m_is_monochrome, m_is_connected, m_is_populated;
    // Set when the next CMD_SCREEN is a new screen (after a clear, a reconnect or a change of
    // layout). Otherwise one for the current index only changes what's different.
    bool m_needs_full;

    static color_type to_color(const response_color_t& c) { return color_type(c.r, c.g, c.b, c.a); }
    static color_type white() { return color_type(255, 255, 255, 255); }
    static color_type black() { return color_type(0, 0, 0, 255); }
    static color_type dimmed(color_type c) {
        return color_type(uint8_t(c.template channel<gfx::channel_name::R>() / 4), uint8_t(c.template channel<gfx::channel_name::G>() / 4), uint8_t(c.template channel<gfx::channel_name::B>() / 4), 255);
    }
    static color_type line_color(int i) {
        static const uint8_t colors[4][3] = {{0, 128, 0}, {255, 165, 0}, {255, 255, 255}, {128, 0, 128}};
        return color_type(colors[i][0], colors[i][1], colors[i][2], 192);
    }
    // the graph's lines are a little see-through
    void set_line(int i, color_type c) { m_graph.line_color(m_lines[i], c.template channel<gfx::channel_name::A>(192)); }
    value_entry& entry(int i) { return i == 0 ? m_top.value1 : i == 1 ? m_top.value2 : i == 2 ? m_bottom.value1 : m_bottom.value2; }

    // copies a label into a field that can be shorter than it. The cut's never
    // in the middle of a UTF-8 character
    static void copy_label(char* dst, size_t size, const char* src) {
        size_t n = strlen(src);
        if (n >= size) {
            n = size - 1;
            while (n > 0 && (uint8_t(src[n]) & 0xC0) == 0x80) --n;
        }
        memcpy(dst, src, n);
        dst[n] = '\0';
    }
    static void format_float(float value, char* buffer, size_t size) {
        if (isnan(value)) {
            snprintf(buffer, size, "---");
            return;
        }
        snprintf(buffer, size, "%0.2f", double(value));
        if (strchr(buffer, '.') == nullptr) return;  // (it was cut before the point)
        size_t n = strlen(buffer);
        while (n > 0 && buffer[n - 1] == '0') buffer[--n] = '\0';
        if (n > 0 && buffer[n - 1] == '.') buffer[n - 1] = '\0';
    }
    static size_t characters(const char* text) {
        size_t n = 0;
        for (; *text != '\0'; ++text) n += (uint8_t(*text) & 0xC0) != 0x80;
        return n;
    }

    // Shows a value's text, at the size it was, unless it's too big for that. So the digits
    // don't change size with the number
    void show(value_entry& e) {
        e.label.font_size(e.size);
        e.label.text(e.text);
        if (e.size.raw != 0) {
            const srect16 b = e.label.bounds();
            const gfx::smargins16& m = e.label.margins();
            if (e.label.text_dimensions().width <= b.width() - m.x1 - m.x2) return;
            e.label.font_size(gfx::fixed24_8());
        }
        const gfx::fixed24_8 fits = e.label.actual_font_size();
        if (e.size.raw == 0 || fits < e.size) e.size = fits;
        e.label.font_size(e.size);
    }
    void format_value(value_entry& e, float value) {
        char text[sizeof(e.text)];
        format_float(value, text, sizeof(text));
        if (!e.unit.visible()) {
            const size_t n = strlen(text);
            copy_label(text + n, sizeof(text) - n, e.suffix);
        }
        if (0 == strcmp(text, e.text)) return;
        memcpy(e.text, text, sizeof(text));
        show(e);
    }
    void place(section& s, int top, int label_top, int height, size_t hit) {
        const int w = m_size.width, x = w / 10 - 1, half = height / 2;
        s.label.bounds(srect16(2, int16_t(label_top), int16_t(w / 10 - 3), int16_t(label_top + height - 1)));
        m_hits[hit] = s.label.bounds();
        for (int i = 0; i < 2; ++i) {
            value_entry& e = i ? s.value2 : s.value1;
            const int y1 = top + i * (half + 2), y2 = y1 + half, x2 = x - 1 + w / 5;
            const int third = (half + 1) / 3 - 2, unit = x2 - (third < 11 ? 11 : third) + 1;  // (smaller can't be read)
            e.wide = srect16(int16_t(x), int16_t(y1), int16_t(x2), int16_t(y2));
            e.narrow = srect16(int16_t(x), int16_t(y1), int16_t(unit - 2), int16_t(y2));
            e.unit.bounds(srect16(int16_t(unit), int16_t(y1), int16_t(x2), int16_t(y2)));
            const int16_t margin = int16_t(w / 160);
            e.label.margins(gfx::smargins16(0, 0, margin, 0));
            e.bar.bounds(srect16(int16_t(x2 + 4), int16_t(y1), int16_t(w - 1), int16_t(y2 - 2)));
            m_hits[hit + 1 + size_t(i) * 2] = e.wide;
            m_hits[hit + 2 + size_t(i) * 2] = e.bar.bounds();
        }
    }
    void place_all() {
        if (m_size.width == 0 || m_size.height == 0) return;
        const int w = m_size.width, h = m_size.height, part = h / (m_has_graph ? 4 : 2);
        const int height = part - 7;
        place(m_top, 4, 4, height, size_t(espmon_hit::top_label));
        place(m_bottom, 4 + part, 4 + part + 3, height, size_t(espmon_hit::bottom_label));
        if (m_has_graph) {
            // a width where a sample is a whole number of pixels, if there's one near enough
            const int nice = uix::graph<surface_type>::best_width(w, espmon_ui::k_samples);
            srect16 b(0, int16_t(h / 2 + 1), int16_t(w - 1), int16_t(h - 1));
            if (w - nice <= w / 4) {
                b.x1 = int16_t((w - nice) / 2);
                b.x2 = int16_t(b.x1 + nice - 1);
            }
            m_graph.bounds(b);
            m_hits[size_t(espmon_hit::graph)] = m_graph.bounds();
        } else {
            m_graph.bounds(srect16(0, 0, -1, -1));  // (it gives back its memory)
        }
        m_message.bounds(srect16(int16_t(w / 4), int16_t(h / 2 - w / 16), int16_t(w / 4 + w / 2 - 1), int16_t(h / 2 + w / 16 - 1)));
        reset();
    }
    // back to a screen that's been sent nothing
    void reset() {
        m_needs_full = true;
        m_is_populated = false;
        for (int i = 0; i < 4; ++i) {
            value_entry& e = entry(i);
            const color_type c = line_color(i).template channel<gfx::channel_name::A>(255);
            e.suffix[0] = '\0';
            e.has_value = false;
            e.size = gfx::fixed24_8();
            e.unit.visible(false);
            e.label.bounds(e.wide);
            strcpy(e.text, "---");
            show(e);
            e.bar.value(0);
            e.bar.color(c);
            e.bar.back_color(black());
            e.bar.gradient((i & 1) != 0 && !m_is_monochrome);
            e.bar.line(m_has_graph ? nullptr : &m_lines[i]);
            set_line(i, c);
        }
        for (section* s : {&m_top, &m_bottom}) {
            strcpy(s->text, "---");
            s->label.text(s->text);
            s->label.color(white());
        }
        turn_sections();
        m_graph.visible(m_has_graph);
        m_main.invalidate();
    }
    // The section labels go up or across, whichever lets both be bigger. They always go the same way
    void turn_sections() {
        gfx::fixed24_8 sizes[2];
        const uix::text_orientation ways[2] = {uix::text_orientation::vertical_up, uix::text_orientation::horizontal};
        for (int i = 0; i < 2; ++i) {
            for (section* s : {&m_top, &m_bottom}) {
                s->label.font_size(gfx::fixed24_8());
                s->label.text_orientation(ways[i]);
                const gfx::fixed24_8 size = s->label.actual_font_size();
                if (s == &m_top || size < sizes[i]) sizes[i] = size;
            }
        }
        // the same size, too
        const int way = sizes[0] < sizes[1] ? 1 : 0;
        for (section* s : {&m_top, &m_bottom}) {
            s->label.text_orientation(ways[way]);
            s->label.font_size(sizes[way]);
        }
    }
    // One value's unit, color, and where the unit goes. full: it's a new screen
    void set_entry(int index, bool beside, const response_screen_value_entry_t& r, bool full) {
        value_entry& e = entry(index);
        char suffix[sizeof(e.suffix)];
        char given[sizeof(r.suffix) + 1] = {};
        memcpy(given, r.suffix, sizeof(r.suffix));
        copy_label(suffix, sizeof(suffix), given);
        const bool changed = 0 != strcmp(suffix, e.suffix), moved = beside != e.unit.visible();
        memcpy(e.suffix, suffix, sizeof(suffix));
        if (full || moved) {
            e.label.bounds(beside ? e.narrow : e.wide);
            e.unit.visible(beside);
            e.size = gfx::fixed24_8();
        }
        if (full) {
            e.bar.value(0);
            e.has_value = false;
            strcpy(e.text, "---");
            show(e);
        }
        if (beside && (full || moved || changed)) e.unit.text(e.suffix);
        if (!full && e.has_value && (changed || moved)) {
            e.text[0] = '\0';
            format_value(e, e.shown);
        }
        const color_type c = to_color(r.color);
        e.bar.color(c);
        e.bar.back_color(m_is_monochrome ? black() : dimmed(c));
        set_line(index, c);
    }
    void set_section(section& s, const response_screen_entry_t& r) {
        char given[sizeof(r.label) + 1] = {}, text[sizeof(s.text)];
        memcpy(given, r.label, sizeof(r.label));
        copy_label(text, sizeof(text), given);
        s.label.color(to_color(r.color));
        if (0 == strcmp(text, s.text)) return;
        memcpy(s.text, text, sizeof(text));
        s.label.text(s.text);
    }
    void set_screen(const response_screen_t& r) {
        const bool full = m_needs_full || !m_is_populated || r.header.index != m_screen_index;
        m_screen_index = r.header.index;
        const response_screen_value_entry_t* const values[4] = {&r.top.value1, &r.top.value2, &r.bottom.value1, &r.bottom.value2};
        // Units go beside the values when any of them is longer than two characters, and
        // then all that are longer than one do
        size_t lengths[4];
        bool beside = false;
        for (int i = 0; i < 4; ++i) {
            char given[sizeof(values[i]->suffix) + 1] = {};
            memcpy(given, values[i]->suffix, sizeof(values[i]->suffix));
            lengths[i] = characters(given);
            beside = beside || lengths[i] > 2;
        }
        set_section(m_top, r.top);
        set_section(m_bottom, r.bottom);
        turn_sections();
        for (int i = 0; i < 4; ++i) {
            set_entry(i, beside && lengths[i] > 1, *values[i], full);
            entry(i).bar.gradient(!m_is_monochrome && (r.header.flags & (1 << i)) != 0);
        }
        if (full && !m_is_populated) clear_data();
        m_is_populated = true;
        m_needs_full = false;
    }
    void set_data(const response_data_t& r) {
        const response_value_t* const values[4] = {&r.top.value1, &r.top.value2, &r.bottom.value1, &r.bottom.value2};
        int16_t samples[4];
        for (int i = 0; i < 4; ++i) {
            value_entry& e = entry(i);
            float v = values[i]->scaled;
            v = isnan(v) || v < 0.f ? 0.f : v > 1.f ? 1.f : v;
            samples[i] = int16_t(v * 255);
            if (!e.has_value || roundf(values[i]->value * 1000) != roundf(e.shown * 1000)) format_value(e, values[i]->value);
            e.shown = values[i]->value;
            e.has_value = true;
            e.bar.value(v);
            if (e.bar.has_line()) e.bar.invalidate();  // its line scrolled
        }
        m_graph.add(samples);
    }

   public:
    // for the application
    void* user_ctx;

    // graph_alloc: the graph's memory, which is the most of it: PSRAM, if there is any.
    // alloc: what draws use, and what's kept between them. Internal RAM is best
    explicit espmon(gfx::allocator& graph_alloc = gfx::default_allocator(), gfx::allocator& alloc = gfx::default_allocator())
        : m_font_stream(monoxbold_data, sizeof(monoxbold_data)),
          m_decoder(m_font_stream),
          m_font(m_decoder),
          m_cache(alloc),
          m_glyphs(alloc, k_glyph_bytes),
          m_layouts(64, alloc),
          m_display(uix::size16(1, 1)),
          m_top(m_points, m_cache),
          m_bottom(m_points, m_cache),
          m_lines{{m_samples[0], espmon_ui::k_samples, line_color(0)}, {m_samples[1], espmon_ui::k_samples, line_color(1)}, {m_samples[2], espmon_ui::k_samples, line_color(2)}, {m_samples[3], espmon_ui::k_samples, line_color(3)}},
          m_size(0, 0),
          m_screen_index(-1),
          m_has_graph(true),
          m_is_monochrome(false),
          m_is_connected(false),
          m_is_populated(false),
          m_needs_full(true),
          user_ctx(nullptr) {
        (void)m_decoder.initialize();
        m_main.background_color(black());
        m_disconnected.background_color(black());
        for (section* s : {&m_top, &m_bottom}) {
            s->label.font(m_font);
            m_main.controls().push_back(s->label);
            for (value_entry* e : {&s->value1, &s->value2}) {
                e->label.font(m_font);
                e->label.color(white());
                e->label.text_justify(gfx::text_justify::center_right);
                e->label.layout_cache(&m_layouts);
                e->unit.font(m_font);
                e->unit.color(white());
                e->unit.text_orientation(uix::text_orientation::vertical_up);
                e->unit.visible(false);
                m_main.controls().push_back(e->label);
                m_main.controls().push_back(e->unit);
                m_main.controls().push_back(e->bar);
            }
        }
        m_graph.lines({&m_lines[0], &m_lines[1], &m_lines[2], &m_lines[3]});
        m_graph.range(0, 255);
        m_graph.background_color(black());
        m_graph.grid_color(color_type(128, 128, 128, 255));
        m_graph.cache_allocator(&graph_alloc);
        m_main.controls().push_back(m_graph);
        m_message.font(m_font);
        m_message.color(white());
        m_message.text("[ disconnected ]");
        m_disconnected.controls().push_back(m_message);
        m_display.draw_cache(&m_cache);
        m_display.glyph_cache(&m_glyphs);
        m_display.root(m_disconnected);
    }
    espmon(const espmon&) = delete;
    espmon& operator=(const espmon&) = delete;

    // the display, for its buffers, alignment, slice and state
    display_type& display() { return m_display; }
    const display_type& display() const { return m_display; }

    bool is_screen_populated() const { return m_is_populated; }
    int8_t screen_index() const { return m_screen_index; }
    bool has_graph() const { return m_has_graph; }
    void has_graph(bool value) {
        if (value == m_has_graph) return;
        m_has_graph = value;
        place_all();
    }
    bool is_monochrome() const { return m_is_monochrome; }
    void is_monochrome(bool value) {
        if (value == m_is_monochrome) return;
        m_is_monochrome = value;
        reset();
    }
    // the bytes that the graph has, or 0 if it hasn't been drawn or there weren't enough
    size_t graph_bytes() const { return m_graph.cache_size(); }
    espmon_hit hit_test(uix::spoint16 pt) const {
        for (size_t i = 0; i < k_hits - (m_has_graph ? 0 : 1); ++i)
            if (m_hits[i].intersects(pt)) return espmon_hit(i);
        return espmon_hit::none;
    }
    uix::size16 dimensions() const { return m_size; }
    // invalid_state while the panel has a buffer: refresh() until display().flushing() is false
    uix::uix_result dimensions(uix::size16 value) {
        if (value == m_size) return uix::uix_result::success;
        const uix::uix_result r = m_display.dimensions(value);
        if (r != uix::uix_result::success) return r;
        m_size = value;
        m_disconnected.bounds(srect16(m_display.bounds()));
        m_main.bounds(srect16(m_display.bounds()));
        m_glyphs.clear();
        place_all();
        return r;
    }
    // hears of touches: hit_test(e.location) says on what
    void on_event_callback(uix::control_base::on_event_callback_type callback, void* state = nullptr) {
        m_main.on_event_callback(callback, state);
        m_disconnected.on_event_callback(callback, state);
    }
    void set_flush_callback(uix::display_base::on_flush_callback_type callback, void* state = nullptr) { m_display.on_flush_callback(callback, state); }
    uix::uix_result set_transfer(uix::update_mode mode, void* buffer1, size_t size, void* buffer2 = nullptr, void* buffer3 = nullptr) { return m_display.buffers(mode, size, buffer1, buffer2, buffer3); }
    // (it can be called in an interrupt)
    GFX_FORCE_INLINE void transfer_complete() { m_display.flush_complete(); }
    void initialize() { disconnect(); }
    void disconnect() {
        m_is_connected = false;
        m_display.root(m_disconnected);
    }
    bool connected() const { return m_is_connected; }
    // Draws and sends what it can without waiting, and returns. full: false to flush once at most
    void refresh(bool full = true) { (void)m_display.update(full); }
    bool is_dirty() const { return m_display.dirty(); }
    // marks all of it to be drawn again
    void invalidate() { m_display.invalidate(); }
    void clear_data() {
        m_graph.clear_data();
        for (int i = 0; i < 4; ++i) {
            value_entry& e = entry(i);
            e.has_value = false;
            if (e.bar.has_line()) e.bar.invalidate();
        }
        // the host clears before every new screen, so the next one's new, whatever its index
        m_needs_full = true;
    }
    void accept_packet(command_t cmd, const response_t& resp, bool refresh_now = true) {
        if (!m_is_connected) {
            m_is_connected = true;
            m_is_populated = false;
            m_display.root(m_main);
        }
        switch (cmd) {
            case CMD_SCREEN: set_screen(resp.screen); break;
            case CMD_DATA: set_data(resp.data); break;
            case CMD_CLEAR: clear_data(); break;
            default: break;
        }
        if (refresh_now) refresh();
    }
};
