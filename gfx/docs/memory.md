#### [← Back to index](index.md)

<a name="11"></a>

# 11. Memory

GFX is built for devices where memory is short and not all of it is alike. So it doesn't call `new` or `malloc` behind your back. What needs memory takes an **allocator**, with the heap as the default, and what can use scratch memory can also do without.

<a name="11.1"></a>

## 11.1 Allocators

An `allocator` is a small struct of function pointers. These come with GFX:

| | |
| --- | --- |
| `default_allocator()` | the heap |
| `no_allocator()` | has nothing to give |
| `arena_allocator` | hands out pieces of one buffer, and frees them all at once |
| `chunked_arena_allocator` | an arena that grows, by taking chunks from another allocator |
| `fixed_pool_allocator<Size, Count>` | blocks of one size, never fragments |
| `buffer_allocator` | one block at a time from a buffer |
| `stats_allocator` | wraps another one and counts what goes through it |

Any of them can be passed where an `allocator&` is wanted:

```cpp
static uint8_t memory[16 * 1024];
arena_allocator arena(memory, sizeof(memory));

auto layer = create_bitmap<rgba_pixel<32>>(size16(40, 40), arena);
geometry shape(arena);
shape.circle(20, 20, 18);
draw::filled_path(layer, shape, color<rgba_pixel<32>>::hot_pink);
draw::copy(dst, spoint16(10, 10), layer);
arena.reset(); // all of it back at once
```

When your platform has more than one kind of memory, wrap its functions in an allocator of your own. This is how you'd put a bitmap in external or DMA-capable RAM. Here `malloc` and friends stand in for them:

```cpp
allocator external{
    [](void*, size_t size, size_t) -> void* { return malloc(size); },
    [](void*, void* p, size_t, size_t new_size, size_t) -> void* { return realloc(p, new_size); },
    [](void*, void* p, size_t) { free(p); },
    nullptr,                  // passed to each of them as the first argument
    allocator_caps::heap()};  // it frees and resizes, like a heap

auto frame = create_bitmap<rgb_pixel<16>>(size16(320, 240), external);
free_bitmap(frame, external);
```
An allocator returns null when it's out. Nothing throws. What was asking returns `gfx_result::out_of_memory`, or finds another way.

<a name="11.2"></a>

## 11.2 Draw caches

The anti-aliased draws need somewhere to work: for the [rasterizer's cells](edges.md#8.2), and for a gradient's table of colors. A `draw_cache` is that. It's scratch memory. A draw leaves nothing in it for the next one, and **a draw looks the same with any cache or none.** With more memory it makes fewer passes.

```cpp
static uint8_t buffer[4096];
draw_cache fixed(buffer, sizeof(buffer));                       // a buffer: never grows
static static_draw_cache<4096> built_in;                        // carries its own
draw_cache growing(default_allocator(), 0, 32 * 1024);          // grows as needed, up to 32 KB
draw_cache both(buffer, sizeof(buffer), default_allocator());   // the buffer first, then the heap

draw::filled_ellipse(dst, srect16(20, 20, 299, 219), color<rgb_pixel<16>>::coral, growing);
printf("that would have liked %d bytes\n", int(growing.high_water()));
```

**One cache is enough for an application**, whatever it draws. Make one, and pass it everywhere. If it can grow, give it a limit on a small heap, as a paragraph drawn as one shape can ask for hundreds of kilobytes. `high_water()` tells you what size would have been best.

`draw_cache_none` is a cache that isn't there, for code that has to pass something.

These three are different, and keep things from one draw to the next: `font_glyph_cache` and `text_layout_cache` ([section 10.6](fonts.md#10.6)), and `edge_list` ([section 8.4](edges.md#8.4)).

<a name="11.3"></a>

## 11.3 Staying off the heap

An anti-aliased draw that isn't given a cache borrows up to 4 KB from the heap, and gives it back before it returns. If there's none to be had, it works in 512 bytes of stack instead, and the pixels are the same. On AVR it goes straight to the stack.

To keep a draw off the heap, give it a cache, or pass `no_allocator()` as the last argument. That comes after the clip, and `no_clip()` stands in for one you don't have:

```cpp
using ink = color<rgb_pixel<16>>;
const srect16 r(20, 20, 119, 119);
draw::filled_ellipse(dst, r, ink::coral, draw_cache_none);            // the stack
draw::filled_ellipse(dst, r, ink::coral, no_clip(), no_allocator());  // the same thing
```

To do it for every draw, define [`GFX_NO_DRAW_HEAP`](configuration.md), or point `GFX_DRAW_ALLOCATOR` at an allocator of your own.

The `fast_` shapes and icons never allocate. Images need memory to decode with, and it comes from the allocators you gave [their decoder and image](images.md#9.4).

<a name="11.4"></a>

## 11.4 Data in flash

On most chips constants in flash read like any other memory, and there's nothing to do. AVR and the ESP8266 are different: data marked `PROGMEM` has to be read with special instructions. GFX handles that when you use the `progmem_` types. Everywhere else they're the ordinary types under another name, so the same code works on both.

| instead of | |
| --- | --- |
| `const_bitmap` | `progmem_bitmap` |
| `const_palette` | `progmem_palette` |
| `const_spath16` | `progmem_spath16` |
| `linear_gradient` and the others | `progmem_linear_gradient`... |
| `const_buffer_stream` | `progmem_stream`, for fonts and images |

```cpp
static const uint8_t bits[] GFX_PROGMEM = {0x3C, 0x42, 0x81, 0x81, 0x81, 0x81, 0x42, 0x3C};
const progmem_bitmap<alpha_pixel<1>> ring(size16(8, 8), GFX_PROGMEM_ADDRESS(bits));
draw::fast_icon(dst, spoint16(4, 4), ring, color<rgb_pixel<16>>::white);

progmem_stream file(GFX_PROGMEM_ADDRESS(bits), sizeof(bits)); // a font or an image would go here
```
`GFX_PROGMEM_ADDRESS` reaches all of flash on an AVR with more than 64 KB, where a pointer only gets to the first part.

<a name="11.5"></a>

## 11.5 Streams

Fonts and images are read through a `stream`. The classes are htcw_io's, and GFX brings them into its namespace:

| | |
| --- | --- |
| `const_buffer_stream` | over an array you only read |
| `buffer_stream` | over memory you can also write |
| `file_stream` | a file: by path, or under Arduino from a `File` |
| `progmem_stream` | over PROGMEM |

GFX's decoders need one that can seek as well as read. They keep a reference to it and come back to it on every draw, so it has to stay open for as long as the font or image is in use.

To read from something else, derive from `stream`: `read()`, `getch()`, `seek()` and `caps()` are what's used. Reads are small and jump around, particularly for fonts, so over a slow bus it pays to buffer.

<a name="11.6"></a>

## 11.6 Threads

Nothing in GFX is thread safe, and nothing in it is shared unless you share it. Threads can draw at the same time, as long as each has its own caches, fonts, images, decoders and streams, and they don't draw to the same memory. `draw_cache_none` can be used by any number of them.

[→ Performance](performance.md)

[← Fonts and text](fonts.md)
