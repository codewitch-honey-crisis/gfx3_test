// The designer's surface. It's uix, on a display that's in memory, with a C interface that the
// page calls (src/designer/engine.js). The page has the project: this only has what's needed to
// draw it, and is made again from the project whenever that changes.
//
// A control's settings have the names that they have in uix, and are sent as text, so that there's
// no list of numbers to keep the same in two languages.
#include <math.h>
#include <string.h>

#include <gfx.hpp>
#include <map>
#include <memory>
#include <string>
#include <type_traits>
#include <uix.hpp>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define EXPORT extern "C" EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT extern "C"
#endif

using pixel = DESIGNER_PIXEL;
// An indexed format has a palette that the page fills in
template <typename PixelType, bool Indexed>
struct palette_for {
    using type = gfx::palette_none<PixelType>;
};
template <typename PixelType>
struct palette_for<PixelType, true> {
    using type = gfx::palette<PixelType, gfx::rgb_pixel<24>>;
};
using palette = typename palette_for<pixel, pixel::is_indexed>::type;
using display = uix::display<pixel, palette>;
using surface = typename display::surface_type;
// red, green, blue, alpha in memory, as a canvas has it
using canvas_pixel = gfx::rgba_pixel<32, gfx::endian::big>;
using std::string;

namespace {
// (an if constexpr only leaves out what depends on a template's arguments, so these are templates)
template <typename PixelType, typename PaletteType>
canvas_pixel to_canvas(PixelType px, const PaletteType& colors) {
    if constexpr (PixelType::is_indexed) {
        gfx::rgb_pixel<24> color;
        (void)colors.map(px, &color);
        return gfx::convert<canvas_pixel>(color);
    } else return (void)colors, gfx::convert<canvas_pixel>(px);
}
template <typename PaletteType>
void set_palette(PaletteType& colors, int index, uint32_t rgba) {
    if constexpr (PaletteType::pixel_type::is_indexed) {
        if (index >= 0 && index < int(PaletteType::size))
            (void)colors.map(PaletteType::pixel_type::from_logical(typename PaletteType::pixel_type::int_type(index)), gfx::rgb_pixel<24>(uint8_t(rgba >> 24), uint8_t(rgba >> 16), uint8_t(rgba >> 8)));
    }
    (void)colors, (void)index, (void)rgba;
}
bool is(const char* a, const char* b) { return strcmp(a, b) == 0; }
uix::uix_pixel to_color(uint32_t rgba) { return uix::uix_pixel(uint8_t(rgba >> 24), uint8_t(rgba >> 16), uint8_t(rgba >> 8), uint8_t(rgba)); }

// ---- what's been imported ----
struct font_asset {
    std::vector<uint8_t> data;
    std::unique_ptr<gfx::const_buffer_stream> stream;
    std::unique_ptr<gfx::ttf_font_decoder> ttf;
    std::unique_ptr<gfx::vlw_font_decoder> vlw;
    std::unique_ptr<gfx::win_font_decoder> win;
    std::shared_ptr<uix::font> face;  // (shared, as that remembers which kind it is)
};
struct image_asset {
    std::vector<uint8_t> data;
    std::unique_ptr<gfx::const_buffer_stream> stream;
    std::unique_ptr<gfx::png_image_decoder> png;
    std::unique_ptr<gfx::jpg_image_decoder> jpg;
    std::unique_ptr<gfx::svg_image_decoder> svg;
    std::unique_ptr<gfx::tvg_image_decoder> tvg;
    std::shared_ptr<uix::image> picture;
};
struct icon_asset {
    std::vector<uint8_t> data;
    gfx::size16 size;
    int bits;
};
std::map<int, font_asset> fonts;
std::map<int, image_asset> images;
std::map<int, icon_asset> icons;

// ---- paints. A gradient's stops have to last as long as what uses them ----
std::vector<std::unique_ptr<uix::uix_stop[]>> stops_in_use;
struct paint_value {
    int count;  // 0 for none, 1 for a color
    uix::gradient_fit fit;
    const uint32_t* colors;
    const int32_t* offsets;  // in thousandths
};
template <typename Set>
void with_paint(const paint_value& v, const Set& set) {
    if (v.count == 0) return set(uix::uix_paint());
    if (v.count == 1) return set(uix::uix_paint(to_color(v.colors[0])));
    const auto make = [&](auto count) {
        constexpr size_t n = decltype(count)::value;
        using array = uix::uix_stop[n];
        stops_in_use.emplace_back(new uix::uix_stop[n]);
        uix::uix_stop* const stops = stops_in_use.back().get();
        for (size_t i = 0; i < n; ++i) stops[i] = uix::uix_stop{float(v.offsets[i]) / 1000.0f, to_color(v.colors[i])};
        set(uix::uix_paint(*reinterpret_cast<const array*>(stops), v.fit));
    };
    switch (v.count) {
        case 2: return make(std::integral_constant<size_t, 2>());
        case 3: return make(std::integral_constant<size_t, 3>());
        case 4: return make(std::integral_constant<size_t, 4>());
        case 5: return make(std::integral_constant<size_t, 5>());
        default: return make(std::integral_constant<size_t, 6>());
    }
}

// ---- the display ----
struct engine {
    int width, height;
    palette colors;
    display screen;
    std::vector<uint8_t> frame;
    std::vector<uint8_t> canvas;
    bool drawn = false;
    gfx::font_glyph_cache glyphs;
    // (as the generated code has. Lines come out a little different without one)
    gfx::static_draw_cache<16384> scratch;
    uix::panel<surface> nothing;
    int x = 0, y = 0;
    bool down = false, over = false;
    uix::key_data keys{};
    uix::pointer_input pointer;
    uix::key_input keyboard;

