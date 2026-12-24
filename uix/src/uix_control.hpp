#ifndef UIX_CONTROL_HPP
#define UIX_CONTROL_HPP
/// @file uix_control.hpp
/// Controls, and the panels that they're in.
#include <math.h>
#include <string.h>

#include "uix_core.hpp"
#include "uix_theme.hpp"

namespace uix {
class display_base;
class container_base;
class control_base;
class pointer_input;
class scroll_area;

/// @brief What's happened to a control.
enum struct event_type : uint8_t {
    /// @brief Something came down on it.
    press,
    /// @brief That moved. It can be outside of the control now: it still belongs to it.
    move,
    /// @brief That was lifted, inside the control or not.
    release,
    /// @brief That was taken away from it: by a panel that's begun to scroll, or because the control was
    /// hidden, disabled or taken off the display. There's no release or click for it.
    cancel,
    /// @brief It was pressed, and what pressed it was lifted inside of it. Sliding off and back
    /// again still counts. With more than one contact on it, it's when the last is lifted.
    click,
    /// @brief The user changed its value.
    value_changed
};
/// @brief Something that's happened to a control.
///
/// An event goes to the control, and then to each one that it's in, until a handler says that it's
/// been handled. So one handler on a panel can serve everything in it.
struct event final {
    /// @brief What happened.
    event_type type;
    /// @brief Which contact it was, for pointer. Each has its own events.
    uint8_t contact;
    /// @brief The control that it happened to.
    control_base* target;
    /// @brief The device, or null if it wasn't one. It has all of the contacts, for a control that uses several.
    pointer_input* pointer;
    /// @brief Where, in the display's coordinates. control_base::to_local() has it in a control's.
    spoint16 location;
    /// @brief When, by the display's clock, in milliseconds.
    uint32_t time;
};

/// @brief What a control is whatever it's drawn on: where it is, and what it's in. Derive from
/// control, which is made from it.
///
/// The application owns every control. uix only links them together, so they have to outlive
/// their use, and one that goes away takes itself out of what it's in.
class control_base {
    friend class container_base;
    friend class display_base;
    friend class pointer_input;

   public:
    /// @brief Hears of events.
    /// @param e what happened
    /// @param sender the control that the handler was given to: e.target, or one that it's in
    /// @param state what was given with the handler
    /// @return true if it's been handled, so that nothing else needs to hear of it
    typedef bool (*on_event_callback_type)(const event& e, control_base& sender, void* state);

   private:
    control_base* m_parent;
    control_base* m_next;
    on_event_callback_type m_on_event;
    void* m_on_event_state;
    const control_theme* m_theme;
    srect16 m_bounds;
    bool m_visible : 1;
    bool m_enabled : 1;
    bool m_touchable : 1;

    spoint16 origin() const;
    void forget();

   protected:
    /// @brief A control with no size, that's in nothing.
    control_base() : m_parent(nullptr), m_next(nullptr), m_on_event(nullptr), m_on_event_state(nullptr), m_theme(nullptr), m_bounds(0, 0, -1, -1), m_visible(true), m_enabled(true), m_touchable(true) {}
    /// @brief Called when its size has changed, before it's drawn again.
    virtual void on_resize() {}
    /// @brief The controls in it, if it's a container.
    /// @return the container, or null
    virtual container_base* container() { return nullptr; }
    /// @brief The same.
    /// @return the container, or null
    const container_base* container() const { return const_cast<control_base*>(this)->container(); }
    /// @brief What it scrolls, if it does.
    /// @return the area, or null
    virtual scroll_area* scrolled_area() { return nullptr; }
    /// @brief Whether it keeps a finger that's moving, rather than letting what it's in scroll.
    /// @param across whether it's moving across, rather than up or down
    /// @return true if it does
    virtual bool holds(bool across) const {
        (void)across;
        return false;
    }
    /// @brief Shows a control over everything on the display, by putting it in what fills the display.
    /// @param popup the control. It's moved to cover all of it
    /// @return false if this isn't on a display
    bool show_over(control_base& popup);
    /// @brief Takes what show_over() showed away again.
    /// @param popup the control
    static void hide_over(control_base& popup);
    /// @brief What the control does with an event itself, before the application's handler has it.
    /// @param e what happened
    /// @return true if it's been handled. The application's handler for this control still gets it, but nothing it's in does
    virtual bool on_event(const event& e) {
        (void)e;
        return false;
    }

   public:
    /// @brief Not copyable: a control is in one place.
    control_base(const control_base&) = delete;
    /// @brief Not copyable: a control is in one place.
    /// @return *this
    control_base& operator=(const control_base&) = delete;
    /// @brief Takes it out of what it's in.
    virtual ~control_base();

