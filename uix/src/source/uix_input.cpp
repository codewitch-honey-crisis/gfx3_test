#include <uix_display.hpp>
#include <uix_input.hpp>

namespace uix {
input::~input() {
    if (m_display != nullptr) m_display->remove(*this);
}

pointer_input::pointer_input(on_read_callback_type callback, void* state) : m_slots(), m_on_read(callback), m_on_read_state(state), m_release_delay(0), m_now(0) {}

pointer_input::~pointer_input() {
    if (display() != nullptr) display()->remove(*this);
}
void pointer_input::on_remove() {
    for (size_t i = 0; i < capacity; ++i) {
        capture(i, nullptr);
        m_slots[i].down = false;
        m_slots[i].target = nullptr;
    }
}

void pointer_input::send(size_t index, event_type type) {
    control_base* const target = m_slots[index].target;
    if (target == nullptr || m_slots[index].mute || m_slots[index].scrolling) return;
    event e = {};
    e.type = type;
    e.target = target;
    e.pointer = this;
    e.contact = uint8_t(index);
    e.location = m_slots[index].location;
    e.time = m_now;
    target->raise(e);
}
size_t pointer_input::count(const control_base& target) const {
    size_t n = 0;
    for (const slot& s : m_slots) n += s.down && s.target == &target;
    return n;
}
void pointer_input::capture(size_t contact, control_base* target) {
    if (contact >= capacity || !m_slots[contact].down || m_slots[contact].target == target) return;
    end_scroll(m_slots[contact]);
    send(contact, event_type::cancel);
    // (unless the handler's given it to something else)
    if (!m_slots[contact].down) return;
    m_slots[contact].target = target;
    m_slots[contact].taken = m_slots[contact].decided = true;
    m_slots[contact].mute = false;
}
void pointer_input::end_scroll(slot& s) {
    if (!s.scrolling) return;
    s.scrolling = false;
    scroll_area* const area = s.target != nullptr ? s.target->scrolled_area() : nullptr;
    if (area != nullptr) area->let_go(m_now, s.seen);
}
// Whether a contact that's moved has begun to scroll something that it's in
bool pointer_input::scroll(size_t index) {
    slot& s = m_slots[index];
    if (s.decided || s.target == nullptr) return false;
    const int dx = int(s.location.x) - s.from.x, dy = int(s.location.y) - s.from.y;
    const int ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
    if (ax < UIX_SCROLL_DISTANCE && ay < UIX_SCROLL_DISTANCE) return false;
    const bool across = ax > ay;
    // the innermost with somewhere to go, or else the innermost that can be pulled
    for (int pass = 0; pass < 2; ++pass)
        for (control_base* c = s.target; c != nullptr; c = c->parent()) {
            if (c->holds(across)) {
                s.decided = true;
                return false;
            }
            scroll_area* const area = c->scrolled_area();
            if (area == nullptr || area->m_dragging || !area->wants(across, across ? dx : dy, pass == 0)) continue;
            send(index, event_type::cancel);
            if (!s.down) return true;
            s.target = c;
            s.taken = s.decided = s.scrolling = true;
            area->grab(s.location, m_now, across, !across);
            return true;
        }
    return false;
}
void pointer_input::on_forget(control_base& target) {
    for (size_t i = 0; i < capacity; ++i) {
        for (const control_base* c = m_slots[i].target; c != nullptr; c = c->parent()) {
            if (c != &target) continue;
            capture(i, nullptr);
            m_slots[i].target = nullptr;
            m_slots[i].scrolling = false;
            break;
        }
    }
}
void pointer_input::report(const pointer_data& data) {
    // which contact each point is: by its number, and otherwise the nearest pairs first
    int8_t from[UIX_CONTACTS];  // point to contact
    uint32_t used = 0;
    const size_t count = data.count < capacity ? data.count : capacity;
    for (size_t p = 0; p < count; ++p) {
        from[p] = -1;
        if (data.points[p].id < 0) continue;
        for (size_t i = 0; i < capacity; ++i) {
            if (!m_slots[i].down || (used >> i & 1u) || m_slots[i].id != data.points[p].id) continue;
            from[p] = int8_t(i);
            used |= uint32_t(1) << i;
            break;
        }
    }
    for (;;) {
        int64_t least = -1;
        size_t point = 0, contact = 0;
        for (size_t p = 0; p < count; ++p) {
            if (from[p] >= 0 || data.points[p].id >= 0) continue;
            for (size_t i = 0; i < capacity; ++i) {
                if (!m_slots[i].down || (used >> i & 1u) || m_slots[i].id >= 0) continue;
                const int64_t dx = int32_t(data.points[p].location.x) - m_slots[i].location.x, dy = int32_t(data.points[p].location.y) - m_slots[i].location.y;
                const int64_t d = dx * dx + dy * dy;
                if (least >= 0 && d >= least) continue;
                least = d;
                point = p;
                contact = i;
            }
        }
        if (least < 0) break;
        from[point] = int8_t(contact);
        used |= uint32_t(1) << contact;
    }
    // The ones that are gone, first, so that there's room for new ones
    uint32_t gone = 0;
    for (size_t i = 0; i < capacity; ++i)
        if (m_slots[i].down && !(used >> i & 1u) && (m_release_delay == 0 || m_now - m_slots[i].seen >= m_release_delay)) gone |= uint32_t(1) << i;
    for (size_t i = 0; i < capacity; ++i) {
        if (!(gone >> i & 1u)) continue;
        control_base* const target = m_slots[i].target;
        m_slots[i].down = false;
        if (m_slots[i].scrolling) {
            end_scroll(m_slots[i]);
            m_slots[i].target = nullptr;
            continue;
        }
        send(i, event_type::release);
        // a click's the last of its contacts lifted inside of it
        if (!m_slots[i].taken && target != nullptr && m_slots[i].target == target && this->count(*target) == 0 && target->hit(target->to_local(m_slots[i].location))) send(i, event_type::click);
        m_slots[i].target = nullptr;
    }
    for (size_t p = 0; p < count; ++p) {
        const spoint16 at = data.points[p].location;
        if (from[p] >= 0) {
            slot& s = m_slots[from[p]];
            s.seen = m_now;
            if (s.location.x == at.x && s.location.y == at.y) continue;
            s.location = at;
            if (!s.down) continue;
            scroll_area* const area = s.scrolling && s.target != nullptr ? s.target->scrolled_area() : nullptr;
            if (area != nullptr) area->drag(at, m_now);
            else if (!scroll(size_t(from[p]))) send(size_t(from[p]), event_type::move);
            continue;
        }
        size_t i = 0;
        while (i < capacity && m_slots[i].down) ++i;
        if (i == capacity || display() == nullptr) continue;
        control_base* const target = display()->control_at(at);
        // (it's nobody's if what's there can't be used, even if it can be before it's lifted)
        m_slots[i] = slot{target, at, m_now, data.points[p].id, at, true, target != nullptr && !target->enabled(), false, false, false};
        // touching something that's still going stops it, and does nothing else
        for (control_base* c = target; c != nullptr; c = c->parent()) {
            scroll_area* const area = c->scrolled_area();
            if (area == nullptr || !area->moving()) continue;
            m_slots[i].target = c;
            m_slots[i].taken = m_slots[i].decided = m_slots[i].scrolling = true;
            area->grab(at, m_now, true, true);
            break;
        }
        send(i, event_type::press);
    }
}
void pointer_input::on_update(uint32_t now) {
    m_now = now;
    if (m_on_read == nullptr) return;
    for (int i = 0; i < UIX_INPUT_READS; ++i) {
        pointer_data data;
        data.count = 0;
        data.more = false;
        m_on_read(data, m_on_read_state);
        report(data);
        if (!data.more || display() == nullptr) break;
    }
}
}  // namespace uix
