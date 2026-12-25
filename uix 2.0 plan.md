# uix 2.0 plan

Dec 23, 2026 · @honey the codewitch

uix 2 is a rewrite of uix on gfx 3, with the same feel as 1.x. It lives in `uix/`, beside `gfx/`, and is packaged for Arduino, PlatformIO, ESP-IDF and Zephyr as gfx is.

## Where it stands

| Step | | State |
| --- | --- | --- |
| 1 | gfx: a clip on `surface`, with docs, sample and tests. The uix package and its test harness | **Done** |
| 2 | Display pipeline: partial and direct modes, 1 to 3 buffers, simulated panels to test against | **Done.** It runs on boards (`espmon_panels/`) |
| 3 | Control, panel, events, contacts, pointer input | **Written and tested on the desktop.** Not the two other update strategies |
| 4 | Styles, then label, button and painter | **Written and tested on the desktop.** Themes for every state, with gradients, textures and shadows (`uix_paint`, `box_style`) |
| 5 | Focus, keyboard and encoder input | **Focus, `key_input` and `joypad_input` are written and tested on the desktop.** Not encoders, with their editing state |
| 6 | Animation | |
| 7 | Gestures and scrolling, measured on boards | **Scrolling is written and tested on the desktop** (`scroll_panel`, `list`, `drop_down`). It draws all of it again for each step. The other gestures are to come |
| 8 | Dock and anchor layouts | |
| 9 | The rest of the controls, and Espmon as the benchmark | **Written and tested on the desktop:** slider, progress bar, knob, gauge, list, drop-down, switch, image and icon boxes, graph, QR code, barcode, battery. Espmon's app runs on it (`espmon/espmon.hpp`). Not the color picker of 1.x |

Not in 2.0, but wanted later: a text box, and an on-screen keyboard. Nothing below should rule them out.

## Ground rules

- **uix allocates nothing.** What needs memory takes one of gfx's allocators, and that should only be caches. The dependency on `htcw_data` is gone.
- **What you don't use isn't linked.** Layouts, animations, gestures and each kind of input are objects that the application makes and hands over. Unused, they cost a null pointer at most.
- **The application owns every object**: controls, inputs, animations, layouts, buffers. uix links them together.
- **One thread for each display.** An interrupt may only store data, or call `flush_complete()`.
- **`update()` never waits.** It's a coroutine: it does some of the work, keeps its place, and returns. `update(false)` does one flush at most, so that something else (audio, say) can be done often. `update()` goes on until the frame's finished, or until there's nothing to do but wait for the panel, and then it returns too. (1.x's went round until a single buffer was free.)
- C++17, and gfx `^3.0.0`.
- **Where it isn't clear what to do, do what LVGL does.**

## Decided

### Results and names

`uix_result` is `gfx_result`, under another name. gfx's position types (`srect16` and the rest) and its text encoders have names in `uix` too, as in 1.x, and they're the same types.

### There's no screen

`display.root(panel)` shows a panel, and fills the display with it. Everything visible is a control. The resolution is given once, to the display. Part of a display is a child panel.

The **display** owns what `screen` had: the buffers, flushing, touch, the dirty rectangles, the palette and the clock. Changing the root in the middle of a transfer is then safe, as the buffers don't belong to it.

### Controls

- `control` is the base of all of them. `canvas_control` is gone.
- **The tree, events and layout go in a base class that isn't a template.** Only painting depends on the pixel type, so only that is compiled for each one.
- **Containers take a fixed array of controls.** The array is walked once, linking the controls through a `next` pointer that each one has. So the array can be temporary, the order in it is the z-order, and adding a control later works as well and doesn't allocate either.

  ```cpp
  main_panel.controls({&header, &list, &ok_button}); // (as built: `controls()` is a container)
  main_panel.controls().push_back(late_arrival);
  ```
- A control is in one container at a time. A copy of one isn't in any.
- **Cost of nesting:** a parent and a `next` pointer for each control, and a first child for each container.

