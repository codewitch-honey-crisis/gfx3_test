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
template <typename ControlType>
class control_iterator;
template <typename ControlType>
class control_collection;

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

/// @brief What a control needs to have others in it: a linked list of them, the first at the back. panel is
/// made from it, and panel::controls() is how they're got at.
class container_base {
    friend class control_base;
    friend class display_base;
    template <typename ControlType>
    friend class control_collection;
    control_base* m_first;
    size_t m_count;
    spoint16 m_offset;  // what's scrolled off the top left
    display_base* m_display;  // for the one that fills it

   protected:
    /// @brief An empty one.
    container_base() : m_first(nullptr), m_count(0), m_offset(0, 0), m_display(nullptr) {}
    ~container_base() = default;
    /// @brief Puts a control in, after taking it out of what it was in. It does nothing if that would put a
    /// container in itself.
    /// @param self the container
    /// @param child the control
    /// @param before the control that it goes just behind, or null to be in front of them all
    void link(control_base& self, control_base& child, control_base* before = nullptr);
    /// @brief Takes a control out. It does nothing if it isn't in this one.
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
    /// @brief How many controls are in it. It's kept, not counted.
    /// @return the number of controls
    size_t count() const { return m_count; }
};

/// @brief What a control paints with.
struct paint_context final {
    /// @brief The part that has to be painted, in the control's coordinates. It's never outside
    /// the control, and nothing outside it is drawn, whatever the control does.
    srect16 clip;
    /// @brief The display's scratch memory for draws, or null.
    draw_cache* cache;
    /// @brief The display's rendered glyphs, or null.
    font_glyph_cache* glyphs;
    /// @brief The scratch memory, for draws that take a reference.
    /// @return the display's, or gfx's draw_cache_none
    draw_cache& scratch() const { return cache != nullptr ? *cache : gfx::draw_cache_none; }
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
inline uint8_t alpha_of(uix_pixel c) { return uint8_t(c.template channel<channel_name::A>()); }
// a rectangle in a color that may be seen through
template <typename SurfaceType>
void fill(SurfaceType& to, const srect16& r, uix_pixel c) {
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
void box(SurfaceType& to, const srect16& r, uix_pixel background, uix_pixel border, int border_width, int radius, draw_cache& cache, const srect16& clip) {
    if (r.x2 < r.x1 || r.y2 < r.y1 || clip.x2 < clip.x1 || clip.y2 < clip.y1 || !r.intersects(clip)) return;
    radius = corner(r.width(), r.height(), radius);
    const srect16 part = r.crop(clip);
    if (alpha_of(border) == 0) border_width = 0;
    const auto shape = [&](const srect16& b, uix_pixel c, int rr) {
        if (alpha_of(c) == 0 || b.x2 < b.x1 || b.y2 < b.y1 || !b.intersects(part)) return;
        if (rr <= 0) fill(to, b.crop(part), c);
        else (void)gfx::draw::filled_rounded_rectangle(to, b, c, corner_radii(rr), cache, part);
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
        const coord_rect middle(coord(float(r.x1) + in), coord(float(r.y1) + in), coord(float(r.x2) - in), coord(float(r.y2) - in));
        (void)gfx::draw::rounded_rectangle(to, middle, border, corner_radii(radius > border_width / 2 ? radius - border_width / 2 : 0), border_width, cache, part);
    }
}
}  // namespace helpers

namespace helpers {
// An icon of any kind, for controls that needn't have one: only the kinds that are given to it are linked
template <typename SurfaceType>
class any_icon final {
    typedef void (*draw_type)(SurfaceType& to, spoint16 at, size16 size, const void* data, uix_pixel color, rotation turned);
    draw_type m_draw;
    const void* m_data;
    size16 m_size;

   public:
    any_icon() : m_draw(nullptr), m_data(nullptr), m_size(0, 0) {}
    template <typename IconType>
    explicit any_icon(const IconType& icon) : m_draw(nullptr), m_data(icon.cspan(point16(0, 0)).cdata), m_size(icon.dimensions()) {
        static_assert(IconType::pixel_type::has_alpha && IconType::pixel_type::channels == 1, "an icon is a bitmap with only alpha, such as const_bitmap<alpha_pixel<4>>");
        m_draw = [](SurfaceType& to, spoint16 at, size16 size, const void* data, uix_pixel color, rotation turned) {
            (void)gfx::draw::fast_icon(to, at, const_bitmap<typename IconType::pixel_type>(size, data), color, turned);
        };
    }
    bool empty() const { return m_draw == nullptr || m_size.width == 0 || m_size.height == 0; }
    size16 dimensions() const { return m_size; }
    void draw(SurfaceType& to, spoint16 at, uix_pixel color, rotation turned = rotation::none) const {
        if (!empty() && alpha_of(color) != 0) m_draw(to, at, m_size, m_data, color, turned);
    }
};
}  // namespace helpers

/// @brief Goes over a container's controls, from the one at the back to the one in front.
///
/// It only goes forward. It's good until its control is taken out, or put in something else: after that,
/// don't use it. Nothing that's done to the other controls matters to it.
/// @tparam ControlType what it gives: control<SurfaceType>, or const that
template <typename ControlType>
class control_iterator final : public gfx::forward_iterator_base<control_iterator<ControlType>, ControlType> {
    template <typename T>
    friend class control_collection;
    template <typename T>
    friend class control_iterator;
    using base_type = gfx::forward_iterator_base<control_iterator<ControlType>, ControlType>;
    friend base_type;
    control_base* m_at;

