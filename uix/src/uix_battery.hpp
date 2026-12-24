#ifndef UIX_BATTERY_HPP
#define UIX_BATTERY_HPP
/// @file uix_battery.hpp
/// A battery gauge.
#include "uix_control.hpp"

namespace uix {
/// @brief How full a battery is. It's drawn in the theme's foreground, and filled with its accent, or
/// low_color() when there isn't much left. It lets touches through.
/// @tparam SurfaceType what it's painted on: the display's surface_type
template <typename SurfaceType>
class battery : public control<SurfaceType> {
    uint8_t m_level, m_low;
    bool m_charging;
    uix::orientation m_orientation;
    color32 m_low_color;

   protected:
    void on_paint(SurfaceType& destination, const paint_context& context) override {
        const control_style& s = this->style();
        const bool upright = m_orientation == uix::orientation::vertical;
        const ssize16 d = this->dimensions();
        const int l = upright ? d.height : d.width, t = upright ? d.width : d.height;
        if (l < 8 || t < 5) return;
        const int line = t / 12 < 1 ? 1 : t / 12, tip = l / 14 < 2 ? 2 : l / 14, body = l - tip;
        const auto part = [&](int from, int to, int side1, int side2) {
            return upright ? srect16(int16_t(side1), int16_t(l - 1 - to), int16_t(side2), int16_t(l - 1 - from)) : srect16(int16_t(from), int16_t(side1), int16_t(to), int16_t(side2));
        };
        gfx::draw_cache& cache = context.scratch();
        const color32 none(0, 0, 0, 0);
        helpers::box(destination, part(body, l - 1, t / 4, t - 1 - t / 4), s.foreground, none, 0, line, cache, context.clip);
        helpers::box(destination, part(0, body - 1, 0, t - 1), none, s.foreground, line, t / 6, cache, context.clip);
        const int in = line * 2, room = body - in * 2, filled = (room * m_level + 50) / 100;
        const color32 fill = m_level <= m_low && !m_charging ? m_low_color : s.accent;
        // (never nothing, unless it's empty)
        if (m_level > 0 && t > in * 2) helpers::box(destination, part(in, in + (filled < 1 ? 1 : filled) - 1, in, t - 1 - in), fill, none, 0, t / 12, cache, context.clip);
        if (m_charging) {
            // a bolt, the same way up either way
            const float w = float(upright ? t : body), h = float(upright ? body : t), x0 = 0.f, y0 = upright ? float(tip) : 0.f, u = (w < h ? w : h);
            const float cx = x0 + (w - 1) / 2.f, cy = y0 + (h - 1) / 2.f;
            static constexpr float shape[6][2] = {{.12f, -.36f}, {-.24f, .06f}, {-.03f, .06f}, {-.12f, .36f}, {.24f, -.07f}, {.03f, -.07f}};
            gfx::pointr points[6];
            for (int i = 0; i < 6; ++i) points[i] = gfx::pointr(cx + shape[i][0] * u, cy + shape[i][1] * u);
            (void)gfx::draw::filled_polygon(destination, gfx::const_pathr(6, points), s.foreground, gfx::fill_rule::non_zero, cache, context.clip);
        }
    }

   public:
    /// @brief A full one, on its side.
    battery() : m_level(100), m_low(15), m_charging(false), m_orientation(uix::orientation::horizontal), m_low_color(229, 57, 53, 255) { this->touchable(false); }
    /// @brief How full it is.
    /// @return from 0 to 100
    uint8_t level() const { return m_level; }
    /// @brief Sets how full it is.
    /// @param value from 0 to 100
    void level(uint8_t value) {
        if (value > 100) value = 100;
        if (value == m_level) return;
        m_level = value;
        this->invalidate();
    }
    /// @brief Whether it's charging.
    /// @return true if it is
    bool charging() const { return m_charging; }
    /// @brief Sets whether it's charging, which puts a bolt on it.
    /// @param value true if it is
    void charging(bool value) {
        if (value == m_charging) return;
        m_charging = value;
        this->invalidate();
    }
    /// @brief The level that it's low at: 15 to begin with.
    /// @return from 0 to 100
    uint8_t low_level() const { return m_low; }
    /// @brief Sets the level that it's low at.
    /// @param value from 0 to 100
    void low_level(uint8_t value) {
        m_low = value;
        this->invalidate();
    }
    /// @brief What it's filled with when it's low.
    /// @return the color
    color32 low_color() const { return m_low_color; }
    /// @brief Sets what it's filled with when it's low.
    /// @param value the color
    void low_color(color32 value) {
        m_low_color = value;
        this->invalidate();
    }
    /// @brief Which way up it is.
    /// @return the orientation
    uix::orientation orientation() const { return m_orientation; }
    /// @brief Sets which way up it is: on its side, or standing.
    /// @param value the orientation
    void orientation(uix::orientation value) {
        if (value == m_orientation) return;
        m_orientation = value;
        this->invalidate();
    }
};
}  // namespace uix
#endif