### Painting

- A control paints on a `gfx::surface` of the frame or strip, from (0, 0). The surface's clip is the dirty area, cropped to each container on the way down. Every surface is over the same target, so there's one type at any depth, and a control can't paint outside its panel or the dirty area even if it ignores the clip it's given.
- **Two sets of bounds.** `bounds()` is for layout and touch. The paint bounds take in what's drawn outside of them, such as a shadow (`shadow_dirty_rect()` in gfx says how far). A 100x40 card with a shadow of blur 16 moved down 4 dirties 143x83.
- `on_paint` is given a context with the clip and the shared `draw_cache` and glyph cache.

### Dirty rectangles

- A fixed number of them, set by a macro. When there's no room, the two whose union wastes least are merged.
- **Two lists: what's pending, and what this frame is drawing.** 1.x has one, and loses anything invalidated while a frame is being drawn or in `on_after_paint`. An animation would do that all the time.

### Buffers and update modes

The pipeline is a ring of 1, 2 or 3 buffers.

**What Espmon has to run on**, and so uix and gfx do:

| | panel | memory |
| --- | --- | --- |
| TTGO T-Display | 240x135, `rgb565_be`, partial | no PSRAM |
| CYD | 320x240, partial | no PSRAM |
| MaTouch 4.3" and 7" | 800x480 and 1024x600, RGB, direct | PSRAM |

A partial buffer is a tenth of a frame, and at most 32,768 bytes.