    ControlType& deref() const { return *static_cast<ControlType*>(m_at); }
    void increment() { m_at = m_at->next(); }
    bool equals(const control_iterator& rhs) const { return m_at == rhs.m_at; }

   public:
    /// @brief One that's at the end of any container.
    control_iterator() : m_at(nullptr) {}
    /// @brief One that's at a control.
    /// @param at the control, or null for the end
    explicit control_iterator(control_base* at) : m_at(at) {}
    /// @brief An iterator converts to a read-only one.
    /// @param rhs the iterator
    template <typename T, typename = gfx::helpers::enable_if_t<gfx::helpers::is_same_v<const T, ControlType>>>
    control_iterator(const control_iterator<T>& rhs) : m_at(rhs.m_at) {}
};

/// @brief The controls in a panel, as a container: what panel::controls() returns. The first is at the back, and
/// the last is in front of the others.
///
///     for (auto& c : main_panel.controls()) c.enabled(false);
///     main_panel.controls().push_back(late_arrival);
///
/// It's a view: small, and good for as long as the panel is. It holds references and not copies, as the application
/// owns the controls, and that's how it's different from a standard container:
///
/// - Putting a control in takes it out of whatever it was in. That can be the same panel, so push_back()
///   brings one that's in there already to the front.
/// - Taking one out doesn't destroy it.
///
/// Iterators only go forward. size() doesn't have to count, but back(), push_back() and insert() go along the list.
/// @tparam ControlType what's in it: control<SurfaceType>, or const that for a read-only one
template <typename ControlType>
class control_collection final {
    template <typename T>
    friend class control_collection;
    using container_type = gfx::helpers::conditional_t<gfx::helpers::is_const_v<ControlType>, const container_base, container_base>;
    using owner_type = gfx::helpers::conditional_t<gfx::helpers::is_const_v<ControlType>, const control_base, control_base>;
    container_type* m_container;
    owner_type* m_owner;

   public:
    /// @brief The element type, without const.
    using value_type = gfx::helpers::remove_const_t<ControlType>;
    /// @brief The type of sizes.
    using size_type = size_t;
    /// @brief Signed distance between iterators.
    using difference_type = gfx::index_diff_t;
    /// @brief What a control is returned as.
    using reference = ControlType&;
    /// @brief A control, always read-only.
    using const_reference = const ControlType&;
    /// @brief The iterator type.
    using iterator = control_iterator<ControlType>;
    /// @brief The read-only iterator type.
    using const_iterator = control_iterator<const value_type>;

    /// @brief A panel's controls. Use panel::controls().
    /// @param container the panel, as a container
    /// @param owner the panel, as a control
    control_collection(container_type& container, owner_type& owner) : m_container(&container), m_owner(&owner) {}

    /// @brief The control at the back.
    /// @return an iterator at it
    iterator begin() const { return iterator(m_container->first()); }
    /// @brief Past the control in front.
    /// @return the end
    iterator end() const { return iterator(); }
    /// @brief The control at the back, read-only.
    /// @return an iterator at it
    const_iterator cbegin() const { return const_iterator(m_container->first()); }
    /// @brief Past the control in front.
    /// @return the end
    const_iterator cend() const { return const_iterator(); }
    /// @brief How many controls there are.
    /// @return the number of controls
    size_t size() const { return m_container->count(); }
    /// @brief Whether there are none.
    /// @return true if there are none
    bool empty() const { return m_container->first() == nullptr; }
    /// @brief The control at the back. There has to be one.
    /// @return the control
    reference front() const { return *begin(); }
    /// @brief The control in front of the others. There has to be one.
    /// @return the control
    reference back() const {
        control_base* c = m_container->first();
        while (c->next() != nullptr) c = c->next();
        return *iterator(c);
    }

