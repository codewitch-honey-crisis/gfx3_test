#include <uix_display.hpp>
#include <uix_scroll.hpp>

namespace uix {
namespace {
constexpr uint32_t k_bar_time = 700;
float absolute(float v) { return v < 0.f ? -v : v; }
// past an end, it goes a third as far as the finger does
float pulled(float at, float most) { return at < 0.f ? at / 3.f : at > most ? most + (at - most) / 3.f : at; }
float unpulled(float at, float most) { return at < 0.f ? at * 3.f : at > most ? most + (at - most) * 3.f : at; }
// how far past an end
float past(float at, float most) { return at < 0.f ? at : at > most ? at - most : 0.f; }
}  // namespace

ticker::~ticker() {
    if (m_display != nullptr) m_display->stop(*this);
}

scroll_area::scroll_area()
    : m_x(0), m_y(0), m_vx(0), m_vy(0), m_from_x(0), m_from_y(0), m_goal_x(0), m_goal_y(0), m_grabbed(0, 0), m_finger(0, 0), m_time(0), m_moved(0), m_shown(0), m_dragging(false), m_seeking(false), m_bar(false),
      m_across(true), m_down(true), m_drag_across(false), m_drag_down(false) {}
int32_t scroll_area::scroll_width() {
    int32_t w, h;
    content_dimensions(&w, &h);
    w -= scrolled_control().dimensions().width;
    return !m_across || w < 0 ? 0 : w;
}
int32_t scroll_area::scroll_height() {
    int32_t w, h;
    content_dimensions(&w, &h);
    h -= scrolled_control().dimensions().height;
    return !m_down || h < 0 ? 0 : h;
}
void scroll_area::limits(float* out_x, float* out_y) {
    *out_x = float(scroll_width());
    *out_y = float(scroll_height());
}
void scroll_area::begin(uint32_t now) {
    display_base* const d = scrolled_control().display();
    if (d == nullptr) return;
    if (!ticking()) {
        m_time = now;
        d->start(*this);
    }
    m_shown = now;
}
bool scroll_area::wants(bool across, int moved, bool room) {
    const int32_t most = across ? scroll_width() : scroll_height(), at = across ? scroll_x() : scroll_y();
    if (most <= 0) return false;
    // (a finger going right shows what's to the left)
    return !room || (moved > 0 ? at > 0 : at < most);
}
void scroll_area::grab(spoint16 at, uint32_t now, bool across, bool down) {
    float mx, my;
    limits(&mx, &my);
    m_from_x = unpulled(m_x, mx);
    m_from_y = unpulled(m_y, my);
    m_grabbed = m_finger = at;
    m_moved = now;
    m_vx = m_vy = 0;
    m_drag_across = across;
    m_drag_down = down;
    m_dragging = true;
    m_seeking = false;
    begin(now);
}
void scroll_area::drag(spoint16 at, uint32_t now) {
    // how fast it's going, mostly by the last few reads
    const float t = now - m_moved < 1 ? 1.f : float(now - m_moved);
    const float share = t >= 40.f ? 1.f : t / 40.f;
    if (m_drag_across) m_vx += (float(m_finger.x - at.x) / t - m_vx) * share;
    if (m_drag_down) m_vy += (float(m_finger.y - at.y) / t - m_vy) * share;
    m_finger = at;
    m_moved = now;
    begin(now);
}
void scroll_area::let_go(uint32_t now, uint32_t seen) {
    if (!m_dragging) return;
    m_dragging = false;
    // It had stopped. (By when the finger was last seen: on a slow display it's a while before it's seen to be gone)
    if (seen - m_moved > 80) m_vx = m_vy = 0;
    begin(now);
}
bool scroll_area::on_tick(uint32_t now) {
    const float t = now - m_time > 250 ? 250.f : float(now - m_time);
    m_time = now;
    float mx, my;
    limits(&mx, &my);
    const int32_t was_x = scroll_x(), was_y = scroll_y();
    bool going = true;
    if (m_dragging) {
        if (m_drag_across) m_x = pulled(m_from_x + float(m_grabbed.x - m_finger.x), mx);
        if (m_drag_down) m_y = pulled(m_from_y + float(m_grabbed.y - m_finger.y), my);
        m_shown = now;
    } else if (m_seeking) {
        const float share = 1.f - expf(-t / 90.f);
        if (m_goal_x > mx) m_goal_x = mx;
        if (m_goal_y > my) m_goal_y = my;
        m_x += (m_goal_x - m_x) * share;
        m_y += (m_goal_y - m_y) * share;
        if (absolute(m_goal_x - m_x) < .5f && absolute(m_goal_y - m_y) < .5f) {
            m_x = m_goal_x;
            m_y = m_goal_y;
            m_seeking = false;
        }
        m_shown = now;
    } else {
        going = false;
        const auto coast = [&](float& at, float& v, float most) {
            if (v != 0.f) {
                // the distance that it goes as it slows, whatever the time between frames
                const float slow = past(at, most) == 0.f ? .0032f : .04f, left = expf(-t * slow);
                at += v * (1.f - left) / slow;
                v = absolute(v * left) < .02f ? 0.f : v * left;
            }
            const float over = past(at, most);
            if (over != 0.f) {
                const float back = absolute(over) < .5f ? over : over * (1.f - expf(-t / 70.f));
                at -= back;
                if (absolute(v) > 1.f) v = v < 0.f ? -1.f : 1.f;
                if (absolute(past(at, most)) < .5f && absolute(v) < .05f) {
                    at = at < 0.f ? 0.f : at > most ? most : at;
                    v = 0.f;
                }
            }
            going = going || v != 0.f || past(at, most) != 0.f;
        };
        coast(m_x, m_vx, mx);
        coast(m_y, m_vy, my);
        if (going) m_shown = now;
    }
    const bool showing = going || now - m_shown < k_bar_time;
    if (was_x != scroll_x() || was_y != scroll_y() || showing != m_bar) {
        m_bar = showing;
        on_scroll();
    }
    return showing;
}
void scroll_area::content_changed() {
    if (m_dragging || ticking()) return;  // (the next tick does it)
    float mx, my;
    limits(&mx, &my);
    const float x = m_x < 0.f ? 0.f : m_x > mx ? mx : m_x, y = m_y < 0.f ? 0.f : m_y > my ? my : m_y;
    if (x == m_x && y == m_y) return;
    m_x = x;
    m_y = y;
    on_scroll();
}
void scroll_area::scroll_to(int32_t x, int32_t y, bool smooth) {
    if (m_dragging) return;
    float mx, my;
    limits(&mx, &my);
    m_goal_x = x < 0 ? 0.f : float(x) > mx ? mx : float(x);
    m_goal_y = y < 0 ? 0.f : float(y) > my ? my : float(y);
    m_vx = m_vy = 0;
    display_base* const d = scrolled_control().display();
    if (smooth && d != nullptr) {
        m_seeking = true;
        begin(d->now());
        return;
    }
    m_seeking = false;
    if (m_x == m_goal_x && m_y == m_goal_y) return;
    m_x = m_goal_x;
    m_y = m_goal_y;
    on_scroll();
}
bool scroll_area::bar(bool across, srect16* out_bar) {
    if (!m_bar) return false;
    const int32_t most = across ? scroll_width() : scroll_height();
    const ssize16 d = scrolled_control().dimensions();
    const int length = across ? d.width : d.height, side = across ? d.height : d.width;
    if (most <= 0 || length < 24 || side < 12) return false;
    const int thick = side < 200 ? 3 : side < 500 ? 4 : 6, room = length - 4;
    int size = int(int64_t(room) * length / (int64_t(length) + most));
    if (size < 12) size = 12;
    const int32_t at = across ? scroll_x() : scroll_y();
    // (it gets shorter past an end, rather than going off it)
    int from = int(int64_t(room - size) * at / most), to = from + size - 1;
    if (from < 0) from = 0, to = to < 5 ? 5 : to;
    if (to > room - 1) to = room - 1, from = from > room - 6 ? room - 6 : from;
    *out_bar = across ? srect16(int16_t(2 + from), int16_t(side - thick - 2), int16_t(2 + to), int16_t(side - 3)) : srect16(int16_t(side - thick - 2), int16_t(2 + from), int16_t(side - 3), int16_t(2 + to));
    return true;
}
}  // namespace uix
