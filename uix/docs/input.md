#### [← Back to index](index.md)

<a name="6"></a>

# 6. Events and touch

<a name="6.1"></a>

## 6.1 Handling events

Each control has one handler, and a `void*` for whatever it needs:

```cpp
main_panel.on_event_callback([](const uix::event& e, uix::control_base& sender, void* state) {
    if (e.type != uix::event_type::click) return false;
    if (e.target == &ok) save_settings();
    return true;                                      // it's been handled
}, nullptr);
```

**An event goes to the control, and then to each one that it's in**, until a handler returns `true`. So one handler on a panel can serve everything in it: `e.target` is the control that it happened to, and `sender` is the one that the handler was given to.

| event | when |
| --- | --- |
| `press` | Something came down on it. |
| `move` | That moved. It can be outside of the control now, and it still belongs to it. |
| `release` | It was lifted, inside the control or not. |
| `cancel` | It was taken away: by a panel that's begun to scroll, or because the control was hidden, disabled or taken off the display. There's no `release` or `click` after it. |
| `click` | It was lifted inside of the control. Sliding off and back on again still counts. |
| `value_changed` | The user changed its value. |

An `event` also has the `contact`, the `pointer` that it's from, the `location` in the *display's* coordinates, and the `time`.

**A handler can move, hide, add and remove controls**, and change the display's root. It mustn't destroy the control that the event's for, or anything that it's in.

A disabled control's handler doesn't hear of anything but a `cancel`.

<a name="6.2"></a>

## 6.2 A touch panel

A `pointer_input` calls you each `update()`, to ask what's touching:

```cpp
static uix::pointer_input touch([](uix::pointer_data& data, void*) {
    uint16_t x, y;
    if (read_touch(&x, &y)) data.add(x, y);           // once for each finger
});
disp.add(touch);
```

The callback must not wait. A mouse is the same, and adds a point while its button's down.

- **Numbers.** If your controller has a number for each finger, give it as the third argument. Without one, a point is taken to be whichever was nearest the last time.
- **Queued reports.** If there's another report waiting, set `data.more`, and it's asked again at once. A quick tap isn't lost in a slow frame then.
- **Fingers that come and go.** Some controllers (an FT6x36) lose sight of a finger that's still there. `release_delay(30)` waits 30 milliseconds before it believes them.

<a name="6.3"></a>

## 6.3 Contacts

Each finger is a *contact*. **It belongs to the control that it came down on until it's lifted**, wherever it goes, and each is on its own. So two fingers can hold two buttons, or be on the same control. There can be 10 of them, or as many as [`UIX_CONTACTS`](configuration.md) says.

`event::contact` says which one an event is about. A control that uses several asks the pointer for the rest:

```cpp
if (e.pointer != nullptr && e.pointer->count(*e.target) == 2) pinch(e);
```

<a name="6.4"></a>

## 6.4 Other devices

Derive from `input` for something that UIX doesn't have. `on_update()` is called at the start of each `display::update()`, and it can raise events of its own. Keyboards, encoders and focus aren't in yet.

[→ Scrolling](scrolling.md)

[← Themes](themes.md)
