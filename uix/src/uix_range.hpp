#ifndef UIX_RANGE_HPP
#define UIX_RANGE_HPP
/// @file uix_range.hpp
/// Controls with a value from one number to another: progress_bar, slider and knob.
#include "uix_control.hpp"

namespace uix {
/// @brief What controls with a value from one number to another have in common.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class range_control : public control<SurfaceType> {
    int32_t m_minimum, m_maximum, m_value, m_step;

   protected:
    /// @brief From 0 to 100, at 0.
    range_control() : m_minimum(0), m_maximum(100), m_value(0), m_step(1) {}
    /// @brief Called when the value or the range has changed, to mark what looks different.
    /// @param was the value before, or the same one if it's the range that's changed
    virtual void on_value(int32_t was) {
        (void)was;
        this->invalidate();
    }
    /// @brief Where a value is, along something.
    /// @param value the value
    /// @param length how long it is
    /// @return from 0 at the minimum to length at the maximum
    int32_t position(int32_t value, int32_t length) const {
        const int64_t span = int64_t(m_maximum) - m_minimum;
        return span <= 0 ? 0 : int32_t(((int64_t(value) - m_minimum) * length + span / 2) / span);
    }
    /// @brief The value nearest to a place along something, on a step.
    /// @param at from 0 at the minimum to length at the maximum. Past either is that one
    /// @param length how long it is
    /// @return the value
    int32_t value_at(int32_t at, int32_t length) const {
        if (at <= 0 || length <= 0) return m_minimum;
        if (at >= length) return m_maximum;
        const int64_t span = int64_t(m_maximum) - m_minimum;
        const int64_t v = (int64_t(at) * span + length / 2) / length;
        const int64_t stepped = (v + m_step / 2) / m_step * m_step;
        return stepped >= span ? m_maximum : int32_t(m_minimum + stepped);
    }
    /// @brief Sets the value because the user did, and says so.
    /// @param value the value
    /// @param e the event that did it
    void user_value(int32_t value, const event& e) {
        if (value == m_value) return;
        this->value(value);
        event changed = e;
        changed.type = event_type::value_changed;
        changed.target = this;
        (void)this->raise(changed);
    }

   public:
    /// @brief The least it can be.
    /// @return the value
    int32_t minimum() const { return m_minimum; }
    /// @brief The most it can be.
    /// @return the value
    int32_t maximum() const { return m_maximum; }
    /// @brief Sets the least and the most it can be. The value's kept between them.
    /// @param minimum the least
    /// @param maximum the most
    void range(int32_t minimum, int32_t maximum) {
        m_minimum = minimum < maximum ? minimum : maximum;
        m_maximum = minimum < maximum ? maximum : minimum;
        if (m_value < m_minimum) m_value = m_minimum;
        if (m_value > m_maximum) m_value = m_maximum;
        on_value(m_value);
    }
    /// @brief The value.
    /// @return the value
    int32_t value() const { return m_value; }
    /// @brief Sets the value. There's no value_changed for that: it's for when the user does.
    /// @param value the value. Past the range is the nearest end of it
    void value(int32_t value) {
        if (value < m_minimum) value = m_minimum;
        if (value > m_maximum) value = m_maximum;
        if (value == m_value) return;
        const int32_t was = m_value;
        m_value = value;
        on_value(was);
    }
    /// @brief What the user's values are multiples of, from the minimum.
    /// @return the step
    int32_t step() const { return m_step; }
    /// @brief Sets what the user's values are multiples of, from the minimum.
    /// @param value the step, 1 or more
    void step(int32_t value) { m_step = value < 1 ? 1 : value; }
};