- **Partial mode:** strips or tiles in small buffers, for SPI and the like. The three update strategies of 1.x stay. (Only `throughput` is in so far. The others cut around controls, so they come with those, in step 3.) Two buffers are worth having with DMA. A third only helps when tiles vary a lot in how long they take.
- **Direct mode:** whole frame buffers. It has tests of its own, and matters as much as partial. `update(false)` draws 16384 pixels or so at a time, where 1.x drew the whole frame. (`slice()` sets it.)
  - **RGB and MIPI panels:** buffers are swapped on vsync. Each knows how many frames old it is, and the dirty areas of those frames are painted again: one frame's with two buffers, two frames' with three.
  - **E-paper:** one flush for each frame, with the area that changed. (1.x always gives the whole screen, so there's no partial refresh.) The driver decides between a partial and a full one.

What a third frame buffer is for: with two, a renderer that misses a vsync waits for the next one with nothing to draw into. A model of a 60 Hz panel, not a measurement:

| time to render | 2 buffers | 3 buffers |
| --- | --- | --- |
| 8 ms | 60 fps | 60 fps, a frame more lag |
| 20 ms | 30 fps | 50 fps |
| 30 ms | 30 fps | 33 fps |

It's 750 KiB for an 800x480 RGB565 panel.

### Events

One handler and a state pointer for each control. An event goes to the control, then to each container above it until one says it's handled. So one handler on a panel can serve a whole keypad.

- `press`, `move`, `release`, `cancel`, `click`, `value_changed`, `key`, `focus`, `blur`, `gesture`, `hover`.
- **`click` is a release inside the control.** Sliding off a button and back on before lifting still clicks. `cancel` is when something else takes the touch over, such as a panel that starts to scroll.

### Input

Each device is an object with a read callback, added to the display. A read can say that there's more waiting, so quick taps aren't lost during a slow frame. Other kinds derive from `input`.

| | reports | goes to |
| --- | --- | --- |
| `pointer_input` | contacts, and hovering | the control under it, then whichever captured it |
| `key_input` | the key, the character typed, modifiers, pressed, released or repeated | the focused control |
| `encoder_input` | steps, and a button | the focused control, or moves the focus |

- **Contacts have an id**: the touch controller's own, or else the nearest contact of the last read. Each is captured on its own, so two fingers can hold two buttons, or pinch one control. Up to 10, about 80 bytes. A macro sets fewer.
- **A release says which contacts were lifted, and where they last were.** (Panels report nothing once a finger is up.) That can be outside the control.
- **Hover:** a pointer can be present but not pressed. Styles for it come later.
- **Focus** follows the order of the controls. An encoder has an editing state, so that a click on a slider lets the knob change it.

### Styles

- Whole structs, which can be `constexpr` in flash. To change one thing, copy the struct.
- A control uses its own style, or else the theme of the nearest container that has one, or else a built-in one.
- One style for each state: normal, pressed, disabled, and focused once there's focus. The three together are a `control_theme`.
- **A gradient in a style is a direction and its stops.** gfx's gradients are in the shape's coordinates, so it's made when it's painted, for the control's size. An `any_paint` is too big to put in each style (96 bytes on a 64-bit PC), so styles point to one.

### Animation

LVGL's model (a target, a setter, a start, an end, a duration, an easing curve, a repeat) without its heap list: the application owns the object.

```cpp
animation slide(label1, set_x, 0, 100, 500, ease::out);
disp.start(slide);
```

- `update()` moves animations along before painting, from a clock. There's no timer interrupt. It can say when it next needs calling, so that the application can sleep.
- **The clock mustn't jump**, so not `gettimeofday()`, which does when the time is set. `millis()`, `esp_timer_get_time()` or `k_uptime_get()`, and a macro or a callback to replace it.
- Fixed point. The last step lands on the end value exactly.
- Transitions between styles, and timelines, can be built on it.

### Gestures and scrolling

- **Recognizers are opt-in objects** over contacts: tap, double tap, long press, pan, swipe, pinch, rotate.
- A finger on a button in a scrolling panel presses the button. Past about 10 pixels the panel captures it, and the button gets `cancel`.
- **LVGL doesn't move pixels to scroll.** It draws the whole panel again for each step. What makes it feel like a phone is that it follows the finger, carries on after (losing 10% of its speed a step), and pulls past the ends and springs back. uix does the same, but by elapsed time rather than steps.
- Drawing again is the default way. Two others are worth measuring before building:
  - **Copying the last frame, shifted, and drawing only the new strip.** Direct mode, an opaque panel, nothing on top. The Core2 copies 300x200 in 9 ms from PSRAM, which would be 58 ms for 800x480, so it won't always win.
  - **The panel's own scrolling**, through a driver hook. Usually only full width.
- An SPI panel has a limit of its own: 320x240 at 40 MHz takes 31 ms to send.

### Layout

`dock_layout` and `anchor_layout` are objects over an array of `{&header, dock::top}` and so on, given to a container. Changes only mark a layout as out of date, and it's worked out once in the next `update()`. So there's no need to suspend and resume it. `perform_layout()` does it now, for reading bounds.

## Questions that are open

- Names: everything in the sketches above.
- What else a panel does itself: borders, scroll bars, a layer on top for popups.

## Lessons from uix 1.21.10

These are fixed in 1.x, and 2 has to get them right from the start. Its tests should take them over: see `regression/` in the 1.x fixes.

- Areas invalidated while a frame is drawn, or in `on_after_paint`, were lost, or the list was changed while it was being walked. A control that sets its own properties in `on_before_paint` mustn't make frames go on for ever, though.
- DMA with a wait callback stopped after the first transfer. Every way of finishing a transfer needs tests: at once, by an interrupt, and by waiting.
- Changing the active screen in mid transfer drew in the buffer that was being sent.
- Aligned updates lost a line when the dirty area ended just past a boundary (monochrome panels).
- The touch callback was told that it had room for 20 points, and there was room for 5.
- The control being touched was kept as a place in a list that could move.
- Text wasn't placed again after a resize.
- Members that constructors left out: the same `in_garbage()` trick finds them.

## Before it can be published

- gfx 3.0.0 has to be on the registries, as uix depends on `^3.0.0`.
- ESP-IDF, Zephyr and Arduino builds haven't been tried on the real tools: only CMake, PlatformIO's packaging, and that the files each one lists exist.