    /// @brief The display that it's on.
    /// @return the display, or null
    display_base* display() const;
    /// @brief What it's in.
    /// @return the container, or null
    control_base* parent() const { return m_parent; }
    /// @brief The control after it, which is drawn over it.
    /// @return the control, or null
    control_base* next() const { return m_next; }
    /// @brief Where it is, in what it's in.
    /// @return the bounds. (x2 < x1 when it has no size yet)
    const srect16& bounds() const { return m_bounds; }
    /// @brief Moves it, or changes its size.
    /// @param value the bounds, in its container's coordinates
    void bounds(const srect16& value);
    /// @brief Its size.
    /// @return the size in pixels
    ssize16 dimensions() const { return ssize16(int16_t(m_bounds.x2 - m_bounds.x1 + 1), int16_t(m_bounds.y2 - m_bounds.y1 + 1)); }
    /// @brief Whether it's drawn.
    /// @return true if it is
    bool visible() const { return m_visible; }
    /// @brief Shows or hides it.
    /// @param value true to show it
    void visible(bool value);
    /// @brief Whether it paints every pixel in its bounds, with nothing showing through. What's
    /// under it isn't drawn then.
    /// @return true if it does
    virtual bool opaque() const { return false; }
    /// @brief Whether it can be used. A control in one that can't be, can't be either.
    /// @return true if it can
    bool enabled() const { return m_enabled; }
    /// @brief Sets whether it can be used. While it can't, it takes touches and does nothing with them, so
    /// that they don't go to what's behind it.
    /// @param value true if it can
    void enabled(bool value);
    /// @brief The theme it's drawn with: its own, or that of the nearest thing it's in that has one, or default_theme.
    /// @return the theme
    const control_theme& theme() const;
    /// @brief Gives it a theme, and what's in it.
    /// @param value the theme (it must outlive the control), or null for whatever it's in to say
    void theme(const control_theme* value) {
        m_theme = value;
        invalidate();
    }
    /// @brief The part of its theme that it's drawn with now.
    /// @param pressed whether it's pressed
    /// @return the style: the disabled one, if it or anything it's in is
    const control_style& style(bool pressed = false) const;
    /// @brief Whether it takes touches, rather than letting them through to what's behind it or what
    /// it's in. A label lets them through, to begin with, so that a panel with text in it is all one button.
    /// @return true if it does
    bool touchable() const { return m_touchable; }
    /// @brief Sets whether it takes touches. (What's in it still can, either way.)
    /// @param value true if it does
    void touchable(bool value) { m_touchable = value; }
    /// @brief Whether a point is on it, for one that isn't a rectangle.
    /// @param location the point, in its own coordinates
    /// @return true if it is
    virtual bool hit(spoint16 location) const { return location.x >= 0 && location.y >= 0 && location.x <= m_bounds.x2 - m_bounds.x1 && location.y <= m_bounds.y2 - m_bounds.y1; }
    /// @brief What's at a point: the frontmost control there that takes touches, in this one or this one itself.
    /// @param location the point, in its own coordinates
    /// @return the control, or null
    control_base* control_at(spoint16 location);
    /// @brief Turns the display's coordinates into its own.
    /// @param location a point on the display
    /// @return the same point, from this control's top left
    spoint16 to_local(spoint16 location) const;

    /// @brief Sets what hears of its events, and of the ones that what's in it doesn't handle.
    ///
    /// A handler can move, hide, add and remove controls. It mustn't destroy the event's target, or
    /// what that's in.
    /// @param callback the handler, or null
    /// @param state something for it, or null
    void on_event_callback(on_event_callback_type callback, void* state = nullptr) {
        m_on_event = callback;
        m_on_event_state = state;
    }
    /// @brief Sends an event to it, and to what it's in, until it's handled.
    /// @param e the event
    /// @return true if it was
    bool raise(const event& e);
    /// @brief Marks all of it to be drawn again.
    void invalidate();
    /// @brief Marks part of it to be drawn again.
    /// @param area the part, in its own coordinates
    void invalidate(const srect16& area);
};

/// @brief A container's list of controls. The first is at the back.
class container_base {
    friend class control_base;
    friend class display_base;
    control_base* m_first;
    spoint16 m_offset;  // what's scrolled off the top left
    display_base* m_display;  // for the one that fills it

   protected:
    /// @brief An empty one.
    container_base() : m_first(nullptr), m_offset(0, 0), m_display(nullptr) {}
    ~container_base() = default;
    /// @brief Puts a control in front of the others, after taking it out of what it was in.
    /// @param self the container
    /// @param child the control
    void link(control_base& self, control_base& child);
    /// @brief Takes a control out.
    /// @param child the control
    void unlink(control_base& child);
    /// @brief Takes them all out.
    void unlink_all();
    /// @brief Takes it off the display.
    void detach();
    /// @brief Moves everything in it, as scrolling does. It has to be invalidated.
    /// @param value what's off its top left, in pixels
    void offset(spoint16 value) { m_offset = value; }
    /// @brief How far everything in it has been moved.
    /// @return what's off its top left, in pixels
    spoint16 offset() const { return m_offset; }