    static const palette* palette_of(const palette& p) {
        if constexpr (pixel::is_indexed) return &p;
        else return nullptr;
    }
    engine(int w, int h)
        : width(w), height(h), screen(gfx::size16(uint16_t(w), uint16_t(h)), palette_of(colors)), frame((size_t(w) * h * pixel::bit_depth + 7) / 8 + 8), canvas(size_t(w) * h * 4),
          pointer([](uix::pointer_data& data, void* state) {
              const engine& e = *static_cast<engine*>(state);
              if (e.down) data.add(e.x, e.y);
              else if (e.over) data.hover(e.x, e.y);
          }, this),
          keyboard([](uix::key_data& data, void* state) {
              engine& e = *static_cast<engine*>(state);
              data = e.keys;
              e.keys = uix::key_data{};
          }, this) {
        (void)screen.buffers(uix::update_mode::direct, (size_t(w) * h * pixel::bit_depth + 7) / 8, frame.data());
        screen.slice(uint32_t(w) * h);
        screen.on_flush_callback([](const uix::flush_info& info, void* state) {
            engine& e = *static_cast<engine*>(state);
            e.show(info.drawn);
            e.screen.flush_complete();
        }, this);
        screen.glyph_cache(&glyphs);
        screen.draw_cache(&scratch);
        screen.add(pointer);
        screen.add(keyboard);
        screen.root(nothing);
    }
    // turns what was drawn into what a canvas takes
    void show(const gfx::rect16& r) {
        const gfx::const_bitmap<pixel, palette> from(gfx::size16(uint16_t(width), uint16_t(height)), frame.data(), palette_of(colors));
        for (int row = r.y1; row <= r.y2; ++row) {
            canvas_pixel* to = reinterpret_cast<canvas_pixel*>(canvas.data()) + size_t(row) * width + r.x1;
            for (int column = r.x1; column <= r.x2; ++column) {
                pixel px;
                (void)from.point(gfx::point16(uint16_t(column), uint16_t(row)), &px);
                *to++ = to_canvas(px, colors);
            }
        }
        drawn = true;
    }
};
std::unique_ptr<engine> now_showing;

// ---- events, for the page to collect ----
struct event_record {
    int32_t id, type, value;
};
std::vector<event_record> events;

// ---- controls ----
template <template <typename...> class ControlType>
using on_surface = ControlType<surface>;

// Whether a control has a setting is worked out from whether the call compiles
#define HAS(name, call)                                                                    \
    template <typename C, typename = void>                                                 \
    struct has_##name : std::false_type {};                                                \
    template <typename C>                                                                  \
    struct has_##name<C, std::void_t<decltype(std::declval<C&>().call)>> : std::true_type {};
HAS(text, text((const char*)nullptr))
HAS(font, font(std::declval<const uix::font&>()))
HAS(font_size, font_size(uix::coord(1)))
HAS(autosize, autosize(true))
HAS(text_wrap, text_wrap(uix::text_wrap::none))
HAS(justify, text_justify(uix::text_justify::center))
HAS(text_orientation, text_orientation(uix::text_orientation::horizontal))
HAS(margins, margins(uix::smargins16(0, 0, 0, 0)))
HAS(orientation, orientation(uix::uix_orientation::vertical))
HAS(range, range(0, 1))
HAS(value, value(1))
HAS(step, step(1))
HAS(angles, angles(uix::angle(1), uix::angle(1)))
HAS(marks, marks(uint8_t(1)))
HAS(line_width, line_width(uix::coord(1)))
HAS(pointer, pointer(uix::gauge_pointer::arc))
HAS(framed, framed(true))
HAS(fit, fit(uix::image_fit::none))
HAS(image, image((const uix::image*)nullptr))
HAS(rotation, rotation(uix::rotation::none))
HAS(level, level(uint8_t(1)))
HAS(grid, grid(uint8_t(1), uint8_t(1)))
HAS(rows, rows(uint8_t(1)))
HAS(hint, hint((const char*)nullptr))
HAS(selected, selected(1))
HAS(margin, margin(int16_t(1)))
HAS(paint_color, color(std::declval<const uix::uix_paint&>()))
HAS(paint_background, background(std::declval<const uix::uix_paint&>()))
HAS(background_color, background_color(uix::uix_pixel()))
HAS(scroll_ways, scroll_ways(true, true))
HAS(side_icon, icon(std::declval<const gfx::const_bitmap<gfx::alpha_pixel<4>>&>(), uix::icon_side::left, int16_t(1)))
HAS(items, items((const char* const*)nullptr, size_t(1)))
#undef HAS

template <typename C>
constexpr bool is_graph = std::is_same_v<C, uix::graph<surface>>;
template <typename C>
constexpr bool is_drop_down = std::is_same_v<C, uix::drop_down<surface>>;
template <typename C>
constexpr bool is_qr = std::is_same_v<C, uix::qr_code<surface>>;
template <typename C>
constexpr bool is_barcode = std::is_same_v<C, uix::barcode<surface>>;
template <typename C>
constexpr bool is_icon_box = std::is_same_v<C, uix::icon_box<surface>>;
template <typename C>
constexpr bool is_battery = std::is_same_v<C, uix::battery<surface>>;
template <typename C>
constexpr bool is_painter = std::is_same_v<C, uix::painter<surface>>;
template <typename C>
constexpr bool is_list = std::is_same_v<C, uix::list<surface>>;
template <typename C>
constexpr bool is_image_box = std::is_same_v<C, uix::image_box<surface>>;
template <typename C>
constexpr bool is_range = std::is_base_of_v<uix::range_control<surface>, C>;

struct item {
    int id = 0;
    virtual ~item() = default;
    virtual uix::control<surface>& base() = 0;
    virtual uix::panel<surface>* panel() = 0;
    virtual int number(const char* name, const int32_t* v) = 0;
    virtual int text(const char* name, const char* v) = 0;
    virtual int paint(const char* name, const paint_value& v) = 0;
    virtual int asset(const char* name, int id) = 0;
    virtual void finish() {}
    virtual int value() const { return 0; }
    virtual void scroll(int, int) {}
};

template <typename C>
struct item_of final : item {
    C control;
    string words;                    // what the control points at, and doesn't copy
    std::vector<string> rows;
    std::vector<const char*> row_pointers;
    std::vector<std::unique_ptr<uix::graph_line>> lines;
    uix::icon_side side = uix::icon_side::left;
    int gap = 4, icon = 0;
    uix::qr_correction correction = uix::qr_correction::medium;
    uix::barcode_type code = uix::barcode_type::code128;

