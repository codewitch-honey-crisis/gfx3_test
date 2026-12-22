# gfx 3.0 plan

Dec 18, 2026 · @honey the codewitch

## Goals and ground rules

gfx 3.0 is a rewrite with the same general ideas as 2.x. It removes the separate vector canvas: everything draws through `draw::`, on one fixed-point integer rasterizer, with no required heap use.

- **C++17 or better only.** `gfx_cpp14.hpp`, `gfx_color_cpp14.hpp`, `GFX_IF_CONSTEXPR` and the C++14 fallbacks go away. Use `if constexpr`, `inline` variables and fold expressions directly.
- **Endianness is part of the pixel type**, as a template argument. `HTCW_GFX_NO_SWAP` goes away.
- **Pixels are LSB-filled.** A 24-bit pixel in a `uint32_t` sits in bits 0–23, not 8–31.
- **Copy by default.** For scalar types (pixels, points, sizes, rects), the plain verb returns a modified copy and the `_in_place` verb mutates. Every `_inplace` suffix becomes `_in_place`.
- **Paths are the exception.** They are views over caller storage, so every path operation is in place. Their methods are still suffixed `_in_place` for consistency, and paths simply have no copy forms.
- **constexpr wherever it is possible.**
- **Everything draws through `draw::`, in two families.** The `fast_*` routines are aliased, take one solid color and integer geometry, and write runs straight to the destination with no rasterizer. The unqualified routines (`line`, `filled_ellipse`, `filled_polygon`, …) are anti-aliased, take any paint, and come in integer and float overloads with an optional cache. Stroke and fill are separate calls, and no draw routine takes a matrix.
- **No floating point in `gfx_draw_common`.** Floats stop at the float overloads of the public routines and are turned into fixed point there.
- **Gradients and textures are general paints**, usable by every anti-aliased routine, integer or float overload. The `fast_*` routines take a single color only, which is what keeps them free of the rasterizer.
- **No dynamic allocation** unless it can’t be avoided or avoiding it would cripple a feature. Where scratch memory is needed, the caller can supply it, or pass an allocator such as a fixed pool or an arena.
- **Built in stages.** Phase 1 is core, positioning, pixel, palette and bitmap, plus the harness. The draw ops come after.

## Decisions taken

### Channel order: the first channel is the highest

In the logical value, channels are read in declaration order from the most significant used bit downward. `rgb_pixel<24>` is `0x00RRGGBB`. `rgb_pixel<16>` keeps R in `0xF800`. Only the padding moves: it is now above the value instead of below it. This matches datasheets and hex color literals.

### Endianness: the stored integer is the memory sample

You asked for “memory layout only” if it was faster in general, and otherwise for the stored integer to be the memory sample. Neither approach is faster in general, so gfx3 uses the memory sample, as you prefer.

Why neither wins: a byte swap is needed every time a value crosses between channel math and memory. The two approaches only move where the swap happens.

| Operation | Memory sample (chosen) | Logical value |
| --- | --- | --- |
| Fill or clear with one color | Swap once, then store | Swap once, then store |
| Copy or blit between the same pixel type | Raw copy | Raw copy |
| Read or write a pixel to a bitmap | Raw load or store | Swap on each access |
| Get or set a channel | Swap, then shift and mask | Shift and mask |
| Blend one pixel into a destination | Swap destination in, swap result out | Same two swaps, in the bitmap accessors |
| Convert to another pixel type | Swap in, convert, swap out | Swap at the bitmap edges |

The per-pixel costs come out equal. Choosing the memory sample has two side effects. A pixel’s integer can be compared directly with bytes in a frame buffer. And a constexpr pixel literal for a non-native endianness looks byte-swapped in a debugger. Accessors such as `channel<>()` and `logical_value()` hide that.

For non-native pixels, the memory sample is loaded so that its bytes fill from the LSB. A big-endian `rgb_pixel<24>` on a little-endian CPU holds memory bytes `R, G, B` as `0x00BBGGRR`. Its logical value is still `0x00RRGGBB`. When the CPU is big-endian too, the pixel type is simply native and nothing is swapped.

Endianness only applies to byte-multiple pixels of 16 bits or more. Pixels narrower than a byte, or a non-whole number of bytes such as 18 bits, are packed MSB-first within each byte, as bitmaps already do for 1, 2 and 4 bits. For these the endian argument has to be `native`, and the code checks this with a `static_assert`.

### Curves: a geometry that is its own edge source (decided and built Dec 19, session 8)

