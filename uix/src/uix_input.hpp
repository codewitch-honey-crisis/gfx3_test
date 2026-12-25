#ifndef UIX_INPUT_HPP
#define UIX_INPUT_HPP
/// @file uix_input.hpp
/// Input devices: what tells controls that they've been touched.
#include "uix_control.hpp"

/// @def UIX_CONTACTS
/// @brief The most fingers that a pointer_input follows at once: 1 to 32. They're about 24 bytes each.
#ifndef UIX_CONTACTS
#define UIX_CONTACTS 10
#endif
/// @def UIX_INPUT_READS
/// @brief The most times that an input is read in one update(), for one that says it has more.
#ifndef UIX_INPUT_READS
#define UIX_INPUT_READS 16
#endif

namespace uix {
class display_base;

/// @brief An input device. Derive from it for a kind that uix doesn't have.
class input {
    friend class display_base;
    input* m_next;
    display_base* m_display;

   protected:
    /// @brief One that isn't on a display.
    input() : m_next(nullptr), m_display(nullptr) {}
    /// @brief The display it's on.
    /// @return the display, or null
    display_base* display() const { return m_display; }
    /// @brief Reads the device and sends events. Each display_base::update() begins with this. It must not wait.
    /// @param now the display's clock, in milliseconds
    virtual void on_update(uint32_t now) = 0;
    /// @brief Forgets a control that's going away, or that can't be used any more, and anything in it.
    /// @param target the control
    virtual void on_forget(control_base& target) { (void)target; }
    /// @brief Whether something's touching.
    /// @return true if it is
    virtual bool on_active() const { return false; }
    /// @brief Called when it's being taken off its display. A derived destructor has to take it off itself,
    /// for this to be called: if (display() != nullptr) display()->remove(*this);
    virtual void on_remove() {}

   public:
    /// @brief Not copyable.
    input(const input&) = delete;
    /// @brief Not copyable.
    /// @return *this
    input& operator=(const input&) = delete;
    /// @brief Takes it off its display.
    virtual ~input();
};

/// @brief What a pointer_input's callback fills in: everything that's touching, now.
struct pointer_data final {
    /// @brief Something that's touching.
    struct point {
        /// @brief Where, in the display's coordinates. It can be off the edge.
        spoint16 location;
        /// @brief Which one it is: the touch controller's number for it, or -1 if it has none.
        int16_t id;
    };
    /// @brief The points.
    point points[UIX_CONTACTS];
    /// @brief How many there are.
    uint8_t count;
    /// @brief Set it when there's another report waiting, to be asked again at once. So a quick tap isn't
    /// lost in a slow frame, with a controller or a driver that queues them.
    bool more;
    /// @brief Adds something that's touching. Past UIX_CONTACTS they're ignored.
    /// @param x where, across
    /// @param y where, down
    /// @param id the controller's number for it, or -1 if it has none. Then it's taken to be whichever was nearest
    void add(int x, int y, int id = -1) {
        if (count < UIX_CONTACTS) points[count++] = point{spoint16(int16_t(x), int16_t(y)), int16_t(id)};
    }
    /// @brief The first point.
    /// @return a pointer to it
    const point* begin() const { return points; }
    /// @brief Past the last point.
    /// @return a pointer past it
    const point* end() const { return points + count; }
    /// @brief The number of points.
    /// @return the same as count
    size_t size() const { return count; }
    /// @brief Whether nothing's touching.
    /// @return true if nothing is
    bool empty() const { return count == 0; }
};

/// @brief A touch panel, or a mouse with its button down.
///
///     static uix::pointer_input touch([](uix::pointer_data& data, void*) {
///         uint16_t x, y;
///         if (read_touch(&x, &y)) data.add(x, y);
///     });
///     disp.add(touch);
///
/// A contact belongs to the control that it came down on until it's lifted, wherever it goes, and each
/// is on its own: two fingers can hold two buttons, or be on the same control.
class pointer_input final : public input {
   public:
    /// @brief Says what's touching. It must not wait.
    /// @param data what to fill in. It's empty
    /// @param state what was given with the callback
    typedef void (*on_read_callback_type)(pointer_data& data, void* state);
    /// @brief The most contacts.
    static constexpr size_t capacity = UIX_CONTACTS;

   private:
    static_assert(UIX_CONTACTS > 0 && UIX_CONTACTS <= 32, "UIX_CONTACTS must be 1 to 32");
    struct slot {
        control_base* target;
        spoint16 location;
        uint32_t seen;
        int16_t id;
        spoint16 from;   // where it came down
        bool down;
        bool mute;       // what it's on couldn't be used
        bool taken;      // it isn't a click any more
        bool decided;    // it isn't to scroll
        bool scrolling;  // it's what target scrolls that it moves, and it sends nothing
    };
    slot m_slots[UIX_CONTACTS];
    on_read_callback_type m_on_read;
    void* m_on_read_state;
    uint16_t m_release_delay;
    uint32_t m_now;

    void send(size_t index, event_type type);
    bool scroll(size_t index);
    void end_scroll(slot& s);
    void report(const pointer_data& data);

   protected:
    void on_update(uint32_t now) override;
    void on_forget(control_base& target) override;
    void on_remove() override;
    bool on_active() const override {
        for (const slot& s : m_slots)
            if (s.down) return true;
        return false;
    }

   public:
    /// @brief A pointer.
    /// @param callback what says what's touching
    /// @param state something for it, or null
    explicit pointer_input(on_read_callback_type callback, void* state = nullptr);
    /// @brief Takes it off its display.
    ~pointer_input() override;
    /// @brief How long something has to be gone before it's been lifted.
    /// @return the time in milliseconds
    uint16_t release_delay() const { return m_release_delay; }
    /// @brief Sets how long something has to be gone before it's been lifted: 0 to begin with. For
    /// controllers that lose sight of a finger that's still there (an FT6x36 can), 20 or 30 is enough.
    /// @param milliseconds the time
    void release_delay(uint16_t milliseconds) { m_release_delay = milliseconds; }
    /// @brief Whether there's a contact.
    /// @param contact which one, under capacity: event::contact
    /// @return true if it's down
    bool down(size_t contact) const { return contact < capacity && m_slots[contact].down; }
    /// @brief Where a contact is, or was when it was lifted.
    /// @param contact which one, under capacity
    /// @return the location, in the display's coordinates
    spoint16 location(size_t contact) const { return m_slots[contact].location; }
    /// @brief The control that a contact belongs to.
    /// @param contact which one, under capacity
    /// @return the control, or null
    control_base* target(size_t contact) const { return contact < capacity ? m_slots[contact].target : nullptr; }
    /// @brief The number of contacts that a control has.
    /// @param target the control
    /// @return the number of contacts
    size_t count(const control_base& target) const;
    /// @brief Gives a contact to another control, as a panel does when it begins to scroll. The one that had
    /// it gets a cancel. The new one gets what comes after, with no press and no click.
    /// @param contact which one
    /// @param target the control, or null for none: then nothing hears of it any more
    void capture(size_t contact, control_base* target);
};
}  // namespace uix
#endif