    ~item_of() override {
        if constexpr (is_graph<C>) control.lines(empty_lines());
    }
    // (a graph's lines have to outlast it, or be taken out of it)
    static auto& empty_lines() {
        static uix::graph_line none(uint16_t(0), uix::uix_pixel(0, 0, 0, 0));
        static uix::graph_line* const list[1] = {&none};
        return list;
    }
    uix::control<surface>& base() override { return control; }
    uix::panel<surface>* panel() override {
        if constexpr (std::is_base_of_v<uix::panel<surface>, C>) return &control;
        else return nullptr;
    }
    int value() const override {
        if constexpr (is_range<C> || std::is_same_v<C, uix::switch_control<surface>>) return int(control.value());
        else if constexpr (has_selected<C>::value) return int(control.selected());
        else return 0;
    }
    void scroll(int x, int y) override {
        if constexpr (std::is_base_of_v<uix::scroll_area, C>) control.scroll_to(x, y, false);
        (void)x, (void)y;
    }
    // the bitmap's type has how many bits a pixel of it is
    template <typename Use>
    static void with_icon(int id, const Use& use) {
        const auto at = icons.find(id);
        if (at == icons.end()) return;
        const icon_asset& a = at->second;
        switch (a.bits) {
            case 1: return use(gfx::const_bitmap<gfx::alpha_pixel<1>>(a.size, a.data.data()));
            case 2: return use(gfx::const_bitmap<gfx::alpha_pixel<2>>(a.size, a.data.data()));
            case 4: return use(gfx::const_bitmap<gfx::alpha_pixel<4>>(a.size, a.data.data()));
            default: return use(gfx::const_bitmap<gfx::alpha_pixel<8>>(a.size, a.data.data()));
        }
    }
    // what has to wait until everything else has been set
    void finish() override {
        if constexpr (has_side_icon<C>::value) {
            if (icon != 0) with_icon(icon, [&](const auto& b) { control.icon(b, side, int16_t(gap)); });
        }
    }
    int number(const char* name, const int32_t* v) override {
        if (is(name, "visible")) return control.visible(v[0] != 0), 1;
        if (is(name, "enabled")) return control.enabled(v[0] != 0), 1;
        if (is(name, "touchable")) return control.touchable(v[0] != 0), 1;
        if (is(name, "focusable")) return control.focusable(v[0] != 0), 1;
        if constexpr (has_font_size<C>::value)
            if (is(name, "font_size")) return control.font_size(uix::coord(v[0])), 1;
        if constexpr (has_autosize<C>::value)
            if (is(name, "autosize")) return control.autosize(v[0] != 0), 1;
        if constexpr (has_text_wrap<C>::value)
            if (is(name, "text_wrap")) return control.text_wrap(uix::text_wrap(v[0])), 1;
        if constexpr (has_justify<C>::value)
            if (is(name, "text_justify")) return control.text_justify(uix::text_justify(v[0])), 1;
        if constexpr (has_text_orientation<C>::value)
            if (is(name, "text_orientation")) return control.text_orientation(uix::text_orientation(v[0])), 1;
        if constexpr (has_margins<C>::value)
            if (is(name, "margins")) return control.margins(uix::smargins16(int16_t(v[0]), int16_t(v[1]), int16_t(v[2]), int16_t(v[3]))), 1;
        if constexpr (has_side_icon<C>::value) {
            if (is(name, "icon_side")) return side = uix::icon_side(v[0]), 1;
            if (is(name, "icon_gap")) return gap = v[0], 1;
        }
        if constexpr (has_orientation<C>::value)
            if (is(name, "orientation")) return control.orientation(uix::uix_orientation(v[0])), 1;
        if constexpr (is_range<C> || is_graph<C>)
            if (is(name, "range")) {
                if constexpr (is_graph<C>) control.range(int16_t(v[0]), int16_t(v[1]));
                else control.range(v[0], v[1]);
                return 1;
            }
        if constexpr (has_step<C>::value)
            if (is(name, "step")) return control.step(v[0]), 1;
        if constexpr (has_value<C>::value)
            if (is(name, "value")) return control.value(v[0]), 1;
        if constexpr (has_angles<C>::value)
            if (is(name, "angles")) return control.angles(uix::angle(v[0]), uix::angle(v[1])), 1;
        if constexpr (has_marks<C>::value)
            if (is(name, "marks")) return control.marks(uint8_t(v[0])), 1;
        if constexpr (has_line_width<C>::value)
            if (is(name, "line_width")) return control.line_width(uix::coord(v[0])), 1;
        if constexpr (has_pointer<C>::value)
            if (is(name, "pointer")) return control.pointer(uix::gauge_pointer(v[0])), 1;
        if constexpr (has_framed<C>::value)
            if (is(name, "framed")) return control.framed(v[0] != 0), 1;
        if constexpr (has_fit<C>::value)
            if (is(name, "fit")) return control.fit(uix::image_fit(v[0])), 1;
        if constexpr (has_rotation<C>::value)
            if (is(name, "rotation")) return control.rotation(uix::rotation(v[0])), 1;
        if constexpr (is_battery<C>) {
            if (is(name, "level")) return control.level(uint8_t(v[0])), 1;
            if (is(name, "low_level")) return control.low_level(uint8_t(v[0])), 1;
            if (is(name, "charging")) return control.charging(v[0] != 0), 1;
        }
        if constexpr (is_graph<C>)
            if (is(name, "grid")) return control.grid(uint8_t(v[0]), uint8_t(v[1])), 1;
        if constexpr (is_drop_down<C>)
            if (is(name, "rows")) return control.rows(uint8_t(v[0])), 1;
        if constexpr (is_drop_down<C> || is_list<C>) {
            if (is(name, "selected")) return control.selected(v[0]), 1;
            if (is(name, "row_height")) return the_list().row_height(v[0]), 1;
            if (is(name, "list_font_size")) return the_list().font_size(uix::coord(v[0])), 1;
        }
        if constexpr (is_list<C>) {
            if (is(name, "selectable")) return control.selectable(v[0] != 0), 1;
            if (is(name, "lines")) return control.lines(v[0] != 0), 1;
        }
        if constexpr (has_margin<C>::value)
            if (is(name, "margin")) return control.margin(int16_t(v[0])), 1;
        if constexpr (has_scroll_ways<C>::value)
            if (is(name, "scroll_ways")) return control.scroll_ways(v[0] != 0, v[1] != 0), 1;
        if constexpr (is_qr<C>)
            if (is(name, "correction")) return correction = uix::qr_correction(v[0]), 1;
        if constexpr (is_barcode<C>)
            if (is(name, "type")) return code = uix::barcode_type(v[0]), 1;
        if constexpr (is_painter<C>)
            if (is(name, "opaque")) return 1;
        return 0;
    }
    auto& the_list() {
        if constexpr (is_drop_down<C>) return control.items();
        else return control;
    }
    // 1 if it took it, 0 if there's no such setting, and -1 if what it was given is no good
    int text(const char* name, const char* v) override {
        if (is(name, "text")) {
            if constexpr (is_qr<C>) return control.text(v, correction) == uix::uix_result::success ? 1 : -1;
            else if constexpr (is_barcode<C>) return control.text(v, code) == uix::uix_result::success ? 1 : -1;
            else if constexpr (has_text<C>::value) {
                words = v;
                control.text(words.c_str());
                return 1;
            }
        }
        if constexpr (is_drop_down<C>)
            if (is(name, "hint")) {
                words = v;
                control.hint(words.c_str());
                return 1;
            }
        if constexpr (is_drop_down<C> || is_list<C>)
            if (is(name, "items")) {
                rows.clear();
                row_pointers.clear();
                for (const char* p = v; *p != 0;) {
                    const char* const end = strchr(p, '\n');
                    rows.emplace_back(p, end != nullptr ? size_t(end - p) : strlen(p));
                    if (end == nullptr) break;
                    p = end + 1;
                }
                for (const string& s : rows) row_pointers.push_back(s.c_str());
                the_list().items(row_pointers.data(), row_pointers.size());
                return 1;
            }
        return 0;
    }
    int paint(const char* name, const paint_value& v) override {
        // (a graph's lines come as their colors, with how many samples each holds as the offsets)
        if constexpr (is_graph<C>)
            if (is(name, "lines")) return make_lines(v), 1;
        const uix::uix_pixel color = v.count > 0 ? to_color(v.colors[0]) : uix::uix_pixel(0, 0, 0, 0);
        if (is(name, "color")) {
            if constexpr (has_paint_color<C>::value && !is_qr<C> && !is_barcode<C>) {
                with_paint(v, [&](const uix::uix_paint& p) { control.color(p); });
                return 1;
            } else if constexpr (is_qr<C> || is_barcode<C>) return control.color(color), 1;
        }
        if constexpr (has_paint_background<C>::value)
            if (is(name, "background")) {
                with_paint(v, [&](const uix::uix_paint& p) { control.background(p); });
                return 1;
            }
        if constexpr (has_background_color<C>::value)
            if (is(name, "background_color")) return control.background_color(color), 1;
        if constexpr (is_graph<C>)
            if (is(name, "grid_color")) return control.grid_color(color), 1;
        if constexpr (is_battery<C>)
            if (is(name, "low_color")) return control.low_color(color), 1;
        return 0;
    }
    void make_lines(const paint_value& v) {
        if constexpr (is_graph<C>) {
            std::vector<std::unique_ptr<uix::graph_line>> made;
            for (int i = 0; i < v.count; ++i) made.emplace_back(new uix::graph_line(uint16_t(v.offsets[i]), to_color(v.colors[i])));
            // (lines() wants an array)
            uix::graph_line* list[4] = {};
            for (int i = 0; i < v.count && i < 4; ++i) list[i] = made[size_t(i)].get();
            const auto put = [&](auto count) {
                uix::graph_line* few[decltype(count)::value];
                for (size_t i = 0; i < decltype(count)::value; ++i) few[i] = list[i];
                control.lines(few);
            };
            switch (v.count) {
                case 0: control.lines(empty_lines()); break;
                case 1: put(std::integral_constant<size_t, 1>()); break;
                case 2: put(std::integral_constant<size_t, 2>()); break;
                case 3: put(std::integral_constant<size_t, 3>()); break;
                default: put(std::integral_constant<size_t, 4>()); break;
            }
            lines = std::move(made);
        }
        (void)v;
    }
    // something to look at, as there aren't any samples until the application has some
    void sample(int from, int count) {
        if constexpr (is_graph<C>) {
            const float middle = (float(control.minimum()) + float(control.maximum())) / 2, reach = (float(control.maximum()) - float(control.minimum())) / 2;
            for (int i = from; i < from + count; ++i) {
                int16_t values[4];
                for (int j = 0; j < 4; ++j) values[j] = int16_t(middle + reach * (0.45f * sinf(float(i) * 0.09f * float(j + 1) + float(j) * 2) + 0.25f * sinf(float(i) * 0.31f + float(j))));
                control.add(values, lines.size() > 4 ? 4 : lines.size());
            }
        }
        (void)from, (void)count;
    }
    int asset(const char* name, int id) override {
        if constexpr (is_drop_down<C> || has_font<C>::value)
            if (is(name, "font")) {
                const auto at = fonts.find(id);
                if (at == fonts.end()) return -1;
                if constexpr (is_drop_down<C>) control.items().font(*at->second.face);
                else control.font(*at->second.face);
                return 1;
            }
        if constexpr (has_side_icon<C>::value)
            if (is(name, "icon")) return icon = id, 1;
        if constexpr (is_icon_box<C>)
            if (is(name, "icon")) return with_icon(id, [&](const auto& b) { control.icon(b); }), 1;
        if constexpr (is_image_box<C>)
            if (is(name, "image")) {
                const auto at = images.find(id);
                if (at == images.end()) return -1;
                control.image(at->second.picture.get());
                return 1;
            }
        return 0;
    }
};
std::map<int, std::unique_ptr<item>> items;
std::map<int, std::unique_ptr<uix::control_theme>> themes;

item* find(int id) {
    const auto at = items.find(id);
    return at == items.end() ? nullptr : at->second.get();
}
item* make(const char* type) {
    if (is(type, "panel")) return new item_of<uix::panel<surface>>();
    if (is(type, "scroll_panel")) return new item_of<uix::scroll_panel<surface>>();
    if (is(type, "label")) return new item_of<uix::label<surface>>();
    if (is(type, "button")) return new item_of<uix::button<surface>>();
    if (is(type, "slider")) return new item_of<uix::slider<surface>>();
    if (is(type, "progress_bar")) return new item_of<uix::progress_bar<surface>>();
    if (is(type, "knob")) return new item_of<uix::knob<surface>>();
    if (is(type, "gauge")) return new item_of<uix::gauge<surface>>();
    if (is(type, "switch_control")) return new item_of<uix::switch_control<surface>>();
    if (is(type, "image_box")) return new item_of<uix::image_box<surface>>();
    if (is(type, "icon_box")) return new item_of<uix::icon_box<surface>>();
    if (is(type, "battery")) return new item_of<uix::battery<surface>>();
    if (is(type, "graph")) return new item_of<uix::graph<surface>>();
    if (is(type, "qr_code")) return new item_of<uix::qr_code<surface>>();
    if (is(type, "barcode")) return new item_of<uix::barcode<surface>>();
    if (is(type, "list")) return new item_of<uix::list<surface>>();
    if (is(type, "drop_down")) return new item_of<uix::drop_down<surface>>();
    if (is(type, "painter")) {
        auto* const p = new item_of<uix::painter<surface>>();
        // what the application will paint isn't known here, so it's a box with a cross in it
        p->control.on_paint_callback([](surface& to, const uix::paint_context& context, void* state) {
            const auto& c = *static_cast<uix::painter<surface>*>(state);
            const uix::srect16 all(uix::spoint16(0, 0), c.dimensions());
            const gfx::rgb_pixel<24> color = gfx::convert<gfx::rgb_pixel<24>>(c.style().border.color());
            (void)gfx::draw::fast_rectangle(to, all, color, context.clip);
            (void)gfx::draw::fast_line(to, all, color, context.clip);
            (void)gfx::draw::fast_line(to, uix::srect16(all.x1, all.y2, all.x2, all.y1), color, context.clip);
        }, &p->control);
        return p;
    }
    return nullptr;
}
}  // namespace

