#### [← Back to index](index.md)

<a name="5"></a>

# 5. Themes

<a name="5.1"></a>

## 5.1 Styles and themes

A `control_style` is how a control looks in one state. A `control_theme` is one for each: `normal`, `pressed` and `disabled`. One theme does for every kind of control.

| in a style | used for |
| --- | --- |
| `background` | what a control is on: a button's face, a slider's track |
| `border` | its outline |
| `foreground` | text and icons |
| `accent` | what stands out: the filled part of a slider, a switch that's on, the row that's selected |
| `handle` | what's held: the end of a slider, the round part of a switch |
| `border_width` | the outline's width in pixels, or 0 for none |
| `radius` | the corners' radius in pixels: 0 for square, and 255 for as round as can be |

There are two to begin with: `default_theme`, which is light on dark, and `light_theme`.

<a name="5.2"></a>

## 5.2 Which theme a control has

Its own, or else that of the nearest panel it's in that has one, or else `default_theme`. So a theme on the root panel is the application's, and changing it changes everything:

```cpp
main_panel.theme(&uix::light_theme);
main_panel.theme(nullptr);                            // back to the default
```

The colors that a control has setters for (a label's `color()`, say) come before the theme once they're set.

**A panel's background isn't part of its theme.** It has its own `background_color()`.

<a name="5.3"></a>

## 5.3 Making one

Copy one, and change what you like. It has to outlive the controls that use it:

```cpp
static uix::control_theme mine = uix::default_theme;
mine.normal.accent = uix::uix_pixel(255, 128, 0, 255);
mine.normal.radius = mine.pressed.radius = mine.disabled.radius = 0;
main_panel.theme(&mine);
```

A theme can be `constexpr` too, and then it's in flash.

If you change a theme that's being used, call `invalidate()` on what uses it: nothing else says that it's changed.

[→ Events and touch](input.md)

[← Control reference](control_reference.md)
