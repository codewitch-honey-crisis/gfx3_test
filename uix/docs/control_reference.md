#### [← Back to index](index.md)

<a name="4"></a>

# 4. Control reference

Every one of these is a template on the [surface type](architecture.md#1.3). What they all have (bounds, visibility, themes, events) is on [the page before](controls.md).

Setting a value yourself doesn't send `value_changed`. That's for when the *user* changes it, so a handler can set other controls without going round in circles.

<a name="4.1"></a>

## 4.1 label

Text, in any font that GFX has, with an icon beside it if you like.

```cpp
title.font(face);
title.text("CPU");                                    // it isn't copied
title.color(uix::uix_pixel(255, 171, 0, 255));        // until then, it's the theme's foreground
title.text_justify(uix::text_justify::center_left);
title.bounds({0, 0, 99, 29});
```

How big the text is depends on two things:

| `font_size()` | `autosize()` | |
| --- | --- | --- |
| 0 | either | The text is the largest that fits the control. This is how it begins. |
| a size | `false` | The text is that size, and is cut off if it's too big. |
| a size | `true` | The *control* is the size of its text. Its top left stays where it is. |

- **`text_orientation()`** turns it: `uix::text_orientation::vertical_up` reads from the bottom to the top, and `vertical_down` from the top to the bottom. `horizontal` is how it begins. (It's a button's as well. `uix_orientation` is another thing: which way a slider or a switch runs.)
- **`text_wrap()`** breaks long lines. They aren't broken to begin with.
- **`margins()`** is the space at each edge of the control. They're the control's own edges, however the text's turned.
- **`icon(bitmap, side, gap)`** puts an icon on any side of the text, in the text's color. With no text, it's in the middle.
- **`color()`** and **`background()`** take a color, or [a gradient or a texture](themes.md#5.4).
- **`layout_cache()`** keeps the text's measurements, for text that changes a lot.

It lets touches through.

<a name="4.2"></a>

## 4.2 button

Something to press. It has text and an icon, as a label has.

```cpp
ok.font(face);
ok.font_size(18);
ok.text("OK");
ok.on_event_callback([](const uix::event& e, uix::control_base&, void*) {
    if (e.type != uix::event_type::click) return false;
    save_settings();
    return true;
});
```

It's a panel too, for when text and an icon aren't enough. Labels and pictures in it let touches through, so that the whole of it is still one button.

<a name="4.3"></a>

## 4.3 slider and progress_bar

A value along a track, from `minimum()` to `maximum()`.

```cpp
volume.range(0, 11);
volume.step(1);                                       // what the user's values are multiples of
volume.value(5);
volume.orientation(uix::uix_orientation::vertical);   // the maximum's at the top
```

A slider sends `value_changed` as it's dragged, and a `release` when it's let go of. If acting on a value is slow, wait for that.

With keys, the arrows that go its way move it a step, page up and page down a tenth of the way, and home and end all of it. The other two arrows are left to move the focus.

A progress bar has the same members, and can't be touched. When its value changes, only the part that's different is drawn.

<a name="4.4"></a>

## 4.4 knob and gauge

A **knob** is a value that's turned. It follows the finger around its middle from wherever it's touched, so it never jumps. Left and right turn it with keys.

A **gauge** only shows a value, and lets touches through. `pointer()` says how: `gauge_pointer::arc` fills an arc up to it, `needle` points to it, and `both` does both.

```cpp
speed.range(0, 220);
speed.pointer(uix::gauge_pointer::needle);
speed.marks(12);                                      // one for each 20, with one at each end
speed.line_width(6);                                  // the arc's. Until then, it's a tenth of the gauge
speed.value(88);
```

Both have `angles(start, sweep)`, which says where they go, in degrees clockwise from the right. It's 135 and 270 to begin with, which leaves a gap at the bottom. For half a circle, with its flat side down:

```cpp
speed.angles(180, 180);
```

The arc is in the theme's `accent`, on its `background`, and the needle and the marks are in its `foreground`. For a number in the middle, put a label over it.

<a name="4.5"></a>

## 4.5 switch_control

On or off. A tap changes it, and sends `value_changed`. (`switch` is a word in C++ already.)

```cpp
wifi.value(true);
if (wifi.value()) connect();
```

It can be upright, with on at the top. It's round at the ends, and `track_radius` in [its style](themes.md#5.6) makes it as square as you like.

<a name="4.6"></a>

## 4.6 image_box

A picture: PNG, JPEG, SVG or TinyVG, opened with GFX. `fit()` says how it's sized:

| | |
| --- | --- |
| `image_fit::contain` | as big as it can be with all of it showing (to begin with) |
| `image_fit::cover` | as small as it can be with no gaps, and cut off at the edges |
| `image_fit::none` | its own size |

It's decoded each time that it's drawn, and in partial mode that's once for each strip that it's in. **Give it a `cache_allocator()` and it's decoded once**, and copied after that. It takes the control's width times its height in pixels.

```cpp
picture.background_color(uix::uix_pixel(0, 0, 0, 255));
picture.cache_allocator(&psram);
picture.image(&photo_image);
```

The cache is in the display's pixels, which can't be seen through. So for it to be used, there has to be a solid `background_color()`, as above, or else pixels with alpha for the cache: `image_box<surface_type, gfx::rgba_pixel<32>>`.

<a name="4.7"></a>

## 4.7 icon_box

An icon: a bitmap of only alpha, such as one from GFX's tools. It's drawn at its own size, in the middle of the control, in the theme's foreground or in the `color()` that you give it. That can be [a gradient or a texture](themes.md#5.4) too.

<a name="4.8"></a>

## 4.8 painter

A control that a callback paints, for when it isn't worth [deriving one](custom_controls.md).

```cpp
dial.on_paint_callback([](surface_type& destination, const uix::paint_context& context, void*) {
    gfx::draw::filled_ellipse(destination, uix::srect16(0, 0, 99, 99), uix::uix_pixel(0, 200, 83, 255), context.scratch(), context.clip);
});
```

If it paints every pixel, say so with `opaque(true)`, and what's behind it isn't drawn for nothing.

<a name="4.9"></a>

## 4.9 graph

Lines that scroll to the left as samples are added, over a grid.

```cpp
static uix::graph_line cpu(101, uix::uix_pixel(0, 200, 83, 255)), gpu(101, uix::uix_pixel(255, 160, 0, 255));
usage.lines({&cpu, &gpu});
usage.range(0, 100);
usage.cache_allocator(&psram);

usage.add({42, 17});                                  // a sample for each line, in their order
```

Each line holds its last so many samples, in memory of yours or from an allocator.

**The lines needn't be the same length.** The one that holds the most samples fills the graph's width, and all of them have their samples as far apart as its are. So a line with half as many shows the newest half, at the right, and they scroll together. `add()` still gives a sample to each.

```cpp
static uix::graph_line minute(61, uix::uix_pixel(0, 200, 83, 255)), last_ten(11, uix::uix_pixel(255, 64, 129, 255));
usage.lines({&minute, &last_ten});
```

**With a `cache_allocator()`, each sample only draws the end of the lines**, which is many times faster. It's at its best where samples are a whole number of pixels apart, and `best_width()` works that out.

`lines()` is what's in it, and each line's samples can be gone over as well, from the oldest:

```cpp
for (const uix::graph_line& line : usage.lines()) {
    int32_t total = 0;
    for (int16_t sample : line) total += sample;
    if (!line.empty()) report(total / int32_t(line.size()), line.back());
}
```

<a name="4.10"></a>

## 4.10 qr_code and barcode

```cpp
if (link.text("https://example.com") != uix::uix_result::success) link.visible(false);
product.text("400638133393", uix::barcode_type::ean13);
```

They're drawn as big as fits in whole pixels, with the margin that readers need. They're black on white whatever the theme, as not every reader takes them any other way.

`text()` can fail, if it's too long or isn't a kind of text that the code can hold. The text isn't needed afterward.

**To put a logo in the middle of a QR code,** put it in front. There's nothing special about the ones that you see: the code isn't made any differently. It's the error correction that makes up for what's covered, so ask for the most of that:

```cpp
link.bounds({0, 0, 199, 199});
if (link.text("https://example.com", uix::qr_correction::high) == uix::uix_result::success) {
    logo.icon(logo_bitmap);
    logo.color(uix::uix_pixel(230, 60, 20, 255));
    logo_back.background(uix::uix_pixel(255, 255, 255, 255));     // a little white around it
    logo_back.bounds({80, 80, 119, 119});
    logo.bounds({0, 0, 39, 39});
    logo_back.controls({&logo});
    main_panel.controls({&link, &logo_back});
}
```

Keep it to a quarter of the code's width at the most, in the middle, and away from the three big squares. (Codes of 25 to 81 squares were read with a third of their width covered, by two readers. But that leaves nothing for dirt, glare or a poor camera.) An `image_box` does for a picture. Try it with a phone before you print a thousand.

<a name="4.11"></a>

## 4.11 list and drop_down

Rows of text that [scroll](scrolling.md). Only the rows that show are drawn, so there can be as many as you like.

```cpp
list1.font(face);
static const char* const colors[] = {"Red", "Green", "Blue"};
list1.items(colors);                                  // neither the array nor the text is copied, so it's static
list1.selectable(true);                               // a tap marks a row, and sends value_changed

// or ask for each as it's drawn
list1.items([](size_t index, void*) -> const char* {
    static char text[24];
    snprintf(text, sizeof(text), "Row %u", unsigned(index));
    return text;
}, 1000);
```

With keys, up and down go through the rows, and on to the next control past either end. Enter is a tap on the row that's selected. In a drop-down that's open they stay in the list, until enter or escape closes it.

`selected()` is the row that's marked, or -1. In a list that isn't `selectable()`, it's the one that was tapped last, by the time that the `click` is sent. `items()` with nothing in it is the rows' text, to go over.

A `drop_down` is one row, and a list that opens over everything else. Its `items()` **is that list**, so set the rows and the font there:

```cpp
theme_choice.items().font(face);
static const char* const themes[] = {"Dark", "Light"};
theme_choice.items().items(themes);
theme_choice.hint("Choose one");                      // what it says until something is
```

<a name="4.12"></a>

## 4.12 battery

How full a battery is, from its `level()`, on its side or standing. At `low_level()` or under it turns `low_color()`, and `charging(true)` puts a bolt on it.

<a name="4.13"></a>

## 4.13 scroll_panel

A panel that scrolls when what's in it is bigger than it is. See [Scrolling](scrolling.md).

[→ Themes](themes.md)

[← Controls and panels](controls.md)