// ---- the display ----
EXPORT void uix_clear();
/// Makes the display, and gives back its pixels: 4 bytes each, as a canvas has them
EXPORT uint8_t* uix_start(int width, int height) {
    if (now_showing) uix_clear();
    now_showing.reset();
    // (another project's can have the same numbers)
    fonts.clear();
    images.clear();
    icons.clear();
    now_showing.reset(new engine(width, height));
    return now_showing->canvas.data();
}
EXPORT void uix_palette(int index, uint32_t rgba) {
    set_palette(now_showing->colors, index, rgba);
    now_showing->screen.invalidate();
}
/// Draws what has to be. Returns 1 if anything was, and 2 if there's more to come (it's scrolling, say)
EXPORT int uix_update() {
    engine& e = *now_showing;
    e.drawn = false;
    (void)e.screen.update();
    return (e.drawn ? 1 : 0) | (e.screen.state() == uix::update_state::busy ? 2 : 0);
}
/// Takes away the controls and the themes. What's been imported stays
EXPORT void uix_clear() {
    now_showing->screen.root(now_showing->nothing);
    for (auto& i : items)
        if (uix::panel<surface>* const p = i.second->panel()) p->controls().clear();
    items.clear();
    themes.clear();
    stops_in_use.clear();
    events.clear();
}
EXPORT int uix_add(int id, const char* type, int parent) {
    item* const made = make(type);
    if (made == nullptr) return 0;
    made->id = id;
    items[id].reset(made);
    item* const in = find(parent);
    if (in != nullptr && in->panel() != nullptr) in->panel()->controls().push_back(made->base());
    made->base().on_event_callback([](const uix::event& e, uix::control_base& sender, void* state) {
        // (each control only reports its own. What it's in would get the same one again)
        if (e.target == &sender && e.type != uix::event_type::move && events.size() < 256) {
            const item& i = *static_cast<item*>(state);
            events.push_back({i.id, int32_t(e.type), i.value()});
        }
        return false;
    }, made);
    return 1;
}
EXPORT void uix_root(int id) {
    item* const i = find(id);
    now_showing->screen.root(i != nullptr && i->panel() != nullptr ? *i->panel() : now_showing->nothing);
    now_showing->screen.invalidate();
}
EXPORT void uix_bounds(int id, int x, int y, int width, int height) {
    if (item* const i = find(id)) i->base().bounds(uix::srect16(int16_t(x), int16_t(y), int16_t(x + width - 1), int16_t(y + height - 1)));
}
/// Where a control is now: a label that's the size of its text sets its own. Four numbers
EXPORT const int32_t* uix_get_bounds(int id) {
    static int32_t out[4];
    if (item* const i = find(id)) {
        const uix::srect16& b = i->base().bounds();
        out[0] = b.x1, out[1] = b.y1, out[2] = b.x2 - b.x1 + 1, out[3] = b.y2 - b.y1 + 1;
    }
    return out;
}
EXPORT int uix_number(int id, const char* name, int a, int b, int c, int d) {
    item* const i = find(id);
    const int32_t v[4] = {a, b, c, d};
    return i != nullptr ? i->number(name, v) : 0;
}
EXPORT int uix_text(int id, const char* name, const char* value) {
    item* const i = find(id);
    return i != nullptr ? i->text(name, value) : 0;
}
EXPORT int uix_paint_value(int id, const char* name, int count, int fit, const uint32_t* colors, const int32_t* offsets) {
    item* const i = find(id);
    return i != nullptr ? i->paint(name, paint_value{count, uix::gradient_fit(fit), colors, offsets}) : 0;
}
EXPORT int uix_asset(int id, const char* name, int asset) {
    item* const i = find(id);
    return i != nullptr ? i->asset(name, asset) : 0;
}
EXPORT void uix_finish(int id) {
    if (item* const i = find(id)) i->finish();
}
EXPORT void uix_scroll(int id, int x, int y) {
    if (item* const i = find(id)) i->scroll(x, y);
}
EXPORT void uix_samples(int id, int from, int count) {
    if (item* const i = find(id))
        if (auto* const g = dynamic_cast<item_of<uix::graph<surface>>*>(i)) g->sample(from, count);
}

