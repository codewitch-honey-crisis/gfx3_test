#### [← Back to index](index.md)

<a name="8"></a>

# 8. Writing a control

<a name="8.1"></a>

## 8.1 The least there is to it

Derive from `control`, and paint in `on_paint()`:

```cpp
template <typename SurfaceType>
class led : public uix::control<SurfaceType> {
    bool m_on;

   protected:
    void on_paint(SurfaceType& destination, const uix::paint_context& context) override {
        const uix::control_style& s = this->style();
        const uix::srect16 all(uix::spoint16(0, 0), this->dimensions());
        gfx::draw::filled_ellipse(destination, all, m_on ? s.accent : s.background, context.scratch(), context.clip);
    }

   public:
    led() : m_on(false) {}
    bool on() const { return m_on; }
    void on(bool value) {
        if (value == m_on) return;
        m_on = value;
        this->invalidate();                           // it looks different now
    }
};
```

A setter does three things: it stops if nothing's changed, stores the value, and calls `invalidate()`.

(`this->` is because the base class is a template. If you only have one display, derive from `uix::control<surface_type>` and leave out both.)

<a name="8.2"></a>

## 8.2 Painting

`on_paint()` is given a GFX [surface](https://github.com/codewitch-honey-crisis/gfx3_test/blob/main/gfx/docs/draw_targets.md#2.4) of the control, so **(0, 0) is the control's own top left**, wherever it is. Anything in `gfx::draw` can draw on it. The `paint_context` has the rest:

| member | |
| --- | --- |
| `clip` | the part that has to be painted, in the control's coordinates |
| `scratch()` | the display's draw cache, or an empty one: pass it to draws that take one |
| `glyphs` | the display's glyph cache, or null |

- **It can be called several times for one frame**, once for each buffer that some of the control is in. So don't change anything in it, and don't count on it being called once.
- **`clip` is a help, not a duty.** Nothing outside of it is drawn, whatever you do. Passing it to draws, and skipping what's outside of it, only saves time.
- **All of `clip` has to be painted if the control says that it's `opaque()`.** What was in the buffer before could be anything.

`style()` is what the theme says about how it looks now: disabled if it's disabled, and `style(true)` for when it's pressed.

With `using namespace uix;`, GFX's types have names in `uix` as well: `angle`, `coord`, `stroke_style`, `linear_gradient` and the rest. They're the same types, so both namespaces can be used at once.

<a name="8.3"></a>

## 8.3 opaque()

Override it if the control paints every pixel in its bounds. Then what's behind it isn't painted, which is often half of the work:

```cpp
class solid_block : public uix::control<surface_type> {
   protected:
    void on_paint(surface_type& destination, const uix::paint_context& context) override {
        gfx::draw::fast_filled_rectangle(destination, context.clip, gfx::color<surface_type::pixel_type>::teal);
    }

   public:
    bool opaque() const override { return true; }
};
```

If it says that it is and it isn't, there's rubbish where it didn't paint. A control with round corners isn't opaque.

<a name="8.4"></a>

## 8.4 Events and size

| override | when it's called |
| --- | --- |
| `on_event(e)` | Before your application's handler has the event. Return `true` if it's been handled: this control's own handler still gets it, but nothing that it's in does. |
| `on_resize()` | Its size has changed. |
| `hit(location)` | To ask if a point's on it, for one that isn't a rectangle. |
| `holds(across)` | To ask if it keeps a finger that's moving that way, so that nothing that it's in scrolls. |

To say that the user has changed a value, raise an event made from the one that did it:

```cpp
class toggle : public uix::control<surface_type> {
    bool m_value = false;

   protected:
    void on_paint(surface_type& destination, const uix::paint_context& context) override {
        gfx::draw::filled_rectangle(destination, context.clip, m_value ? style().accent : style().background);
    }
    bool on_event(const uix::event& e) override {
        if (e.type != uix::event_type::click) return false;
        m_value = !m_value;
        invalidate();
        uix::event changed = e;
        changed.type = uix::event_type::value_changed;
        changed.target = this;
        (void)raise(changed);
        return true;
    }
};
```

For a control with a number in a range, derive from `range_control`, which has the range, the steps and the events already.

<a name="8.5"></a>

## 8.5 Painting a panel

**A panel paints what's in it by itself**, in `panel::on_paint()`. So a class that's derived from `panel` has nothing to do, unless it overrides `on_paint()`. Then it takes that job over, and there are two ways to do it.

**To draw over the controls, or just to add something,** call the panel's and draw after it:

```cpp
class framed_panel : public uix::panel<surface_type> {
   protected:
    void on_paint(surface_type& destination, const uix::paint_context& context) override {
        uix::panel<surface_type>::on_paint(destination, context);      // the background and the controls
        gfx::draw::fast_rectangle(destination, uix::srect16(uix::spoint16(0, 0), dimensions()), gfx::color<surface_type::pixel_type>::white);
    }
};
```

**To have a background of your own,** paint it, and then call `paint_controls()`:

```cpp
class sky_panel : public uix::panel<surface_type> {
   protected:
    void on_paint(surface_type& destination, const uix::paint_context& context) override {
        uix::control_base* const from = cover(context.clip);
        if (from == nullptr) {
            const uix::gradient_stop<uix::uix_pixel> stops[] = {{0, uix::uix_pixel(10, 20, 60, 255)}, {1, uix::uix_pixel(80, 120, 200, 255)}};
            gfx::draw::filled_rectangle(destination, context.clip, uix::linear_gradient(uix::point16(0, 0), uix::point16(0, uint16_t(dimensions().height)), stops));
        }
        paint_controls(destination, context, from);
    }

   public:
    bool opaque() const override { return true; }
};
```

**If you call neither, nothing in the panel is drawn.**

There are three helpers:

- **`paint_controls(destination, context, from)`** paints the controls, from the back to the front, each cut off at the panel's edges. `from` is the first to paint, or null for all of them.

- **`cover(clip)`** finds how much can be skipped. Suppose that a panel has three things in it, and that the part to be painted is all inside the third:

  ```
  background ─ A ─ B ─ C (opaque, and over all of clip)
                       ▲
                       cover() returns this: nothing before it can be seen
  ```

  So the background needn't be painted, and `paint_controls()` can begin with C. It's null if there's no such control, and then the background shows. **It only saves time.** Without it you'd paint your background and call `paint_controls(destination, context)`, and it would look the same.

- **`placed(control)`** is where a control is to be painted. That's its `bounds()`, except in a panel that's scrolled. Scrolling doesn't change the `bounds()` of what's in a panel, so when it's scrolled down by 250, a control at y = 300 still has bounds that say 300, and `placed()` says 50. You need it if you draw something around a control, such as a mark on the one that's chosen, and not otherwise: `paint_controls()` uses it already.

<a name="8.6"></a>

## 8.6 Things that move

A `ticker` is called before each frame, with the time, until it says that it's done. `display::start()` starts one:

```cpp
class blinker : public uix::ticker {
    uix::control_base& m_control;

   public:
    explicit blinker(uix::control_base& control) : m_control(control) {}

   protected:
    bool on_tick(uint32_t now) override {
        m_control.visible(now / 500 % 2 == 0);
        return true;                                  // call it again
    }
};
```

While one's going, `display::state()` is never `idle`.

[→ Memory](memory.md)

[← Scrolling](scrolling.md)