/// @brief What a slider and a progress_bar have in common: a track that's filled up to the value.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class track_control : public range_control<SurfaceType> {
    uix::orientation m_orientation;

   protected:
    /// @brief One that runs left to right.
    track_control() : m_orientation(uix::orientation::horizontal) {}
    /// @brief Whether it's upright.
    /// @return true if it is
    bool upright() const { return m_orientation == uix::orientation::vertical; }
    /// @brief How long it is, the way that it runs.
    /// @return the length in pixels
    int length() const { return upright() ? this->dimensions().height : this->dimensions().width; }
    /// @brief How thick it is.
    /// @return the thickness in pixels
    int thickness() const { return upright() ? this->dimensions().width : this->dimensions().height; }
    /// @brief Part of it, whichever way it runs.
    /// @param from where it begins, from the minimum's end
    /// @param to where it ends
    /// @param side1 its near side
    /// @param side2 its far side
    /// @return the rectangle
    srect16 along(int from, int to, int side1, int side2) const {
        const int end = length() - 1;
        return upright() ? srect16(int16_t(side1), int16_t(end - to), int16_t(side2), int16_t(end - from)) : srect16(int16_t(from), int16_t(side1), int16_t(to), int16_t(side2));
    }
    /// @brief Draws a track, filled up to a place.
    /// @param destination the control
    /// @param context what to paint with
    /// @param s the style
    /// @param from where the track begins
    /// @param to where it ends
    /// @param side1 its near side
    /// @param side2 its far side
    /// @param filled where it's filled to: before this
    void paint_track(SurfaceType& destination, const paint_context& context, const control_style& s, int from, int to, int side1, int side2, int filled) const {
        const srect16 all = along(from, to, side1, side2);
        // the same shape twice, cut where they meet, so that its edges are only drawn once
        if (filled > from) {
            const srect16 part = along(from, filled - 1 < to ? filled - 1 : to, side1, side2);
            if (part.intersects(context.clip)) helpers::box(destination, all, s.accent, s.accent, 0, s.radius, context.scratch(), part.crop(context.clip));
        }
        if (filled <= to) {
            const srect16 part = along(filled > from ? filled : from, to, side1, side2);
            if (part.intersects(context.clip)) helpers::box(destination, all, s.background, s.border, s.border_width, s.radius, context.scratch(), part.crop(context.clip));
        }
    }

   public:
    /// @brief Which way it runs.
    /// @return the orientation
    uix::orientation orientation() const { return m_orientation; }
    /// @brief Sets which way it runs. The maximum's at the right, or the top.
    /// @param value the orientation
    void orientation(uix::orientation value) {
        if (value == m_orientation) return;
        m_orientation = value;
        this->invalidate();
    }
};

/// @brief How far along something is. It lets touches through.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class progress_bar : public track_control<SurfaceType> {
   protected:
    void on_value(int32_t was) override {
        if (was == this->value()) return this->invalidate();
        // only what's between them
        const int a = this->position(was, this->length()), b = this->position(this->value(), this->length());
        if (a != b) this->invalidate(this->along(a < b ? a : b, (a < b ? b : a) - 1, 0, this->thickness() - 1));
    }
    void on_paint(SurfaceType& destination, const paint_context& context) override {
        this->paint_track(destination, context, this->style(), 0, this->length() - 1, 0, this->thickness() - 1, this->position(this->value(), this->length()));
    }

   public:
    /// @brief From 0 to 100, at 0.
    progress_bar() { this->touchable(false); }
};

/// @brief Something to drag along a track. It sends value_changed as it goes, and a release when it's let go of.
/// Touching the track moves it there.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class slider : public track_control<SurfaceType> {
    bool m_pressed;

    int handle() const {
        const int t = this->thickness(), l = this->length();
        return t < l ? t : l;
    }
    int room() const { return this->length() - handle(); }

   protected:
    bool holds(bool across) const override { return across != this->upright(); }
    void on_value(int32_t was) override {
        if (was == this->value()) return this->invalidate();
        const int a = this->position(was, room()), b = this->position(this->value(), room());
        if (a != b) this->invalidate(this->along(a < b ? a : b, (a < b ? b : a) + handle() - 1, 0, this->thickness() - 1));
    }
    bool on_event(const event& e) override {
        const bool was = m_pressed;
        switch (e.type) {
            case event_type::press:
            case event_type::move: {
                m_pressed = true;
                const spoint16 p = this->to_local(e.location);
                const int at = this->upright() ? this->length() - 1 - p.y : p.x;
                this->user_value(this->value_at(at - handle() / 2, room()), e);
                break;
            }
            case event_type::release:
            case event_type::cancel: m_pressed = false; break;
            case event_type::click: return true;
            default: return false;
        }
        if (was != m_pressed) this->invalidate();
        return e.type != event_type::release;  // (what it's in may want to know that it's done)
    }
    void on_paint(SurfaceType& destination, const paint_context& context) override {
        const control_style& s = this->style(m_pressed);
        const control_style& track = this->style();
        const int t = this->thickness(), h = handle(), at = this->position(this->value(), room());
        const int thin = t / 3 < 4 ? (t < 4 ? t : 4) : t / 3, side = (t - thin) / 2;
        control_style line = track;
        line.accent = s.accent;
        line.radius = 255;
        this->paint_track(destination, context, line, h / 2 - thin / 2, this->length() - 1 - (h / 2 - thin / 2), side, side + thin - 1, at + h / 2);
        const int half = (t - h) / 2;
        helpers::box(destination, this->along(at, at + h - 1, half, half + h - 1), s.handle, s.accent, s.border_width == 0 ? 0 : s.border_width + 1, 255, context.scratch(), context.clip);
    }

   public:
    /// @brief From 0 to 100, at 0.
    slider() : m_pressed(false) {}
    /// @brief Whether it's being dragged.
    /// @return true if it is
    bool pressed() const { return m_pressed; }
};