// ---- themes ----
/// Makes a theme. base is 0 for default_theme, or 1 for light_theme
EXPORT void uix_theme(int id, int base) { themes[id].reset(new uix::control_theme(base == 1 ? uix::light_theme : uix::default_theme)); }
EXPORT int uix_style(int id, int state, const char* name, int a, int b) {
    const auto at = themes.find(id);
    if (at == themes.end()) return 0;
    uix::control_theme& t = *at->second;
    uix::control_style* const all[] = {&t.normal, &t.pressed, &t.disabled, &t.focused, &t.hovered};
    uix::control_style& whole = *all[state];
    const bool handle = strncmp(name, "handle.", 7) == 0;
    uix::box_style& s = handle ? whole.handle : static_cast<uix::box_style&>(whole);
    if (handle) name += 7;
    if (is(name, "border_width")) return s.border_width = uint8_t(a), 1;
    if (is(name, "radius")) return s.radius = uint8_t(a), 1;
    if (is(name, "track_radius")) return whole.track_radius = uint8_t(a), 1;
    if (is(name, "shadow_color")) return s.shadow_color = to_color(uint32_t(a)), 1;
    if (is(name, "shadow.offset")) return s.shadow.offset = uix::coord_point(uix::coord(a), uix::coord(b)), 1;
    if (is(name, "shadow.blur")) return s.shadow.blur = uix::coord(a), 1;
    if (is(name, "shadow.spread")) return s.shadow.spread = uix::coord(a), 1;
    if (is(name, "shadow.inset")) return s.shadow.inset = a != 0, 1;
    return 0;
}
EXPORT int uix_style_paint(int id, int state, const char* name, int count, int fit, const uint32_t* colors, const int32_t* offsets) {
    const auto at = themes.find(id);
    if (at == themes.end()) return 0;
    uix::control_theme& t = *at->second;
    uix::control_style* const all[] = {&t.normal, &t.pressed, &t.disabled, &t.focused, &t.hovered};
    uix::control_style& s = *all[state];
    uix::uix_paint* const to = is(name, "background") ? &s.background : is(name, "border") ? &s.border : is(name, "foreground") ? &s.foreground
        : is(name, "accent") ? &s.accent : is(name, "handle.background") ? &s.handle.background : is(name, "handle.border") ? &s.handle.border : nullptr;
    if (to == nullptr) return 0;
    with_paint(paint_value{count, uix::gradient_fit(fit), colors, offsets}, [&](const uix::uix_paint& p) { *to = p; });
    return 1;
}
/// Gives a control a theme: one that was made, -1 for default_theme, -2 for light_theme, or 0 for whatever it's in to say
EXPORT void uix_use_theme(int id, int theme) {
    item* const i = find(id);
    if (i == nullptr) return;
    const auto at = themes.find(theme);
    i->base().theme(theme == -1 ? &uix::default_theme : theme == -2 ? &uix::light_theme : at != themes.end() ? at->second.get() : nullptr);
}

