#### [← Back to index](index.md)

<a name="10"></a>

# 10. Configuration

Define these for the whole build, and not in one file, as they change the size of objects.

| macro | begins as | |
| --- | --- | --- |
| `UIX_DIRTY_RECTS` | 16 | How many areas a display keeps track of, 1 to 255. There are four lists of them, at 8 bytes an area. More of them draw less when a lot of small things change at once. |
| `UIX_CONTACTS` | 10 | The most fingers that a `pointer_input` follows, 1 to 32. |
| `UIX_INPUT_READS` | 16 | The most times that an input's read in one `update()`, when it says that it has more. |
| `UIX_SCROLL_DISTANCE` | 10 | How far a finger moves, in pixels, before it's scrolling. |
| `UIX_MILLISECONDS()` | the platform's | The clock. See [section 2.9](display.md#2.9). |

`UIX_VERSION_MAJOR`, `UIX_VERSION_MINOR` and `UIX_VERSION_PATCH` are the headers' version, and `uix::version()` is that of the library that was linked.

GFX has [its own](https://github.com/codewitch-honey-crisis/gfx/blob/main/gfx/docs/configuration.md). UIX needs GFX's floating point, so don't define `GFX_NO_FLOATING_POINT`.

[→ Migrating from UIX 1.x](migrating.md)

[← Memory](memory.md)