This replaced the earlier measure-then-flatten `path_builder`. [The Geometry section below explains it in full.](#paths) In short:

1. A `geometry` records SVG's path commands (move, line, horizontal, vertical, quadratic, cubic, their smooth forms, arc, close), each absolute or relative, and SVG's basic shapes, into a buffer, an allocator, or both.
2. It is itself an edge source. Curves are cut into lines each time the rasterizer walks it, so no point array is ever stored.
3. `geometry` is 24.8 fixed point, `geometry16` is 12.4 (half the memory), and `geometryr` is float, as with `matrix` and `matrixr`.

### Dependencies: keep htcw\_bits and htcw\_io

The gfx3 core keeps using `htcw_bits` (word types, endian detection, `swap`) and `htcw_io` (streams). The harness fetches `htcw_io` 1.4.9, which brings in `htcw_bits` 1.4.7. `htcw_data` and `htcw_ml` are only needed later, for SVG and TVG, so they are added when those land. The duplicates in gfx\_core (`helpers::is_same`, `tuple`, `gfx_move`) are deleted where htcw\_bits or the language already covers them.

### Naming: fast\_\* and unqualified draws

The name says which family a routine is in, not which geometry type it takes. The 2.x unqualified draws become `fast_*`. The 2.x `aa_` routines and the planned `v_` routines merge into the unqualified names, as integer and float overloads.

| Family | Names | Edges | Color | Geometry | Machinery |
| --- | --- | --- | --- | --- | --- |
| fast | `fast_point`, `fast_line`, `fast_rectangle`, `fast_filled_rectangle`, `fast_ellipse`, `fast_filled_ellipse`, `fast_arc`, `fast_filled_arc`, `fast_rounded_rectangle`, `fast_filled_rounded_rectangle`, `fast_polygon`, `fast_polyline`, `fast_filled_polygon` | aliased | one color, any pixel type | integer: `spoint16`, `srect16`, `const_spath16` | direct runs through `fill`/`point`; no rasterizer, no cache, no allocation |
| unqualified | `line`, `rectangle`, `ellipse`, `arc`, `rounded_rectangle`, `polygon`, `polyline`, `path`, and the `filled_` pairs | anti-aliased | any paint: color, gradient, texture | integer and float overloads | shared coverage, paint and composite |

The rasterizer behind the unqualified family is one fixed-point cell rasterizer, used by every shape, with fast paths so it doesn't fall behind 2.x's `aa_` routines (see Draw architecture). Output is close to the SVG rules, not pixel-exact.

## Layering and module map

*Diagram: Every anti-aliased draw shares one integer pipeline (gfx3 layers · API, geometry, shared pipeline, destination)*

Geometry differs by entry point, but the anti-aliased routines share coverage, paint and composite. That is why gradients and textures work with every anti-aliased routine, and why floats never reach `gfx_draw_common`. The `fast_*` routines skip that pipeline: they take one color and write runs directly. Phase 1 builds the bottom row: pixel, palette and bitmap.

## Phase 1 design: core, positioning, pixel, palette, bitmap

Phase 1 delivers the value types and the bitmap, plus tests for clear, fill and point. Nothing in phase 1 allocates.

### Core (`gfx_core.hpp`)

- Requires C++17. On MSVC it needs `/Zc:__cplusplus`, and the library target sets that flag publicly.
- Keeps `gfx_result`, `GFX_FORCE_INLINE`, the `GFX_BIG_ENDIAN / GFX_LITTLE_ENDIAN` overrides and the stream aliases.
- Adds `enum struct endian { little, big, native }`.
- `line_cap`, `line_join` and `fill_rule` stay, but move to the draw headers when they land. `stroke_style` becomes fixed point at the `draw_common` level.
- **Preprocessor names drop `HTCW_`.** Every gfx3 define is `GFX_*`: `GFX_CORE_HPP`, `GFX_VERSION_MAJOR`, `GFX_BIG_ENDIAN`, and so on. The only `HTCW_*` names left are the ones htcw\_bits itself reads (`HTCW_BIG_ENDIAN`, `HTCW_LITTLE_ENDIAN`, `HTCW_MAX_WORD`). gfx\_core forwards the `GFX_` endian overrides to those, so users never set an `HTCW_` define for gfx.
- Floating point is assumed by default. Defining `GFX_NO_FLOATING_POINT` compiles out every public float API. That covers `channelr` and the other float pixel accessors and constructors, float blend overloads, `pointf`/`rectf`/`pathf`, `matrixr`, `geometryr`, the float overloads of the draw routines, and float gradient and texture constructors. The integer and fixed-point core (`fast_*`, the integer overloads and `gfx_draw_common`) is unaffected, because it never uses floats.

### Math (`gfx_math.hpp`)

All the arithmetic that isn't specific to one module lives in `gfx::math`, so there is one copy in flash.

- **Integer helpers:** `clamp`, `abs`, `trunc_div`, `floor_div`, `ceil_div`, `round_div`, `mul_div` (a rounded a·b/c in a wider type) and `isqrt`.
- **Fixed point on plain integers**, with the fraction bits as a template argument: `fx_one`, `fx_half`, `fx_from_int`, `fx_floor`, `fx_ceil`, `fx_round`, `fx_frac`, `fx_mul`, `fx_div`, `fx_rescale<From, To>`, `fx_lerp` and `fx_sqrt`, plus the float conversions (compiled out by `GFX_NO_FLOATING_POINT`). The pixel conversions and the fast draws use these.
- **`fixed<T, Frac>`**, a value type built on those functions, with operators and explicit conversions between precisions. Aliases: `fixed16_16`, `fixed24_8` and `ufixed16_16`. It is meant for the anti-aliased overloads and public geometry.
- **Trig in whole degrees:** `sin_deg` and `cos_deg`, scaled by 32767. They use the 2.x/LVGL table, stored once as an inline variable.
- **Rounding is chosen for code size.** Fixed-point results round halves up with one add and a shift, and have no sign branch. Integer division rounds halves away from zero.
- **No 64-bit divides on the hot paths.** They are a slow library call on ESP32 and other 32-bit MCUs.
  - Where the operand width is known at compile time, `uint_for_bits<N>` picks 32-bit math. Channel blends, `channel8` and the palette distance do this, so they never divide in 64 bits for channels of 24 bits or less.
  - Elsewhere, the division helpers check at run time and divide in 32 bits when the operands fit.
  - Compositing over an opaque background normalizes with a shift. Over a translucent background, the weights drop to Q12 so the divide is a 32-bit one.

### Positioning (`gfx_positioning.hpp`)

- `pointx`, `sizex` and `rectx` are fully constexpr literal types.
- Each operation comes as a pair: `offset()` returns a copy, and `offset_in_place()` mutates and returns `*this`. The same goes for `inflate`, `normalize`, `center`, `center_horizontal`, `center_vertical`, `crop`, `flip_horizontal`, `flip_vertical`, `split`, `merge` and so on.
- `pathf` stays what it already is: a non-owning view of `size` and `point*`. Every operation on it is in place and keeps the `_in_place` suffix, with no copy counterpart: `offset_in_place`, `scale_in_place`, `transform_in_place`. Read-only queries such as `bounds()` and `intersects()` return values.
- **Yes, a const path is needed.** Without it, a `const pointf[]` (for example a constexpr table in flash) can’t be drawn without a `const_cast`. It is cheap to add. One template, `basic_path<PointT>`, covers both cases. `pathf` is `basic_path<pointf>` and `const_pathf` is `basic_path<const pointf>`. The mutating members are only enabled when the point type isn’t const, and a `pathf` converts implicitly to a `const_pathf`. Every `draw::` routine takes `const_pathx`.
- A path can be built from an array with `template<size_t N> constexpr basic_path(PointT (&points)[N])`, so `draw::polygon(bmp, const_pathf(kStar), ...)` needs no size argument.

### Pixel (`gfx_pixel.hpp`)

The declaration becomes `template <gfx::endian Endian, typename... ChannelTraits> struct pixel;`. The aliases default to native order: `rgb_pixel<16>`, `rgb_pixel<16, endian::big>`, `rgba_pixel<32>`, `gsc_pixel<8>` and so on. The metadata is kept: the `channel_by_index`, `channel_by_name`, `has_channel_names` and `is_color_model` traits, the color models, and `color<P>` named colors.

Storage is held in two forms:

- `value`: the stored memory sample in `int_type`, LSB-filled (see Decisions).
- `logical_value()`: constexpr. It equals `value` when the pixel is native.

The pixel API moves to copy by default:

| 2.x | 3.0 copy (returns a new pixel) | 3.0 in place (mutates, returns `*this`) |
| --- | --- | --- |
| `channel<I>(v)` mutates | `channel<I>(v)` | `channel_in_place<I>(v)` |
| `channel<Name>(v)` mutates | `channel<Name>(v)` | `channel_in_place<Name>(v)` |
| `channel8<I>(v)`, `channelr<I>(v)` | same names, return a copy | `channel8_in_place`, `channelr_in_place` |
| `blend(rhs, ratio, &out)` | `blend(rhs, ratio8)` | `blend_in_place(rhs, ratio8)` |
| `premultiply()` | `premultiply(amount)` | `premultiply_in_place(amount)` |
| `convert(src, &dst)` | `convert<Dst>(src)`, constexpr, for non-indexed types | n/a |

Getters such as `channel<I>()` and `channel8<I>()` are unchanged. Conversions involving palettes keep the `gfx_result` + out-parameter form, because a palette lookup can fail. Floating-point channel accessors (`channelr`) are kept as a convenience, but the internal conversion and blend math stays Q16 integer, as 2.11 already does it. Blend ratios are 8- or 16-bit integers, with float overloads that convert to them.

#### 18-bit pixels

The `using` aliases keep their 2.x meaning: the number is the total bit count. `rgb_pixel<16>` is 16 bits and `rgb_pixel<18>` is a packed 18-bit 6/6/6 pixel, exactly as the alias computes it today. The only change to the aliases is the new endian argument, which defaults to `native`.

The display format is a separate helper, built the way you define it by hand: from `channel_traits` with `nop` padding channels.

- **`rgb666_pixel<E>`** is `R6, nop2, G6, nop2, B6, nop2`: 24 bits, with each color in the top 6 bits of its own byte. ILI9341, ILI9488 and ST7796 panels take this over SPI. Because it is byte-aligned, endianness applies.
- **Hand definitions:** the helper has three `nop2` channels (24 bits), the same as hand-written 2.x definitions. A definition with only the two inner nops is 22 bits; because gfx3 fills from the top, its R lands in the low bits of the first byte. The phase 1 tests pin both layouts.

Converting between the two is an ordinary pixel conversion.

#### Pinned layouts

The phase 1 tests pin literal values in a table: R=0x12, G=0x34, B=0x56 stored as `rgb_pixel<16>`, `rgb_pixel<24>` and `rgba_pixel<32>` in both endiannesses, as `rgb666_pixel` and `rgb_pixel<18>`, and as 1-, 2- and 4-bit grayscale. Each row checks `value`, `logical_value()` and the bytes in a bitmap buffer.

### Palette (`gfx_palette.hpp`)

The concept is unchanged. A palette points at a caller table, which may be constexpr, so it never allocates. Nearest-color search moves to integer distance (`diff_sum8`). Each palette is a cheap value type, and bitmaps hold it by pointer as they do now.

### Bitmap (`gfx_bitmap.hpp`)

Bitmaps keep their 2.x role and features. They stay non-owning views, support any bit depth, and keep palettes, `point`/`fill`/`clear`, pixel iterators and proxies, blt spans, `sizeof_buffer` and `create_bitmap`. Bitmaps stay thin, because `draw::` does the real work through the source and destination concept. These eight improvements are accepted for phase 1:

1. **Row alignment in the type.** `bitmap<P, Pal, RowAlignment>` fixes the memory layout at compile time, so the type still tells you the footprint. `RowAlignment` 0 (the default) packs rows end to end, as in 2.x. N starts every row on an N-byte boundary, for GDI DIBs (4) or DMA-aligned rows. `sizeof_buffer(size)` is `constexpr`, so it sizes static and dynamic buffers alike. Bitmaps have no runtime stride.
2. **Surfaces instead of sub-views.** `surface<Target>` (in `gfx_surface.hpp`) is a rectangle of any draw target, used as a draw target itself, modeled on uix’s `control_surface`. It translates and clips, and the rectangle may hang off the target’s edges, for a control scrolled partly off screen. It passes `fill`, `clear`, `copy_from` and `span`/`cspan` through to the target, so the target’s fast paths survive, and `visible_bounds()` gives the part that lies on the target. It works at every bit depth, and surfaces nest. A surface is read-only over a const target, readable and writable otherwise. It is a template, not virtual, and it must not outlive its target.
3. **Fixed storage helper.** `static_bitmap<P, W, H>` owns a correctly sized array, which works as a global or on the stack, with no heap.
4. **Allocator-aware creation, still a helper.** `create_bitmap(size, allocator& = default_allocator())` allocates and nothing more; there is no malloc-function overload (wrap another heap, such as `ps_malloc`, in an `allocator`). As in 2.x, the bitmap never owns or frees its memory. Its rows are packed, so `bmp.buffer().data` is the allocated pointer for the caller to free. `create_bitmap_from(source, size, ...)` clones an empty, writable bitmap of a source, palette included. For padded rows, allocate `sizeof_buffer(size, stride)` yourself.
5. **Raw access through spans.** `begin()`, `end()` and `row()` are gone. `span(pt)` / `cspan(pt)` return a `gfx_span` / `gfx_cspan` from a pixel to the end of its row (or a surface’s edge), for byte-aligned pixel types. `buffer()` / `cbuffer()` return the bitmap’s whole block, row padding included.
6. **Faster fills.** `fill`/`clear` use the memory sample directly: a pattern store for 8-, 16- and 32-bit pixels, and a 3-byte pattern for 24-bit.
7. **Draw targets are checked, caps are gone.** `is_draw_source_v<T>` (readable) and `is_draw_destination_v<T>` (writable) give readable `static_assert` errors in place of deep template failures. `gfx_caps` is removed from the contract. Draw code asks the type directly: `has_fill_v`, `has_clear_v`, `has_span_v`, `has_cspan_v` and `has_copy_from_v<Dst, Src>`.
8. **`[[nodiscard]]` where failure is realistic.** Calls that allocate or do I/O (`create_bitmap`, and later image and font loading) warn when their result is ignored. Defining `GFX_STRICT` extends that to every `gfx_result`.

### Phase 1 tests

- Pixel layouts (the pinned table above), constexpr round trips, `channel` vs `channel_in_place`, and `convert<>` across RGB, gray, YCbCr and indexed.
- Bitmap `clear` and `fill` (full and rect, clipped edges) at 1, 4, 8, 16, 18 and 24 bits and big/little 565, `point` reads and writes, iterators, stride and views.
- Each visual test also writes a `.bmp` to `out/` through the gfx-independent writer.

### Phase 1 implementation notes

- **Default pixels:** a default-constructed pixel takes each channel’s default value, so alpha is opaque. In 2.x the value was zeroed.
- **Constructors with padding:** pixels that have `nop` channels also get a constructor that skips them, so `rgb666_pixel<>(r, g, b)` works.
- **RGBW:** RGB to RGBW is now integer math. W takes three times the common component, which inverts the 2.x RGBW-to-RGB rule. 2.x used float trigonometry here.
- **YCbCr:** YCbCr to RGB uses Q16 coefficients, not 2.x’s 8-bit intermediate, so results can differ by 1.
- **`[[nodiscard]]`:** copying methods (`offset()`, `channel<>(v)` and so on) always warn when their result is ignored, because that is always a bug. `gfx_result` is only `[[nodiscard]]` under `GFX_STRICT`; otherwise just the calls that allocate or do I/O warn.
- **2.x bugs fixed:**
  - rect `inflate_inplace` (set `y1 = -y`)
  - `delta_x` and `delta_y` direction
  - `gsc_palette::nearest`
  - operator precedence in the 1-bit fill offset
- **Row access:** bitmaps no longer implement the virtual `blt_span` interface. `row(y)`, `stride()` and `gfx_caps::blt_rows` replace it.
- **Views:** views work at every bit depth, because they carry a bit offset.
- **Not yet compiled with MSVC.**
- **Ownership:** bitmaps never own or free memory. `create_bitmap` / `create_bitmap_from` only allocate (from an `allocator`, the heap by default), and the caller frees `bmp.buffer().data`. `static_bitmap` holds its buffer by value.

## Allocation policy and allocators

**Platforms:** nothing platform-specific appears in the public API, allocators included. To use a particular heap (a second RAM bank, external RAM, DMA memory), the app wraps that heap's functions in an `allocator`. Platform-specific code inside the library (an asm row blender for a common MCU, say) is fine when it is conditionally compiled with a portable fallback and invisible to callers.

### PROGMEM (flash that ordinary loads can't read)

Arduino specifics are dropped for 3, except PROGMEM. On AVR flash is its own address space, and on ESP8266 it must be read 32 bits at a time, so data there is read with `pgm_read_*` / `memcpy_P`. Everywhere else flash reads like RAM. (Landed Dec 18, session 5.)

- **Detection:** `GFX_HAS_PROGMEM` is defined on AVR and ESP8266, and `GFX_PROGMEM_FAR` on AVRs with more than 64 KB of flash. `GFX_NO_PROGMEM` turns it off, and defining `GFX_HAS_PROGMEM` yourself turns it on for another chip whose pgmspace has `PROGMEM` and `memcpy_P`. `GFX_PROGMEM` marks a table for flash.
- **`memory_space { ram, progmem }`:** a template parameter on the types that read caller data, with aliases. Where there's no PROGMEM, `progmem == ram`, so the aliases *are* the plain types, at no cost (the same trick as `endian::native`).
  - `const_bitmap<P, Pal, Align, Space>` and `progmem_bitmap<P, Pal, Align>`. A flash bitmap points at a distinct byte type, so code that would read it with ordinary loads doesn't compile. It has no `cspan()` or `cbuffer()`; it has `pspan()` instead, for `memcpy_P`.
  - `const_palette<P, M, Space>` and `progmem_palette<P, M>`.
  - `basic_path<PointT, Space>` and `progmem_pathx<T>` (`progmem_spath16`, `progmem_pathf`, …). The polygon and polyline draws take `progmem_spath16` too.
- **gfx's own tables** (the sin table, the CGA and EGA tables) are in flash there. `sin_deg`, `cos_deg` and the palette entries are therefore `constexpr` except where `GFX_HAS_PROGMEM` is defined.
- **`draw::copy`** from a flash bitmap: one `memcpy_P` per row for the same type, a 64-byte window per row for conversions and blends.
- **Streams** already read flash through htcw_io's `const_buffer_stream`.
- **Which chips matter:** ESP8266 and 8-bit AVR all the way (the goal: TrueType on an 8-bit AVR, at least in theory). SAMD51 (Cortex-M4) and the other ARM, ESP32 and RP2040 parts read flash like RAM, so the `progmem_*` types are the plain ones there (checked with arm-none-eabi-g++ for Cortex-M4).
- **AVR limits, fixed:**
  - `size_t` and `ptrdiff_t` are 16 bits there. Bit positions, pixel indexes and `sizeof_buffer()` use `index_t` (at least 32 bits; `size_t` elsewhere), and iterators use `index_diff_t`.
  - AVRs with more than 64 KB of flash (`GFX_PROGMEM_FAR`) hold flash addresses as 24-bit `progmem_address` values, read with `memcpy_PF` / `pgm_read_*_far`. `GFX_PROGMEM_ADDRESS(var)` gets one, and every `progmem_*` type and `progmem_stream` takes one. A plain pointer still works for the first 64 KB.
  - One C object can't be over 32 KB on AVR, so bigger assets are linked in from assembly (`.incbin` into a `.progmem` section) and declared `extern`. `test_avr/` does that with an 80 KB image and runs in simavr on an ATmega1284.
- **gfx's tables** are defined once, in `gfx_core.cpp`, where they're in PROGMEM. Inline variables in a named section can lose their definitions at link time.
- **`progmem_stream`** (in `gfx_core.hpp` for now): a read-only, seekable stream over flash at a `progmem_address`, with 32-bit size and position. It's how fonts and images stored in flash get read.

### Notes for htcw_io (when it's open for changes)

- (Done in the session 18 zip, for 2.0.1: `const_buffer_stream` reads plain memory, `io::progmem_stream` reads flash with far addresses and 32-bit sizes.) **Fix its 64 KB limits.** `const_buffer_stream` reads with `pgm_read_byte` through a near pointer and keeps its size and position in `size_t`. On AVR that reaches only the first 64 KB of flash and 64 KB of data. It needs far addresses and 32-bit sizes, as `progmem_stream` has.
- **Move `progmem_stream` into htcw_io** and leave a `using` alias in gfx.
- **Move text encoding into htcw_io** when the fonts land: 2.x's `gfx_encoding` (UTF-8 and the other encodings text layout reads with) belongs with the streams, not in gfx.

Nothing in gfx3 allocates unless the caller asks it to. Anything that needs scratch memory gets it from a cache object, and a cache is backed by either a caller buffer or an allocator.

### The allocator interface

The allocator is a small, type-erased struct, so any routine can take one without becoming a template on it:

```cpp
struct allocator {
    void* (*allocate)(void* state, size_t size, size_t align);
    void* (*reallocate)(void* state, void* ptr, size_t old_size, size_t new_size, size_t align); // may be null
    void  (*deallocate)(void* state, void* ptr, size_t size);
    void* state;
};
allocator& default_allocator();   // malloc/realloc/free
```

Passing the old size to `reallocate` and the size to `deallocate` lets pool and arena allocators skip a header on every block.

Shipped allocators (`gfx_memory.hpp`). Each converts to `allocator&`, can't be copied, and returns null on failure:

- **`arena_allocator`** is a bump pointer over a caller buffer, with `reset()`, `save()`/`rewind()` and no per-block free except the newest block. The newest block grows and shrinks in place. It suits per-frame and per-draw scratch: flattening, stroking, rasterizer cells, glyph outlines.
- **`chunked_arena_allocator`** is an arena that takes chunks from a backing `allocator` (a heap, usually), optionally starting in a caller buffer. Blocks never move. The newest block grows in place while its chunk has room; a block alone in its chunk grows by reallocating the chunk through the backing allocator, so a heap can extend it without fragmenting. It suits work of unknown size, such as decoding a downloaded image.
- **`fixed_pool_allocator<BlockSize, Count>`** holds same-size blocks on a free list in static storage. It suits long-lived objects of one size, such as glyph cache entries.
- **`buffer_allocator`** is a single-shot allocator over one buffer. It fails if a second live block is requested.

### Caches

A `draw_cache` (`gfx_draw_cache.hpp`, landed Dec 18, session 6) is one non-template type. Every anti-aliased draw has an overload that takes a `draw_cache&` (session 17; it was a pointer) and one without it, and `draw_cache_none` stands in where one must be passed. It holds the rasterizer's cells now, and will hold the gradient table later. You can build it these ways:

- **Over a fixed buffer:** `draw_cache(buffer, size)`. It never grows. When the buffer is too small for a shape, the rasterizer works in horizontal bands (and tiles, for a row that still doesn't fit), so a draw still succeeds, only slower.
- **With its own storage:** `static_draw_cache<Size>`, for a global or static cache. On AVR, declare it at namespace scope: a function-local static with a constructor needs `__cxa_guard_*`, which avr-libc lacks.
- **Over an allocator:** `draw_cache(allocator&, initial, max)`. It grows on demand up to `max` (0: no limit) and keeps its memory between calls; `release()` gives it back. If the allocator fails, the draw bands in whatever it already has. Any gfx_memory allocator works (an arena over a static buffer, say).
- **A buffer first, then an allocator:** `draw_cache(buffer, size, allocator&, max)`. Small shapes never touch the allocator.
- **Not at all.** A routine passed `nullptr` uses a `GFX_DRAW_CACHE_STACK_SIZE` (512-byte) stack buffer, and bands.

`high_water()` is the most memory any one draw wanted. A cache that size draws those shapes in one pass.

### Stack budget

Stack is as scarce as heap on the targets that matter. FreeRTOS tasks often have only a few KB, and 2.x saw draws fail with a 256-entry table on the stack. So every `draw::` routine has a documented worst-case stack use. Large scratch (cells, lookup tables, flattened points) goes in the cache when there is one, and otherwise in small fixed stack buffers, never in large arrays. The ESP32 build of `gfx_bench` is compiled with `-fstack-usage` and reports each routine’s frame size, so a regression shows up as a number, not a crash. The budget target is a few hundred bytes per call; the exact figure is set from the first measurements.

The last case is the important guarantee: every `draw::` routine works with no heap at all. Caches only buy speed.

## Draw architecture

Every anti-aliased routine goes through three shared stages in `gfx_draw_common`: coverage, paint and composite. All three use only integer and fixed-point math. Floats exist only in the float overloads of the public routines, and they are converted once at entry. The `fast_*` routines use only the clipping and solid-color run writer from `gfx_draw_common`.

### Coverage: one fixed-point scanline rasterizer

**Written fresh (decided and landed Dec 18, session 6), in `gfx_draw_raster.hpp`.** It uses the same area/cover cell method as FreeType's gray raster, but none of its code:

- 24.8 coordinates; integer coordinates are pixel corners, so an axis-aligned AA polygon covers exactly the pixels `fast_filled_polygon` fills.
- Cells (12 bytes: cover, area, x, next) are kept per row in sorted linked lists inside the cache, so there's no sort pass. The cell being accumulated stays in registers until the edge moves on.
- Non-zero and even-odd fill rules.
- **Banding and tiling:** the first band's height comes from an upper bound on the cells (a pre-pass over the edges), halved because shapes share cells. An overflow halves the band. At one row, it halves the tile width instead, so any cache of 16 bytes or more finishes. Edges left of a tile add their cover to its first column; edges right of it are dropped.
- **Exactness:** each edge's crossing of every row and column boundary is an exact function of the edge (floor of a rational, stepped with a remainder). Banded, tiled, clipped and one-pass renders therefore write identical pixels. The tests check this with caches from 16 bytes up, on desktop, and on AVR against a desktop hash.
- **32-bit:** cell and row math is 32-bit. The only 64-bit operation is one multiply and divide when an edge starts more than 256 rows above a band (the band-jump fallback), which the Cortex-M0 build confirms.
- **Output:** a span renderer gets runs. Fully covered runs go to `solid_writer` (`fill_packed`), partial ones to `blend_row` with a coverage array (64-byte stack chunks). Gaps of up to 4 pixels at a partial coverage are folded into the coverage array.

With banding, a fixed cache of any size still renders correctly. That is how the no-heap guarantee holds.

Every anti-aliased routine is a geometry generator on top of the shared pipeline, emitting coverage spans into the same paint and composite stages. Output is close to the SVG rules rather than pixel-exact, which is enough for embedded displays.

**One rasterizer, no hybrid (decided Dec 18).** The 2.x benchmark below looked like a split, but the cases the distance field won are not losses of the cell rasterizer itself:

- Polyline joins (4.9×) and the star outline (2×) are the cost of plutovg's stroker building the outline, with `realloc` and float math.
- The r8 filled circle (1.6×) and short lines (2.9×) are per-call setup: a float path, the cell pool, then rasterizing, on a 20-pixel shape.
- Wherever the shape was large, the cell rasterizer won by 4–5×.

So every anti-aliased routine uses the cell rasterizer, with a cheap stroke (see Strokes) and these fast paths. The 2.x `aa_` timings are the bar each routine has to clear in `gfx_bench`; a hybrid comes back only if a case can't clear it.

- **Fully covered runs of a solid color** go straight to `fill` / `fill_packed`: the big PSRAM win.
- **Partly covered spans** go to `blend_row`, which already takes a coverage array.
- **Small shapes** rasterize from a stack cell buffer with no setup.
- **Edge list first (session 11).** The edge list (16 bytes an edge, 16 an active edge, one dense row) is tried before one dense band, since the band must be cleared over its whole area. One- and two-column pieces split inline, edges sort by a counting sort, a cell sets one mask bit for itself and its spill, and the sweep reads runs. Behind `GFX_RASTER_SMALL` (AVR's default) the inline pieces and the counting sort are left out for flash. The thin round-joined polyline with an 8 KiB cache is now 1.3x 2.x `aa_` (0.68M instructions against 0.75M), and Espmon's graph 1.2x (per-sample tail) to 4.3x (full rebuild). Without a cache, wide thin strokes still band in the stack buffer and lose (0.2-0.4x).
- **Dense rows (session 10).** When a row's width fits in the memory, the rasterizer accumulates into a plain int32 array per row instead of cell lists: one dense band for the whole shape if it fits, else an edge list (edges gathered once, stepped row by row) into one dense row, else dense or cell bands. Same pixels as the cell bands. This took the thin round-joined polyline from 0.33x to about 0.8x of 2.x `aa_` with an 8 KiB cache, and to parity from 10 KB. A 2.x-style distance path for thin strokes was tried and lost (slower and not exact), so no hybrid.

**`draw::rasterize` at the bottom.** It takes an edge source, a style (fill with a `fill_rule`, or stroke with a `stroke_style`), a paint, an optional `draw_cache&` and a clip. Every named shape is a thin layer on top of it. As landed in session 6 it is `draw::rasterize(dst, source, color, fill_rule, cache, clip)`: fills only, solid color. An edge source has `bool bounds(srect16*) const` and `template <typename Sink> void edges(Sink&) const`, which calls `sink.line(x0, y0, x1, y1)` (24.8) for every edge of closed contours and stops when it returns false. `edges` must produce the same edges each call (it is walked once for the estimate and once per band). A source may also have `uint32_t cells_estimate() const`, an upper bound on its cells, which replaces the estimate walk (the shape generators have it).

- **Edges come from a source, not only an array.** A `geometry` (recorded commands, curves cut as they're walked) is one kind of source. Ellipses, arcs and rounded rectangles are generators that produce their edges as the rasterizer asks, so a big ellipse needs no point array. Banding still works, because a generator can be walked again per band.
- **Fill rules stay choosable** (non-zero and even-odd, as in SVG) for every fill.

### 2.x benchmark: distance field vs cell rasterizer

This was measured in the separate `gfx_bench` project, not in `gfx3_test`. It ran gfx 2.11.9 on a 320×240 RGB565 bitmap, on x86-64 at -O2, timing the same shapes through `draw::aa_*` and through the canvas (plutovg’s FreeType-derived rasterizer and stroker). Output images were checked to match, apart from anti-aliased edges and half-pixel placement.

| Shape | x86 aa\_ (µs) | x86 canvas (µs) | ESP32 aa\_ (ms) | ESP32 canvas (ms) | Faster on ESP32 |
| --- | --- | --- | --- | --- | --- |
| Line w1, 290×190 diagonal | 86.8 | 17.6 | 17.38 | 3.36 | canvas, 5.2× |
| Rounded rect stroke 200×150 r24 w3 | 82.3 | 24.5 | 21.39 | 4.82 | canvas, 4.4× |
| Line w5, 290×190 diagonal | 91.7 | 20.8 | 18.31 | 4.60 | canvas, 4.0× |
| Filled rounded rect 24×24 r6 | 1.06 | 1.46 | 0.553 | 0.391 | canvas, 1.4× |
| Arc 270° r60 w4 | 22.4 | 24.6 | 6.33 | 4.47 | canvas, 1.4× |
| Filled circle r100 | 54.6 | 21.9 | 16.98 | 16.29 | even |
| Filled rounded rect 200×150 r24 | 20.5 | 7.1 | 12.70 | 13.00 | even |
| Filled circle r8 | 0.78 | 1.67 | 0.207 | 0.333 | aa\_, 1.6× |
| Polygon star outline w2 miter | 48.9 | 84.4 | 7.49 | 14.66 | aa\_, 2.0× |
| Short line 20×6 w3 round | 0.79 | 1.85 | 0.153 | 0.439 | aa\_, 2.9× |
| Polyline 32 points w3 round joins | 131 | 1378 | 24.36 | 119.26 | aa\_, 4.9× |

ESP32 means an M5Stack Core2: a classic ESP32 at 240 MHz, with the bitmap in PSRAM, because 150 KB doesn’t fit in internal RAM. The aa\_ column uses a reused cache. An MSVC Release build on Windows matched the x86 column to within about 1.5× per case.

What the numbers show:

- **The 2.x distance-field routines do work across an area, not just the outline.** A 1-pixel diagonal line costs about as much as filling its bounding box: 17 ms on ESP32. gfx3 must keep coverage work proportional to the pixels a shape actually covers, whichever method a routine uses.
- **Large fills are limited by how fast pixels can be written.** Both methods ran at about 400 ns per pixel on the Core2. With the bitmap in PSRAM, writing the pixels costs more than computing coverage. So the biggest ESP32 win in gfx3 is the compositor: writing solid interior runs as pattern stores through row pointers, not pixel by pixel.
- **The canvas stroker is expensive for joins everywhere,** at 4.9× slower on ESP32 and about 10× on x86. The gfx3 stroker port needs its own benchmark before it replaces anything.
- **Reusing the cache saves about 5–7% on small shapes on ESP32,** and nothing measurable on x86.

Not yet measured: S3, C3/C6 (no FPU) and P4. `gfx_bench` has environments ready for those.

### Paint: solid, gradient, texture

Paint moves out of the vector code into `gfx_draw_paint.hpp`, next to `draw_common`. A paint is a small value type that fills a run of colors for a span:

- **`solid_paint<P>`** holds one pixel of any type `P`. Pass a bare pixel and it becomes a solid paint. It is converted to the destination’s pixel type once per draw, never per pixel. When `P` already is the destination’s type, nothing is converted at all.
- **`linear_gradient`, `radial_gradient` and `conic_gradient`** take stops (offset plus a color; every stop shares one pixel type, with a palette when indexed) and a spread mode (pad, repeat, reflect, none). **Table in the draw cache (session 12):** with a cache, the stops are baked per draw into 256 colors in the destination's type (plus an alpha per entry only when a stop is translucent: 512 bytes for 565, 1 KB at most), held at the cache's front (`draw_cache::hold_front`) and never on the stack. Entries next to a hard stop are marked and those pixels computed exactly, so stripes stay sharp. Without a cache, each pixel computes its entry's color from the stops: no table, no stack, no heap, and the same pixels (a cache changes the speed, never the output). Positions are exact functions of each pixel (integer affine forms stepped by adds). The radial finds a pixel's entry by comparing its squared distance with the entries' squared bounds, from its neighbor's entry, with no root; the conic uses `math::atan2_turn`. Geometry comes in as integers, any `math::fixed` or floats (`gradient_coord`) and is held as 16.16.
- **`texture<Source>`** works with any draw source (a bitmap, a gradient, later an image), in its own pixel type. Whole-pixel moves and nearest sampling read the source pixel and convert it straight to the destination's type (cached). Bilinear and bicubic filter in the destination's own channels when source and destination share an opaque layout (565 in either byte order, 888, gray8: session 13, about 1.5x faster than the rgba path), and through rgba8888 otherwise (alpha, indexed, or differing layouts). `GFX_PAINT_SMALL` (AVR's default) leaves the in-place filters out for flash. It holds an inverse affine transform in 16.16 and takes the same spread modes.

Because paint is separate from geometry, every anti-aliased routine takes a gradient or texture, integer overloads included. The `fast_*` routines don’t: they take one color, converted once per call, and that keeps them off the rasterizer.

### Choosing a paint

A routine takes its paint as one argument, and the argument’s type selects solid, gradient or texture at compile time. There is no runtime switch for the common cases:

```cpp
// solid: pass any pixel; it is converted to the destination's pixel type at compile time
draw::filled_ellipse(bmp, rectf(10, 10, 90, 60), color<rgb_pixel<16>>::purple);

// gradient: stops are a caller array, so nothing is copied and nothing is allocated
const gradient_stop stops[] = {{0.0f, color<rgba_pixel<32>>::red}, {1.0f, color<rgba_pixel<32>>::blue}};
linear_gradient grad({10, 0}, {90, 0}, stops);
draw::filled_ellipse(bmp, rectf(10, 10, 90, 60), grad);

// texture: any draw source, with its own placement and spread mode
draw::filled_ellipse(bmp, rectf(10, 10, 90, 60), texture(photo, {0, 0}, spread_method::repeat));

// stroke: the same paint argument, plus a stroke style
draw::ellipse(bmp, rectf(10, 10, 90, 60), stroke_style{2.5f}, grad);
```

(Done, session 12: textures take any source in its own pixel type and palette, gradient stops share one pixel type of their own, and conversion takes the fast paths.)

The mechanism:

- The routines are templates on the paint type. A `paint_traits<T>` adapter treats a bare pixel as `solid_paint<T>` and passes real paint types through. Any other type fails with a readable `static_assert` (“not a pixel or paint type”).
- Every paint type has a `fill_span(x, y, count, out)` member. A solid paint also exposes its single pixel, and the compositor uses `if constexpr` to pick the 2.x solid fast path from that. Passing a plain pixel therefore compiles to the same code as 2.x.
- `any_paint` covers paint chosen at runtime, such as an SVG renderer reading `fill="url(#g)"` or `fill="red"`. It is a tagged union of the three kinds, with no heap, and it switches once per span, not once per pixel. Routines accept it like any other paint.

Placement is the one place a matrix is still accepted. Gradients and textures carry their own geometry: gradient endpoints, a texture’s offset and scale, and optionally a `matrix` for rotation.

**The matrix doesn't need floats (decided Dec 18).** `gfx::matrix` is six `fixed16_16` values. Composing and inverting happen once per draw (the inverse with one 32-bit divide), so drawing needs no floats. Float constructors are a convenience, compiled out under `GFX_NO_FLOATING_POINT`. Rotation is in whole degrees through `math::sin_deg`/`cos_deg`, which is fine for now. If that proves too coarse, a `matrixr` with finer angles can come later. 16.16 gets coarse when scaling down a lot.

**Gradients and textures are for the rasterizer only.** The `fast_*` routines keep taking one color.

### Composite: blend spans into the destination

There is no fixed intermediate pixel format: `vector_pixel` (BGRA) goes away. Every routine takes colors in any pixel type and composites in the destination’s own pixel type. The 2.x `aa_row_impl` fast paths for 565, RGB888, RGBA8888 and indexed pixels become the compositor’s specializations, so anti-aliased and vector drawing into an RGB565 bitmap blends coverage straight in 565. Under the chosen endianness, the fast paths gain big-endian variants, such as big-endian 565 for SPI panels. Other pixel types use a generic path through `convert`. Clipping happens here, once, against the destination bounds and an optional clip rect.

### Strokes

**Strokes are built from pieces, not by a stroker (decided Dec 18, built Dec 19, session 9, `gfx_draw_stroke.hpp`).** Each segment is a quad, each join a small wedge (round, miter or bevel) and each cap a polygon, all wound the same way, straight into the rasterizer. Under non-zero (which SVG itself uses to paint strokes) they fill as one shape. There is no outline to build, nothing to allocate, and dashes are just shorter segments. The cost: where two pieces' anti-aliased edges overlap, coverage can come out slightly too strong. That's within "close to SVG", and font rasterizers rely on the same thing for overlapping contours. `plutovg-ft-stroker.cpp` is not ported.

As built:
- **Shared edges are never emitted.** Neighboring pieces share edges, which cancel exactly, so what reaches the rasterizer is each segment's two sides, two edges through the vertex on the inside of each join, the outer join, and the caps. The coverage is the same as the pieces'.
- **Round parts** (round joins and caps, and the joints inside curves) use the circles' chord grid. The vertices between two normals are found by a binary search of the grid with cross products. A turn smaller than 1/16 px of error is one bevel edge.
- **Coordinates:** integer draws put the center line through pixel centers. A box shape's center line is its fill's boundary inset half a pixel, so a 1 px `rectangle` is `fast_rectangle`. Geometries and matrices take coordinates as given.
- **Ellipses and arcs** (and undashed ellipses and rounded rectangles in a geometry) are rings of two curves at r +- w/2: exact for circles and rounded rectangles; on an eccentric ellipse the width varies a little. Dashed, shapes are walked along their center line.
- **Dashes:** each subpath restarts the pattern. On a closed contour, a dash over the start joins the first one (its start cap is held back, O(1) memory).
- **`stroke_style`** is one type: `fixed24_8` width and miter limit, with int, fixed and float constructors, and dash arrays of `int16_t`, `fixed24_8` or `float` (views, never copied).
- **All 32-bit.** The emitter and pens are type-erased, so each is one copy in flash.

### Public routines

- **Stroke and fill are separate calls.** `ellipse` strokes and `filled_ellipse` fills. Every shape is split the same way: `rectangle`/`filled_rectangle`, `rounded_rectangle`/`filled_rounded_rectangle`, `ellipse`/`filled_ellipse` and `arc`/`filled_arc` (a pie slice). `line` is stroke only. To draw an outlined shape, make two calls, fill first. The `fast_*` family uses the same pairs.
- Simple point lists work the way they do in 2.x. `polygon`, `filled_polygon` and `polyline` each take one path, integer (`const_spath16`) or float (`const_pathf`), as they do in 2.x. A `geometry` is a different kind of thing: several subpaths with curves, each open or closed, which together can make holes. It fills through `draw::filled_path` (or `draw::rasterize`) under the `fill_rule` (session 8), and strokes through `draw::path` (session 9): open subpaths get caps, closed ones joins. `draw::stroke(geometry, style)` gives the stroke as an edge source (for `clip_to`, `transform`, `rasterize`).
- **Clip parameter (session 13):** every draw takes its clip last, by reference, as an optional template `Clip` defaulted to the empty `no_clip`: leave it off, pass an `srect16`, or (rasterized draws only) a `shape_clip` from `clip_to()`. No pointers, no extra overloads, and no ambiguity (`Clip` only matches `no_clip`, `srect16` or `shape_clip`, so anything else drops the overload). The `fast_*` draws give a readable `static_assert` for a clip shape. Code holding a clip that may be null calls the draw with or without it (the tests have a small `with_clip` adapter).
- **One entry point (session 13):** every anti-aliased draw is a one-line call to `helpers::raster_draw(dst, source, paint, rule, m, cache, clip)`, which resolves `identity_matrix` at compile time, a runtime identity after one check, and rect or shape clips. The plain and matrix overloads no longer forward through each other.
- **Naming (session 13):** a draw's destination rectangle parameter is `bounds`; a line's is `line`; a paint argument is `paint` (a color in any pixel type, or any paint).
- **Strokes follow gfx 2.x's signatures (decided Dec 18, session 7b).** Order: destination, geometry, color, shape parameters (angles, radius), `int16_t width`, then `line_cap cap = line_cap::butt` where the shape has open ends, `line_join join = line_join::miter` and `int16_t miter_limit = 4` where it has corners, then `draw_cache* cache = nullptr` and an optional clip. A line is an `srect16` from (x1, y1) to (x2, y2), as in 2.x, so the rect tools (offset, crop, flip, normalize) apply to it. For example: `line(dst, srect16 line, color, int16_t width, line_cap cap = butt, cache, clip)`, `polyline(dst, const_spath16, color, width, cap, join, miter_limit, cache, clip)`, `polygon(dst, const_spath16, color, width, join, miter_limit, cache, clip)`, `ellipse(dst, srect16, color, width, cache, clip)`, `arc(dst, srect16, color, start_angle, end_angle, width, cap, cache, clip)` and `rounded_rectangle(dst, srect16, color, radius, width, cache, clip)`. Each also has an overload with `const stroke_style&` in place of width, cap, join and miter limit. `stroke_style` has 2.x's fields (width, cap, join, miter limit) plus an optional dash: a view over the caller's array of on/off lengths plus a start offset, copied nowhere. Dashes come only through `stroke_style`. The AA fills and the `fast_*` family follow the same order (color right after the geometry, as in 2.x `aa_filled_arc` and `aa_filled_rounded_rectangle`; clip last), and every routine has a `rect16`/`point16` overload beside its signed one, as in 2.x (session 7c). `filled_polygon` and `filled_path` take a `fill_rule`.
- **Shape clips (decided and built Dec 18, session 7c; `draw::clip_to` and `shape_clip` in `gfx_draw_raster.hpp`).** Every rasterized draw takes, in the clip slot, either a clip rectangle or a compound clip object: a clip shape, which is any edge source (a flattened path, a polygon, a geometry, a stroke, or a generator such as `rounded_rectangle_edges`) with its `fill_rule`, plus an optional rect: `draw::clip_to(shape, rule[, rect])`. `draw::copy` takes them too (session 13): it goes through the rasterizer then, with the source as a texture. The rasterizer walks the clip shape's cells alongside the drawn shape's in each band and multiplies the two coverages per pixel, anti-aliased, as SVG `clip-path` does. Edges the two shapes share come out slightly faint (conflation), as in every library that clips this way. **No cost when unused:** calls with a rect or `nullptr` resolve to today's overload and compile to today's code, and the clip code is instantiated only for the shape types actually clipped with. **Per call:** the clip shape is rasterized on each draw, with nothing held between calls; a reusable clip that keeps its cells in the cache can come later behind the same overload if profiling asks for it. Only rasterized draws take shape clips: every shape, stroke, path, `rasterize`, and `copy`. Text will clip the same way (see Fonts). The `fast_*` family keeps rect clips only.
- **Matrix parameter on the rasterized draws (decided Dec 18, session 7c; replaces "no matrix parameter").** Every rasterized draw (`rasterize`, `filled_polygon`, `filled_ellipse`, `filled_arc`, `filled_rounded_rectangle`, and strokes when they land) has overloads taking a transform after the color, shape parameters and fill rule, before the cache and clip. The transform is `matrix` (16.16 fixed point, whole degrees), `matrixr` (float, angles in radians as in 2.x; each vertex is mapped in float straight to the rasterizer's 24.8 coordinates, so its precision survives a big scale-down, and only vertices pay for the float math, never pixels) or `identity_matrix`. `matrix::identity` and `matrixr::identity` are static fields of type `identity_matrix`, so passing one compiles to the plain draw (each overload forwards to it); a `matrix` that equals identity at runtime takes the plain path after one check. **The matrix moves the drawn shape only (revised Dec 18, session 7c, for SVG):** a clip rect and a clip shape both stay in destination coordinates, since an SVG `clip-path` has its own coordinate system. A clip shape is placed with its own matrix through `draw::transform(shape, m)`, a public edge-source wrapper (nothing stored; `matrix::identity` returns the shape itself). Gradients and textures carry their own transforms too, independent of the shape's. The `fast_*` family takes no matrix. `transform_in_place(matrix)` on paths stays, for transforming points ahead of time.
- Float overloads take `pointf`, `rectf` and `const_pathf`. Integer overloads take `srect16`, `spoint16` and `const_spath16`, with integer or 8.8 widths, and the same polygon/filled polygon/polyline trio.
- **Every rasterized routine takes a paint** (see Choosing a paint, above), plus an optional `draw_cache&` and clip.
- **Plain routines** (`point`, `line`, `polygon`, `filled_polygon`, `polyline`, `filled_rectangle`, `bitmap`, `text`) keep their 2.x shape, with the `_in_place` and endianness changes. The filled ones accept any paint too.

### Strokes under a matrix, and calls from SVG (noted Dec 18, session 7c; to keep in mind)

- **A matrix scales the stroke, as in SVG (decided).** Pieces (segment quads, joins, caps, dashes) are built in the shape's own units from the given width, then their edges go through the matrix like any other edge source. So a non-uniform scale gives an elliptical pen, as SVG specifies, and dash lengths scale too. SVG 2's `vector-effect: non-scaling-stroke` (width in device pixels) would be an option on `stroke_style` later, not the default.
- **Units and DPI belong to the SVG renderer, not the draws.** The draws work in one unit (user units, which are pixels when there's no matrix), and everything else reduces to that plus a matrix before the call. The renderer turns `mm`, `cm`, `in`, `pt` and `pc` into user units with a DPI it is given (CSS's default is 96), resolves percentages against the viewport, and turns `viewBox` and `preserveAspectRatio` into a matrix (`create_fit_to` / `create_fit_preserve` are the start of that). No DPI parameter on the draws.
- **What SVG will need from the draws, beyond what exists:**
  - Float geometry overloads (`pointf`, `rectf`, `const_pathf`), since SVG coordinates are fractional (phase 6, already planned).
  - **A clip shape with its own transform (done, session 7c):** draws don't transform clips; the renderer composes the clip's matrix (the element's transform, the clip path's `transform`, and the `objectBoundingBox` mapping) and passes `draw::clip_to(draw::transform(shape, m))`.
  - Gradients and patterns with their own transform and `objectBoundingBox` units (the paint phase; the plan already gives paints their own placement).
  - `fill-opacity` and `stroke-opacity` fold into the paint's alpha. **Group `opacity` belongs to the SVG renderer (parked, session 7c):** fading each shape's color would show overlaps inside the group darker, so the group is drawn into a temporary bitmap with alpha (only as big as the group's bounds) and composited once with `draw::copy`'s opacity overloads (done, session 7c). A group with one shape can fold its opacity into the paint instead, which is exact. The memory for layers is the open question on small parts.
  - Matrix precision (done, session 7c): `matrixr` maps vertices in float, so a large `viewBox` scaled down keeps its precision (a 30000x20000 shape scaled by 0.0032 lands within a pixel's worth of coverage; through 16.16 it grows about 0.14% per axis).

## Geometry: paths and curves {#paths}

The rasterizer only understands straight edges, so curves become many short lines before they reach it. That conversion is called *flattening*. gfx3 does it as the rasterizer walks the shape, so nothing flattened is ever stored.

### What a geometry is (built Dec 19, session 8, `gfx_geometry.hpp`)

- **One object records the shape and is the edge source.** It isn't called a path, so it isn't confused with `pathx` and its views, which it doesn't build. It works with `draw::rasterize`, `draw::clip_to` and `draw::transform` directly.
- **Commands:** `move_to`, `line_to`, `horizontal_line_to`, `vertical_line_to`, `quad_to`, `smooth_quad_to`, `cubic_to`, `smooth_cubic_to`, `arc_to` and `close`, as in SVG and gfx2's canvas. Each takes its coordinates as separate values, then `bool absolute = true`; false makes the command relative, as SVG's lowercase commands are. The smooth forms reflect the last control point.
- **Shapes:** `rectangle` (x, y, width, height, rx, ry), `circle`, `ellipse`, `line`, `polyline` and `polygon`, as in SVG's basic shapes. Each stands alone: it ends the open subpath and doesn't move the current point. Circles, ellipses and rounded rectangles are stored as themselves and drawn with the same chords as `filled_ellipse` and `filled_rounded_rectangle`, so they match those pixel for pixel.
- **An SVG parser hands it what it reads.** It doesn't parse anything itself. SVG's "auto" radius on rect stays the parser's to resolve.
- **Arcs** become cubics when recorded: 90 degree pieces, or 45 past 448 pixels of radius, so a piece stays within the 1/8 pixel tolerance. Radii too small are scaled up, a zero radius is a line, and equal ends add nothing, all as SVG says.
- **Types:** `basic_geometry<Coord>`, where `Coord` is a signed `gfx::math::fixed` or `float`. `geometry` (24.8, int32), `geometry16` (12.4, int16, within +-2047 px) and `geometryr` (float, compiled out by `GFX_NO_FLOATING_POINT`). Arguments convert from integers, any `math::fixed`, and floats when floats are on. Everything is drawn in 24.8.
- **Memory:** like `draw_cache`: a caller buffer, an allocator with an optional limit, or a buffer first and then an allocator. A command that doesn't fit fails with `out_of_memory` and leaves the geometry as it was. A command costs one value per coordinate plus one for its tag (a cubic is 7 values: 28 bytes in `geometry`, 14 in `geometry16`).
- **Flattening:** at most 1/8 pixel off the curve by default (`tolerance()` changes it), 1 to 256 lines per curve, chosen from the curve's second differences, and more under a matrix that stretches it. Points are evaluated with Horner's rule in 32-bit fixed point, and `t` steps exactly, so every walk emits the same edges.
- **Bands:** the rasterizer's band tells a geometry which rows it is collecting, and a curve or shape wholly above or below them isn't flattened at all.

```cpp
uint8_t buf[256];
geometry g(buf, sizeof(buf));
g.move_to(10, 10);
g.cubic_to(40, 0, 60, 40, 90, 10);
g.arc_to(20, 20, 0, false, true, 90, 60);
g.line_to(-80, 0, false);  // relative
g.close();
draw::rasterize(bmp, g, color<rgb_pixel<16>>::purple, fill_rule::non_zero, cache);
```

### Still to come

- `rasterize()` keeps its name (decided session 11): it draws strokes as well as fills (`draw::rasterize(dst, draw::stroke(g, style), ...)`), so `fill()` would mislead.

- Strokes of a geometry: done (session 9). The view's `contours()` walks subpaths for a pen. Ellipses and rounded rectangles go to the pen as shapes: rings when solid, center-line walks (in contour order) when dashed.
- Text: glyph outlines are quads and cubics, so the TrueType decoder can feed a geometry.
- Getting the flattened points out into caller arrays, if something needs them.




## TrueType and retiring plutovg
I need to redesign the font api

Yes: stb\_truetype can be cut down to a TTF/OTF decoder. Both callers already use only its decoding API. Between them, `gfx_tt_font.cpp` and `plutovg-font.cpp` call `InitFont`, `FindGlyphIndex`, `GetGlyphShape`/`FreeShape`, the metric, box and kern functions, and `ScaleForPixelHeight`. Neither calls stb’s bitmap rasterizer.

### The TrueType plan

(Done, session 20, and simpler than this: `ttf_font_decoder` was written fresh and allocates nothing per glyph. See the handoff.)

1. Strip stb’s rasterizer, SDF and packing code from the local copy (`stbtt__rasterize`, `MakeGlyphBitmap*`, `GetGlyphSDF`, `PackFont*`), and drop `stb_rect_pack.h`. What remains is the table parser, cmap, glyph outlines (TrueType quads and CFF cubics), metrics and kerning.
2. Wrap it in one internal `ttf_decoder` that both the font code and any later SVG `<text>` support go through, so there is a single copy. I don't want stb_truetype to exist anymore in this lib, since it collides with an existing offering which it won't be compatible with after this change. move everything into gfx, and rename/rafactor as appropriate
3. Route its allocation through gfx3’s allocator. `GetGlyphShape` is the only allocating call, and stb already passes a user pointer to `STBTT_malloc(size, userdata)`. That pointer becomes an `allocator*`, normally an `arena_allocator` that is reset after each glyph. Today the macro ignores the pointer and calls `malloc`.
4. Glyph vertices are integer font units. They are scaled straight into 24.8 fixed point by the font scale (held as 16.16), flattened in fixed point, and passed to the common rasterizer. No float is involved per glyph.
5. An optional glyph coverage cache (an alpha bitmap per glyph) sits on a `fixed_pool_allocator`. It is off by default.

### What happens to plutovg

| File | Fate |
| --- | --- |
| `plutovg-ft-raster.cpp` | Not ported: gfx3's rasterizer was written fresh (`gfx_draw_raster.hpp`, see Draw architecture) |
| `plutovg-ft-stroker.cpp` | Not ported: strokes are emitted as pieces (see Strokes) |
| `plutovg-ft-math.cpp` | Kept as fixed-point math helpers (trigonometry, vector length) |
| `plutovg-path.cpp` | Not ported: `geometry` has its own arc-to-cubic (fixed point and float) and stores rounded rectangles as themselves |
| `plutovg-matrix.cpp` | Becomes `gfx::matrix` (16.16) and `gfx::matrixr` (float) in `gfx_matrix.hpp`, with 2.x's API (`create_*` factories, operations with `_in_place` variants, `invert`, `map*`, fit helpers) and `identity` as a static field. Taken by the rasterized draws, by `transform_in_place` on paths, and later for gradient and texture placement |
| `plutovg-paint.cpp`, `plutovg-blend.cpp` | Replaced by gfx3 paint and composite. The gradient spread logic is reused |
| `plutovg-canvas.cpp`, `plutovg-rasterize.cpp`, `plutovg-font.cpp`, `gfx_canvas*.cpp` | Removed |

SVG and TVG rendering (`gfx_svg.cpp`, `gfx_tvg.cpp`) are rewritten later as clients of `geometry` and the float draw overloads, and they bring back the htcw\_data and htcw\_ml dependencies.

There shouldn't be anything left of plutovg in 3. All of the functionality will have been subsumed by the new engine

## Session 13 decisions, and designs for what comes next

### Settled and built (Dec 21, session 13)

- **One entry point for the anti-aliased draws:** `helpers::raster_draw` (see Public routines). Overloads are one-liners; nothing forwards back and forth.
- **Clips by reference, optional** (see Public routines, Clip parameter). Shape clips work on every rasterized draw, `draw::copy` included.
- **`bounds`** names a draw's destination rectangle.
- **Fixed-point aliases live in `gfx`:** `gfx::fixed16_16`, `gfx::fixed24_8`, `gfx::ufixed16_16` (the `math::fixed<T, Frac>` template stays in `gfx::math`). `math::is_pow2` and `math::align_up` moved there from `gfx_memory.hpp`.
- **The palette model is gfx 2.x's:** the palette instance lives on the target and `palette()` returns it. It is required only when `pixel_type` is indexed; a `palette_none` target leaves it out (bitmaps and surfaces erase it with SFINAE), and generic code reads `palette_of(target)` (null without one). `has_palette_v` and `is_palette_none_v` detect it. Conversions go through `convert_palette_to/from` as before, so a writable palette later needs no draw changes: `draw::copy` already compares palettes when `palette_type::writable`.
- **`draw::copy` takes a transform** (after the mode and optional opacity, then an optional `resample_mode`, cache and clip), so it subsumes `draw::stretch`, which is gone. `matrix::identity` with a rect clip is the plain 1:1 copy at no cost; anything else draws the landing rectangle with the source as a texture (spread pad). A scale-and-move transform whose corners land within 1/64 px of whole pixels draws the rectangle untransformed at those bounds, so a stretch's edges are exact (pixel-identical to the old `stretch`; the AVR hash confirms it).
- **Textures filter in the destination's channels** when the layouts match (see Paint), and nearest sampling under a transform converts source pixels straight to the destination's type.

### Dithering (planned; designed with the user's notes)

- **A paint wrapper:** `dither(paint)` returns a `dithered_paint<Paint>`, so it wraps a color, a gradient, a texture or an `any_paint`: `draw::filled_ellipse(epd, r, dither(rgb_pixel<24>(200, 120, 40)))`. Not on `fast_` draws.
- **Only where it matters:** its span renderer is a specialization chosen at compile time, so non-dithered draws compile to today's code, and the dithering code exists in flash only when a draw uses `dither()`. On a destination that isn't indexed or low-bit it is the wrapped paint.
- **The algorithm is 2.x's** (ordered, Bayer, from `dither::bayer_16` / `dither_color`), keyed on destination x and y, picking between the two nearest palette entries. It works per pixel inside the span renderer, sharing the rasterizer's row data (the coverage array and the chunk of paint colors), so there's no second pass.
- **Anti-aliasing:** on an indexed or monochrome destination, partial coverage blends in rgba over the destination's mapped color and the result is dithered, so edges dither instead of quantizing. A threshold mode (coverage >= 128 is in, nothing blends) is the cheaper option for 1-bit panels; which is the default is open.
- **Bitmaps onto indexed destinations:** a copy through the rasterizer is already a texture paint, so a dithered copy is `dither(texture)`. Exposed either as a `copy_mode::dither` or as an overload taking a dithered source wrapper; open, ask the user.

### Drop shadows (planned; the user chose CSS's look and both paths)

- **The look is CSS `box-shadow`:** the shadow stops at the shape's edge and isn't drawn under it, so a translucent shape doesn't show its own shadow through itself. That needs no second rasterization of the shape: the shadow is drawn through the shape's complement as a clip shape (`clip_to` of the shape plus its bounds rectangle under even-odd is the outside of the shape), with the existing clip machinery.
- **Why the edge-direction idea alone doesn't give a soft shadow:** an edge's facing says which side the shadow is on, but the shadow's intensity at a pixel depends on how much of the shape lies within the blur radius, which can be several edges away (corners, thin parts). So the fade needs either a closed form for the shape or a blurred coverage mask.
- **Closed-form path (rectangles, rounded rectangles, ellipses):** the LVGL approach. Intensity is a function of the distance to the offset, spread-grown shape: straight sides are one 1D ramp, and the four corners share one blurred corner patch, computed once per draw into the cache (or per pixel without one). No mask, no blur pass. The named shape draws pick it from the edge source's type.
- **General path (any edge source: polygons, geometries, strokes, text later):** rasterize the shape's coverage into an 8-bit mask in the cache, band by band with the blur radius as overlap, blur it with three separable box passes (close to a Gaussian), and composite with the shadow's paint, offset. Memory is (band width + 2 blur) x (band height + 2 blur) bytes; smaller caches band more.
- **API sketch:** `shadow_style{offset, blur, spread, paint}` and `draw::shadow(dst, shape, style, cache, clip)`, drawn before the shape, with overloads for the named shapes. Open: whether the named draws also take a `shadow_style` directly.

### Draw cache memory: sub-allocators (assessed, not built)

The cache is shared by the gradient table (`hold_front`), the rasterizer (cells, edge list or dense rows) and, for clip shapes, a proportional split between the two shapes' cells. Each part is one contiguous region whose size is known before the draw, so allocator objects per part would add a vtable call per request and per-draw state without making anything possible that isn't now. Revisit when the font glyph cache lands: an LRU of glyph bitmaps does need allocate and free, and a pool allocator over a region of the cache (or the font's own allocator) fits there.

### Icons and text (from the user's notes; with phase 8)

- **Built (session 15):** `draw::fast_icon(dst, location, alpha_source, color, rotation = r0, invert = false, clip)` and `draw::icon(dst, location, alpha_source, paint, m, resample_mode, invert, cache, clip)` (plus an identity form), in `gfx_draw_icon.hpp`. `gfx::rotation` (`r0..r270`, `mirror_r0..mirror_r270`; TFT_eSPI's 0-7) is in `gfx_core.hpp`. Packed 1/2/4/8-bit coverage with invert goes to the blenders through `helpers::blend_row_cov`. See the handoff's Session 15.
- **Built (session 15):** the internal glyph-window form, `helpers::icon_draw(..., source_rect, ...)`. The paint lies in shape space and doesn't move with the icon's location, so a gradient or texture spans a string drawn glyph by glyph, clipped as a block, with no image of the string.
- `draw::text()` takes a text info and a matrix like the other rasterized draws. A raster font goes through the texture machinery; a vector font may reuse cached glyph coverage when size and rotation match exactly.
- `resample_mode::none` (added by the user for fonts: the nearest native font size) is treated as bilinear by textures today.


## Session 18 decisions

- **One coordinate rule for the named draws.** Integers, fixed point and floats go in the same signatures and mean the same: rectangles are inclusive, and strokes run through pixel centers. A fraction moves the edge by that much. `gfx::geometry` is the SVG side and uses coordinates as given, so the SVG renderer never meets the other rule. (This replaces "integer and float overloads" above.)
- **Flattened edges** are an edge source (`edge_list`, `draw::flatten`), which streams from the shape when its lines aren't kept.
- **Raster fonts, the glyph cache, text layout, `draw::fast_text` and `draw::text`** are built. Rotation is the layout's. See the handoff.
- **Nothing is thread safe:** one cache per thread.

## Phases and milestones

Each phase ends with green tests in `gfx3_test` on your Windows machine and on Linux (gcc and clang). Phase 0 is done.

0. **Harness (done).** Bare CMake project with `gfx/` as its own subproject (target `htcw_gfx`), fetching `htcw_io` 1.4.9 and with it `htcw_bits` 1.4.7. It has a heap-free `TEST`/`CHECK` runner and a gfx-independent `.bmp` writer for output images. It builds warning-free under `-Wall -Wextra` on gcc and clang. MSVC uses `/W4 /Zc:__cplusplus`, which still needs a first run on your machine.
1. **Core, positioning, pixel, palette, bitmap (done: 19 tests, 226 checks, clean on gcc and clang).** Covers everything in the Phase 1 design section. *Exit:* the pinned-layout table passes, and `clear`, `fill` and `point` pass at every listed bit depth and endianness, with output images.
2. **Allocators and cache (done: allocators in session 4, `draw_cache` in session 6).** `gfx_memory.hpp`: `arena_allocator`, `chunked_arena_allocator`, `fixed_pool_allocator`, `buffer_allocator`, plus `reallocate_or_copy` and the `*_array` helpers. *Exit:* unit tests, including exhaustion behavior (done). `draw_cache` and `static_draw_cache` are in `gfx_draw_cache.hpp`.
3. **Fast draws (done except blits: 17 tests, about 9,600 checks, plus 5 `gfx_math` tests; clean on gcc, clang -Wpedantic, ASan/UBSan, `GFX_NO_FLOATING_POINT`, -Wconversion and MSVC /W4).** `fast_point`, `fast_line`, `fast_rectangle`, `fast_filled_rectangle`, `fast_ellipse`, `fast_filled_ellipse`, `fast_arc`, `fast_filled_arc`, `fast_rounded_rectangle`, `fast_filled_rounded_rectangle`, `fast_polygon`, `fast_polyline` and `fast_filled_polygon` work on any draw destination, including surfaces. Every pixel is written once, so translucent colors never double-blend, and a clipped draw matches the unclipped one inside the clip.
   - Arcs take start and end angles in whole degrees, like 2.x `aa_arc`: 0 is east and they sweep clockwise. A sweep of 0 or less draws nothing; 360 or more draws the whole ellipse.
   - On an ellipse the angles are parametric, as in SVG and canvas.
   - A pixel belongs to an arc when its center is in [start, end), so arcs that split 360° tile the ellipse exactly.
   - `fast_filled_arc` is a pie wedge. A ring segment waits for the AA stroke.
   - **`draw::copy(dst, location, src, src_rect, mode, clip)`**, plus overloads with an `opacity` before the clip (session 7c), in `gfx_draw_copy.hpp`, is the one copy API. It copies 1:1 between any draw targets and picks its path at compile time:
     - a destination's `copy_from()` hook (driver DMA, 2D engines) when nothing needs blending;
     - row `memmove` for the same type with row memory, or bit-level rows for sub-byte bitmaps;
     - row-by-row conversion (through palettes when indexed);
     - per-pixel blending through the shared row-blend math;
     - else `point()`.
   - Overlap within one bitmap, or between surfaces over one, is handled. Bitmaps' `copy_to` and `helpers::copy_pixels` are gone. Scaled copies wait for the texture paint (3b).
   - **PROGMEM (done, session 5).** Flash-aware bitmaps, palettes, paths and `progmem_stream`; gfx's tables in flash; 32-bit offsets and far flash on AVR. Tested under `GFX3_TEST_PROGMEM_EMULATE` and on an ATmega1284 in simavr (`test_avr/`).
4. **Common rasterizer and solid paint (done, sessions 6 and 7b).** A fresh 24.8 cell raster, `draw::rasterize` over edge sources, span output, the compositor with fast paths, and banding under a deliberately tiny cache. *Exit (met):* `filled_polygon` with non-zero and even-odd fill, holes (a two-contour edge source in the tests), and identical output from caches of 16 bytes to unlimited. The ellipse, pie-wedge and rounded-rectangle generators landed in session 7b (`gfx_draw_shapes.hpp`): edges generated on demand from one mirrored chord grid, (pi/2)·sqrt(r) chords per quarter, 32-bit, with `draw::filled_ellipse`, `filled_arc` and `filled_rounded_rectangle`.
5. **Strokes (done, session 9):** anti-aliased integer overloads on the common pipeline, strokes as pieces, with caps, joins, miter limits, dashes, matrices and shape clips. *Exit:* the reference tests are in gfx3\_test (`test_draw_stroke.cpp`). Against 2.x `aa_` with a cache, the long lines, the rounded-rectangle stroke, the star and the arc are 1.6–6.6x ahead. Three cases are behind: the 32-point 3 px polyline (0.64x), the short line (0.52x), and draws without a cache whose rows need more cells than the 512-byte stack buffer holds. These wait on the user's call (see the handoff).
6. **Geometry (fills done, session 8; strokes done, session 9):** `geometry`, `geometry16` and `geometryr`, with SVG's commands and shapes, as edge sources, filled and stroked. Still to come: the float overloads of the named shapes.
7. **Gradients and textures (done, session 12):** `gfx_draw_paint.hpp`. Textures over any draw source with four samplers and four spreads, linear, radial (SVG's focal form) and conic gradients (draw sources too, with a 256-color table per draw in the draw cache), `solid_paint`, `any_paint`, `sample()`. (`draw::stretch` was removed in session 13: a copy through `matrix::create_fit_to` does it, exactly.) Every anti-aliased routine takes them, integer and matrix overloads, through shape clips. See the handoff, session 12.

### Paint decisions (Dec 19, session 12)

- **The paint follows the draw's matrix (SVG's model).** The element's transform moves the shape and its fill; a gradient's or texture's own matrix (`gradientTransform`, pattern placement, `objectBoundingBox`) sits on top. Clips still stay in destination coordinates.
- **Textures:** `texture<Source>` over any draw source, in the source's own pixel type, converted to the destination's with the existing fast paths (raw copy when the types match and nothing is scaled). Spread modes: pad, repeat, reflect, and none (transparent outside, for images drawn through a shape). Samplers: nearest, bilinear, bicubic and `automatic` (the default: nearest for a whole-pixel move, bilinear when shrinking, bicubic when enlarging). Bicubic falls back to bilinear when shrinking. The mode is set per texture (and per transformed `draw::copy` call). Samplers are templated on the coordinate type (any `math::fixed<T, Frac>` or `float`), so fonts can reuse them. A stretch is a `draw::copy` through `matrix::create_fit_to` (session 13).
- **Gradients:** `linear_gradient<P>`, `radial_gradient<P>` (SVG's full focal form: cx, cy, r, fx, fy, fr, with a fast path when the focal point is the center) and `conic_gradient<P>` (a sweep, for gauges). `P` is the stops' pixel type: every stop shares it. Gradients are templated on the palette type too (`linear_gradient<P, Pal = no_palette>`), and an indexed `P` takes a palette pointer, as bitmaps do. Stops are a caller view, RAM or `progmem_`.
- **Every template that takes a pixel or palette type exposes it** as `pixel_type` and `palette_type`, as 2.x does: gradients, `texture<Source>` (the source's), `solid_paint<P>` and `any_paint<P, Pal>`.
- **Gradients are draw sources (decided session 12, revised):** a gradient has `point()`, so `texture()` and `draw::copy` take it like any source, and `texture(gradient, m)` keeps the gradient's own fast path. It keeps no memory of its own: the earlier `source()`/`rspan()`/source-factory design (a gradient source owning a row buffer) was removed, since nothing on the draw path used it. The table belongs to the draw, in its cache.
- **Tables are opt-in or come from the caller's memory:** nothing allocates a table on the stack. A further table for speed (say `GFX_FAST_RADIALS`) would be opt-in by a define.
- **Passing a source directly:** `paint_traits` maps a pixel to a solid paint, a paint to itself, and a draw source to an identity-placed texture. A solid color compiles to today's code.
- **`any_paint<P>`** for paint chosen at runtime: a solid `P`, a gradient of `P`, or a texture over any source of pixel type `P` through a small type-erased reader. No heap. The SVG renderer uses `any_paint<rgba_pixel<32>>`.

8. **Fonts.** The `ttf_decoder` cut-down of stb\_truetype, `tt_font` on the common rasterizer, then the win/vlw fonts and text layout. Fonts read through streams, so a font in flash works on AVR through `progmem_stream` (see the htcw_io notes: fix its 64 KB limits and move text encoding there first).

I want a font base class that's accepted by things like my ui lib's label control (uix at my github though i'll be releasing a gfx3 compliant version after i release gfx3)
I want a vector_font, and raster_font that are perhaps derived from there.
I want a separate text_layout engine for actually deciding where to plot the glyphs, as I plan to support things like margins, justification, LTR reading order, and vertical text (in either orientation). I haven't decided how to expose it, other than a probably want text layout and the actual drawing of the glyphs to be factored into separate entities, used together by draw::text

vector fonts and raster fonts each take font decoders. like for TTF or win3.1 raster, or VLW raster. In each case, they can produce icons used by draw::icon for any given codepoint.

draw::icon will work like it does in gfx2, forwarding to the rasterize_row stuff for fast paths like rasterized font glyphs

i want orientation to be able to be shifted into several directions, maybe internally have a code for it like 0-7 like Bodmer/TFT_eSPI does for its screen rotations in that lib on github, but I'm not sure how to expose it.

I want glyph font caches, like in 2, but i think i want it to be part of the font itself.

Here's the PITA. I want both to have a height reassignable at runtime preferably without reloading the font. For raster fonts that means bicubic or bilinear resamples plus possibly multiple font tables at different sizes packed into a single raster_font somehow. how to do that is an open question. For vector, resizing is pretty straightforward. I'm not sure if i'd prefer to invalidate the font glyph cache on a size or orientation change, or store different glyphs for different sizes and orientations. perhaps the latter, and keep it all in one cache. I'm unsure. Either way, I don't really want to use memory other than the glyph caches for this. yes that means on the fly resampling for raster. I think for performance it will probably be better to favor linear, and shrinking fonts down over blowing them up, but i think i want a way to specify the resampling method used.

I want to support TTF/OTF out of the box like GFX does currently. there's code in STB that implements this, but i don't like it, and even if the decoder code draws from it i think it should be rewritten or at least refactored into gfx itself and furthermore it can be made more efficient. The vector font decoders could produce edge sources directly.

Decoders should report monospaced or not, em, ascent, descent, line height, and any other things pertinent to laying out the text. the font class itself uses font decoders to relay this information through it's own api and the text_layout engines use THAT to decide where to plot glyphs. Layout engines themselves will have a cache attached to them that can be set to cache kerning computations (for monospace this isn't necessary).

9. Images and vector documents. PNG and JPG ported, then SVG and TVG as clients of the float overloads.

To be determined. I may actually make draw::image take a stream and an allocator, or i may make an image class, with different image docoders similar to how font works.
maybe even a vector_image, and raster_image and go whole hog with it.

Either way, it seems to me that TVG is a natural fit for fixed point geometries due to it having fixed point scaling (at various precisions) inside it. we're going to leverage that probably.

The test program in `gfx3_test` holds no 2.x code and no timings. Comparisons against 2.x, and timings, live in `gfx_bench`, under `bench/` in the same repository (see `bench/README.md`).
- It is two programs, because 2.x and gfx3 share the `gfx` namespace. The gfx 2.x program fetches 2.11.9. The gfx3 program builds this repository's `gfx/` folder, so it always measures the working tree.
- Both print the same CSV rows. `bench/collate.py` joins them per target into one table, and it also compares before and after runs of one library.
- The `draw` group pairs 2.x's aliased draws with gfx3's `fast_*`, like for like. The `gfx3` group covers what 2.x lacks. The `aa` group keeps the 2.x aa-versus-canvas study.
- New gfx3 routines get bench cases as each phase lands, paired with a 2.x case wherever 2.x has the same kind of draw.
- On ESP32 the same runner builds for either library (`gfx2-<board>` / `gfx3-<board>` envs). gfx3 comes in through `gfx/library.json` and a `symlink://` dependency.

## Open questions

- [x] Bitmap improvements: all eight are accepted for phase 1.
- [x] Coverage source per anti-aliased routine: one cell rasterizer for everything, with fast paths; no hybrid unless a case can't reach its 2.x `aa_` timing (changed Dec 18).
- [x] Strokes: emitted as pieces under non-zero, no ported stroker. Fill rules stay choosable for fills.
- [x] Matrix: `matrix` (fixed point, whole-degree rotation) and `matrixr` (float, any angle), both built in session 7c and taken by the rasterized draws. Advanced paints are for the rasterizer only.
- [x] PROGMEM: ESP8266 and 8-bit AVR, all of flash (far addresses) and 32-bit offsets; SAMD51 is ARM and needs nothing. Flash-aware types through a `memory_space` parameter plus `progmem_*` aliases.
- [x] 18-bit: aliases keep their 2.x meaning (`rgb_pixel<18>` is packed). The panel layout is the `rgb666_pixel` helper, built from `channel_traits` with `nop` padding.
- [x] Float APIs, `channelr` included, stay on by default. `GFX_NO_FLOATING_POINT` removes them.
- [x] Arcs take start and end angles in whole degrees, with the 2.x `aa_arc` convention: 0 is east, they sweep clockwise, and the bounding rectangle is any size (an ellipse). There are no 2.x flipped-corner quarter arcs.
- [x] Fixed-point and integer math lives in `gfx_math.hpp`, as free `fx_` functions plus a `fixed<T, Frac>` type. Flash size and avoiding 64-bit divides come before exact rounding.
- [x] Copying is one call, `draw::copy`, that converts and blends as needed. Sources with alpha blend by default; `copy_mode::replace` writes them as they are, for restoring a saved region of an RGBA layer or a source whose alpha byte isn't alpha. The 2.x transparent color key is dropped.
- [x] The only target hook for copies is the destination-side `copy_from()`, for drivers and 2D hardware. Bitmaps no longer have `copy_to`.
- [x] Scaling is a texture-paint feature with a choice of sampler: nearest, bilinear, bicubic. It is reached through `draw::copy` with a transform (session 13; `draw::stretch` was dropped): `copy(dst, {0, 0}, src, src_rect, copy_mode::blend, matrix::create_fit_to(src_rect size, bounds), resample_mode::bilinear)`. A scale-and-move transform whose corners land on whole pixels draws its rectangle untransformed at those bounds, so a stretch's edges are exact.
- [x] Narrowing a full-range channel (888 to 565) keeps the top bits, as 2.x does: one shift per channel.
- [ ] Coordinates stay 16-bit (`size16`, `srect16`). Is any target bigger than 32767 px on a side? - not on any embedded targets i've encountered, nor on the PC. LVGL uses 32 bit and that's why i don't want to rule it out. I think they may have had a good reason/
- [ ] Library name and versioning: does `htcw_gfx` 3.0 replace 2.x in the same repo on a branch, or go in a new repo? - it's the same repo, but I'm not pushing it for awhile until after it's solid
- [ ] Classic ESP32 (Core2) is measured. Run `gfx_bench` on S3, C3/C6 and P4 later, to set the per-target thresholds. I'll get to it when we're more or less feature complete and doing the final optimization passes.