    /// @brief Puts a control in front of the others.
    /// @param item the control
    void push_back(value_type& item) const { m_container->link(*m_owner, item); }
    /// @brief Puts a control behind the others.
    /// @param item the control
    void push_front(value_type& item) const { m_container->link(*m_owner, item, m_container->first()); }
    /// @brief Puts a control just behind another.
    /// @param position the other one, or end() for in front of them all
    /// @param item the control
    /// @return an iterator at the control, or end() if it has this panel in it, and so can't go in
    iterator insert(const_iterator position, value_type& item) const {
        m_container->link(*m_owner, item, position.m_at);
        return item.parent() == m_owner ? iterator(&item) : end();
    }
    /// @brief Takes a control out.
    /// @param position the control
    /// @return an iterator at the one that was in front of it, or end()
    iterator erase(const_iterator position) const {
        control_base* const next = position.m_at->next();
        m_container->unlink(*position.m_at);
        return iterator(next);
    }
    /// @brief Takes a control out. It does nothing if it isn't in here.
    /// @param item the control
    void remove(value_type& item) const { m_container->unlink(item); }
    /// @brief Takes them all out.
    void clear() const { m_container->unlink_all(); }
};

/// @brief A control with others in it. They're cut off at its edges.
///
/// controls() is what's in it. A panel paints its background_color(), and then them, by itself. **A class derived from it only
/// has to call paint_controls() if it overrides on_paint()**, and doesn't call panel::on_paint() from there.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class panel : public control<SurfaceType>, public container_base {
   public:
    /// @brief What can be in it.
    using control_type = control<SurfaceType>;
    /// @brief What controls() returns.
    using controls_type = control_collection<control_type>;
    /// @brief What controls() returns for a const panel.
    using const_controls_type = control_collection<const control_type>;
    /// @brief The pixels.
    using pixel_type = typename SurfaceType::pixel_type;

   private:
    uix_pixel m_background;

   protected:
    container_base* container() override { return this; }
    /// @brief Where one of its controls is to be painted, in this panel's coordinates.
    ///
    /// That's the control's bounds(), unless this is a panel that scrolls. A scroll_panel leaves the bounds of what's in it
    /// alone, and says how far it's scrolled in offset(). So a control at y = 300, in a panel that's scrolled down
    /// by 250, has bounds() that still say 300, and this says 50.
    /// @param c the control, which has to be in this panel
    /// @return its bounds(), less offset(). It can be outside of the panel
    srect16 placed(const control_base& c) const { return c.bounds().offset(int16_t(-this->offset().x), int16_t(-this->offset().y)); }
    /// @brief Finds how much can be left out of painting a part of the panel, because it would only be painted over.
    ///
    /// It looks for the frontmost control that's visible(), is opaque() (it paints every pixel in its bounds), and
    /// has all of clip inside of it. Whatever's behind that one can't be seen there: neither the panel's own
    /// background, nor the controls before it in the list. So on_paint() skips its background when there is
    /// one, and has paint_controls() begin with it.
    ///
    /// It's there to save time. A panel that never calls it looks the same, and paints more.
    /// @param clip the part to be painted: paint_context::clip
    /// @return the control to begin painting with, or null if the background shows
    control_base* cover(const srect16& clip) const {
        control_base* from = nullptr;
        for (control_base* c = this->first(); c != nullptr; c = c->next())
            if (c->visible() && c->opaque() && placed(*c).contains(clip)) from = c;
        return from;
    }
    /// @brief Paints the controls that are in it, from the back to the front, each cut off at the panel's edges.
    ///
    /// panel::on_paint() calls it, so most panels never have to. **If you override on_paint(), call either
    /// that or this, or nothing that's in the panel is drawn.** Anything that's painted before the call is behind the
    /// controls, and anything after it is in front of them. button does the first, and scroll_panel's bars are the second:
    ///
    ///     void on_paint(SurfaceType& destination, const uix::paint_context& context) override {
    ///         uix::control_base* const from = this->cover(context.clip);
    ///         if (from == nullptr) paint_my_background(destination, context);
    ///         this->paint_controls(destination, context, from);
    ///     }
    /// @param destination the panel's surface, as on_paint() was given it
    /// @param context the part to paint, and the display's caches, as on_paint() was given it
    /// @param from the first to paint: what cover() returned, or null for all of them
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
    /// @brief The controls in it, to go over, add to or take from: panel.controls().push_back(label3)
    ///
    /// While something's open over everything else (a drop_down's list), that's among the root panel's.
    /// @return the controls. The first is at the back
    controls_type controls() { return controls_type(*this, *this); }
    /// @brief The controls in it, read-only.
    /// @return the controls. The first is at the back
    const_controls_type controls() const { return const_controls_type(*this, *this); }
    /// @brief What's behind the controls.
    /// @return the color
    uix_pixel background_color() const { return m_background; }
    /// @brief Sets what's behind the controls.
    /// @param value the color
    void background_color(uix_pixel value) {
        if (value == m_background) return;
        m_background = value;
        this->invalidate();
    }
    bool opaque() const override { return m_background.template channel<channel_name::A>() == 255; }
};
}  // namespace uix
#endif