// ---- what's imported. These return 0, or the number of the gfx_result that it failed with ----
EXPORT int uix_font(int id, const char* kind, const uint8_t* data, int length) {
    if (fonts.count(id)) return 0;
    font_asset& f = fonts[id];
    f.data.assign(data, data + length);
    f.stream.reset(new gfx::const_buffer_stream(f.data.data(), f.data.size()));
    gfx::gfx_result r;
    if (is(kind, "ttf")) {
        f.ttf.reset(new gfx::ttf_font_decoder(*f.stream));
        r = f.ttf->initialize();
        f.face.reset(new gfx::vector_font(*f.ttf));
    } else if (is(kind, "vlw")) {
        f.vlw.reset(new gfx::vlw_font_decoder(*f.stream));
        r = f.vlw->initialize();
        f.face.reset(new gfx::raster_font(*f.vlw));
    } else {
        f.win.reset(new gfx::win_font_decoder(*f.stream));
        r = f.win->initialize();
        f.face.reset(new gfx::raster_font(*f.win));
    }
    if (r != gfx::gfx_result::success) fonts.erase(id);
    return int(r);
}
EXPORT int uix_image(int id, const char* kind, const uint8_t* data, int length) {
    if (images.count(id)) return 0;
    image_asset& m = images[id];
    m.data.assign(data, data + length);
    m.stream.reset(new gfx::const_buffer_stream(m.data.data(), m.data.size()));
    gfx::gfx_result r;
    if (is(kind, "png")) {
        m.png.reset(new gfx::png_image_decoder(*m.stream));
        r = m.png->initialize();
        m.picture.reset(new gfx::raster_image(*m.png));
    } else if (is(kind, "jpg")) {
        m.jpg.reset(new gfx::jpg_image_decoder(*m.stream));
        r = m.jpg->initialize();
        m.picture.reset(new gfx::raster_image(*m.jpg));
    } else if (is(kind, "svg")) {
        m.svg.reset(new gfx::svg_image_decoder(*m.stream));
        m.svg->enable_embedded_fonts();
        m.svg->enable_embedded_raster_fonts();
        m.svg->enable_embedded_images();
        r = m.svg->initialize();
        m.picture.reset(new gfx::vector_image(*m.svg));
    } else {
        m.tvg.reset(new gfx::tvg_image_decoder(*m.stream));
        r = m.tvg->initialize();
        m.picture.reset(new gfx::vector_image(*m.tvg));
    }
    if (r != gfx::gfx_result::success) images.erase(id);
    return int(r);
}
/// (An icon can change, when it's given another size)
EXPORT void uix_icon(int id, int width, int height, int bits, const uint8_t* data, int length) {
    icon_asset& a = icons[id];
    a.data.assign(data, data + length);
    a.size = gfx::size16(uint16_t(width), uint16_t(height));
    a.bits = bits;
}

// ---- using it ----
EXPORT void uix_pointer(int x, int y, int down, int over) {
    engine& e = *now_showing;
    e.x = x, e.y = y, e.down = down != 0, e.over = over != 0;
}
EXPORT void uix_key(int code, uint32_t character, int modifiers, int down) {
    uix::key_data& k = now_showing->keys;
    if (!down) (void)k.release(uix::key_code(code), character, uint8_t(modifiers));
    else if (character != 0) (void)k.type(character, uint8_t(modifiers));
    else (void)k.press(uix::key_code(code), uint8_t(modifiers));
}
EXPORT int uix_event_count() { return int(events.size()); }
/// Three numbers for each: the control, the event_type and the control's value
EXPORT const int32_t* uix_events() { return events.empty() ? nullptr : &events[0].id; }
EXPORT void uix_events_clear() { events.clear(); }
