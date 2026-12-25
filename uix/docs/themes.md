#### [← Back to index](index.md)

<a name="5"></a>

# 5. Themes

<a name="5.1"></a>

## 5.1 Styles and themes

A `control_style` is how a control looks in one state. A `control_theme` is one for each. One theme does for every kind of control.

| in a style | used for |
| --- | --- |
| `background` | what a control is on: a button's face, a slider's track |
| `border` | its outline |
| `border_width` | the outline's width in pixels, or 0 for none |
| `radius` | the corners' radius in pixels: 0 for square, and 255 for as round as can be |
| `shadow_color`, `shadow` | [its shadow](#5.5). There's none to begin with |
| `foreground` | text and icons |
| `accent` | what stands out: the filled part of a slider, a switch that's on, the row that's selected |
| `track_radius` | the corners of what a handle goes along: all of a switch, and the line of a slider. It's 255 to begin with, whatever `radius` is |
| `handle` | what's held: the end of a slider, the round part of a switch. [It has a style of its own](#5.6) |

`background`, `border`, `foreground` and `accent` are [paints](#5.4), so each can be a color, a gradient or a texture.

| in a theme | when it's used |
| --- | --- |
| `disabled` | It isn't `enabled()`, or something that it's in isn't. |
| `pressed` | It's being pressed. |
| `focused` | It has [the focus](input.md#6.5), and there are keys to use it with. |
| `hovered` | A mouse is over it. |
| `normal` | None of those. |

If it's in more than one of those states, the first of them is the one that's used.

There are two themes to begin with: `default_theme`, which is light on dark, and `light_theme`.

<a name="5.2"></a>

## 5.2 Which theme a control has

Its own, or else that of the nearest panel it's in that has one, or else `default_theme`. So a theme on the root panel is the application's, and changing it changes everything:

```cpp
main_panel.theme(&uix::light_theme);
main_panel.theme(nullptr);                            // back to the default
```

What a control has setters for (a label's `color()`, say) comes before the theme once it's set.

**A panel's background isn't part of its theme**, unless it's [`framed()`](controls.md#3.3). It has its own `background()`.

<a name="5.3"></a>

## 5.3 Making one

Copy one, and change what you like. It has to outlive the controls that use it:

```cpp
static uix::control_theme mine = uix::default_theme;
for (uix::control_style* s : {&mine.normal, &mine.pressed, &mine.disabled, &mine.focused, &mine.hovered}) s->radius = 0;
mine.normal.accent = uix::uix_pixel(255, 128, 0, 255);
main_panel.theme(&mine);
```

A theme can be `constexpr` too, and then it's in flash. It's about 680 bytes on a 32-bit chip, so that's where a copy in RAM goes.

If you change a theme that's being used, call `invalidate()` on what uses it: nothing else says that it's changed.

<a name="5.4"></a>

## 5.4 Paints: colors, gradients and textures

Wherever something takes a `uix_paint`, **give it a color, and that's all there is to it.** Any kind of pixel will do:

```cpp
main_panel.background(uix::uix_pixel(16, 18, 22, 255));
main_panel.background(gfx::color<gfx::rgb_pixel<16>>::navy);
```

It takes these as well:

**A gradient that fits itself** to whatever it's painted on, however big that is. This is the one for a theme, where one style is used at every size:

```cpp
static constexpr uix::uix_stop sky[] = {{0, uix::uix_pixel(10, 40, 90, 255)}, {1, uix::uix_pixel(90, 160, 230, 255)}};
main_panel.background({sky, uix::gradient_fit::down});   // or across, diagonal, or outward from the middle
```

**A texture**, from a bitmap with any kind of pixel:

```cpp
static uix::texture_paint wood(wood_bitmap);          // it repeats, from the control's top left
main_panel.background(wood);
```

**Any of GFX's own gradients, or an `any_paint`.** Those are in the control's coordinates, and stay the size that they're made:

```cpp
static constexpr uix::uix_stop embers[] = {{0, uix::uix_pixel(255, 230, 120, 255)}, {1, uix::uix_pixel(200, 40, 0, 255)}};
static const gfx::radial_gradient<uix::uix_pixel> glow(uix::spoint16(60, 20), 80, embers);
title.color(glow);
```

- **Only a color is copied.** Everything else is pointed at, so it has to outlive its use, and it's a compiler error to give a temporary one.
- **They cost time.** Text in a color is drawn a lot faster than text in a gradient. A gradient that goes down is the cheapest, as each row is one color.
- **They cost flash,** about 21 KB on a Cortex-M4, whether a theme has any or not. Define [`UIX_NO_PAINTS`](configuration.md) to leave them out, and then a `uix_paint` can only be a color.
- **A few things are always one color,** and take the first of a gradient's: the lines between a list's rows and its border, a graph's grid and background, scroll bars, and an `icon_box` that's turned.

<a name="5.5"></a>

## 5.5 Shadows

A shadow is a color, whose alpha is how strong it is, and a `shadow_style`, which is GFX's:

```cpp
static uix::control_theme raised = uix::light_theme;
raised.normal.shadow_color = uix::uix_pixel(0, 0, 0, 90);
raised.normal.shadow = uix::shadow_style({0, 3}, 6);  // 3 down, with a blur of 6
raised.pressed.shadow_color = uix::uix_pixel(0, 0, 0, 90);
raised.pressed.shadow = uix::shadow_style({0, 2}, 4).as_inset();   // pressed in
main_panel.theme(&raised);
```

Buttons, switches, drop-downs and panels that are `framed()` have them, and so do handles.

- **It's outside of the control**, on the panel that it's in, and doesn't change its `bounds()`. Leave room for it: it's cut off at the panel's edges, and other controls that are behind are drawn under it.
- **It's drawn again along with whatever it's on**, so shadows make scrolling slower.
- If a style's background can be seen through, use `shadow_edge::cutout`, so that the shadow isn't seen through it.
- They're about 11 KB of flash on a Cortex-M4. `UIX_NO_SHADOWS` leaves them out.

<a name="5.6"></a>

## 5.6 Handles

What's held in a slider or a switch is a box of its own, so `handle` has a background, a border, corners and a shadow that aren't the control's:

```cpp
static uix::control_theme square = uix::default_theme;
square.normal.handle.radius = 3;
square.normal.handle.background = uix::uix_pixel(255, 193, 7, 255);
square.normal.handle.border = uix::uix_pixel(255, 255, 255, 255);
square.normal.handle.border_width = 1;
square.normal.track_radius = 4;                       // or its corners would stick out of a switch's round ends
volume.theme(&square);
```

A slider makes its handle smaller to leave room for a shadow. A switch doesn't draw its handle's border, and the mark on a knob is only the handle's background.

[→ Events and input](input.md)

[← Control reference](control_reference.md)