   public:
    /// @brief The control at the back.
    /// @return the control, or null. control_base::next() has the rest
    control_base* first() const { return m_first; }
};

/// @brief What a control paints with.
struct paint_context final {
    /// @brief The part that has to be painted, in the control's coordinates. It's never outside
    /// the control, and nothing outside it is drawn, whatever the control does.
    srect16 clip;
    /// @brief The display's scratch memory for draws, or null.
    gfx::draw_cache* cache;
    /// @brief The display's rendered glyphs, or null.
    gfx::font_glyph_cache* glyphs;
    /// @brief The scratch memory, for draws that take a reference.
    /// @return the display's, or gfx's draw_cache_none
    gfx::draw_cache& scratch() const { return cache != nullptr ? *cache : gfx::draw_cache_none; }
};

/// @brief Something on a display. Derive from it, and paint in on_paint().
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class control : public control_base {
   public:
    /// @brief What it's painted on.
    using surface_type = SurfaceType;
    /// @brief The pixels.
    using pixel_type = typename SurfaceType::pixel_type;

   protected:
    /// @brief Paints it. It's called for each part of it that's in a buffer, so it can be
    /// several times for one frame.
    /// @param destination the control: (0, 0) is its top left corner
    /// @param context the part to paint, and the display's caches
    virtual void on_paint(surface_type& destination, const paint_context& context) = 0;

   public:
    /// @brief Paints it. uix calls this.
    /// @param destination the control
    /// @param context the part to paint, and the display's caches
    void paint(surface_type& destination, const paint_context& context) { on_paint(destination, context); }
};

namespace helpers {
inline uint8_t alpha_of(color32 c) { return uint8_t(c.template channel<gfx::channel_name::A>()); }
// a rectangle in a color that may be seen through
template <typename SurfaceType>
void fill(SurfaceType& to, const srect16& r, color32 c) {
    if (r.x2 < r.x1 || r.y2 < r.y1) return;
    if (alpha_of(c) == 255) (void)gfx::draw::fast_filled_rectangle(to, r, gfx::convert<typename SurfaceType::pixel_type>(c));
    else if (alpha_of(c) != 0) (void)gfx::draw::filled_rectangle(to, r, c);
}
inline int corner(int width, int height, int radius) {
    const int most = (width < height ? width : height) / 2;
    return radius > most ? most : radius;
}
// a box with round corners and an outline, where it's in clip
template <typename SurfaceType>
void box(SurfaceType& to, const srect16& r, color32 background, color32 border, int border_width, int radius, gfx::draw_cache& cache, const srect16& clip) {
    if (r.x2 < r.x1 || r.y2 < r.y1 || clip.x2 < clip.x1 || clip.y2 < clip.y1 || !r.intersects(clip)) return;
    radius = corner(r.width(), r.height(), radius);
    const srect16 part = r.crop(clip);
    if (alpha_of(border) == 0) border_width = 0;
    const auto shape = [&](const srect16& b, color32 c, int rr) {
        if (alpha_of(c) == 0 || b.x2 < b.x1 || b.y2 < b.y1 || !b.intersects(part)) return;
        if (rr <= 0) fill(to, b.crop(part), c);
        else (void)gfx::draw::filled_rounded_rectangle(to, b, c, gfx::corner_radii(rr), cache, part);
    };
    if (border_width <= 0) {
        shape(r, background, radius);
    } else if (alpha_of(background) == 255) {
        shape(r, border, radius);
        shape(r.inflate(int16_t(-border_width), int16_t(-border_width)), background, radius - border_width);
    } else {
        shape(r, background, radius);
        // (the line's middle)
        const float in = float(border_width - 1) / 2.f;
        const gfx::coord_rect middle(gfx::coord(float(r.x1) + in), gfx::coord(float(r.y1) + in), gfx::coord(float(r.x2) - in), gfx::coord(float(r.y2) - in));
        (void)gfx::draw::rounded_rectangle(to, middle, border, gfx::corner_radii(radius > border_width / 2 ? radius - border_width / 2 : 0), border_width, cache, part);
    }
}
}  // namespace helpers

namespace helpers {
// An icon of any kind, for controls that needn't have one: only the kinds that are given to it are linked
template <typename SurfaceType>
class any_icon final {
    typedef void (*draw_type)(SurfaceType& to, spoint16 at, size16 size, const void* data, color32 color, gfx::rotation turned);
    draw_type m_draw;
    const void* m_data;
    size16 m_size;

