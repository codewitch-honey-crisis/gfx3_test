#### [← Back to index](index.md)

<a name="9"></a>

# 9. Memory

UIX takes none by itself. Controls, displays and inputs are objects of yours, and they're linked by pointers inside of them. What's big, or whose size depends on what you give it, comes from a `gfx::allocator`:

| what | where it comes from | how much |
| --- | --- | --- |
| the display's buffers | you | [your choice](display.md#2.2) |
| `graph_line` | your array, or an allocator | 2 bytes a sample |
| `graph`, with a `cache_allocator()` | that | its width times its height, in the display's pixels |
| `image_box`, with a `cache_allocator()` | that | its width times its height, in the cache's pixels |
| `qr_code` | an allocator | 56 bytes for 14 characters, and 3917 at the most |
| the glyph and draw caches | their own allocators | see GFX's docs |
| a theme that isn't `constexpr` | you | about 680 bytes on a 32-bit chip |

**An allocator that's a parameter is `gfx::default_allocator()` if you don't give one.** That's the heap, unless GFX's been [told otherwise](https://github.com/codewitch-honey-crisis/gfx3_test/blob/main/gfx/docs/memory.md#11.7): with `GFX_STATIC_HEAP` it's a heap of a fixed size, and with `GFX_DEFAULT_ALLOCATOR` it's one of yours. UIX has no setting of its own for it. Nothing has a `cache_allocator()` until you give it one, and it works without: it draws from the start each time.

If there isn't enough memory for a cache, the control draws without it. If there isn't enough for something that it can't do without, you're told: `qr_code::text()` returns `out_of_memory`, and `graph_line::capacity()` is 0.

**What you don't use isn't linked.** Each control is a template, and scrolling and touch are objects that you make.

To hold it all in one place, make a class that has the controls as members, and sets them up in its constructor. `controls_demo.hpp`, in the test repository's `uix_demo`, does that with every control there is.

[→ Configuration](configuration.md)

[← Writing a control](custom_controls.md)