/// @brief A knob to turn, with its value around it. It follows the finger around its middle, from wherever
/// it's touched, so it never jumps. As a gauge, touchable(false).
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class knob : public range_control<SurfaceType> {
    int16_t m_start, m_sweep;
    bool m_pressed;
    float m_last;    // the finger's angle, in degrees
    float m_turned;  // where it's been turned to, from 0 to the sweep

    int size() const { return this->dimensions().width < this->dimensions().height ? this->dimensions().width : this->dimensions().height; }
    float angle_of(const event& e, bool* out_near) const {
        const spoint16 p = this->to_local(e.location);
        const float dx = float(p.x) - float(this->dimensions().width - 1) / 2.f, dy = float(p.y) - float(this->dimensions().height - 1) / 2.f;
        const float near = float(size()) / 10.f;
        *out_near = dx * dx + dy * dy < near * near;  // there's no telling the angle there
        return atan2f(dy, dx) * 57.29578f;
    }

   protected:
    bool holds(bool) const override { return true; }
    bool on_event(const event& e) override {
        const bool was = m_pressed;
        bool near;
        switch (e.type) {
            case event_type::press:
                m_pressed = true;
                m_last = angle_of(e, &near);
                m_turned = float(this->position(this->value(), m_sweep * 64)) / 64.f;
                break;
            case event_type::move: {
                const float angle = angle_of(e, &near);
                if (near) break;
                float by = angle - m_last;
                if (by > 180.f) by -= 360.f;
                if (by < -180.f) by += 360.f;
                m_last = angle;
                m_turned += by;
                if (m_turned < 0.f) m_turned = 0.f;
                if (m_turned > float(m_sweep)) m_turned = float(m_sweep);
                this->user_value(this->value_at(int32_t(m_turned * 64.f), m_sweep * 64), e);
                break;
            }
            case event_type::release:
            case event_type::cancel: m_pressed = false; break;
            case event_type::click: return true;
            default: return false;
        }
        if (was != m_pressed) this->invalidate();
        return e.type != event_type::release;
    }
    void on_paint(SurfaceType& destination, const paint_context& context) override {
        const control_style& s = this->style(m_pressed);
        const control_style& plain = this->style();
        const int d = size();
        if (d < 8) return;
        gfx::draw_cache& cache = context.scratch();
        const float cx = float(this->dimensions().width - 1) / 2.f, cy = float(this->dimensions().height - 1) / 2.f;
        const float line = float(d) / 12.f < 2.f ? 2.f : float(d) / 12.f, r = float(d - 1) / 2.f - line / 2.f;
        const gfx::coord_rect ring(gfx::coord(cx - r), gfx::coord(cy - r), gfx::coord(cx + r), gfx::coord(cy + r));
        const float turned = float(this->position(this->value(), m_sweep * 64)) / 64.f, at = float(m_start) + turned;
        const auto arc = [&](float from, float to, color32 c) {
            if (to - from >= .5f) (void)gfx::draw::arc(destination, ring, c, gfx::math::fixed<int32_t, 8>(from), gfx::math::fixed<int32_t, 8>(to), gfx::coord(line), gfx::line_cap::butt, cache, context.clip);
        };
        arc(at, float(m_start + m_sweep), plain.border);
        arc(float(m_start), at, s.accent);
        // the knob itself, and its mark
        const float k = r - line * 1.5f;
        if (k < 2.f) return;
        const gfx::coord_rect face(gfx::coord(cx - k), gfx::coord(cy - k), gfx::coord(cx + k), gfx::coord(cy + k));
        (void)gfx::draw::filled_ellipse(destination, face, s.background, cache, context.clip);
        if (s.border_width != 0) (void)gfx::draw::ellipse(destination, face, s.border, s.border_width, cache, context.clip);
        const float a = at / 57.29578f, m = k * .68f, q = k * .16f < 1.5f ? 1.5f : k * .16f;
        const float mx = cx + cosf(a) * m, my = cy + sinf(a) * m;
        (void)gfx::draw::filled_ellipse(destination, gfx::coord_rect(gfx::coord(mx - q), gfx::coord(my - q), gfx::coord(mx + q), gfx::coord(my + q)), s.handle, cache, context.clip);
    }

   public:
    /// @brief From 0 to 100, at 0, over three quarters of a turn.
    knob() : m_start(135), m_sweep(270), m_pressed(false), m_last(0), m_turned(0) {}
    /// @brief Whether it's being turned.
    /// @return true if it is
    bool pressed() const { return m_pressed; }
    /// @brief The angle that the minimum's at.
    /// @return degrees, clockwise from the right
    int16_t start_angle() const { return m_start; }
    /// @brief How far it turns.
    /// @return degrees
    int16_t sweep() const { return m_sweep; }
    /// @brief Sets where it turns: 135 and 270 to begin with, which leaves a gap at the bottom.
    /// @param start the angle that the minimum's at, in degrees, clockwise from the right
    /// @param sweep how far from there to the maximum, clockwise, from 1 to 360
    void angles(int16_t start, int16_t sweep) {
        m_start = start;
        m_sweep = sweep < 1 ? int16_t(1) : sweep > 360 ? int16_t(360) : sweep;
        this->invalidate();
    }
};
}  // namespace uix
#endif