   public:
    any_icon() : m_draw(nullptr), m_data(nullptr), m_size(0, 0) {}
    template <typename IconType>
    explicit any_icon(const IconType& icon) : m_draw(nullptr), m_data(icon.cspan(gfx::point16(0, 0)).cdata), m_size(icon.dimensions()) {
        static_assert(IconType::pixel_type::has_alpha && IconType::pixel_type::channels == 1, "an icon is a bitmap with only alpha, such as const_bitmap<alpha_pixel<4>>");
        m_draw = [](SurfaceType& to, spoint16 at, size16 size, const void* data, color32 color, gfx::rotation turned) {
            (void)gfx::draw::fast_icon(to, at, gfx::const_bitmap<typename IconType::pixel_type>(size, data), color, turned);
        };
    }
    bool empty() const { return m_draw == nullptr || m_size.width == 0 || m_size.height == 0; }
    size16 dimensions() const { return m_size; }
    void draw(SurfaceType& to, spoint16 at, color32 color, gfx::rotation turned = gfx::rotation::none) const {
        if (!empty() && alpha_of(color) != 0) m_draw(to, at, m_size, m_data, color, turned);
    }
};
}  // namespace helpers

/// @brief A control with others in it. They're cut off at its edges.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class panel : public control<SurfaceType>, public container_base {
   public:
    /// @brief What can be in it.
    using control_type = control<SurfaceType>;
    /// @brief The pixels.
    using pixel_type = typename SurfaceType::pixel_type;

   private:
    gfx::rgba_pixel<32> m_background;

   protected:
    container_base* container() override { return this; }
    /// @brief Where a control in it is now, on it.
    /// @param c the control
    /// @return its bounds, less what's been scrolled
    srect16 placed(const control_base& c) const { return c.bounds().offset(int16_t(-this->offset().x), int16_t(-this->offset().y)); }
    /// @brief The control that hides everything behind it, in a part of this one: painting can begin there.
    /// @param clip the part
    /// @return the control, or null if there's none
    control_base* cover(const srect16& clip) const {
        control_base* from = nullptr;
        for (control_base* c = this->first(); c != nullptr; c = c->next())
            if (c->visible() && c->opaque() && placed(*c).contains(clip)) from = c;
        return from;
    }
    /// @brief Paints what's in it.
    /// @param destination this control
    /// @param context the part to paint, and the display's caches
    /// @param from the first to paint, or null for all of them
    void paint_controls(SurfaceType& destination, const paint_context& context, control_base* from = nullptr) {
        const srect16 clip = context.clip;
        const srect16 at = destination.target_bounds();
        for (control_base* c = from != nullptr ? from : this->first(); c != nullptr; c = c->next()) {
            const srect16 r = placed(*c);
            if (!c->visible() || r.x2 < r.x1 || r.y2 < r.y1 || !r.intersects(clip)) continue;
            const srect16 part = r.crop(clip);
            SurfaceType to(destination.target(), r.offset(at.x1, at.y1), part.offset(at.x1, at.y1));
            paint_context inner = context;
            inner.clip = part.offset(int16_t(-r.x1), int16_t(-r.y1));
            static_cast<control_type*>(c)->paint(to, inner);
        }
    }
    void on_paint(SurfaceType& destination, const paint_context& context) override {
        control_base* const from = cover(context.clip);
        if (from == nullptr) helpers::fill(destination, context.clip, m_background);
        paint_controls(destination, context, from);
    }

   public:
    /// @brief An empty panel, that whatever's behind it shows through.
    panel() : m_background(0, 0, 0, 0) {}
    ~panel() override {
        this->detach();
        this->unlink_all();
    }
    /// @brief Puts controls in it, in place of the ones that are. The first is at the back. The
    /// array is only read here, so it can be a temporary one: panel.controls({&label1, &label2})
    /// @param items the controls
    template <size_t Count>
    void controls(control_type* const (&items)[Count]) {
        this->unlink_all();
        for (control_type* c : items) this->link(*this, *c);
    }
    /// @brief Puts a control in it, in front of the others.
    /// @param item the control
    void add(control_type& item) { this->link(*this, item); }
    /// @brief Takes a control out of it.
    /// @param item the control
    void remove(control_type& item) { this->unlink(item); }
    /// @brief Takes them all out.
    void clear() { this->unlink_all(); }
    /// @brief What's behind the controls.
    /// @return the color
    gfx::rgba_pixel<32> background_color() const { return m_background; }
    /// @brief Sets what's behind the controls.
    /// @param value the color
    void background_color(gfx::rgba_pixel<32> value) {
        if (value == m_background) return;
        m_background = value;
        this->invalidate();
    }
    bool opaque() const override { return m_background.template channel<gfx::channel_name::A>() == 255; }
};
}  // namespace uix
#endif
