# gfx 3.0 handoff (2026-12-24, sessions 2-32)


## New user notes (remove as necessary in successive handoffs)

(Session 26 took up the performance notes: the Espmon bench, the 565 orders and other formats, the folder's new name, small shapes. What's left of them:)

- **Run the devices** (see Next steps): the Teensy 4.1 and the ESP32s, `embedded_bench` and `espmon_bench`.
- Lower priority: the PC may lag 2 a bit because gfx3 doesn't use floating point. An option to use it internally might help something like a Cortex-M7 too: test it on the Teensy.
- Things needn't work the same as in 2, or look *exactly* the same: close enough and legible is fine.
- uix draws things several times to fill a screen from a back buffer, so clips that save work help, and so do caches. But not always (direct mode), so don't add setup cost to save time with clipping.


## Notes (remove what's no longer pertinent in successive handoffs)

(Sessions 19 and 20 did the font ids, the text benches and images, and vector fonts, from the notes here; 21 did dithering, 22 shadows and the benches' RAM column.)

Standing rules from the notes and from session 18:
- **The SVG parser stays a peephole parser**, like 2.x's: renders are fire and forget wherever possible. (Session 25.)
- **Really small differences don't matter** when avoiding them costs performance or API consistency. (Session 25.)
- **Share major code where possible** (Huffman decoding, say): one copy in flash. (Session 23.)
- First-class (anti-aliased) draws take fixed point wherever the rasterizer can use it, unless an int makes more sense. Ints go in where fixed does, not the reverse.
- Nothing in this library is thread safe. A cache used on several threads is several caches. (Fonts can be made on several threads at once, since session 19.)
- Character sets are mapped through `text_encoder`s.
- Text stays clipped to its rectangle in `fast_text`, overhang at a line's ends included: an app that wants more room gives it a bigger rectangle, or wraps.
- Test fonts: `test_fonts/` has one clean file of each kind, and https://github.com/codewitch-honey-crisis/gfx_demo/ has a `fonts` folder full of .fon files and a few .ttf and .otf.


## Repositories

- **gfx3 (this harness, with the library under `gfx/`):** https://github.com/codewitch-honey-crisis/gfx3_test
- **gfx 2.x (the reference, htcw_gfx 2.11.9):** https://github.com/codewitch-honey-crisis/gfx, and since session 17 a patched copy in `gfx2/` that the bench builds
- Dependencies, fetched by CMake: https://github.com/codewitch-honey-crisis/htcw_io (2.1.0 for gfx3, 1.4.9 for gfx2; both bring htcw_bits 1.4.7), and since session 25 https://github.com/codewitch-honey-crisis/htcw_ml (0.3.1), for svg. 2.x also needs htcw_data and htcw_ml from the same account.

The user checks everything in before each clean session, so clone fresh. The plan doc (`gfx 3.0 plan.md`) is in gfx3_test: read it first, then this file. Comparisons and timings live in `bench/` (gfx_bench), never in the test program; see `bench/README.md`.

Changes reach the user as a zip of the changed files at their repo paths, every time. Not as a git patch: those
have been failing silently. When files are removed, the zip has a small `remove.ps1` for the gfx3_test folder that removes them.

## Starting a session

```
git clone https://github.com/codewitch-honey-crisis/gfx3_test.git && cd gfx3_test
cmake -S tests -B tests/build -DCMAKE_BUILD_TYPE=Release && cmake --build tests/build -j && (cd tests/build && ./gfx3_test)
cmake -S tests -B tests/build_pgm -DGFX3_TEST_PROGMEM_EMULATE=ON && cmake --build tests/build_pgm -j && (cd tests/build_pgm && ./gfx3_test)
test_avr/run.sh      # (Windows: powershell -ExecutionPolicy Bypass -File test_avr\run.ps1) after: apt-get install gcc-avr avr-libc simavr (uses tests/build's fetched htcw_io/htcw_bits/htcw_ml)
```

Expect 290 tests, 658,824 checks, 0 failures in the normal build (291 with `-DGFX3_TEST_PROGMEM_EMULATE=ON`, which adds the PROGMEM stroke test; 288 with `-DCMAKE_CXX_FLAGS=-DGFX_NO_FLOATING_POINT`, which must keep building), and `23 passed, 0 failed.`, `14 passed, 0 failed.`, `5 passed, 0 failed.`, `12 passed, 0 failed.`, `14 passed, 0 failed.`, `6 passed, 0 failed.`, `6 passed, 0 failed.` `5 passed, 0 failed.`, `4 passed, 0 failed.`, `10 passed, 0 failed.` and `13 passed, 0 failed.` from the AVR test (eleven programs) (`sh test_avr/run.sh` if the execute bit is lost).

What the cloud workspace allowed in session 5:
- **Worked:** GitHub clones, apt (gcc-avr 7.3, simavr, gcc-arm-none-eabi, g++-multilib, clang; run `apt-get update` first), pip.
- **Worked (session 16):** cloning Teensy's core (github.com/PaulStoffregen/cores) and compiling and linking the bench against `cores/teensy4` with `arm-none-eabi-g++ -mcpu=cortex-m7 -mfloat-abi=hard -mfpu=fpv5-d16` plus `-D__IMXRT1062__ -DARDUINO_TEENSY41 -DTEENSYDUINO=159 -DARDUINO=10813 -DF_CPU=600000000 -DUSB_SERIAL -DLAYOUT_US_ENGLISH`, with `cores/teensy4/imxrt1062_t41.ld`. gfx 2.11.9 builds from its GitHub tag with htcw_data 1.4.9, htcw_ml 0.2.15 and htcw_io 1.4.9 (what PlatformIO resolves; master htcw_ml is 0.3.0).
- **Blocked:** the PlatformIO registry, so no PIO builds here; the user runs the device envs. Downloading the xtensa-lx106 toolchain from GitHub releases was refused. ESP8266 code was checked as a 32-bit host build against stub Arduino/pgmspace headers instead (stubs not committed; easy to rewrite: `Serial.printf`, `ESP.getMaxFreeBlockSize()`, `ESP.getCpuFreqMHz()`, `micros64()`, `yield()`, `memcpy_P`, `pgm_read_byte/word/dword`).

## Where it stands

| Phase | State |
| --- | --- |
| 0 Harness | Done. |
| 1 Core, positioning, pixel, color, palette, target, bitmap, surface | Done. |
| 1b `gfx_math.hpp` | Done. |
| 2 Allocators + draw_cache | Done: allocators (session 4, `gfx_memory.hpp`), `draw_cache` + `static_draw_cache` (session 6, `gfx_draw_cache.hpp`). |
| 3a `draw::fast_*` | Done, including arcs and `draw::copy`. Scaled blits wait for the texture paint. |
| PROGMEM | Done (session 5): flash-aware bitmaps, palettes, paths and `progmem_stream`; gfx's tables in flash; far flash and 32-bit offsets on 8-bit AVR. |
| 4 Cell rasterizer, solid paint | Done (sessions 6 and 7b): `draw::rasterize` over edge sources and `draw::filled_polygon` (`gfx_draw_raster.hpp`); the ellipse, pie-wedge and rounded-rectangle generators and `draw::filled_ellipse`, `filled_arc`, `filled_rounded_rectangle` (`gfx_draw_shapes.hpp`). |
| 5 AA strokes | Done (session 9): `gfx_draw_stroke.hpp`. `line`, `polyline`, `polygon`, `rectangle`, `ellipse`, `arc`, `rounded_rectangle`, `path` (a geometry), with caps, joins, miter limits and dashes, plus `filled_path` and `draw::stroke()`. See Session 9. |
| 6 Geometry | Done: fills (session 8) and strokes (session 9). The float overloads of the named shapes are still to come. |
| 7 Paints | Done (session 12): `gfx_draw_paint.hpp`. Textures, gradients (linear, radial with SVG's focal form, conic), `solid_paint`, `any_paint`, gradient sources. Session 13: textures filter in the destination's channels; `draw::stretch` became `draw::copy` with a transform. |
| API cleanup (session 13) | Done: one raster entry point, clips by reference, `bounds`, fixed aliases in `gfx`, the palette model, shape clips and transforms on `copy`, Doxygen comments. See Session 13. |

| 8 Icons (session 15) | Done: `draw::fast_icon`, `draw::icon`, 1/2/4/8-bit coverage blends (`gfx_draw_icon.hpp`, `blend_row_cov`), `gfx::rotation`. |
| 8+ Raster fonts and text (session 18) | Done: win and vlw decoders, `raster_font`, `font_glyph_cache`, `text_layout`, `draw::fast_text`, `draw::text`. |
| 8+ Text benches, thread-safe font ids (session 19) | Done. Device runs pending. |
| 8+ Vector fonts (session 20) | Done: `ttf_font_decoder` (.ttf, .otf, .ttc), `vector_font`, `glyph_edges`, `text_edges`, strokes of text. |
| Dithering (session 21) | Done: `dither()` over any paint, Bayer and Floyd-Steinberg (`gfx_dither.hpp`). |
| Shadows (session 22) | Done: `draw::shadow()` for every anti-aliased shape, outset and inset (`gfx_draw_shadow.hpp`). Device runs pending. |
| 9 Raster images (session 23) | Done: png and jpg decoders, `raster_image`, `draw::fast_image`, `draw::image`. Device runs pending. |
| 9 Vector images: tvg, and the stack pass (session 24) | Done: `vector_image`, `tvg_image_decoder`. The stack is down where there's an allocator. Device runs, MSVC and AVR pending. |
| 9 Vector images: svg (session 25) | Done: `svg_image_decoder`, with text, embedded fonts and error locations. Device runs and MSVC pending. |
| 9 WOFF, WOFF2 | Not started. See "WOFF and WOFF2". |
| Focal radial perf (session 16) | 6.1 ms to 0.53 ms on desktop (0.03x to 0.28x the canvas's hardware-float sqrt). Device runs pending. |

| Rasterizer perf (session 11) | Thin strokes reach 2.x `aa_` with a cache (the polyline 1.3-1.5x, Espmon's graph 1.2-4.3x); no-cache wide strokes and tiny shapes still lose. See Session 11. |
| Bench (`bench/`) | gfx2 vs gfx3 head to head, plus gfx3-only cases. Desktop, ESP32 and ESP8266 (ESP-01, sram group only), with collatable CSV. The user considers perf good for now (end of session 5). |

Session 7 fixed the two open items from session 6 (MSVC C4324, the ESP32/S3 translucent fill regression); the devices confirmed the fill fix. Session 7b sped up quarter arcs and convert-over-565 and landed the shape generators. See Session 7 and 7b.

Tests: 90 tests, 191,821 checks, 0 failures (session 7b), in the normal build, with `-DGFX3_TEST_PROGMEM_EMULATE=ON`, and with `-m32`. `test_avr/run.sh`: 23 checks pass on an ATmega1284 in simavr. The gfx headers have no warnings on:
- gcc Release
- clang -Wpedantic
- ASan/UBSan
- `GFX_NO_FLOATING_POINT`
- `-Wconversion -Wsign-conversion` on gcc and clang (the only warnings come from htcw_bits)
- `GFX_STRICT`

Also `-m32` (gcc), and the headers parse for `arm-none-eabi` (Cortex-M0) with and without `GFX_NO_STL`.

MSVC: the user's build of the session 3 code showed C4702 (unreachable code). Session 4 fixed the five
causes (see Gotchas) but couldn't build on MSVC to confirm. Rebuild there first.

## Settled (session 2)

- **Arcs:** `fast_arc(dst, bounds, color, start_angle, end_angle, clip)` and `fast_filled_arc` (a pie wedge). Color follows the bounds since session 7c (2.x order).
  - The angle convention is 2.x `aa_arc`'s. Angles are int16 whole degrees, 0 is east, and the arc sweeps clockwise from start to end. A sweep of 0 or less draws nothing; 360 or more draws the whole ellipse.
  - The bounds can be any size, so the shape is an ellipse. On an ellipse the angles are parametric (SVG/canvas).
  - A pixel belongs to the arc when its center is in [start, end). Arcs that split 360° therefore tile the ellipse exactly, and the center pixel counts as east (0°).
  - The ring segment (thick arc) waits for the AA stroke in 3b.
- **`gfx_math.hpp` (`gfx::math`)** holds all the generalizable integer and fixed-point math:
  - Free `fx_*<Frac>` functions on plain ints, plus a `fixed<T, Frac>` type on top (`fixed16_16`, `fixed24_8`, `ufixed16_16`).
  - `trunc/floor/ceil/round_div`, `mul_div`, `isqrt`, `clamp`, `abs`.
  - `sin_deg` / `cos_deg`, using the 2.x/LVGL table stored once as an inline variable.
- **Flash size comes first.** Small departures from pixel-perfect are fine; fixed-point rounding is halves-up with one add and a shift.
- **Avoid 64-bit divides (ESP32).** Pick the type with `math::uint_for_bits<N>` when the width is known at compile time. Otherwise use the `math::*_div` helpers, which divide in 32 bits when the operands fit.
  - Over an opaque background, the composite in `convert(src, bg)` normalizes with a shift. Over a translucent background, it uses Q12 weights and a 32-bit divide.
- **Polylines and polygons now write each joint and corner once.** Segments are half-open, and `fast_line_impl(..., last=false)` leaves off the end pixel. This was a session 1 bug: joints were written twice, so translucent colors double-blended there. Segments that cross each other still overlap.

## Bench (session 3)

- **Two programs:** `gfx2_bench` (gfx 2.11.9, from `bench/`) and `gfx3_bench` (gfx3 from `gfx/`, its own project in `bench/gfx3/`). They share the `gfx` namespace and the `htcw_gfx` target name, so they can't be one program or one CMake project.
  - The top-level `bench/` CMake builds both, with gfx3 as an `ExternalProject` with `BUILD_ALWAYS` set.
  - Its `compare` target runs both, then `collate.py`, and prints `out/bench.md`. `BENCH_MS` and `BENCH_FILTER` are cache variables.
  - In session 3 the user ran the gfx2 program alone and expected the comparison. That's why `compare` exists, and why each program says which library it measured.
- **Shared code:** `bench/common/bench_report.hpp` holds the timer and the reporter. Every result is a `bench,lib,target,group,case,variant,ns,calls` row.
- **Collating:** `bench/collate.py` joins CSVs or raw serial logs per target, with a ratio column when there are two inputs. It also compares before and after runs of one library.
- **ESP32:** one PIO project with `gfx2-<board>` and `gfx3-<board>` envs and one runner. The include path picks the case list. gfx3 comes in via `symlink://../../gfx` and the new `gfx/library.json`.
  - These envs were not built in session 3: the PIO registry is blocked from that workspace.
  - The device runner was compiled 32-bit (`-m32`, gcc and clang) against stub Arduino headers, for both libraries.
  - The gfx3 test suite passes as 32-bit code.
- **`sram` group (session 3):** the `draw` kinds in a 320x48 rgb565 strip (30 KiB, a uix back buffer). It's in internal RAM on ESP32, allocated before the big bitmap. Without PSRAM, a board runs only this group. On the Core2 this is the group to read; the big bitmap's results are capped by PSRAM.
- **Add cases as features land**, with a 2.x pair wherever 2.x has the same kind of draw. Compare like with like: the same kind of shape at the same size, not pixel for pixel.

**Fill fix (session 3).** `bitmap::fill` was slower than 2.x for three reasons:
- After writing the first row, it `memcpy`'d that row into every other row: a read plus a write per byte, twice the memory traffic, and much worse in PSRAM.
- It wrote 565 one 16-bit pixel at a time.
- It multiplied out every row address.

What it does now:
- Every row is written from registers, stepping a row pointer.
- 565 is doubled into 32-bit words; 24-bit writes a three-word pattern after aligning; 32-bit uses word stores. Odd buffer addresses fall back to `memcpy` per pixel.
- Whole rows with no padding are one run.
- `bits_set_range` (1-bit) masks the partial bytes at either end with one mask each, the same approach as htcw_bits `set_bits`, so htcw_bits needs no change.
- The new test `bitmap_fill_unaligned_buffers` checks every pixel type against a reference at buffer offsets 0 to 3.

**Desktop numbers (interleaved, filtered runs):**
- **Opaque fills:** about 1.0–1.5× vs 2.x (rectangles, `bitmap.fill`); filled ellipses and rounded rectangles 1.2–1.6×; 24-bit 2–3×.
- **Per-call cost:** a 4x4 fill costs about 25 ns in both libraries.
- **Noise:** whole-suite runs on the cloud VM swing about ±30%, so compare with the filter argument and back-to-back runs.

**Core2 (classic ESP32, bitmap in PSRAM), first run:** gfx3 lost on translucent fills (0.37×), `convert` over a background (0.47×), outlines (0.48–0.7×), arcs (0.16–0.25×) and filled polygons (0.8×). Opaque fills tied at about 10.8 ms full screen in both libraries: that's PSRAM's write bandwidth, so fill speed differences only show with the bitmap in internal RAM (S3/C3/C6).

**Session 3 fixes for those:**
- **Row compositor** `helpers::blend_row(dst, x, y, width, px, cov, alpha)` in `gfx_draw_common.hpp`, modeled on 2.x's `aa_row_*`:
  - In-place span paths for rgb565 (5-bit alpha, the 2.x trick), rgb888 (byte_mul32), rgba8888 ("over") and gray8. These are matched by logical channel layout, so both byte orders.
  - An indexed path that blends in rgba and maps back to the palette, and a generic `point()` path (`blend8`, or Q16 "over" when the destination has alpha).
  - Every path caches its last result.
  - Takes an optional coverage array, so the phase 3b AA draws use it as-is.
  - `solid_writer` blends translucent runs through it.
- **`convert(src, background)`:** for an opaque RGB or gray destination, it converts once and uses `blend8` in the destination's channels instead of the Q16 compositor.
- **`solid_writer` direct writes:** opaque single rows, columns and pixels go straight into `span()` memory:
  - the row pointer is cached per row
  - columns step by a stride taken from two spans
  - larger rectangles go to `fill()`
- **`helpers::fill_packed`:** the word-store row fill now lives here, shared by `bitmap::fill` and the writer. It's `GFX_FORCE_INLINE`: without that, gcc stopped inlining it and full-screen fills lost about 25%.
- **`round_shape::inset` steps from the previous row's value** (a hint) instead of a square root per row: same results, no divides. Outlines emit the straight sides of rounded rectangles as two columns.
- **Arcs:** `sector_bounds()` cuts `sector_writer`'s clip to the sector's bounding box (center, end points, axis extremes, 2 px margin), so only reachable rows are walked.
- **Filled polygon:** each row's crossings go in a 16-entry, 112-byte stack buffer sorted on insert, so each edge's x is computed once per row. More crossings than that fall back to the zero-storage walk. `poly_edge_x` is 32-bit when |k| and |dx| are under 4096.
- **New tests:** `fast_blend_row_formats` (every path, both byte orders, through a surface, against the exact composite) and `fast_filled_polygon_row_buffer` (buffered and fallback rows against the old walk, pixel for pixel).

**Desktop after the fixes (gcc, back-to-back filtered runs):**
- **Faster than 2.x:** translucent fills 1.5–2×, `convert` over a background 2.1–2.5×, filled polygon 1.8–3×, rectangle outline 2.3–3×, rounded-rectangle outline 1.3–2.5×, vertical line 1.4–2.2×, filled shapes 1.2–2.7×.
- **About even:** opaque fills, about 1.0–1.3×.
- **Still behind:** ellipse outline about 0.7–0.85×, outline quarter arc 0.5–0.65×, 1-bit rectangle about 0.9×. These were not re-measured on the Core2 yet.

**Core2, second run (after the fixes above):**
- **Now ahead:** filled polygon (1.41×), clipped ellipse, rounded-rectangle outline.
- **Still behind:** vertical lines got *slower* (0.50×), rectangle outline 0.54×, translucent fills 0.45×, arcs 0.42–0.5×, `convert` over a background 0.84×.

Cause, confirmed with xtensa-lx106-elf-g++: `pixel_store::load/store` used `memcpy` of unknown alignment. On Xtensa that compiles to two byte stores (`s8i`) per 565 pixel, and the Core2's `-mfix-esp32-psram-cache-issue` adds a barrier per store. The new column path used `pixel_store`, where it had been going through `fill_packed`'s typed stores, which is why vertical lines regressed.

**Fixes (session 3, round 3):**
- **`pixel_store`:** aligned 16- and 32-bit loads and stores through `alias_u16` / `alias_u32` (`may_alias` on gcc and clang). Xtensa now emits `s16i`; `memcpy` is only the odd-address fallback. `fill_packed` uses the same alias types.
- **`convert_channel_depth`:** one rounded 32-bit rescale with a constant divisor (16-bit channels and smaller), instead of the Q16 round trip.
- **`ellipse_sector`:** directions cut to 30 − bits(W·H) bits, so the sector test is 32-bit for W·H up to about 4M. 64-bit stays as the fallback.
- **`round_shape::inset`:** all 32-bit, with `frac` = min(8, 16 − bits(cw)) fraction bits. Output is identical for corners up to 255 wide.
- **Check:** compiling the hot draws for Cortex-M0 (`arm-none-eabi`, no 64-bit multiply or divide instructions) shows `__aeabi_lmul` / `ldivmod` only in the fallback branches (polygon edges beyond 4096, sectors over about 4M pixels).

**Core2, third run (sram group added):**
- **Ahead of 2.x on the strip:** most draws.
- **Behind:** `point x1000` 0.51× (0.76× on the big bitmap), filled quarter arc 0.59×, quarter arc outline 0.48–0.91×.
- **Points matter:** the user notes point() is the per-pixel fallback (indexed bitmaps, generic paths).

**Fixes (session 3, round 4):**
- **`fast_point`:** opaque colors skip `solid_writer` (no clip rectangles, no `span()`): a bounds test, the clip test, one palette conversion, and the destination's own `point()`. Translucent colors still blend through the writer.
- **`pixel_store` read/write for 1-, 2- and 4-bit pixels:** a single-byte shift and mask, not the general `bits_get_msb` / `bits_put_msb` (which loop over up to 4 bytes). This is the indexed/mono `point()` path.
- **`ellipse_sector::quad`:** starts and sweeps on multiples of 90 degrees classify pixels by the signs of their offsets from the center (at most three x-zones per row, no multiplies). It's pixel-identical to the general test; `fast_arc_quadrants` checks it against the general test, clipped too.
- **`half_line`:** solves the edge crossing with one 32-bit divide plus an exact fix-up, falling back to the binary search. On desktop that's a wash; it's kept for its fewer multiplies.
- **New bench cases** in `sram`: `ega 4bpp point x1000`, `ega 4bpp ellipse 120x40`, `ega 4bpp filled ellipse 120x40`, `1bpp point x1000`, all head to head.

**Desktop after round 4:**
- **Faster than 2.x:** points 1.5–2×, 1-bit points about 1.6×, filled quarter arcs 1.3–1.7×, EGA ellipse 4–9× (2.x draws indexed shapes pixel by pixel).
- **Even:** EGA points about 1.0× (both are dominated by the palette's nearest search).
- **Behind:** the 100x75 quarter arc outline, 0.33–0.57×. It walks about 77 rows of the half ellipse, with insets and two runs each, where 2.x traces just the quarter.

**Next perf work, if the Core2 still shows these:**
- **Quarter arc outline:** for `quad` sectors, iterate only the quadrant's rows and emit one run per row: the quadrant is a rectangle, so round_shape can run with that rectangle as its clip and no sector test.
- **EGA points:** cache the last color-to-index mapping in a palette-aware writer, if UI code draws runs of same-color points through point().
- **Ellipse outline:** the per-row cost is the inset's 32-bit divide plus two runs. A midpoint-style incremental `s` would drop the divide.
- **Arc outline:** binary searches with 64-bit cross products. Narrow them to 32 bits when W and H are at most 1024 (directions at Q10).

## Session 4

**Rule from the user:** gfx is platform-agnostic, geared to embedded; ESP32 is only where it's tested most.
Nothing platform-specific in the public API, allocators included. Inside the library, conditionally
compiled platform code (an asm row blender for a major MCU) is fine with a portable fallback. Arduino
specifics are being dropped for 3, with the exception of detecting and using PROGMEM as necessary. Anything that can come from a const_buffer_stream for example, might be PROGMEM on arduino platforms.

**MSVC C4702 fixes:** code after a returning `if constexpr` branch in `convert_channel_depth`, `channel8`,
`pixel_store::load`/`store`, and `copy_impl`'s double return. All are `else` branches or a single return now.
gfx_pixel.hpp:413 (the default constructor) was the same dead `load()` tail seen through inlining.

**Channel shifts at -Os:** the per-channel folds used `shift_of(i++)`, a runtime call to
`channel_shift()` (a loop) that `-Os` doesn't fold. Arduino-ESP32 and IDF build at `-Os`. The folds now
count a shift down: `size_t s = bit_depth; ... (s -= ChannelTraits::bit_depth)`. `blend8` went from 92
to 64 instructions on M0, and from 63 to 37 on M4. `shift_of` is gone.

**64-bit audit (pixel hot paths are 32-bit now).** `math::fx_mul<16, uint32_t>` widens to 64 bits, so
code that looked 32-bit did `__aeabi_lmul` on M0. Changes:
- `math::fx_mul_narrow<Frac, T>`: multiplies in T itself; the caller guarantees a*b + half fits.
  Q16 one (65536) times anything under 65536 fits in 32 bits.
- `channel_to_fp16_t` / `fp16_to_channel` pick 32-bit math per channel at compile time (channels up
  to 16 bits). 0-255 channels use `v*257 + (v>>7)`, exact.
- Opaque-background "over" in `convert(src, bg)`: Q15 weights summing to exactly 2^15, 32-bit, within
  one 8-bit step of the old result (0.1% of cases differ). The translucent background branch's weight
  uses `fx_mul_narrow`.
- `blend_channel` on channels of 8 bits or fewer: `(y + 1 + (y >> 8)) >> 8` replaces `/255`, exact for y up to 65152.
- Gray from RGB: Q15 luma weights (9798 + 19235 + 3735 = 32768).
- `put_clamped` compares in 32 bits unless the input or channel is wider; premultiply and
  diffuse are 32-bit for channels up to 16 (resp. 30) bits. Premultiply amounts past the channel's
  scale count as the scale (they used to wrap).
- `diff8_channel` on 0-255 channels is the value (no divide).
- **Result on M0 for convert/blend/premultiply/diff:** no `__aeabi_lmul` or `uldivmod` left. The
  remaining `uidiv`s are constant divisors (31, 63) that M0 can't turn into multiplies; M3/M4,
  Xtensa and RISC-V turn them into `umull` at -O2. YUV/YCbCr/HSV/HSL/CMYK conversions are still
  64-bit (cold paths).
- **Widening full-range channels repeats the bits** (5/6-bit to 8-bit, say) instead of dividing by 31
  or 63; the user approved the trade. It's one step of the *wider* channel off the exact rescale for
  4 of 32 and 10 of 64 values; exact at 0 and full scale, monotonic, and narrowing back is lossless
  (`pixel_widen_by_replication` checks all three). 565 to 888 has no calls on M0 at -Os now.
- **Desktop bench:** `convert rgb888 to rgb565` 1.27×, `convert rgba8888 over rgb565` 1.39×. `sram
  filled ellipse 120x40 alpha` read 0.87× in the bench binary, but callgrind shows identical
  instruction counts for that draw in a standalone build: it's code placement after the inlining
  changes. Watch it on the Core2.

**Iterators (`gfx_core.hpp`):**
- `random_access_iterator_base<Derived, Value, Reference>`: CRTP, all operators from `deref()`,
  `advance(n)`, `distance_to(other)`, plus optional cheaper `increment()`/`decrement()`.
- `index_iterator<Fn>` (element i is fn(i)), `range<It>`, and `array_view<T>` (pointer + count,
  plain pointer iterators, `subview`).
- STL interop: when `<iterator>` exists and `GFX_NO_STL` isn't defined, iterators get
  `iterator_category` (`GFX_STL_ITERATORS`). Compile time only. Proxy iterators work with `std::sort`
  via `swap(pixel_proxy, pixel_proxy)`.
- `basic_path` is an `array_view<PointT>` now (same API).
- The bitmap pixel iterator steps by tracking x and the row's bit position; it used to do
  `i % width`, `i / width` per pixel. Only random jumps divide.
- New: `bitmap.rows()` / `crows()` (each row a `basic_pixel_range`), `palette_entries(pal)` for any
  palette (the range points at the palette, which must outlive it),
  `rect.split(r, array_view<rectx>)`.

**Allocators (`gfx_memory.hpp`, included by gfx.hpp):** `arena_allocator`, `chunked_arena_allocator`,
`fixed_pool_allocator<BlockSize, Count, Align>`, `buffer_allocator`, plus `reallocate_or_copy`,
`allocate_array`, `reallocate_array`, `deallocate_array`. Each converts to `allocator&`, is
non-copyable, and returns null on failure.
- `chunked_arena_allocator(backing, chunk_size, first_buffer, first_size)`: the user's "arena that
  calls out to the platform heap's realloc". Blocks never move except through `reallocate` itself.
  The newest block grows in place while its chunk has room. A block alone in its chunk grows by
  reallocating the chunk through the backing allocator, with 1.5× headroom (one growing array
  stays in one chunk). Otherwise the block is copied to fresh space. Freeing a block that was alone
  in its chunk returns the chunk; each chunk remembers where the previous one's free space began.
- `max_align` is `alignof(::max_align_t)`; on MSVC `2 * sizeof(void*)`; `GFX_MAX_ALIGN` overrides it.
  A probe struct gave 4 on i386, which is why.
- `default_allocator()` now fails alignments above `max_align` (it used to ignore `align`).

## Session 5

**Core2 bench review (old vs new gfx3, `core2_bench_old.md` / `core2_bench_new.md`).** The two runs agree within ±1% except: `sram arc quarter 60x20` 51.7 → 58.0 µs (slower), `convert rgba8888 over rgb565` 290 → 320 µs (slower on Xtensa, though 1.39× faster on desktop: watch the Q15 opaque-background path), `filled arc 30deg` 185 → 170 µs. It's unclear whether "new" was built from the session 4 code. Against 2.x, every large loss from the first Core2 run is gone. Still behind on the device: quarter arc outline 100x75 0.71× (also the only desktop loss, 0.94× on MSVC), translucent fills 0.92–0.99× (0.92× in SRAM, so compute, not PSRAM), vertical line in PSRAM 0.92× (1.06× in SRAM), the 4x4 fill's per-call cost 0.94×, EGA points 0.99×. RGBA-over-565 copies are at parity (0.99×/1.01×), so no separate rerun was needed.

**Decisions (user):**
- **One rasterizer.** Drop the hybrid. The cell rasterizer for everything, with fast paths (solid runs to `fill_packed`, partial spans to `blend_row`, stack cells for small shapes). The 2.x `aa_` timings are the bar. `draw::rasterize(edge source, style, paint, cache, clip)` at the bottom, with named shapes on top. Edge sources: preflattened contours, or generators (ellipse, arc, rounded rect) that can be walked again per band.
- **Strokes from pieces** (segment quads, join wedges, cap polygons) under non-zero; no ported stroker. Fill rules stay choosable for fills.
- **Matrix:** six `fixed16_16`, whole-degree rotation through `sin_deg`; a `matrixr` later if 1° is too coarse.
- **Gradients and textures are rasterizer-only.** `fast_*` keeps one color.
- **PROGMEM:** flash-aware types via a `memory_space` template parameter with `progmem_*` aliases. ESP8266 and 8-bit AVR, all the way ("TTF on 8-bit, even in theory"). SAMD51 is Cortex-M4: flash reads like RAM, nothing needed.
- **htcw_io, when it's open for changes:** fix `const_buffer_stream`'s 64 KB limits, move `progmem_stream` there, and move 2.x's text encoding (`gfx_encoding`) there when fonts land. These are in the plan under "Notes for htcw_io". Update: htcw_io has been updated. see notes

**PROGMEM (`gfx_core.hpp` and the types that read caller data):**
- **Detection:** `GFX_HAS_PROGMEM` on `__AVR__` and ESP8266; `GFX_NO_PROGMEM` turns it off; defining `GFX_HAS_PROGMEM` turns it on elsewhere. `GFX_PROGMEM` marks a table. `GFX_PROGMEM_EMULATE` (tests) takes the PROGMEM paths on a desktop with plain memory and counts reads in `helpers::progmem_emulated_reads`.
- **`memory_space { ram, progmem }`:** `progmem` equals `ram` without `GFX_HAS_PROGMEM`, so `progmem_bitmap`, `progmem_palette` and `progmem_pathx` are then the plain types (no duplicate overloads, no cost).
- **Addresses:** `progmem_address` holds a flash address: 24-bit on AVRs with more than 64 KB of flash (`GFX_PROGMEM_FAR`: `memcpy_PF`, `pgm_read_*_far`), a pointer's bits elsewhere. Get one with `GFX_PROGMEM_ADDRESS(var)`. Every `progmem_*` type has a constructor that takes one; plain pointers still work for the first 64 KB.
- **Reads:** `helpers::progmem_load<T>(address)` uses `pgm_read_byte/word/dword` (or `_far`) for 1/2/4-byte values and `memcpy_P`/`memcpy_PF` otherwise. It's not constexpr, because gcc 7 rejects inline asm anywhere in a constexpr body. `helpers::memory_at<T>(pointer or address, i)` reads either kind. `GFX_TABLE_AT(table, i)` reads gfx's own tables.
- **AVR's 16-bit `size_t`:** bit positions, pixel indexes, `bitmap_layout`, `sizeof_buffer()`, `size_pixels()`, `bit_offset()` and the pixel iterators use `index_t` (at least 32 bits; `size_t` everywhere else). Iterator distances use `index_diff_t`: `ptrdiff_t` wrapped at 65,536 and made `begin() == end()`, which the simavr test caught.
- **`progmem_stream`** (`gfx_core.hpp`): a read-only, seekable `io::stream` over flash at a `progmem_address`, with a 32-bit size and position.
- **Bitmaps:** `const_bitmap<P, Pal, Align, Space>`. For flash the byte type is the tag `const helpers::progmem_byte`, and the bitmap holds a `progmem_address` (`helpers::byte_pointer_t<Byte>`), so reading flash with ordinary loads doesn't compile. Flash bitmaps have no `cspan()`/`cbuffer()`; they have `pspan()` (`gfx_pspan`, `has_pspan_v`). `pixel_store::read(progmem_address, bitpos)` copies the touched bytes to the stack, then decodes.
- **`draw::copy`:** same type from flash: one `memcpy_P` per row. Conversions and blends: `progmem_row_reader`, a 64-byte window per row.
- **Paths:** `basic_path<PointT, Space>` over `progmem_array_view` (points by value, no pointer iterators). `fast_polyline`, `fast_polygon` and `fast_filled_polygon` are now `helpers::` templates on the path type, with `const_spath16` and (under `GFX_HAS_PROGMEM`) `progmem_spath16` overloads.
- **Tables:** where there's no PROGMEM, `sin_table` and the CGA/EGA tables are `inline constexpr` in the headers. Under `GFX_HAS_PROGMEM` they're declared `extern` and defined once in `gfx_core.cpp` (the values are shared through `GFX_*_VALUES` macros). Inline variables in a named section broke the link when two source files used different tables. `sin_deg`, `cos_deg` and the palette entries are `GFX_TABLE_CONSTEXPR`: constexpr, or just inline under `GFX_HAS_PROGMEM`.
- **Checked:**
  - the normal and emulated desktop builds
  - the whole suite as a 32-bit ESP8266-flavored host build (real `pgm_read_*` path, stub pgmspace)
  - `test_avr/run.sh`: an ATmega1284 in simavr, with an 80 KB image at 0x0015E–0x139DD, pixel reads, copies, iteration and the stream past 64 KB and past bit 65,535, and a 256x256 1-bit RAM bitmap
  - avr-g++ 7.3 for ATmega2560 and ATmega328p (near flash), with no warnings
  - arm-none-eabi-g++ for Cortex-M4 (SAMD51: the progmem types are the plain ones, trig is still constexpr)
  - gcc and clang `-Wpedantic -Wconversion -Wsign-conversion`, ASan/UBSan, `-m32`, `GFX_NO_FLOATING_POINT`
  - Not built with xtensa-lx106 (the toolchain download was blocked in this workspace) or MSVC.
- **AVR assets over 32 KB:** one C object can't be that big there (`size_t`), so link them from assembly (`.incbin` into a `.progmem` section, as `test_avr/img.S` does), declare them `extern`, and pass `GFX_PROGMEM_ADDRESS(name)`.

**Bench: ESP-01 (ESP8266, 1 MB).** `gfx2-esp01_1m` and `gfx3-esp01_1m` envs at 160 MHz. The runner (`embedded_bench/src/main.cpp`) now has an ESP8266 branch: `malloc`, `micros64()`, `yield()`. `BENCH_SRAM_ONLY` compiles out everything but the sram group (an ESP8266 never holds the 320x240 bitmap), and `BENCH_MAX_RESULTS` sizes the results table. The three copy sprites now share one 10 KiB buffer, filled before each case (case names unchanged, on every board). Both case lists compile and run as 32-bit ESP8266-flavored host builds; the PIO envs themselves weren't built (the PIO registry is blocked here). Not known yet: whether gfx 2.11.9 builds for ESP8266 under PIO, and the free heap at boot (the 30 KiB strip plus about 12 KiB static should fit in about 50 KiB).

**ESP-01, first gfx2 run (user):** it crashed with Exception 3 (LoadStoreError, `excvaddr` in flash) in `ega_palette::nearest`, on `ega 4bpp point x1000` (right after the last printed case, so it looked like the CSV dump). The cause is a gfx 2.11.9 bug: `ega_color_table` is `PROGMEM`, but `index_to_mapped` reads it with `helpers::ega_color_table[idx]`. The gfx2 runner now skips the EGA cases on ESP8266/AVR. `gfx2_ega_progmem_fix.patch` (for the gfx 2.x repo) reads it with `pgm_read_byte(&table[idx])`, drops `constexpr` from that function (AVR's read is inline asm), and parenthesizes 2.x's off-Arduino `#define pgm_read_byte(x) (*x)`. Without that, `pgm_read_byte(table + idx)` read `table[0] + idx`. The patch was checked on desktop: all 16 EGA entries and `nearest` match the unpatched results. 2.x's other PROGMEM tables (`dither_color::threshold_map`, `dither::bayer_16`) aren't read inside the library, but are public pointers into flash.

**ESP32-S3 (MaTouch, user):**
- **PSRAM:** `esp32-s3-devkitc-1` has no PSRAM by default. Octal PSRAM needs `board_build.arduino.memory_type = qio_opi` plus `-DBOARD_HAS_PSRAM`; quad PSRAM needs `qio_qspi`. Without PSRAM, 2.x's canvas ran out of heap in the `aa` polyline case and crashed. That's a 2.x bug: plutovg's `ft_stroke_border_grow` nulls its buffers on a failed `realloc` and still returns success. It was not patched, since gfx3 drops plutovg.
- **`copy scroll 300x40 within`:** 78.4 µs (2.x) vs 1.21 ms (gfx3), 0.06×. 2.x copies rows with `memcpy`; gfx3 used `memmove` for every row. The S3's `memmove` looks far slower (about 20 MB/s, likely the ROM newlib byte loop; unconfirmed). `draw::copy`'s same-type row path and `copy_bits` now use `memcpy` unless a row's source and destination really overlap (a sideways scroll within one row). Desktop is unchanged; ASan is clean on the overlap tests. Rerun on the S3 to confirm.

## Session 6

**Decisions (user):** build `draw_cache` and the rasterizer together, the rasterizer as its first client. `draw_cache` is one non-template type. The rasterizer is **written fresh** (not ported from plutovg-ft-raster). When an allocator-backed cache can't grow, the draw **falls back to banding**. "Overloads for static caches" just meant `static_draw_cache<N>`; there are no other overloads.

**`draw_cache` (`gfx_draw_cache.hpp`):** over a fixed buffer; over an allocator (`initial`, `max`; keeps its memory; `release()`); a buffer first, then an allocator; `static_draw_cache<Size>` with its own aligned storage. `reserve(bytes)` doesn't keep contents (it frees before allocating) and records `high_water()`. A cache too small to use (under 16 bytes) means the draw uses the stack buffer (`GFX_DRAW_CACHE_STACK_SIZE`, 512).

**Rasterizer (`gfx_draw_raster.hpp`):** see the plan's "Coverage" section for the design. The key points:
- `helpers::raster_cells` holds one band and tile's cells: per-row sorted lists, 12-byte cells, `uint16_t` indexes (at most 65,534 cells per band).
- `line()` steps rows and `row()` steps cells, each with an exact quotient and remainder. That makes every boundary crossing a pure function of the edge, which is why banded, tiled and clipped output is identical. Keep it that way when touching it: any new clipping or jump must compute crossings from the same origin with the same floor.
- `raster_run` picks the band height from `raster_estimate_sink` (Manhattan cells per edge, halved), halves on overflow, tiles at one row, and doubles after a band that used under a quarter of its cells.
- `raster_sweep` turns cells into runs for a renderer with `solid(x, y, len, alpha)` and `cover(x, y, len, cov*)`. `solid_span_renderer` maps those onto `solid_writer`/`blend_row`; a write-only destination gets coverage ≥ 128 drawn opaque.
- `polygon_edges<Path>` is the first edge source (`const_spath16` and `progmem_spath16`).
- `fill_rule` moved from `gfx_draw_fast.hpp` to `gfx_draw_common.hpp`. `solid_writer` gained `color()` and `alpha()`.

**Tests (8 new):** `draw_cache_fixed`, `draw_cache_allocator`, `raster_square_matches_fast`, `raster_coverage_is_area` (coverage sums to area; hypotenuse pixels half covered), `raster_fill_rules_and_holes` (custom two-contour edge source), `raster_identical_with_any_cache` (16 B to unlimited, stack, clipped, four shapes, both rules), `raster_offscreen_matches_shifted`, `raster_rgb565_and_alpha`. The AVR test adds two checks: a PROGMEM triangle and an even-odd star, with the stack buffer and a 64-byte cache, against a hash from the desktop build.

**Checked:** gcc Release, clang `-Wpedantic`, ASan/UBSan, `GFX_NO_FLOATING_POINT`, `-Wconversion -Wsign-conversion` (gcc and clang; headers clean, old warnings in `test_draw_fast.cpp` and htcw_bits), `GFX_STRICT` (only test code ignoring results), `-m32`, `GFX_PROGMEM_EMULATE`, AVR in simavr. Cortex-M0 `-Os`: `__aeabi_lmul`/`uldivmod` appear only at the band-jump fallback in `raster_cells::line`. Not built with MSVC or xtensa.

**Bench (desktop, gcc, `BENCH_FILTER=aa`):** gfx3 `filled_polygon` vs 2.x `aa_filled_arc`:
- **Filled circle r8 (32-pt polygon):** 1.04× with no cache, 1.11× with one.
- **Filled circle r100 (128-pt polygon):** 2.8× and 5.4×.
- **Star:** 23.9 µs (15.9 cached) vs 2.x canvas 28.9 µs.

Without a cache, big shapes band in 512 bytes (r100: 21 µs vs 11 µs cached). New cases are in the `aa` group of both programs; gfx2 adds canvas-only star fills under the same names.

## Session 7

**Translucent fill regression on ESP32 and S3 (0.91x to 0.64x of 2.x), found and fixed.**
- **Cause:** session 6 gave `blend_row` two more callers (the rasterizer's `solid()` and `cover()`). At `-O2`, the ESP32 envs' level, gcc then stopped inlining the 565 `blend_row_impl` into `solid_writer`. It emitted an `.isra` clone with `cov` still a runtime argument, so every pixel of a `fast_*` translucent fill tested for coverage. x86 hides that (and the desktop bench is `-O3`, which clones on constants). In-order Xtensa doesn't. ESP-01 didn't regress because `BENCH_SRAM_ONLY` compiles the `aa` cases out, leaving one caller.
- **Confirmed** by `nm` on the bench object at `-O2`: out of line with the `aa` cases, inlined without. Instruction counts per pixel (callgrind, `-O2`, the 200x40 alpha rectangle): session 5 18.4, session 6 28.6 (+55%, matching the device's 1.42x), now 8.5.
- **Fix (`gfx_draw_common.hpp`):** `blend_row` picks a loop once per row. With no coverage it calls the new `blend_run_impl` (565, 888, 8888, gray8; indexed and generic forward to the coverage path, since they go through `point()` anyway). The run loops (`for_each_sample`, `blend_run_mem`, `store_run_mem`) hoist the alpha tests. They key the cache on the stored sample, so non-native 565 doesn't swap on a hit, and the cache starts holding the blend over the color itself, so there's no empty state. For 2- and 4-byte pixels they check alignment once per span and step a word pointer (`pixel_store` checks it per pixel). The coverage paths are unchanged.
- **Desktop `-O3`:** alpha fills about 2.4x faster than session 6 (200x40 rectangle 6.9 to 2.7 us, 120x40 ellipse 3.9 to 1.8 us; 2.x is 9.2 and 5.8 us).
- **Not yet confirmed on a device.** Rerun the sram and draw alpha cases on the Core2 and the S3.

**S3 bench note:** the S3 env now has PSRAM on (`qio_opi`). Its gfx2 column in `matouchesps3_43_bench_new.md` matches the old file exactly, so gfx2 likely wasn't rerun with PSRAM. Rerun both libraries with the same env before comparing the `draw` group.

**MSVC C4324 (`static_draw_cache`):** the `alignas(max_align)` member padded the class. The storage is now `Size + max_align - 1` plain bytes, and the constructor aligns the pointer and passes exactly `Size`, so `size()` is still `Size` (the `draw_cache_fixed` test pins it). Same footprint as the padding. Not built on MSVC here. `fixed_pool_allocator` and the raster's stack buffer also use `alignas` members, if MSVC flags those.

**Checked:** both desktop builds, `-m32`, ASan/UBSan, clang `-Wpedantic -Wconversion -Wsign-conversion` and gcc `-Wconversion` (no header warnings), `GFX_NO_FLOATING_POINT`, AVR in simavr (21 passed).

**Gotcha:** gcc at `-O2` doesn't clone functions for constant arguments (`-fipa-cp-clone` is `-O3`), so a constant `nullptr` reaching a shared helper is only folded when the helper is inlined. When a hot helper gains callers, pick the loop at its top, not per pixel.

## Session 7b

**Device results for session 7 (user):** the alpha fills are fixed: 1.48–1.60x ahead of 2.x on the Core2 and S3 (were 0.64–0.80x).

**Quarter, half and three-quarter arcs (`fast_arc_impl`, `gfx_draw_fast.hpp`):** a quad sector is a union of at most a few rectangles. Each of `ellipse_sector`'s 8 angle classes (the four rays and four open quadrants) is a rectangle of the box, and neighbors merge (`quad_sector_rects`). A quarter arc is one rectangle, plus the center pixel when it starts at 0 on an odd x odd box. The round shape is drawn once per rectangle through `rect_writer` (a writer cropped to a rectangle), with no per-row sector test. `sector_writer` stays for the other angles.
- **`round_shape::inset` without a divide:** the hint is now a `round_shape::walk`. `s` steps by a quotient and remainder fixed per shape (`step_q`, `step_r`, set in the constructor) when |t| moves by 2, and `d` steps with running squares. It recomputes with the divide only after a jump (the straight sides of a rounded rectangle).
- **Pixel-identical:** `fast_arc_quadrants` passed at 20,000 cases (run once, back at 120 in the file). A differential run against the session 6 code also matched byte for byte: 6,000 random ellipses, rounded rectangles and arcs, filled and outlined, clipped, up to 4000 px wide.
- **Desktop:** the arc quarter 100x75 outline went from 1.78 to 0.99 us, and 60x20 from 0.52 to 0.31 us. Against 2.x on this VM, the 100x75 is 0.85x and the 60x20 1.6x. The 100x75 is now limited by the same outline machinery as the full ellipse outline (0.86x here, 1.01–1.03x on the devices): about 300 instructions per row, 40% of it in `solid_writer`'s per-run overhead. Expect about 90 us on the Core2 (was 163; 2.x 114).

**`convert(rgba8888, rgb565 background)`:** for an opaque 565 destination, `blend8` now runs with R and B side by side in the 16-bit lanes of one word (`helpers::is_rgb565_layout`). That's 4 multiplies instead of 6, with the same rounding. It matched the old path on 60 million random pairs, in both byte orders. The bench loop is 8% fewer instructions on x86 (the source construction and channel sums dominate it). The 290 to 320 us Xtensa shift can't be seen on x86 (s4, s5 and s6 compile to identical instruction counts), and clang 18 here has no Xtensa target, so it's unconfirmed. It is 1.46x ahead of 2.x already.

**Shape generators (`gfx_draw_shapes.hpp`, new, in `gfx.hpp`):**
- **Edge sources:** `ellipse_edges(bounds)`, `arc_edges(bounds, start, end)` (a pie wedge) and `rounded_rectangle_edges(rect, radii)`, public in `gfx::` so they work with `draw::rasterize`. **Draws:** `draw::filled_ellipse(dst, bounds, color, cache, clip)`, `filled_arc(dst, bounds, color, start, end, cache, clip)`, and `filled_rounded_rectangle(dst, rect, color, radii | radius, cache, clip)` (orders as of session 7c).
- **Geometry:** the `fast_*` boxes. The curve runs through the box's outer pixel corners (x1 to x2 + 1), so center and radii are exact in 24.8 and the AA shape covers the `fast_*` twin's pixels. Arcs follow `fast_arc`: whole degrees, 0 east, clockwise, parametric on an ellipse. Radii are clamped to half the size.
- **Chords:** (pi/2)·sqrt(r) per quarter (2 to 256), at most about 1/8 px from the curve. Vertices come from the first quadrant of `math::helpers::sin_table`, interpolated in Q16 degrees, accurate to about 1/25000. `raster_mul_q15` rescales the table's 32767 to exactly 1.0 so axis points land on the box, and splits `a` at bit 15 so it's 32-bit at any radius.
- **One grid, mirrored:** every vertex in every quadrant is a mirror of first-quadrant vertex j (`raster_grid_unit`/`raster_grid_point`). So the ellipse, the wedge and the rounded rectangle's corners share vertices exactly. A rounded rectangle with half-size radii, and a 360 degree wedge, are the ellipse pixel for pixel (tested). The ellipse and rounded rectangle emit each first-quadrant chord with its three mirrors (`raster_quad_chords`), one trig evaluation per vertex. Edges therefore come in quadrant order, not around the contour; the rasterizer doesn't need contour order. (Contour order was tried for its cell merges: slightly slower, from the extra trig.)
- **Wedges:** center, the true point at the start angle, the grid's vertices strictly between, the true end point, center. Wedges that split 360 share their radial edges exactly, so interior pixels sum to the ellipse's coverage within rounding. Where a cut falls between grid vertices, the wedges bulge by at most the 1/8 px chord error. The wedge's bounds are `sector_bounds`.
- **`cells_estimate()`:** an optional edge-source member (documented in `gfx_draw_raster.hpp`). `helpers::rasterize` uses it instead of the estimate walk (`has_cells_estimate_v`). The three generators compute it from their Manhattan perimeter.
- **32-bit only:** Cortex-M0 `-Os` shows no `__aeabi_lmul`/`uldivmod` in the generators (`raster_quarter_steps` has its own 32-bit square root, identical to the 64-bit one for every r below 40,000). The only 64-bit calls left in these draws are the pre-existing cold ones: the band-jump fallback, `sector_bounds` (once per arc), and the general sector test's wide fallback.
- **Tests (`src/test_draw_shapes.cpp`, 7):** area and the `fast_*` pixels, symmetry, identical output with any cache (16 B to 64 KB, stack, clipped), the degenerate forms, wedges tiling the ellipse, wedges inside their `fast_filled_arc` sector, 565 alpha and off-target shapes. The AVR test adds two checks, ellipse, wedge and rounded rectangle against the desktop hash with the stack buffer and a 64-byte cache (the sine table read from far flash).

**Bench (`aa` group, both programs):** gfx3's circles use `filled_ellipse` now, and the rounded rectangles and a new pair, `filled arc 270deg r60` (2.x `aa_filled_arc` and canvas), are head to head. Plus gfx3-only `filled circle r100 alpha`. Desktop (VM):

| case | no cache | cached |
| --- | --- | --- |
| filled circle r8 | 0.63x | 0.66x |
| filled circle r100 | 2.26x | 4.03x |
| filled rrect 24x24 r6 | 0.95–0.98x | 0.97–1.01x |
| filled rrect 200x150 r24 | 2.03x | 3.22x |
| filled arc 270deg r60 | 1.75x | 4.85x |

- **r8 is the one loss.** A 32-point polygon of the same circle takes 755 ns against the ellipse's 1,170 ns. The rounded polygon has flat runs on pixel boundaries, while the true curve leaves partial pixels all around the box, so `row()` takes the multi-cell path (2.9x the polygon's instructions). An insertion hint for `flush()` was tried and changed nothing (reverted). On the Core2 in session 6 the rasterizer did much better against 2.x than on desktop (polygon r8: 1.11x desktop, 1.95x Core2), so check the device before working on it.

## Session 7c

**gfx 2.x signature conventions, applied across the draw API (the user's call).** 2.x's order is destination, geometry, color, shape parameters (angles, radius), stroke width, cap, join, miter limit, cache, clip. Clip always comes last. A line is an `srect16` from (x1, y1) to (x2, y2), so the rect tools apply to it. Every routine also has an unsigned `rect16` (or `point16`) overload. Changes:
- **Color right after the geometry:** `fast_arc`, `fast_filled_arc` and `filled_arc` (was after the angles), and `fast_rounded_rectangle`, `fast_filled_rounded_rectangle` and `filled_rounded_rectangle` (was after the radii). 2.x's aliased `filled_rounded_rectangle(rect, ratio, color)` is the one 2.x routine the other way; gfx3 follows the `aa_` order.
- **`draw::copy`:** `mode` before `clip`, so the clip is last.
- **`fast_line`:** the two-point overload is gone; pass `srect16(from, to)`.
- **Unsigned overloads:** `rect16` overloads of every `fast_*` shape and the three AA fills, and `point16` overloads of `fast_point` and both `copy`s. Each forwards with the explicit cast, as 2.x does (`rect16` to `srect16` is explicit in gfx3, so before this, `rect16` callers couldn't call the draws). Test: `unsigned_overloads_match_signed`.
- **Callers:** the tests, the AVR test and the gfx3 bench were rewritten by a script that parses each call's arguments (the gfx 2.x bench is untouched; it calls 2.x's own API). Old-order calls fail to compile rather than misdraw: the color's type is deduced, so a swapped angle or radius never lands in a color slot.
- **Not yet in 2.x form:** `fast_filled_polygon` and `filled_polygon` put the `fill_rule` after the color, which 2.x has no equivalent for (its `aa_` polygon is a stroke). It sits where 2.x puts shape parameters, so it was left alone.

Tests: 102 tests, 192,151 checks, 0 failures in both builds, `-m32` and ASan/UBSan; AVR 25 + 10 passed (two programs); both benches build; no header warnings (clang `-Wpedantic -Wconversion`, gcc `-Wconversion`, `GFX_NO_FLOATING_POINT`, `GFX_STRICT`).

**Matrices (built, session 7c; `gfx_matrix.hpp`, `src/test_matrix.cpp`).** The user's decisions:
- The matrix goes after the color, shape parameters and fill rule, before the cache and clip.
- `matrixr` is float and finer-grained.
- A clip rect is always a hard clip in destination coordinates, never transformed or promoted. (Later the same session: clip shapes don't follow the matrix either; see "Clips, matrixr precision, copy opacity".)
- 2.x's matrix API, with constant factories as static fields (`matrix::identity`), and the same for the positioning constants.

What was built:
- **Types:** `matrix`: six `fixed16_16` (2.x's `a`–`f`; `x' = a*x + c*y + e`), whole-degree angles through the sine table. `matrixr`: six floats, float degrees, compiled out under `GFX_NO_FLOATING_POINT`. Both have `create_translate`/`scale`/`skew`/`skew_x`/`skew_y`/`rotate` (plus `rotate(angle, center)`), `create_fit_to`/`create_fit_preserve`, the copying operations and `_in_place` variants (both apply their step *first*, as 2.x does), `*` (left first), `invert`, `map`, `map_point(s)`, `map_rect` (bounding box of all four corners), `is_identity` and `is_axis_aligned`. Angles grow clockwise on screen: `matrix` takes whole degrees, and `matrixr` takes radians, as 2.x's matrix does (the user's call).
- **No 64-bit math:** `matrix` uses `helpers::fx16_mul` (16-bit halves, the sum mod 2^32, exact whenever the result fits). Inverting is one 32-bit divide. The fit helpers use a 32-bit ratio rather than `fixed16_16`'s divide, which is 64-bit. Cortex-M0 `-Os`: transformed draws make no 64-bit calls beyond the rasterizer's existing band-jump fallback. (`matrixr` later moved to mapping each vertex in float; see "Clips, matrixr precision, copy opacity".)
- **Identity:** `identity_matrix` is an empty type, and `matrix::identity`/`matrixr::identity` are `static constexpr` fields of it, convertible to either matrix. Every matrix overload forwards `identity_matrix` to the plain overload (`if constexpr`). On M0, a program calling every draw with `matrix::identity` has the same functions as the plain one, except for which thin wrappers gcc inlines (50–176 bytes). A runtime identity takes the plain path after one check, through `raster_plain`, which unwraps a user's source. Polygons use non-owning edges there, so that branch reuses the plain instantiation instead of adding a third copy of the band loop.
- **How the transform runs (`gfx_draw_raster.hpp`):** `raster_xform` has 16.16 linear terms and a 24.8 translation. `transformed_edges<Source>` maps each edge's endpoints as the rasterizer walks; its bounds come from the transformed box, and its `cells_estimate` is scaled by `max_scale()` (max(|a|+|b|, |c|+|d|), an upper bound). Generators have `scale_steps(scale)`, which raises their chord count for the stretch (`raster_scaled_radius`). `transformed_edges` calls it on its copy of the drawn shape when it is built. A user's own source has no `scale_steps`; that's their call.
- **Overloads:** the matrix versions of `rasterize`, `filled_polygon` (RAM and PROGMEM), `filled_ellipse`, `filled_arc` and `filled_rounded_rectangle` (both radius forms), each with a rect clip or a shape clip, plus `rect16` versions; constrained by `is_transform_v`. The plain shape-clip overloads were moved above the matrix ones so the identity forwarding finds them (argument-dependent lookup searches `gfx::`, not `gfx::draw::`).
- **Positioning constants:** `pointx`/`sizex` `min_`, `zero` and `max_` are static fields now (`spoint16::zero`), declared in the class and defined `constexpr` after it, since a class can't hold a constexpr member of its own type. clang 18 won't fold that generic definition in a constant expression, so the end of `gfx_positioning.hpp` explicitly specializes all six constants for gfx's coordinate types (`int16_t`, `uint16_t`, `int32_t`, `uint32_t`, and `float` unless `GFX_NO_FLOATING_POINT`). They're compile-time constants on clang, gcc and avr-gcc (`static_assert` in `matrix_basics`); a coordinate type gfx doesn't define falls back to the generic definition (constexpr on gcc, runtime on clang). The user allowed signature changes to get this; none were needed. A base-class form (the constant typed as a `pointx` base) also worked, but would have changed the constant's type. Nothing in gfx3 used the old functions.
- **Tests (7):** basics (composition order, the operations, rotate about a point, invert round trip, skew, `map_rect`, fit, `matrixr` against `matrix`, the fields); identity, `matrix()` and `matrixr()` drawing the same as plain; exact transforms (whole-pixel translations of every shape, a quarter turn and a 2x scale of polygons, equal to drawing the moved geometry); rotation keeping area under float angles, and an 8x-scaled ellipse matching the big one drawn directly; clip semantics (the shape moves, the rect doesn't, both together, and a rotated clip polygon); identical output with any cache; user sources through `rasterize`.
- **AVR:** `test_avr/avr_test_matrix.cpp` is a second simavr program (10 checks: the math, transformed draws against the desktop hash with a PROGMEM polygon, identity). `run.sh` builds and runs both. The first program has no room left for the transformed rasterizer instantiations (it was 18 KB over). This also fixed an AVR-only `-Wtype-limits` warning in `raster_clip_split`.
- **Bench (gfx3 only, `aa` group):** `filled polygon star 10pt rotated 30deg` (16.2 us against 17.0 us upright, desktop, cached: the transform itself is close to free), and `filled rrect 200x150 r24 rotated 30deg` and `... 30.5deg matrixr` (15.8 us against 7.0 us upright: the sides go diagonal, so far more pixels are partly covered; `matrixr` costs the same as `matrix`).
- **About this work:** the matrix code was written in this session, but its tool calls dropped out of the visible conversation, and it was briefly mistaken for someone else's. It was then reviewed against the decisions, and three things were fixed: identity forwarding, the runtime-identity duplicate instantiations, and the fit helpers' 64-bit divide.

**Clips, matrixr precision, copy opacity (session 7c, after the user's SVG questions).**
- **The matrix moves only the drawn shape.** Clip shapes are no longer transformed by the draw's matrix: an SVG `clip-path` has its own coordinate system, and only the SVG renderer knows it. This reverses what was built earlier in the session. Public **`draw::transform(shape, m)`** wraps any edge source, or a `const_spath16`/`progmem_spath16` path, as `transformed_edges<Source, Xform>`, so a clip can be placed with a matrix of its own. With `matrix::identity` it returns the shape (or `polygon_edges`) itself. It also works with `draw::rasterize`. Paths have explicit non-template overloads, since the generic template made `transform(path, m)` ambiguous. Test: `matrix_clip_semantics`, rewritten (the clip stays put; moving it takes `transform`; a clip rotated 180 degrees under a draw rotated 90; a transformed generator through `rasterize`).
- **`matrixr` maps in float:** `raster_xformf` maps each vertex in float straight to 24.8, rounding and clamping to +-2^30 without libm. `matrix` keeps `raster_xform` (16.16). `transformed_edges` takes the form as a template parameter (`make_raster_xform` picks it), and calls the inner source's `scale_steps` in its constructor. Test `matrixr_maps_in_float`: a 30000x20000 polygon scaled by 0.0032 lands within one pixel's worth of coverage of its 96x64 area; through `matrix` it measurably grows; a 0.0123-radian rotation keeps the area. On the M0 this is software float per vertex, only when `matrixr` is used.
- **`draw::copy` opacity:** overloads with `copy_mode mode, uint8_t opacity` before the clip (2.x's options-then-clip order), for both locations and with or without a source rect. Each source pixel's alpha is multiplied by the opacity (a source without alpha becomes uniformly translucent). It applies in blend mode; replace ignores it; a write-only destination gets the pixels at 128 or more. `copy_impl` takes a `Fade` template flag, so copies without an opacity don't carry the extra code: the M0 copy probe came out 14 bytes smaller than before, from moving the cropping into `helpers::copy_rects`. Test `copy_opacity` (exact gray blends at five opacities, 255 and 0, replace, an alpha source, clip and unsigned location, write-only).
- **Group opacity** stays with the SVG renderer (a layer bitmap composited with the opacity copy); see the plan.

**64-bit math off the everyday paths (session 7c; the user: ESP32s are slow at 64-bit multiply and divide too, not just the M0).** A Cortex-M0 probe of everyday work showed no `__aeabi_l*` calls in pixel conversions, blends or `copy`. Four spots used 64-bit at screen sizes, and now don't:
- **`fast_line_impl`'s clip skip** (once per line, so constant in line-heavy drawing): `line_clip_skip` is 32-bit for spans under 32,768 px, with 64-bit only past that.
- **`raster_cells::line`'s band jump** (an edge starting more than 256 rows above the band, or more than 256 px wide; on an 800x480 panel, every long diagonal in every band): 32-bit long division, 4 bits of `d` at a time (`rem < dy <= 2^27`, `adx < 2^27`; int16 coordinates are under 2^24). 64-bit only for coordinates far outside the int16 range.
- **`sector_bounds`:** unsigned 32-bit products with floor rounding for negative values.
- **`ellipse_sector`'s constructor:** `w * h` in `uint32_t`.

A differential run against the previous headers was byte-identical: 4,000 random clipped lines, some spanning the full int16 range, and 1,500 giant AA shapes, wedges, `fast_*` arcs and transformed polygons, banded through caches from 16 bytes up. An instrumented build confirmed the new long division ran 33,349 times in that test, its 64-bit fallback never, and the line fallback 47 times (spans past 32,767). Left as fallbacks, unreachable at screen sizes: `poly_edge_x` past 4,096 px, the general-angle sector test's wide form for boxes past about 2048x2048, and the two above.

**Shape clips (built, session 7c):** see the plan, Public routines, for the design.
- **API (`gfx_draw_raster.hpp`):** `shape_clip<Shape>` holds the shape (any edge source, by value), its `fill_rule` and an optional rect. `draw::clip_to(shape, rule, rect)` makes one, with overloads for `const_spath16` and `progmem_spath16`, which hold the path view through `helpers::polygon_edges<Path, true>`; the points are never copied. Overloads that take it in the clip slot: `draw::rasterize`, `filled_polygon` (RAM and PROGMEM), `filled_ellipse`, `filled_arc` and `filled_rounded_rectangle` (both radius forms), plus their `rect16` versions. Use it as `draw::filled_ellipse(dst, r, color, cache, draw::clip_to(rounded_rectangle_edges(panel, radii), fill_rule::non_zero, &rect))`.
- **How it works:** `helpers::rasterize_clipped` crops the area to the shape's bounds, the rect and the clip shape's bounds, then asks the cache for both shapes' cells. `raster_run_clipped` is `raster_run`'s band loop (halving, growing, single-row tiling) with both shapes rasterized into two parts of the memory (`raster_clip_split`, proportional to their estimates). Either overflowing halves the band. The sweep is the existing `raster_sweep`, through `raster_clip_renderer`. It wraps the real renderer, and its `raster_clip_cursor` walks the clip's cells along each row as the sweep moves left to right: uniform runs between cells, single partial pixels at them. Each coverage is multiplied by the clip's (rounded once, `div255`). Solid runs stay solid runs (split where the clip changes), and partial pixels are batched into `cover` spans. A row the clip doesn't touch costs one cursor check per emission.
- **Unclipped code is unchanged:** a rect-clip program compiles to identical instructions on Cortex-M0 `-Os` (5,216 lines) and x86 `-O2` (6,645 lines) against the 7c headers. `raster_run` is untouched, and `polygon_edges` still holds its path by reference unless asked to own it: holding it by value had shifted gcc's inlining by 28 bytes. The first clipped shape type costs about 1.5 KB on M0. The clip path has no 64-bit calls.
- **Tests (`test_draw_shapes.cpp`, 4 new):** every clipped pixel equals the drawn shape's coverage times the clip's, exactly (4 clips, including an even-odd star and a rect plus a wedge, times 5 shapes); identical output with any cache (16 B to 64 KB, stack); a clip covering everything equals no clip; disjoint and empty clips draw nothing; the rect crops too; `rect16`; translucent 565. AVR: two more checks (polygon through an ellipse, ellipse through an even-odd star) against the desktop hash, with the stack buffer and a 64-byte cache.
- **AVR flash:** the test no longer fit the ATmega1284 (5 KB over), so its far-flash image is now 200x168 (67,200 bytes). It still crosses 64 KB (0x98 to 0x10717). 25 checks pass.
- **Bench (gfx3 only, `aa` group):** `filled circle r100 clipped to rrect` (11.0 us against 15.3 us unclipped, desktop, cached) and `filled polygon star 10pt clipped to circle` (11.2 against 17.2 us). Clipped draws are faster than unclipped ones because the area is cropped to the clip first.
- **Limits:** where the drawn shape and the clip share an edge it comes out slightly faint (coverages multiply), as in every library that clips this way. A reusable clip that keeps its cells between draws is not built; add it behind the same overload if profiling asks for it.

## Session 8

**The user's decisions:** the object that records shapes is named `geometry` (not a path: it doesn't build `pathx` views, and "builder" isn't the pattern; it's an object with methods, like 2.x's canvas path). It is an edge source itself, flattening curves as the rasterizer walks it, with no stored points. The fast generators stay. Fixed and float types as with `matrix`/`matrixr`, with the precision templated (displays are rarely past 1024 px). Path methods take an absolute flag. It doesn't parse SVG; it takes what a parser emits. Arcs become cubics when recorded.

**`gfx_geometry.hpp` (new, in `gfx.hpp`):**
- **Types:** `basic_geometry<Coord>` (`Coord` a signed `math::fixed` or `float`): `geometry` (24.8, int32), `geometry16` (12.4, int16, within +-2047 px), `geometryr` (float, out under `GFX_NO_FLOATING_POINT`). `basic_geometry::value_type` converts from any integer, any `math::fixed`, and float/double (when floats are on), so `g.move_to(10, 20)` works on all three. Coordinates clamp to the rasterizer's +-32767 px.
- **Commands:** `move_to`, `line_to`, `horizontal_line_to`, `vertical_line_to`, `quad_to`, `smooth_quad_to`, `cubic_to`, `smooth_cubic_to`, `arc_to(rx, ry, x_axis_rotation, large_arc, sweep, x, y)`, `close`; each with `bool absolute = true` last. A line or curve with no open subpath starts one at the current point (as after SVG's Z). A move right after a move replaces it; closing an empty subpath drops it.
- **Shapes:** `rectangle(x, y, w, h, rx = 0, ry = 0)`, `circle`, `ellipse`, `line`, `polyline`/`polygon` (`const_spath16`, and `const_pathf` with floats). Shapes end the open subpath and don't move the current point. Ellipses and rounded rectangles are stored as their own tags and drawn by the generators' emitters, so `geometry::ellipse`/`rectangle` on a pixel box's center and radii equal `filled_ellipse`/`filled_rounded_rectangle` pixel for pixel (tested).
- **Storage:** a flat array of `store_type` (the fixed type's raw integer, or float): a tag value, then the command's values (move/line 3, quad 5, cubic 7, close 1, ellipse 5, rect 7). Memory like `draw_cache`: buffer, allocator with a byte limit, or buffer then allocator; `clear()`, `release()`, move-only. Every command reserves its whole size first, so a failure (`out_of_memory`) changes nothing.
- **Edge source:** `basic_geometry_view<Coord>` (`g.view()`) does the walking; it's copyable and has `scale_steps`, so `transformed_edges` cuts curves finer for a stretching matrix. The geometry itself also has `bounds`/`edges`/`cells_estimate` (through its view), so `draw::rasterize(dst, g, color, rule, cache, clip)` works directly. Overloads for a geometry: `rasterize` with a matrix (rect clip and shape clip), `clip_to(g)`, and `transform(g, identity | matrix | matrixr)`, all using the view. Open subpaths are closed by the fill, as SVG does.
- **Flattening:** lines per curve from the second differences (Manhattan): quad n = sqrt(dd / (4 tol)), cubic n = sqrt(3 max(dd) / (4 tol)), +1, from 1 to 256; tolerance default 1/8 px (`tolerance()`), the generators' figure. Points by Horner's rule in 32-bit (`fx16_mul`; every term under 2^27, so exact products), `t` stepped by an exact quotient and remainder. Horner was 30% faster than de Casteljau on the banded heart.
- **Bands:** `raster_cells::band(&top, &bottom)` (new) gives the band's rows, and `helpers::has_band_v<Sink>` detects it (documented in the edge source comment in `gfx_draw_raster.hpp`). A curve, ellipse or rounded rectangle whose controls lie wholly above or below the band is skipped. Exactness holds: what is emitted for the rows inside is the same every walk. Banded draws of the circle-as-arcs went from 68 to 35 us, the cloud from 31 to 17 (desktop, 512-byte stack buffer).
- **Arcs, fixed point (`helpers::geometry_arc`):** SVG's endpoint parameterization in the unit-circle space, all 32-bit. The chord is turned with as many fraction bits as fit under 2^29 (exact products for chords under 128 px); `(x1'/rx, y1'/ry)` at Q30 by a shift-and-subtract division (`geometry_div_shift`); 1 - d^2 at Q30 from 15-bit halves, divided by the table's cos^2 + sin^2 (which isn't exactly 1), so a chord close to a diameter keeps its center on the right side; the center's direction recomputed with up to 16 more bits when the chord is short next to the radii; radii too small scaled up through `(x1' ry, y1' rx)` with each factor normalized on its own. Angles by binary search of the sine table (`geometry_atan2`), sine and cosine of any Q16 angle (`geometry_sincos`, the table's 32767 made exactly 32768). Pieces of 90 degrees, or 45 past 448 px of radius (the 90-degree cubic strays 2.7e-4 of the radius). `geometry_arcf` is the same in float (libm, as `matrixr` uses).
- **Arc accuracy (2.7M random arcs against exact double math, radii to 600 px, sampled along the cubics):** in units of 0.02 px + 1e-4 of the radius, the float version's worst is 1.9 (the cubic approximation itself) and the fixed version's 5.5 (0.37 px on an elongated ellipse with a near-diameter chord at 483 px radius; the sine table's interpolation, about 4e-5, decides those). Rotation 0 has no table error. Ends too close to tell apart make a line, or the whole ellipse for a large arc. `geometry_arcs_against_exact` runs 3,000 of these with a limit of 8.
- **Shared code:** `helpers::raster_emit_grid`, `raster_emit_ellipse` and `raster_emit_rounded_rectangle` in `gfx_draw_shapes.hpp` are the generators' old `edges()` bodies; `ellipse_edges` and `rounded_rectangle_edges` call them, and so does geometry. Output is unchanged (the first AVR program's desktop hashes still match).
- **Generic change:** `draw::rasterize(..., matrix)` now passes a source that has `scale_steps` by value (copied), not through `transformed_source_ref`, so its curves are cut for the stretch. That changes output for generators passed to `rasterize` with a stretching matrix (finer chords); nothing in the tests depended on the old behavior.

**Tests (`src/test_geometry.cpp`, 13):** polygon through geometry (absolute and relative) equals `filled_polygon`; H/V and `rectangle` equal the fast fill; shapes equal the generators (5 boxes, ellipse and rounded rectangle); curve areas (a parabola's segment, a circle as 4 and 2 arcs, within 0.3%); arc flags (all four, against the circular segment's area, and the bulge's side), too-small radii, zero radius, equal ends; a rotated ellipse from two arcs against the ellipse shape through a rotation (fixed and float); S/T reflection (and T after a cubic); identical output with caches from 16 B to 64 KB and the stack buffer, both rules, and clipped; integer coordinates identical in all three types, 12.4 within rounding of float; memory (fixed buffer failures change nothing, allocator limit, buffer then heap, moves, no memory); matrices (3x scale near the shape drawn 3x, more edges under it, identity is the plain draw) and clips (a geometry as a clip, placed by `transform`, a geometry drawn through a clip and a matrix); edge cases (far coordinates clamp, empty and zero-area shapes, polyline fills as polygon, tolerance, invalid tolerance); random arcs against exact math. AVR: a third simavr program, `test_avr/avr_test_geometry.cpp`, checks `geometry` and `geometry16` (cubic, smooth quad, rotated arc, circle, rounded rectangle; even-odd; stack and 64-byte cache) and a geometry as a transformed clip against desktop hashes (5 checks). It built at 81.7 KB, since it has two geometry types, both rules and a clip. It caught a 16-bit `int` overflow (`448 << 8`) on the first run.

**Checked:** gcc Release (117 tests, 192,730 checks), `GFX3_TEST_PROGMEM_EMULATE`, `-m32`, ASan/UBSan, clang `-Wpedantic -Wconversion -Wsign-conversion` and gcc `-Wconversion` (no header warnings), `GFX_STRICT`, all three AVR programs, and `GFX_NO_FLOATING_POINT` (115 tests; see below).

**`GFX_NO_FLOATING_POINT` builds again (the user: it has to work).** `test_matrix.cpp` hadn't compiled under it since session 7c: its `matrixr`, `pointf` and `to_float` cases weren't guarded. Now the float-only checks are under `#ifndef GFX_NO_FLOATING_POINT` (the `matrixr` agreement, round trip, invert and constants in `matrix_basics`; the `matrixr` scale in `matrix_exact_transforms`; `matrixr_maps_in_float` entirely), and two tests use a fixed `matrix` instead without floats, so they still run: `matrix_rotation_and_scale_quality` rotates by whole degrees (7 + 32k), and `matrix_identical_with_any_cache` uses a 23 degree rotation scaled 1.1 x 0.9 in 16.16. `matrix_identity_draws_untransformed` checks `matrix()` in place of `matrixr()`. The gfx3 bench builds under it too. Check this config whenever float APIs are touched. Not built with MSVC or xtensa.

**64-bit and size (Cortex-M0, `-Os`):** a probe recording every command and shape and drawing them has `__aeabi_lmul`/`uldivmod` only in `raster_cells::line`'s band-jump fallback, as before. Code size of a probe object (the rasterizer instantiation included): `filled_polygon` 6.3 KB; a geometry with lines, quads and cubics 10.5 KB; with arcs, ellipses and rounded rectangles too, 13.0 KB.

**Bench (`aa` group):** new head-to-head cases against 2.x's canvas, each recording the geometry on every call as the canvas builds its path: `filled path heart 2 cubics`, `filled path circle r100 2 arcs`, `filled path cloud 7 quads`; gfx3 only: `... heart 2 cubics geometryr` and `... circle r100 2 arcs prerecorded`. The images match the canvas's. Desktop (VM, gcc -O3):

| case | 2.x canvas | gfx3 (stack) | gfx3 + cache | canvas / gfx3+cache |
| --- | ---: | ---: | ---: | ---: |
| heart 2 cubics | 24.6 us | 42.2 us | 13.1 us | 1.89x |
| circle r100 2 arcs | 22.1 us | 34.6 us | 15.7 us | 1.41x |
| cloud 7 quads | 12.6 us | 17.4 us | 9.6 us | 1.30x |

With no cache, gfx3 bands in its 512-byte stack buffer and re-walks the curves per band; the canvas keeps its cells on the heap. The heart's two cubics each span its whole height, so band skipping can't help it.

## Session 9

**The user's decisions:**
- Scope: all of phase 5 in one go, meaning lines, shapes, geometry strokes and dashes.
- Integer overloads put the center line through pixel centers (+0.5). Geometry and matrices take coordinates as given (SVG).
- Ellipses and arcs are stroked as a two-ellipse ring.
- Widths are 24.8 inside, with int and float APIs.
- Mid-session the user asked for the fastest algorithm for round joins (2.x's aa_ beat its canvas there).

**`gfx_draw_stroke.hpp` (new, in `gfx.hpp`):**
- **Outline, not loose pieces.** A stroke is the sum of pieces (a rectangle per segment, an outer wedge per join, caps), all wound one way, under non-zero. Edges that neighboring pieces share cancel exactly, so they're never emitted. What's left per segment is its two sides. Per join it's two edges through the vertex on the inside, plus the outer miter, round or bevel. Per open end it's the cap. The coverage is identical to the pieces, with fewer edges and no seams.
  - Piece orientation: the segment A to B with left normal n is the rectangle A+hn, B+hn, B-hn, A-hn. That is opposite to the fill generators' winding, so rings emit their outer curve reversed.
  - Every round part runs down in angle.
- **Round parts** (round joins, caps, and the joints inside curves, which are "smooth") are fans on the circle's chord grid: (pi/2)*sqrt(r) chords per quarter.
  - The grid vertices between two normals come from `stroke_grid_index`, a log2(n) binary search of the grid by cross products, with no atan2.
  - A turn whose bevel strays under 1/16 px is a single bevel edge whatever the join (`m_dot_min`, Q14). So curves cost one edge per side per chord.
  - Miters use an isqrt for cos(a/2) and two 32-bit divides; past the limit they bevel.
- **32-bit only.** Unit vectors are Q14 (`stroke_unit`: the vector is scaled to 15 bits, then an isqrt and one divide). Offsets go through `stroke_mul14`. The Cortex-M0 `-Os` probe (every stroke kind, dashes, geometry, matrix) shows `__aeabi_lmul`/`uldivmod` only in `raster_cells::line`'s old band-jump fallback.
- **Pens and contour sources.**
  - A contour source has `raw_bounds` (24.8 center-line extent), `contours(pen, top, bottom)`, and optionally `cells_estimate(params, scale)` and `scale_steps`.
  - Pen calls: `begin`/`to(x, y, smooth)`/`end(closed, smooth_close)`, or `ellipse`/`arc`/`rrect` for shapes.
  - Sources: `stroke_path_source<Path, Closed>` (RAM and PROGMEM paths), `stroke_line_source`, `stroke_rrect_source` (radius 0 is the rectangle), `stroke_ellipse_source`, `stroke_arc_source`, and `basic_geometry_view` (new `contours()` and `raw_bounds()`).
  - The **emitter** (`stroke_emitter`) turns pens into edges and draws the shapes as rings. Ellipse: radii +-h. Rounded rectangle: exact. Arc: a ring segment with caps; round caps are centered on the center line's point. With a radius of 0, a rounded rectangle walks its corners with joins.
  - The **dasher** (`stroke_dasher`) sits in front of the emitter when the style is dashed, and walks shapes along their center line (`stroke_walk_*`, SVG's start points).
- **Flash.** The emitter takes a type-erased sink (`stroke_sink`) and sources take a type-erased pen (`stroke_pen_ref`), so the emitter, the dasher and each source's walk (a geometry's flatteners included) are one copy whatever the sink: cells, the counting pass, or a transform's mapper. Without that, the AVR stroke program was 31 KB over the ATmega1284's flash. Desktop speed is unchanged.
- **Banding.** Pieces wholly outside the band (widened by `extent()`: h, h*miter limit, h*sqrt2 for square caps, plus a pixel) are skipped. A geometry's curves outside it are passed as chords, safe because everything a chord touches is also outside. Dashed strokes walk the whole center line every band (so the dashes land the same) and only skip emitting. Tested: identical pixels with caches from 16 bytes up and the stack, clipped too, over random geometries in every style.
- **Dashes.** Each subpath restarts the pattern at the offset (taken mod the period; negative offsets wrap). Odd counts repeat. A negative length or a zero sum draws solid. Zero-length dashes are dots or squares along the path. On a closed contour, a dash running over the start joins the first one there: the first dash's start cap is held back (`begin(..., defer)`, `join_deferred`/`cap_deferred`, O(1) memory). Dash arrays are views: `int16_t` pixels, `fixed24_8` or `float`.
- **`stroke_style`:** one type, not a separate float type. It has `fixed24_8` width and miter limit, with int, fixed, float and double constructors (the float ones are out under `GFX_NO_FLOATING_POINT`). Its dashes are `dashed(array, offset)` / `dashed_in_place` / `solid()`.
- **Estimates.** Point paths, lines and the box shapes have `cells_estimate`, an upper bound (tested on 18,000 random shapes) that spares the rasterizer its counting walk. Dashed strokes and geometries are walked.

**Draws (2.x signatures):**
- `line(dst, srect16, color, width = 1, cap = butt, cache, clip)`
- `polyline(dst, path, color, width, cap, join, miter_limit, cache, clip)`
- `polygon(dst, path, color, width, join, miter_limit, cache, clip)`
- `rectangle(dst, rect, color, width, join, miter_limit, cache, clip)`
- `ellipse(dst, rect, color, width, cache, clip)`
- `arc(dst, rect, color, start, end, width, cap, cache, clip)`
- `rounded_rectangle(dst, rect, color, radii | radius, width, cache, clip)`
- `path(dst, geometry, color, width, cap, join, miter_limit, cache, clip)`

Each also has:
- a `const stroke_style&` form in place of width/cap/join/limit;
- a matrix form (after the stroke parameters, before the cache; the pen is transformed, so an uneven scale gives an elliptical pen);
- a `rect16` form for the box shapes;
- PROGMEM path forms.

The last parameter is a template `Clip`, which takes `const srect16*`, null or a `shape_clip`, so each routine needs half the overloads (`helpers::is_draw_clip_v`). Also new: `filled_path(dst, geometry, color, rule, cache, clip)` (plus a matrix form), and `draw::stroke(geometry, style)`, a stroke as an edge source for `clip_to`/`transform`/`rasterize`.

Box shapes' center lines are the fill's boundary inset half a pixel:
- a 1 px `rectangle` covers exactly `fast_rectangle`'s pixels (tested);
- `ellipse` radii are (x2 - x1)/2;
- `rounded_rectangle` radii are r - 0.5.

**Rasterizer changes (`gfx_draw_raster.hpp`), output unchanged:**
- **Per-row insertion hints:** the cell last touched in each row. `flush()` walks from it when it lies left of the new cell. That makes inserts O(1) for edges that move across a row in order, which strokes do.
  - The heads area is now 4 bytes a row, so `heads_size` doubled and the band planning counts it.
  - The stroke emitter emits each segment's left side first, so the hints hit.
  - The polyline case went from 871 to 346 us, then to 222 us with the side order. Fills didn't change; the uncached star improved 25 to 20 us.
- **The sweep folds opaque gaps of 4 pixels or fewer into the coverage span**, not only partial ones. Thin strokes have 1-2 pixel opaque runs, and `solid()`'s per-call setup cost more than the span. About 10% on the polyline; fills unchanged.
- **Bug fixed (latent since session 6):** after empty bands, `raster_run` doubles the band height. It could double past what the memory holds for the row heads alone, and then `begin()` failed and the draw returned `out_of_memory`. Now a band too tall to start halves, in `raster_run` and `raster_run_clipped`. Dashed strokes (empty bands in their gaps) plus the doubled heads exposed it. Test: `raster_band_growth_after_empty_bands`.

**Geometry changes:**
- `quad`/`cubic` take any pen with `x`, `y`, `outside`, `to` and the new `skip` (the fill's pen just moves; the stroke's passes the chord).
- The view keeps every point's extent (a straight line has no fill area, but its stroke does) and has `contours()` (subpaths for strokes: open ones end with `end(false)`, `close` with `end(true)`; ellipse and rounded-rectangle tags go to the pen as shapes).

**Tests (`src/test_draw_stroke.cpp`, 16; 15 without PROGMEM):**
- areas of lines with each cap, and joins against exact geometry;
- pixel centers, and the 1 px rectangle equal to `fast_rectangle`;
- the miter limit;
- every point balanced (closed contours) over 1,500 random geometries in every style, and the shapes;
- identical output with any cache, clipped too;
- dashes: offsets, odd counts, dots, solid fallbacks, fixed and float arrays, and seams;
- box shapes: rings, arcs tiling the ring, caps, rrect length times width;
- geometry: circle = `ellipse` exactly, polyline = integer polyline exactly, arcs, open against closed, overlaps with no holes, `geometry16`/`geometryr` equal;
- degenerate forms (width 0, zero length, 180 degree turns, far coordinates);
- transforms (identity is the plain draw, scale widens the pen, uneven scale, `matrixr`, banding under a matrix);
- clip shapes (coverage product), rect clips, unsigned overloads, a stroke as a clip;
- translucent 565 blends once;
- PROGMEM paths;
- estimate bounds; band growth.

AVR: `test_avr/avr_test_stroke.cpp`, a fourth simavr program (12 checks): a PROGMEM polyline with round joins, a dashed polygon, the ellipse ring, an arc with round caps, a geometry with curves and a circle, and a rotated line, each with the stack buffer and a 64-byte cache, against desktop hashes. 100 KB of flash.

**Checked:**
- gcc Release (133 tests), `GFX3_TEST_PROGMEM_EMULATE` (134), `GFX_NO_FLOATING_POINT` (131), `-m32`, ASan/UBSan, `GFX_STRICT`
- gcc `-Wconversion -Wsign-conversion` and clang `-Wpedantic -Wconversion -Wsign-conversion` (no header warnings)
- all four AVR programs
- the M0 probe (33 KB for every stroke kind)
- the gfx3 bench builds under `GFX_NO_FLOATING_POINT`

Not built with MSVC or xtensa.

**Bench (`aa` group; desktop VM, gcc -O3; 2.x time over gfx3's, above 1 is gfx3 faster):**

| case | 2.x aa_ | 2.x canvas | gfx3 (stack) | gfx3 + cache | aa_ / gfx3+cache | canvas / gfx3+cache |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| line w1 290x190 | 69.9 us | 17.5 us | 15.5 us | 11.2 us | 6.23x | 1.56x |
| line w5 290x190 | 74.6 us | 20.7 us | 18.5 us | 14.8 us | 5.0x | 1.40x |
| line w3 short 20x6 | 598 ns | 1872 ns | 2459 ns | 1147 ns | 0.52x | 1.63x |
| polyline 32pt w3 round | 129 us | 1.36 ms | 646 us | 202 us | 0.64x | 6.75x |
| polygon star w2 miter | 49.3 us | 83.2 us | 58.7 us | 31.0 us | 1.59x | 2.68x |
| rrect stroke 200x150 r24 w3 | 83.1 us | 24.2 us | 27.2 us | 12.6 us | 6.60x | 1.92x |
| arc 270deg r60 w4 | 23.1 us | 24.2 us | 51.9 us | 13.0 us | 1.79x | 1.87x |

gfx3 only: `stroke circle r100 w3` 26 us cached, `stroke polyline 32pt w3 dashed 8 4` 711 us, `stroke path heart 2 cubics w3` 37 us.

**Where gfx3 still loses to 2.x aa_ (open; ask the user before a hybrid):**
- **`polyline 32pt w3 round`, 0.64x cached.** The zigzag is 31 near-vertical 120 px segments, about 62 edges through every row, and almost every pixel of a 3 px stroke is an edge pixel. The rasterizer does about 3.2M instructions for 7,800 cells and 13,700 touched pixels: half in cells (`row()`), half in the sweep and blend. Round joins aren't the cost, nor is the list walk any more. Closing the rest likely needs a thin-stroke path that computes coverage per pixel (2.x's aa_ approach: capsule distance in each segment's box), i.e. the hybrid the plan rules out unless a case can't clear aa_. This case can't, yet.
- **Uncached draws of shapes with many edges per row:** the polyline at 0.20x, the arc at 0.44x. The 512-byte stack buffer holds about 40 cells, a row of the zigzag needs about 65, so every row is tiled and each tile re-walks the whole stroke. A bigger `GFX_DRAW_CACHE_STACK_SIZE` or a cache fixes it. Cached, the arc is 1.79x ahead.
- **Short strokes, 0.52x** (`line w3 short`, 1.1 us against 0.6 us): per-call setup (bounds, estimate, band setup, two round caps). The small-shape fast path from the plan ("stack cells with no setup") would help here and for the r8 circle.

**Known limits (documented in the header):**
- Where pieces overlap, anti-aliased edges inside the overlap count twice. It shows most on a path that doubles back on itself: a 180 degree turn makes the shared edge rows come out fully covered. Acute turns barely show it.
- The ring is exact on circles and rounded rectangles. On a strongly eccentric ellipse the width varies (a dashed ellipse, which walks the true offset, comes out about 1% fuller on a 90x65 ellipse).
- Round parts are chord polygons: a 2 px dot is 12 chords, 4.5% under pi r^2.
- Not built: float overloads of the named shapes (`pointf`/`rectf`/`const_pathf`); geometry covers SVG.


**Session 9, later: device runs and the internal-RAM strip.**
- **The device `aa` group measures PSRAM.** It draws into the 150 KB PSRAM bitmap, and on the Core2 gfx3's heap cache lands in PSRAM too. The user: on SPI panels the draws go to internal RAM (only RGB panels draw into PSRAM). Core2 star fill: 3.99 ms with the stack buffer, 5.30 ms with the PSRAM cache. Strokes have about 25x more cells per pixel than fills, so they suffer most.
- **New `sram` cases in both bench programs:**
  - `aa line w1 300x40`, `aa line w3 short 20x6`, `aa polyline 32pt w3 round` (zigzag y 6 to 42), `aa polygon star small w2 miter`, `aa rrect stroke 200x40 r12 w3`, `aa arc 270deg r20 w4`, `aa filled circle r8`, `aa filled rrect 200x40 r12`.
  - Variants `aa` (2.x no cache; gfx3 the stack buffer) and `aa+cache` (2.x its `mask_draw_cache`; gfx3 a draw_cache over a static `BENCH_SRAM_CACHE_BYTES` buffer: 8 KiB, or 4 KiB under `BENCH_SRAM_ONLY`).
  - Desktop, 2.x over gfx3 (aa / aa+cache): line w1 1.45x/1.95x, short line 0.26x/0.56x, polyline 0.17x/0.33x, star 1.04x/1.99x, rrect stroke 5.9x/9.0x, arc 0.69x/1.72x, circle r8 1.00x/1.07x, filled rrect 4.6x/5.4x. Not run on devices yet.
- **Why the thin polyline loses** (48.7 us for 2.x; gfx3 146 us with 8 KiB, 107 us in one pass with 128 KB):
  - With 8 KiB its cells (about 27 KB) band, and each band re-walks the stroke.
  - Even in one pass, cells plus sweep plus blend cost about 3x aa_'s per-pixel capsule math on a 3 px stroke, where nearly every pixel is an edge pixel.
- **Prototype "A", the edge list (kept in `gfx_draw_raster.hpp`, not used by the draws).** `raster_run_edges` gathers the edges once, sorts them by first row, and sweeps rows with an active list. Each edge steps exactly as `raster_cells::line` does (`raster_jump` is now shared, and `raster_cells::piece` exposes `row()`). It writes identical pixels to the banded path, fallbacks included (test: `raster_edge_list_matches_banded`). But it was no faster:
  - at 8 KiB the zigzag's 62 active edges overflowed the active list and fell back;
  - with room, keeping the 48-byte active records sorted each row cost a third of the time, while cells and sweep cost the same.
  - `rasterize()` is back to session 9's flow.
- **Next, for the user to choose:**
  - A2: dense per-row accumulation (cover and area arrays over the row's width, no cell lists, no sorting) with compact active records (about 28 bytes, index-sorted). An estimated 1.5x on thin strokes; I'm not sure it reaches aa_.
  - B: a thin-stroke coverage path (2.x aa_'s approach). Translucent joins need care.
  - C: the small-shape path.

## Session 10: dense rows (A2), and the thin-stroke tries

The user: "not reaching parity with aa_ is fine, but let's try for it. implement these and see which wins." Three candidates were tried for the thin strokes behind 2.x aa_ in the strip (`sram`) cases. **A2 won and is in.** B and C were dropped (C folded into A2).

**Results, desktop strip, 8 KiB cache, ratio is 2.x aa_ time over gfx3** (above 1 = gfx3 faster):

| case | before (session 9) | A2 (now) |
| --- | --- | --- |
| polyline 32 w3 round | 0.33x | 0.78x (63 us; 49 us, parity, with a 10 KB or bigger cache) |
| line w3 short 20x6 | 0.58x | 0.57x |
| line w1 300x40 | 2.0x | 2.5x |
| star w2 | 1.95x | 1.73x (noise; 7.0-7.2 us both ways) |
| rrect stroke | 8.7x | 8.1x |
| arc 270 w4 | 1.76x | 1.54x |
| filled circle r8 | 1.12x | 1.00x |
| filled rrect | 5.9x | 4.9x |

The big-bitmap (`aa` group) zigzag polyline with a heap cache: 202 to 140 us (aa_ 129). The other draws are unchanged within noise. Pixels are identical to session 9 everywhere (strip hash 46E17630, all tests).

(The user's notes here, "try the stroke rasterizer with polyline" and "rename `draw::rasterize()` to `draw::fill()`", were taken up in session 11: see there.)


- **B, a thin-stroke coverage path** (float distance to capsules, max-union per row, the aa_ approach): 76 us on the polyline against A2's 60, 1.22 us against 1.16 on the short line. Not exact either: up to 26/63 green off at joins against the exact coverage. Dropped.
- **C, the small-shape path:** became A2's "one dense band" mode. It doesn't help the short line, whose 1.1 us is spread over fixed per-draw work (setup, pen erasure, the sweep's blend calls), not rasterizing.

**How A2 works (`gfx_draw_raster.hpp`):**
- **Dense rows.** A row is one int32 per column. A cell adds `cover*512 - area` at x and `area` at x+1, so the running sum across the row is exactly the cell sweep's value: same pixels, no lists, no sorting. A bitmask marks the touched words so the sweep (`raster_sweep_dense`) skips empty stretches and clears as it goes.
- **Three modes, tried in order by `raster_rasterize_core`:**
  1. **One dense band** when every row fits in the memory (this is C).
  2. **Edge list plus one dense row** (`raster_run_edges_core`): the edges are gathered once (16 bytes each), Shell-sorted by first row, and stepped row by row as unsorted 24-byte active records (removed by swap). On active-list overflow it carries on with dense bands for the remaining rows, or the cell bands if a row doesn't fit.
  3. **Dense bands** (`raster_run_dense_bands_core`, re-walking the source per band) when they're at least as tall as cell bands would be, else **the cell bands** (`raster_run_core`), as before.
  - A cache always reserves at least `GFX_DRAW_CACHE_STACK_SIZE`; the bigger of the cache and the stack buffer is used. When the estimate grows the cache, the edge list is retried.
- **Flash work (AVR's 128 KB program overflowed by 134 KB at first):**
  - **Type erasure:** `raster_sink_ref` (stroke_sink is now this), `raster_source_ref` (walk plus estimate), `raster_renderer_ref` (cover and solid), and non-template cores for the sweeps and runs. The old template names (`raster_sweep`, `raster_run`, `raster_run_dense_bands`, `raster_run_edges`, `raster_run_clipped`) are thin wrappers.
  - **`raster_split_line`/`raster_split_row`**, templates on the accumulator: the old `raster_cells::line` body. `raster_split_row` is out of line unless `GFX_RASTER_INLINE_SPLIT` is defined (5-10% on desktop for the flash).
  - **`GFX_RASTER_MERGED_ACC`** (on by default on AVR; `GFX_RASTER_NO_MERGED_ACC` turns it off): the cell bands split lines through `raster_any_acc` (cells or dense band, one pointer test per cell), sharing one copy of the splitter with the dense bands. Saves about 5 KB; costs about 25% on big fills drawn in cell bands (r100 circle fill without a cache: 28 to 36 us). Off elsewhere.
  - AVR `avr_test`: 129,396 bytes (session 9: 122,076), fits. The other three programs are unchanged in size class (61,926 / 92,798 / 107,520).
- **Fixes on the way:**
  - `stroke_edges::edges` widened the sink's band by the pen extent without saturating; with the erased sink's default ±0x7FFFFFFF band that wrapped and geometry strokes drew nothing. It saturates now.
  - `raster_ctz` uses `__builtin_ctzl` where `unsigned int` is 16 bits (AVR).
  - AVR test runs that seemed to hang were `sed`/`tee` buffering in `run.sh` plus slow simulation; they finish.
- **Test:** `raster_edge_list_matches_banded` now also checks dense bands at every memory size against the cell bands (the edge list is used in about 600 of its 1,680 draws).
- **Checked:** desktop (134 tests), PROGMEM emulate (135), `GFX_NO_FLOATING_POINT` (132), forced `GFX_RASTER_MERGED_ACC`, ASan/UBSan, `-m32`, strict, gcc and clang conversion warnings (none from gfx headers), the four AVR programs, and the Cortex-M0 probe (64-bit helpers only in `raster_jump`'s fallback, as before).
- **Memory, for the cache work later:** the dense row costs 4 bytes per column plus the mask, so a 320-wide row is about 1.3 KB; the 512-byte stack buffer can't hold one and stays on cell bands for anything wider than about 110 px. The user: that's for the cache facilities to solve, not a bigger stack buffer.

## Session 11: the thin polyline, and Espmon

**The user's decisions:**
- **No rename.** `draw::rasterize()` already draws strokes too (`draw::rasterize(dst, draw::stroke(g, style), color, rule, ...)`), so it keeps its name; `fill()` would have suggested fills only. (`draw::fill` was free: only `bitmap::fill`/`surface::fill` members and `helpers::fill_rect`/`fill_packed` exist.)
- **The polyline must reach 2.x `aa_`**, with a separate internal path only as a last resort. It wasn't needed: the shared pipeline got there.
- **Why it matters:** Espmon (`common/espmon.hpp` in github.com/codewitch-honey-crisis/espmon) draws its graphs and bars with `aa_polyline`: up to 101 points, width height/30 (about 4 px), butt caps, bevel joins, color at alpha 192, always with a `mask_draw_cache`, and a clip. Its steady state redraws only the tail: about 5 points clipped to a strip N*S + pad wide (6-7 px). gfx3 + the new UIX has to be faster overall than gfx2 there.

**Where `draw::polyline` goes:** the stroke emitter (`stroke_path_source`) into `raster_rasterize_core`, the same pipeline as every AA draw. All the changes below are in that pipeline, so they help every AA shape. Output is pixel-identical to session 10 everywhere (test hashes, AVR desktop hashes, the strip hash `F7831D7B`).

**What changed (`gfx_draw_raster.hpp`, `gfx_draw_common.hpp`):**
- **`raster_split_piece`**: `raster_split_row()` with the one- and two-column pieces inline (one add; or one divide and two adds), the same values. 73% of the zigzag's row pieces are one column, most of the rest two. `raster_split_line` and the edge list each have one call site for it (the end-of-edge piece is selected, not a second call), so it's inlined in four places.
- **Edge list:** active records are 16 bytes (were 24): an edge's slot holds `raster_edge_step` (end, height, whole step) once it's active, and its first row is drawn when it starts, so edges within one row never take a slot. The 8 KiB strip cache now holds the zigzag's 316 edges and 96 actives in one pass (it used to overflow to dense bands of 6 rows, re-walking the stroke 7 times).
- **Edge list first.** `raster_rasterize_core` tries the edge list before the one-dense-band mode: the band clears h x w ints (49 KB for the strip polyline: tens of microseconds on an ESP32), the edge list one row. Faster on every case measured except the r8 circle (+6% instructions; still faster than session 10).
- **Counting sort** of the edges by first row (in place, American flag, O(n + h)) in the active list's memory, Shell sort when that doesn't fit.
- **Dense rows:** w + 1 accumulators (the last takes the spill past the right edge, unread), and mask bit i means columns i and i + 1, so a cell is two adds and one OR, no bounds test. The sweep widens each word (`raw | raw << 1 | carry`), finds runs with `x & (x + low)`, sums runs straight into the span buffer, and continues through holes of up to 4 columns (they hold 0, so the alphas are gap()'s; a zero is a no-op pixel). Alpha is `|sum| >> 9` (the same as `|sum / 512|`), templated on the fill rule.
- **565 coverage blend** (`blend_row_565`): a word-pointer loop, with an opaque color's alpha taken straight from the coverage (`div255(c * 255)` is c). Every AA draw into 565 uses it.
- **Flash switches:** `GFX_RASTER_SMALL` (on by default on AVR; `GFX_RASTER_NO_SMALL` turns it off) drops the inline pieces and the counting sort; `GFX_RASTER_ONE_SWEEP` (AVR default) keeps one sweep for both fill rules. Without them the first AVR program overflowed by 26 KB. With them it's 130,842 of 131,072 bytes (was 130,016): little room left. Cortex-M0 probe (polylines, fills, a line): 26,884 bytes before, 29,360 now, 26,894 with `GFX_RASTER_SMALL`. 64-bit calls still only in `raster_jump`'s fallback.
- Tried and reverted: assigning on a column's first add instead of clearing the row (the mask test per add cost more than the memset saved).

**Instructions per draw (callgrind, the strip polyline, 8 KiB cache):** session 10 1.28M (1.0M with 128 KiB), now 0.68M; 2.x `aa_` 0.75M.

**Bench (desktop VM, gcc -O3, 2.x time over gfx3's, best of two runs):**

| case | session 10 | now |
| --- | --- | --- |
| sram polyline 32pt w3 round, aa+cache (8 KiB) | 0.52-0.78x | 1.31x |
| aa polyline 32pt w3 round, aa+cache | 0.67x | 1.51x |
| aa graph 101pt w4 bevel alpha, aa+cache (new, Espmon) | | 4.32x |
| aa graph tail 5pt clipped, aa+cache / aa (new, Espmon) | | 1.21x / 1.18x |
| sram rrect stroke 200x40, aa+cache | 8.1x | 6.0x (noise; fewer instructions now) |
| aa rrect stroke 200x150, aa+cache | 6.6x | 7.1x |
| sram line w1 300x40, aa+cache | 2.5x | 3.3x |

The other `aa` cases are unchanged or a little faster. New bench cases in both programs (`aa` group): `graph 101pt w4 bevel alpha` (a 303x100 graph at (8, 70), 101 samples of a fixed random walk, the full rebuild) and `graph tail 5pt clipped` (the last 5 points, clipped to 7 columns: Espmon's per-sample redraw). 2.x's canvas draws the same path opaque.

**Still behind 2.x:**
- **No cache (the 512-byte stack buffer):** polyline 0.17-0.21x, graph full rebuild 0.40x, arc 0.38-0.51x. A 300-wide dense row is 1.2 KB and the edge list 5 KB, so these fall back to cell bands and re-walk the stroke per band and tile. Espmon always passes a cache, so this doesn't touch it. The user said earlier that memory is the cache's job, not the stack buffer's. Closing it without memory means a per-pixel thin-stroke path (session 10's B: slower and inexact then). Ask before building one.
- **Small shapes:** the short line 0.61x, the r8 circle 0.65x, the 24x24 filled rrect 0.88x. Per-call setup (emitter, gather, sort, per-row blend calls), spread thin; no single hot spot.

**Checked:** desktop (134 tests), PROGMEM emulate (135), `GFX_NO_FLOATING_POINT` (132), forced `GFX_RASTER_SMALL` + `GFX_RASTER_MERGED_ACC` + `GFX_RASTER_ONE_SWEEP` on desktop (134), ASan/UBSan, `-m32`, `GFX_STRICT`, clang `-Wpedantic -Wconversion -Wsign-conversion` and gcc `-Wconversion -Wsign-conversion` over every test source (no header warnings), the four AVR programs (25/10/5/12), the Cortex-M0 probe, the gfx3 bench under `GFX_NO_FLOATING_POINT`. Not built with MSVC or xtensa.

## Session 12: paints (phase 7)

**The user's decisions (all in the plan's "Paint decisions"):**
- The paint follows the draw's matrix (SVG's model: the element's transform moves the shape and its fill); a paint's own matrix sits on top. Clips still don't follow it.
- Textures over any draw source, in the source's own pixel type and palette; gradients templated on the stops' pixel type **and palette type**; every paint, source and texture exposes `pixel_type` and `palette_type` (draw targets already did, and `is_draw_source_v` enforces both).
- Radial gradients in SVG's full focal form, with a fast path; a conic gradient too.
- Samplers nearest, bilinear, bicubic, all templated on the coordinate type (for fonts later). `resample_mode::automatic` (the default): nearest for whole-pixel moves, bilinear shrinking, bicubic enlarging; explicit bicubic falls back to bilinear when shrinking. The mode lives on the texture (and `draw::stretch`).
- Spread modes pad, repeat, reflect and none (transparent outside).
- Gradients are draw sources (`point()`), so `texture()` takes any source and gradients go through that abstraction; `texture(gradient, m)` keeps the gradient's own fast path. **They keep no memory of their own.** A first version had `grad.source()` returning a source that owned a row buffer, with `rspan()` and source-factory traits; the user didn't like the gradient keeping its own cache, and nothing on the draw path used it, so it was removed (as was `copy`'s rendered-row path).
- **No tables on the stack** (plutovg's 256-entry stack table failed on embedded stacks, which is why 2.x went to 64). A table comes from caller memory (the draw cache), or is opt-in by a define.
- `any_paint<P, Pal>` for runtime paint; the SVG renderer will use `any_paint<rgba_pixel<32>>`.
- Generalizable math goes in `gfx_math.hpp`.

**What was built (`gfx_draw_paint.hpp`, in `gfx.hpp`):**
- **Wiring:** `helpers::span_renderer_t<Destination, Paint>` (`gfx_draw_raster.hpp`) picks `solid_span_renderer` for a pixel (unchanged code: the 134 old tests and all AVR hashes are identical) and `paint_span_renderer` for anything else (specialized in the paint header; without it a readable `static_assert`). The 7 renderer sites pass the draw's matrix (`identity_matrix` where there is none), so every AA draw, stroke, geometry and shape clip takes any paint with no new overloads.
- **`paint_span_renderer`:** renders `GFX_PAINT_CHUNK` (32) pixels at a time into stack buffers (colors in the destination's type, or rgba for indexed destinations, plus alphas), then composites through `draw::copy`'s `row_writer` and `blend_px` (565, 888, 8888, gray8, generic; indexed blends in rgba and maps back through the palette; write-only destinations get alpha >= 128). About 160 bytes of stack at most.
- **Placement:** `helpers::paint_inverse` composes the paint's matrix with the draw's (identity, `matrix`, or `matrixr` in float) and inverts once per draw; `paint_mapper` maps pixel centers to paint space in 16.16 and steps by adds (exact: `mul16(a, X + 65536) == mul16(a, X) + a`).
- **Textures (`texture<Source>`):** by offset, matrix, `matrixr`, or source rect to destination rect. A whole-pixel move reads pixels directly (cspan or point) with a last-conversion cache; otherwise nearest, bilinear (premultiplied, 8-bit weights) or bicubic (Catmull-Rom, Q16 weights, premultiplied, clamped). `math`-style `sample(source, x, y, &out, sampler, spread)` takes integer, any `math::fixed` or float coordinates. A texture over a gradient is the gradient placed (keeps its fast path under any matrix).
- **Gradients:** `gradient_stop<P>` (offset Q16 from int 0/1, `math::ufixed16_16` or float), `linear_gradient`, `radial_gradient`, `conic_gradient<P, Pal, Space>` with `progmem_*` aliases (stops in flash, read through `memory_at`), `gradient_coord` (int, any fixed, float: mixable), deduction guides, `transformed(m)`, `opacity`, `size` as a source. Stops out of order clamp up (SVG). **Colors: 256 entries.** Entry k is the color at k / 255. With a draw cache, `gradient_context` bakes them into a table in the destination's type (plus alphas only when a stop is translucent: 512 bytes for 565) held at the cache's front with `draw_cache::hold_front()` for the draw; the rasterizer uses the rest. Without one, each pixel computes its entry's color from the stops (a ramp caching the current segment). The quantizing lives in `gradient_walker`, which every path shares (draws, `point()`, copies), so output never depends on the cache. Entries next to a hard stop are marked (a 32-byte mask) and their pixels computed exactly. Linear t is an exact Q20 integer affine form over destination pixels (falls back per pixel for gradients a few pixels long); radial uses an exact Q16 affine form of the normalized point and, inside the circle, finds the pixel's entry by comparing its squared distance with the entries' squared bounds from the neighbor's entry (no root; `walker_t::entry_code()` hands the entry straight to the context), with exact roots (`math::isqrt32_near`) only for hard-stop entries and past the circle under repeat or reflect; the focal form solves SVG's two-circle quadratic with `math::umul_wide`/`isqrt_wide` (no 64-bit calls) and takes the largest t with r(t) >= 0 (SVG 2 cones: unreached pixels are transparent); conic uses `math::atan2_turn`.
- **`draw_cache::hold_front(bytes)` / `front()` / `release_front()`:** a paint holds the cache's first bytes for a draw; `data()`/`size()`/`reserve()` then describe the rest, so the rasterizer is unchanged. When the cache grows during the draw, the held part is copied to the new block, so the context finds its table through `front()` every chunk (a test grows a heap cache mid-draw; an earlier version kept a stale pointer, which that test caught). `reserve()`'s two growth paths are one now, for AVR flash. The renderers take the draw's cache (the 7 sites pass it).
- **`solid_paint<P, Pal>`** (an indexed color in its own palette), **`erased_source<P, Pal>`** and **`any_paint<P, Pal>`** (tagged union, no heap, no placement new: each kind's context is built in place through a tagged union constructor and C++17's guaranteed elision).
- **`draw::stretch(dst, dst_rect, src[, src_rect], sampler, cache, clip)`.**

**Changes elsewhere:**
- **`matrix::invert` was one ulp short for every power-of-two determinant** (a translation inverted to a scale of 0.99998): it now checks the remainder of `0xFFFFFFFF / det`, giving floor(2^32 / det) exactly, same cost. No existing test or AVR hash changed.
- **`gfx_math.hpp` gained** `bit_length` (`__builtin_clzl` where `int` is 16-bit), `uabs`, `isqrt32`, `isqrt32_near`, `mul16`, `mul16_sat`, `div_shift`, `u64_parts`/`umul_wide`/`wide_*`/`isqrt_wide`, `atan2_turn`. `helpers::fx16_mul`, `geometry_isqrt` and `geometry_div_shift` forward to them (one copy in flash).
- `is_color_name_in` (`gfx_pixel.hpp`) is written so gcc 7 (AVR) doesn't warn on its fold.

**Tests (`src/test_draw_paint.cpp`, 12):** uniform paints equal the solid color pixel for pixel (fills and strokes); 1:1 textures equal `draw::copy`, with repeat, reflect, pad and none; the paint follows the draw matrix (translation exactly, a half turn, `matrixr` within 3); linear values, diagonals, hard stops, spreads, degenerate ends, long gradients; radial values and symmetry, the focal form, focal path against the plain one; conic quarters; 565 alpha, indexed stops through their palette, indexed destinations, `solid_paint` palettes, rgba textures; samplers exact at centers with int/fixed/float coordinates, bilinear means, nearest 2x stretch, monotonic upscales, 2x bilinear shrink; a gradient as a source (copied, painted and textured agree, same and converted type, texture over a gradient); identical output with any cache (16 B to 64 KB, the stack, a heap cache growing mid-draw), banded, clipped, rotated, hard stops included; shape clips and every stroke kind; `any_paint` equals each paint it holds, and the type exposure. AVR: `test_avr/avr_test_paint.cpp`, a fifth simavr program (14 checks: PROGMEM stops, radial, focal, conic, a rotated bilinear PROGMEM texture, a bicubic stretch, a gradient polygon; stack buffer and 64-byte cache, against desktop hashes); 104 KB. It caught two AVR-only bugs on its first runs: `int`-width shifts (`360 << 16`) and `__builtin_clz` on a 16-bit `unsigned int`.

**Checked:** release (146), PROGMEM emulate (147), `GFX_NO_FLOATING_POINT` (144), ASan/UBSan, `-m32`, gcc `-Wconversion -Wsign-conversion` and clang `-Wpedantic -Wconversion -Wsign-conversion` (no gfx header warnings), the five AVR programs, and a Cortex-M0 `-Os` probe of every paint kind: the only 64-bit calls are `raster_jump`'s old fallback. Per-pixel 32-bit divides remain (M0 library calls): `isqrt32_near`'s Newton step (radial), `atan2_turn` (conic), texture repeat/reflect outside the source, unpremultiplying translucent bilinear/bicubic samples. Not built with MSVC or xtensa.

**Bench (`aa` group, both programs; desktop VM, gcc -O3, 565, 2.x canvas time over gfx3+cache):**

| case | 2.x canvas | gfx3 (no cache) | gfx3 + cache | canvas / gfx3+cache |
| --- | ---: | ---: | ---: | ---: |
| paint rrect 200x150 linear | 100.0 us | 174.9 us | 78.2 us | 1.28x |
| paint rrect 200x150 radial | 124.0 us | 354.5 us | 250.3 us | 0.50x |
| paint rrect 200x150 texture | 103.2 us | 98.2 us | 95.1 us | 1.09x |

gfx3 only: radial focal 5.1 ms, conic 179 us, texture rotated 30deg bilinear 1.30 ms, stretch 32x32 to 200x150 bicubic 3.28 ms and bilinear 979 us. History: the first version (no table) had linear 0.69x and radial 0.08x; the affine forms, `isqrt32_near` and `atan2_turn` brought the radial to 0.37x; the table, the entry search and handing entries over directly to 0.50x and linear to 1.28x. A direct-store path for opaque interior chunks was tried and measured slower (the composite loop was already tight); removed.

**Still behind (open; ask the user):**
- **Radial 0.50x against 2.x's canvas** (desktop, where the canvas has a hardware float sqrt; on parts without an FPU it should look different: measure on the devices). About 95 instructions per pixel with no hot spot left: the entry search (~20%), the pass over the positions, the table lookups and the composite. Options: an opt-in table (`GFX_FAST_RADIALS`: squared distance straight to a starting entry, ~1 KB of flash, maybe 10-15%), or fusing the walker and the table lookup into one pass. A faster sqrt wouldn't help now; roots are taken once per run.
- **Without a cache gradients are slower than before the table** (linear 175 us; 150 us in the first version): each pixel computes its entry's color so the output matches the table's. Pass a cache.
- **The focal radial (5.1 ms)** does a wide multiply, a wide root and two shift-and-subtract divides per pixel. Rare (SVG only); an incremental form would cut it a lot.
- **Bicubic (16 taps, each a spread, read, convert and premultiply)** and bilinear could read rows once per run instead of per tap.
- **AVR flash:** the first AVR program has 72 bytes left (230 before; the cache's hold logic is in every draw). (Session 13: 529.)
- Device runs of all of it.
## Session 13: API cleanup, copy with transforms, in-place filtering, benches, Doxygen

The user's review notes (from the top of this file) are done or folded into the plan's "Session 13 decisions, and designs for what comes next". The user chose this session's scope: API cleanup, paint conversion plus benches, and the Doxygen pass. Dithering, drop shadows, sub-allocators and icons were designed (in the plan), not built.

**Raster forwarding (the user: "superfluous").** Every anti-aliased draw now calls `helpers::raster_draw(dst, source, paint, rule, m, cache, clip)` (`gfx_draw_raster.hpp`) in one line. It picks the plain path for `identity_matrix` at compile time, `rasterize_xf` otherwise (which takes the plain path after one runtime identity check), and a rect or shape clip. The separate shape-clip overloads are gone, as are the plain/matrix overloads forwarding to each other. Strokes' `stroke_draw`/`stroke_draw_xf` are one-line wrappers over it. Pixels are unchanged (all hashes), and the first AVR program shrank: 529 bytes of flash left, was 72.

**Clips by reference.** Every draw's clip is `const Clip& clip = Clip()`, `Clip` defaulting to the empty `gfx::no_clip` (in `gfx_draw_common.hpp`): leave it off, pass an `srect16`, or pass a `clip_to()` shape (rasterized draws and `copy`). `helpers::is_draw_clip_v` / `is_rect_clip_v` gate the overloads by SFINAE, so no call is ambiguous: a non-clip type drops the overload. The `fast_` draws accept a clip shape only to `static_assert` with a readable message (`helpers::fast_clip_check`, lazy so it never fires during overload resolution). `shape_clip` holds its rect by value (`rect`, `has_rect`, `rect_ptr()`); `clip_to(shape, rule)` and `clip_to(shape, rule, rect)`. Old calls passing `&clip` or `nullptr` fail to compile. Code holding a clip that may be null calls the draw with or without it; the tests use `test::with_clip(ptr, lambda)` (`src/test_clip.hpp`). Internals still use `const srect16*` (`helpers::clip_rect()` converts).

**Naming.** Destination rectangles are `bounds` in the draws and edge sources (`clip_to`'s clip rectangle stays `rect`). Rasterized draws name their color argument `paint` (template `Paint`), since every one takes any paint. `fixed16_16`, `fixed24_8` and `ufixed16_16` moved from `gfx::math` to `gfx` (the template stays in `math`); 193 references updated. `is_pow2` and `align_up` moved to `gfx::math`.

**Palette model.** `palette()` is required only on indexed targets: `is_draw_source_v`/`is_draw_destination_v` no longer demand it otherwise, bitmaps and surfaces of `palette_none` types don't have it (SFINAE-erased), and generic code reads `palette_of(target)`. New: `has_palette_v`, `is_palette_none_v`. Test: `palette_only_on_indexed_targets` (a bare target with no `palette()` through fast, AA, copy and texture draws).

**`draw::copy`: shape clips, transforms, and no more `stretch`** (the user: "stretch can probably be eliminated due to copy with transform; make sure you can specify everything stretch could").
- `copy(dst, loc, src[, src_rect], mode[, opacity], const shape_clip&)` and, in `gfx_draw_paint.hpp`, `copy(..., mode[, opacity], const Transform& m, resample_mode interpolation = automatic, draw_cache* cache = nullptr, clip)` with any clip, for both location types. `matrix::identity` with a rect clip compiles to the plain copy.
- Otherwise `helpers::copy_raster` draws the landing rectangle with the source as a texture (moved by whole pixels, spread pad). Replace mode ignores the source's alpha there (`helpers::opaque_source`), and edge pixels blend by coverage.
- A stretch is `copy(dst, {0, 0}, src, src_rect, copy_mode::blend, matrix::create_fit_to(size, bounds), resample_mode::...)`. `copy_snap_bounds`: when a transform is scale and move only and maps the rectangle's corners within 1/64 px of whole pixels, the rectangle is drawn untransformed at those bounds with the texture placed by the matrix, so the edges are exact. The AVR bicubic-stretch hash is unchanged through the copy.
- Tests: `paint_copy_and_stretch_through_clip_shapes`, `paint_copy_and_stretch_through_transforms` (identity is the plain copy, a whole-pixel translation moves it, a quarter turn turns the pixels, a stretch moved by whole pixels is the stretch moved). The tests' stretch checks run through a local `test_stretch` over copy.
- Dithered copies (the user asked) are designed with the dither paint in the plan.

**Paint conversion (the user: "you are converting to rgba_pixel<32>").** The per-pixel rgba detours were in the resampled texture paths; whole-pixel moves and gradient tables already worked in the destination's type.
- Nearest sampling under a transform reads the source pixel and converts it straight to the destination's type (the whole-pixel path's cached `direct()`).
- Bilinear and bicubic filter in the destination's own channels when source and destination share an opaque layout (`helpers::paint_same_opaque_layout`: same channels at the same bits of the logical value, no alpha, none over 8 bits; 565 in either byte order, 888, gray8), with no premultiply and no unpremultiply divide. A/B on desktop (copy-stretch plus a rotated textured rounded rectangle, 565): bilinear 1.45x faster, bicubic 1.8x. Results round instead of truncating, so they differ slightly from the rgba path; test `paint_filters_in_destination_channels` holds them within a step of it, and both byte orders identical.
- Alpha, indexed and mixed layouts keep the rgba path. Indexed destinations blend in rgba by design (then map to the palette).
- `GFX_PAINT_SMALL` (on by default on AVR; `GFX_PAINT_NO_SMALL` turns it off) leaves the in-place filters out: the paint program had overflowed the ATmega1284 by 2,752 bytes. So the AVR hashes stay on the rgba path; `avr_test_paint.cpp`'s header now says to build its desktop hash run with `-DGFX_PAINT_SMALL`.

**Benches (the user: "we're not benching gfx2 canvas with textures and gradients").** New head-to-head cases in both programs (`aa` group): `paint rrect 200x150 radial focal`, `texture rotated 30deg nearest`, `linear repeat 5 stops`, `paint circle r100 linear alpha`, `paint rrect 24x24 linear`, `paint stroke rrect 200x150 w8 linear`, and the stretches (`nearest`, `bilinear`, `bicubic`) against 2.x's resizing `draw::bitmap` (in the `aa` column, as 2.x's direct routine) and the canvas. The canvas samples textures nearest-neighbor (its stretch is blocky, its rotated texture jagged; checked in the output images), so its texture rows are paired with gfx3's nearest, and gfx3's rotated bilinear stays gfx3-only. Desktop VM, gcc -O3, 2.x over gfx3+cache (above 1: gfx3 faster; the VM swings about +-30%):

| case | 2.x | ratio |
| --- | --- | --- |
| paint stroke rrect 200x150 w8 linear | canvas 72.5 us | 1.81x |
| paint stretch 32x32 to 200x150 nearest | canvas / draw::bitmap | 1.89x / 1.37x |
| paint rrect 200x150 texture rotated 30deg nearest | canvas 387 us | 1.74x |
| paint rrect 200x150 linear repeat 5 stops | canvas 129 us | 1.33x |
| paint circle r100 linear alpha | canvas 205 us | 1.24x |
| paint rrect 200x150 linear / texture | canvas | 1.16x / 1.09-1.17x |
| paint stretch bilinear / bicubic | draw::bitmap 2.1-3.6 / 6.2-10.8 ms | 2.8x / 4.3-4.7x |
| paint rrect 24x24 linear | canvas 6.5 us | 0.96x |
| paint rrect 200x150 radial | canvas 149 us | 0.54x |
| paint rrect 200x150 radial focal | canvas 154 us | 0.03x |

The focal radial (about 6 ms) and the plain radial are the open paint losses (see Session 12's "Still behind"); the focal one is now head to head and stands out.

**Doxygen pass.** Every doc block in the library headers starts with `@brief`, and every documented function has `@param` for each parameter and `@return` when it returns something. That is about 1,470 blocks; the user's proposal headers (`gfx_font.hpp`, `gfx_text.hpp`, `gfx_draw_icon.hpp`) were left as they are. Done with a generator (descriptions from the existing prose and a per-name dictionary), then reviewed: about 200 generic parameter descriptions and 86 returns were rewritten by hand. A few were newly documented: `fixed`'s operators, the iterator comparisons, `solid_paint`'s constructor, deleted copies ("Not copyable"), the gradient deduction guides, and the channel-name macro. The out-of-class constant specializations in `gfx_positioning.hpp` are under `@cond` (their declarations are documented). Checked against Doxygen 1.9.8's XML: every public function in `gfx` (outside `helpers`) documents every parameter; no `@param` names a missing parameter. Comments on internals stay plain `//`. To re-check: Doxygen with `GENERATE_XML = YES`, `EXTRACT_ALL = YES`, then compare each function's parameters with its `parameternamelist`.

**TODOs:** the `gfx_memory.hpp` "move these to gfx_math" TODO is done and removed. The others are for features not built yet (text, icons, 1/4-bit coverage, allocator caps and stats, spans in pixels, `resample_mode::none`) and stay. `resample_mode::none` is treated as bilinear by textures today.

**Other notes:**
- `scratch/` (the user's) isn't part of any build here: its CMake adds `../../gfx`, and its `main` returns `void`.
- New test files and helpers: `src/test_clip.hpp`.

**Checked:** release (150 tests, 214,848 checks), PROGMEM emulate (151), `GFX_NO_FLOATING_POINT` (148), ASan/UBSan, `-m32`, `GFX_STRICT`, gcc `-Wconversion -Wsign-conversion` and clang `-Wpedantic -Wconversion -Wsign-conversion` (no warnings from gfx headers), the five AVR programs (25/10/5/12/14), both bench programs, and the gfx3 bench under `GFX_NO_FLOATING_POINT` (it had stopped building: a `0.5f` stop offset in `bench_cases.hpp`, now fixed point). Not built with MSVC, xtensa, or the Cortex-M0 probe (the new code is 32-bit integer math: the in-place filters, the snap test, the clip plumbing).

## Session 14: create_bitmap allocators, scratch CMake

- **`create_bitmap` / `create_bitmap_from` take only an `allocator&`** (default `default_allocator()`). The malloc-function overloads are gone (the user's review note). Another heap (`ps_malloc`, DMA) is wrapped in an `allocator` by the app. The test frees its default-allocator bitmap through `default_allocator().deallocate`. Plan updated.
- **`scratch/`:** `main` returns `int` (gcc rejected `void main`; MSVC only warned), the bench's copied comment replaced, the gfx binary folder is under the build folder, the redundant `../gfx/include` include dropped (htcw_gfx carries it, with C++17 and `/Zc:__cplusplus`), `CMAKE_EXPORT_COMPILE_COMMANDS` on. Builds and runs on gcc. **The VS Code + CMake Tools + MSVC IntelliSense problem is not reproduced or confirmed fixed** (no Windows here): waiting on the user's details (which folder is opened, the exact IntelliSense error).
- **Checked:** release (150 tests, 214,848 checks), scratch on gcc.

## Session 15: free_bitmap, rotation, packed coverage, icons

The user's review notes at the top, in their order. Decided with the user at the start: the enum is `rotation` with `r0..r270` and `mirror_r0..mirror_r270`; `fast_icon` keeps `invert` but not 2.x's back color (an opaque background is a `fast_filled_rectangle` first); `draw::icon` is placed by a location plus a matrix and takes `resample_mode` and `invert`. Mid-session the user asked for the row blenders to take an invert flag so icons reach the fast paths: `blend_row_cov` takes it.

- **`free_bitmap(bmp, alloc = default_allocator())`** (`gfx_bitmap.hpp`): deallocates a `create_bitmap`/`create_bitmap_from` result through its allocator and resets the bitmap (`initialized()` false), so a second free does nothing. The test and `scratch/` use it.
- **`enum struct rotation : uint8_t`** (`gfx_core.hpp`): bits 0-1 are quarter turns clockwise from upright, bit 2 mirrors left to right first (backward text), so value & 1 swaps width and height, as TFT_eSPI's 0-7 does. `rotation_swaps_axes(r)` in `gfx_core.hpp`, `rotate_size(size16, r)` in `gfx_positioning.hpp` (next to `size16`). Whether TFT_eSPI's 4-7 mirror on the same axis per panel wasn't checked: ours are defined by the docs, and `mirror_r180` is the top-to-bottom flip.
- **`helpers::blend_row_cov<Bits>(dst, x, y, width, px, cov, bit_offset, invert, alpha)`** (`gfx_draw_common.hpp`, replacing the TODO): 1, 2, 4 or 8-bit coverage, MSB first, from a bit offset that is a multiple of Bits (as bitmap pixels are). Uninverted 8-bit is `blend_row`. Everything else decodes `GFX_COVERAGE_CHUNK` (32) pixels at a time (a byte at a time once aligned, `coverage_reader::decode`): an all-clear chunk is skipped, an all-solid one is one `blend_run_impl` (a store at alpha 255), any other is one `blend_row_impl` call. A first version split rows into runs (skip/fill/expand per run): about 3x slower than 8-bit on glyph-like data, since each run costs a span lookup. Desktop, a 24x32 glyph onto 565 at alpha 255: 1-bit 1.2 us, 4-bit 1.65 us, 8-bit 1.0 us (ad hoc timing, not in `bench/`).
- **`draw::fast_icon(dst, location, source, color, rotation = r0, invert = false, clip)`** (`gfx_draw_icon.hpp`): any draw source with an alpha channel; the color's own alpha multiplies the icon's. RAM bitmaps of one alpha channel at 1/2/4/8 bits (`helpers::icon_packed`: `cbuffer()` and `bit_offset()`) are read as packed rows: rows read forward (r0, mirror_r180) go straight to `blend_row_cov`; turned rows and other sources (PROGMEM, rgba, anything with alpha) fill 8-bit chunks (`helpers::icon_rows`) for `blend_row`. An 8-bit packed row read forward and not inverted is passed with no copy (2.x's fast path). Write-only destinations get the pixels at least half covered, opaque.
- **`draw::icon(dst, location, source, paint, m, resample_mode = automatic, invert = false, cache = nullptr, clip)`** and `icon(dst, location, source, paint, invert = false, cache = nullptr, clip)` (identity). Any paint, any clip (rect or shape). The paint lies in the shape's coordinates under m and doesn't move with `location`: icons drawn one after another share one gradient or texture. A `draw_cache*` passed where `invert` goes would convert to bool silently, so a five-argument overload taking it there `static_assert`s ("pass invert before the cache"). It must stay fixed-arity: a variadic version (`draw_cache*, Rest&&...`) was ambiguous on MSVC (C2666) for `icon(..., false, nullptr, clip)`, since MSVC treats `false` as a null pointer constant; gcc shows the same misbehavior with a literal `0` for invert.
  - `matrix::identity` with a rect clip never rasterizes: a color is `fast_icon`; a paint renders each row's alpha as coverage through the paint's own span renderer.
  - Otherwise the icon's rectangle is rasterized through m (`copy_snap_bounds` first: a scale-and-move landing on whole pixels is drawn untransformed at those bounds, like copy). The "paint" handed to `raster_draw` is `helpers::icon_mask<Paint, Source, Transform>`, which `span_renderer_select` maps to `icon_mask_renderer`: it wraps the paint's own renderer (`solid_span_renderer` for a color, so palettes and write-only destinations behave as in every other draw; `paint_span_renderer` for paints), samples the icon's alpha per pixel (whole-pixel moves read directly; nearest or bilinear with pad edges, since the rectangle's coverage does the edge anti-aliasing; bicubic and none are bilinear here) and multiplies it into the coverage. Both the paint and the mask use the icon_mask's own transform, so the snapped path doesn't move either.
- **The glyph-window form (the user's "partial windows into textures/gradients"):** `helpers::icon_draw(dst, location, source, source_rect, paint, m, interpolation, invert, cache, clip)`, which `draw::icon` calls with the whole source. `source_rect` picks a glyph out of a cache or atlas; since the paint stays in shape space, text draws each glyph at its pen position with one paint and one matrix and the gradient runs across the string, with no image of the string built. Test: two halves drawn apart equal the whole.
- **Tests** (`tests/src/test_draw_icon.cpp`, 7 tests): the rotation enum and the inverse walk against turning forward; `blend_row_cov` at 1/2/4/8 bits, offsets, invert and alpha against `blend_row` on expanded coverage (gray8, 888, 8888, 565 both orders with a one-step tolerance for its 5-bit cache, EGA indexed, 1-bit generic); `fast_icon` in all eight rotations against a per-pixel reference built by turning forward (gray8, 888 exact; 565 within a step), clipped and off the edges; rgba and PROGMEM sources equal packed ones; invert equals the inverted map; write-only; `draw::icon` identity equals `fast_icon` and a gradient rectangle, a whole-pixel matrix move equals the moved identity draw, the paint follows the matrix (equals `rasterize` of the rectangle), a 2x nearest stretch is 2x2 blocks, a matrix quarter turn equals `fast_icon` r90 exactly, a clip shape equals `filled_ellipse`, and a scaled, turned, bilinear gradient icon (`icon_transformed.bmp`, `icon_rotations.bmp`).
- **AVR:** a sixth program, `test_avr/avr_test_icon.cpp` (102 KB): `fast_icon` from 1- and 4-bit maps in RAM and in real flash, all rotations, 565 translucent, `draw::icon` transformed with a gradient and through a clip shape. It builds on the desktop too (prints its hashes).
- **Removed:** the commented `fast_icon` sketch in `gfx_draw_fast.hpp`; the old `gfx_draw_icon.hpp` proposal (replaced); the rotation TODO in `gfx_text.hpp` (now points at `gfx::rotation`). `gfx.hpp` includes `gfx_draw_icon.hpp`.
- **Checked:** release (157 tests, 214,996 checks), PROGMEM emulate (158), `GFX_NO_FLOATING_POINT` (155), ASan/UBSan, `GFX_STRICT`, gcc `-Wconversion -Wsign-conversion`, clang `-Wpedantic -Wconversion -Wsign-conversion` (only htcw_bits warns), the six AVR programs. Not checked: `-m32` (no multilib package in this workspace), MSVC, xtensa.

## Session 16: focal radial speed, Teensy 4.1 bench

The user's review notes, last paragraph. The user, mid-session: the PC will lag because gfx doesn't use the FPU; embedded matters far more. So the work was judged by the hot loop's operations on the devices (32-bit only, one divide), not by desktop time.

**Focal radial (`radial_eval::focal_fast`, `gfx_draw_paint.hpp`).** The general solver (`focal()`) costs two wide multiplies, a wide square root and two 16-step `div_shift` loops per pixel. For SVG's common form (fr 0, the focal point inside the circle with |A| at least 1/16 of r^2, i.e. not within about 3% of the edge) `set()` sets `fast`, and `at()` takes a 32-bit path:
- past the outer circle (a multiply-and-compare against the circle around the center) a padded gradient is exactly 1 with no root, as the plain radial does;
- inside, t = (s - B) / |A| with s = sqrt(B^2 + |A| C): `isqrt32_near` from the last pixel's root (one divide) and a multiply by 2^32/|A| (computed once). B and C are scaled per pixel from C's own bit length (Q(24 - a), a from 5 to 11, `bit_length` is one instruction on Xtensa and M3+), so near the focal point they keep their precision. A first version with one fixed Q14 scale was 4.5 entries off next to the focal point. The hint carries its scale in its top byte.
- Accuracy against a double-precision root over 320x240 pixels and nine focal positions: within 0.04 entries of the general solver's own error everywhere (at most 1.06 entries, at a focal point 96% out, where the general solver is 1.02); fast and general agree within 125 Q16 units (half an entry).
- Desktop, 200x150 rounded rectangle, 565: 6.13 ms to 0.53 ms with a cache (0.68 ms without); the canvas is 148 us there (hardware double sqrt). The Core2 had spent about 100 ms on the focal part (142.8 vs 44.3 ms for the plain radial); if it shrinks as on desktop, the Core2 should land near 45-50 ms against the canvas's 35 ms (an estimate: rerun the devices).
- Cortex-M0 `-Os`: the loop calls only `__aeabi_uidiv` and `__clzsi2`, no 64-bit helpers. Cortex-M7: no calls at all. Not built for Xtensa (no toolchain here).
- `GFX_PAINT_SMALL` (AVR's default) leaves the fast form out: it cost 2.7 KB on AVR and the paint program had 340 bytes left. With it out the paint program has 3,048 bytes left (was 3,104) and the AVR hashes are unchanged (the AVR focal case has fr 2, the general path anyway).
- Test: `paint_radial_focal_fast_path` (fast against general at every pixel for ten focal positions, padding past the circle, and the cases that must stay general: fr above 0, focal near the edge, focal outside).

**Teensy 4.1 in the device bench** (`embedded_bench/platformio.ini`, `embedded_bench/src/main.cpp`). Envs `gfx2-teensy41` and `gfx3-teensy41` (platform `teensy`, default uploader, `monitor_filters = default` since `[env]` sets the ESP32 decoder; `-std=gnu++14` added to the unflags). The runner's Teensy branch: the sram strip is a static 48 KB buffer in RAM1 (DTCM, uncached, the fastest RAM), the 320x240 bitmap is `malloc()` in RAM2 (OCRAM, behind the 32 KB data cache, where frame buffers usually live), so the target reads `teensy41@600MHz-ram2`; `micros()` is carried into 64 bits; `F_CPU_ACTUAL` for the clock. EXTMEM (the optional PSRAM chips) isn't used. Checked here without PlatformIO (registry blocked): both runners and gfx 2.11.9's sources compile for the M7 against Teensy's real core headers, and the gfx3 firmware links with the T4.1 linker script (RAM1: 228 KB ITCM code, 88 KB data and bss). Not run on hardware. Teensy's `Arduino.h` defines `min()` and `max()` as function-like macros; gfx3, htcw_io and htcw_bits have no calls by those names (keep it that way: the Gotchas' Windows note now covers Teensy too).

**Checked:** release (158 tests, 215,029 checks), PROGMEM emulate (159), `GFX_NO_FLOATING_POINT` (156), ASan/UBSan, gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` with `GFX_STRICT` (no warnings from gfx headers), the six AVR programs (25/10/5/12/14/6). Not checked: MSVC, xtensa, `-m32`.

**Fonts: questions for the user before building** (from `gfx_font.hpp`, `gfx_text.hpp` and the plan), asked at the end of session 16:
1. Which decoder first: a raster one (win 3.x `.fon` / vlw, through `fast_icon` and the glyph cache) to settle the cache and layout, or TTF first?
2. Vector glyphs as a streaming edge source: the rasterizer walks an edge source once per band, so a glyph straight from the file is re-read (re-seeked) per band. Is flattening one glyph's outline into the draw cache (arena) acceptable, falling back to re-reading the stream when the cache is too small?
3. The glyph cache's memory: its own `allocator&` (LRU with max bytes and max entries, as 2.x), separate from `draw_cache`? And the hash table: internal to gfx (dropping htcw_data), as the proposal suggests?
4. (Answered: `gfx/CMakeLists.txt` and `gfx/library.json` are on htcw_io 2.0.0.)
5. `draw::fast_text`: rotation as a parameter, or carried in the layout/text_info?

## Session 17: caches by reference, fractional arcs, allocator caps and stats, gfx2 vendored, IntelliSense

The user's review notes, plus fractional arc angles (asked for mid-session). Decided with the user at the start: overloads with and without the cache, plus `draw_cache_none`; one implicit angle type; caps and a stats wrapper, with usage info in the wrapper so allocators do no bookkeeping nobody asked for; gfx2's crash fixed inside this repository, by vendoring it.

- **Caches are references.** All 90 anti-aliased `draw::` signatures became pairs: one without a cache, and one with `draw_cache&` where the pointer was. So a clip no longer needs a null cache in front of it: `filled_ellipse(dst, r, paint, clip)`. In the cache form the parameters before the cache have no defaults (C++ requires it; you had to pass them anyway). `helpers::` keeps `draw_cache*` (null: the stack buffer).
  - **`draw_cache_none`** (`gfx_draw_cache.hpp`, defined in `source/gfx_draw_cache.cpp` so it links only when named): `draw_cache& c = big ? cache : draw_cache_none;`. It holds nothing and no draw writes to it (`high_water()` included), so threads can share it. Constant-initialized.
  - **`draw::icon`:** a pointer would still turn into `invert` silently, so two guards `static_assert` on a `draw_cache*` there. Everywhere else an old `&cache` or `nullptr` just doesn't compile.
- **`gfx::angle`** (`gfx_math.hpp`): degrees in 16.16, implicit from any integer type, any `math::fixed`, float and double (as `gradient_coord` is); saturates at +-32767. `draw::arc`, `draw::filled_arc` and `arc_edges` take it; `helpers::arc_sweep` (`gfx_draw_shapes.hpp`) is the shared wrap and sweep. The arc code was Q16 inside already. Whole degrees draw what they did; wedges split at a fractional angle tile as well as at whole ones (29/255 at worst for both). `fast_arc` stays in whole degrees, and so does `matrix::create_rotate` (it could take an `angle` through `gfx_geometry.hpp`'s Q16 sine, if wanted). `matrixr` is in radians.
- **`allocator::caps`** (`allocator_caps`, `gfx_core.hpp`): `deallocate`, `deallocate_recent`, `reallocate`, `reallocate_recent`, `fixed_size`, `fragments`. All false by default, so an allocator with the old four-field initializer still compiles and promises nothing. `allocator_caps::heap()` is for wrapped heaps. A chunked arena takes `fixed_size` from its backing allocator.
- **`stats_allocator`** (`gfx_memory.hpp`): wraps an `allocator&` and counts live and peak bytes and blocks, allocations, resizes, moves, frees, failures and the largest request. Over a class with `used()` and `capacity()` (`arena_allocator`) it also gives `capacity()`, `available()` and `wasted()`. Call `forget_blocks()` when the arena under it is reset.
- **The Teensy crash (`gfx2/`, see `gfx2/CHANGES.md`).** It isn't an `aa_` draw: it's the canvas variant that runs right after them in `polyline 32pt w3 round`. That zigzag's spans need 256 KB, grown by doubling, with 512 KB of RAM2 less a 150 KB bitmap. plutovg's stroker ignored a failed `realloc` and wrote through null. There is no exception to catch (and Teensy's core builds with `-fno-exceptions`). Stock 2.11.9 crashes at the same case on a desktop with the heap capped. The copy in `gfx2/` returns `out_of_memory` instead: 630 runs with the nth allocation failing (once, or from there on), no crash, no leak, and the canvas draws again after.
  - The bench tries each canvas case once and prints `out of memory, skipped` rather than time a failed draw. That polyline ran with 500 KB of heap (the bitmap included) and was skipped with 400, so expect it skipped on the Teensy.
- **ESP-01 EGA cases:** `gfx2/` reads its EGA table with `pgm_read_byte` now (session 5's fix), so the bench no longer skips gfx2's three EGA cases on ESP8266. Not run on the board yet. The user reports the desktop benches and gfx2 on the other boards run fine.
- **IntelliSense.** CMake Tools answers IntelliSense only for files that some target lists (`src/cpptools.ts`, an exact path lookup). gfx's headers weren't in any target, and `bench/gfx3` is an external project, so once CMake had configured they had no include path; until then the C++ extension was guessing. Now `gfx/CMakeLists.txt` lists the headers, a new root `CMakeLists.txt` has gfx, tests, scratch and bench/gfx3 in one project, and `bench/` has an editor-only target for gfx3's cases. Checked by running the extension's lookup over CMake's file API: opening `tests/`, 27 of 45 files had no configuration before, 0 now; from the root, 0 of 49. **Not tried in VS Code itself, or with MSVC.** Add new gfx headers to `gfx/CMakeLists.txt`.
- **AVR:** the first program ran out of flash (gcc 7's inlining went the wrong way), so its shape-clip checks moved to the matrix program, which also checks fractional arcs.
- **Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `-m32`, ASan/UBSan, gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` with `GFX_STRICT` (no warnings from gfx), the six AVR programs, both benches on the desktop, and both Teensy runners and gfx2's plutovg and canvas sources compiled for the M7 against Teensy's core. Not checked: MSVC, xtensa, PlatformIO (registry blocked: `symlink://../gfx2` is untried), hardware.

## Session 18: fixed-point draws, flattened edges, raster fonts

Decided with the user at the start: a fraction means what the integer does (inclusive rectangles, strokes through pixel centers), with SVG left to `gfx::geometry`, which uses coordinates as given; flattened edges after the sweep, as an edge source that can stream; a font size a file doesn't have comes from the next larger strike, shrunk.

**The sweep.** Parameters are small types that convert implicitly, as `angle` does, so there's one signature instead of one per coordinate type:
- `coord` (24.8) and `scalar` (16.16), in `gfx_math.hpp`: from any integer, `math::fixed`, float or double. Saturating, 32-bit math for signed sources up to 32 bits.
- `coord_point`, `coord_rect`, `corner_radii`, `coord_path`, `scalar_point`, in `gfx_positioning.hpp`: from any `pointx`/`rectx`/`sizex`/path. `coord_path` reads points through a function pointer, so int, fixed, float and PROGMEM paths share one copy of the draws, and float code is linked only when a float path is used.
- `pointx`, `sizex`, `rectx` and paths work over `math::fixed` (`pointfx`, `rectfx`, `const_pathfx`, ...).
- Take them now: every named fill and stroke (rectangles, paths, widths, radii, miter limits), `stroke_style`, dash offsets, `clip_to`/`transform` of a path, gradients (array forms too), texture offsets and destination rectangles, `matrix` (`create_rotate`, skews and the fit helpers take fractions; `math::sin_angle`), `draw::icon` and transformed or shape-clipped `draw::copy` (a fractional location resamples). `gradient_coord` is `scalar`.
- Still ints, on purpose: the `fast_` family, clip rectangles, the plain 1:1 `draw::copy`, source rectangles.
- 82 overloads went away (the `rect16`, PROGMEM and single-radius twins). `polygon_edges` and `stroke_path_source` lost their path template parameter.
- **Pixels:** 26 kinds of draw, 400 random integer calls each in three pixel formats, old headers against new: identical, except that a transformed `filled_arc` of 360 degrees or more now cuts its curve for the scale (it ignored it). The AVR hashes are unchanged. Instructions for Espmon's graph: +0.2%. (Wall time in one test binary moved 20% with the hot functions identical: code placement.)

**Flattened edges (`gfx_edges.hpp`).** `edge_list` keeps any edge source's lines (a buffer, an allocator, or both; 8 bytes a chained line). `draw::flatten(shape, list[, scale])` makes a `flattened_edges`, an edge source that replays the list, or streams from the shape when it didn't fit or a transform enlarges it past `scale`. Both work with `rasterize`, `transform` and `clip_to`. Desktop, a 12-cubic path: fill 31 to 28 us, 3 px round stroke 155 to 113 us (23 KB). It's worth it for strokes and for sources that are slow to walk (glyph outlines), hardly for fills.

**Fonts (`gfx_font.hpp`, `gfx_win_font.hpp`, `gfx_vlw_font.hpp`, `gfx_encoding.hpp`).**
- `font` is the base apps pass around: `metrics`, `glyph`, `render` (a window of a glyph's packed coverage), `sizes`/`size_at`, `kerning`, and `id()`, a plain counter that caches key on. A size is the cell height (ascent plus descent).
- `raster_font` takes one `raster_font_decoder` or an array of them. All their strikes are its sizes. Between sizes it shrinks the next larger, and enlarges only the largest. Shrinking averages the area each pixel covers, whatever "bilinear" would say, since plain bilinear drops stems; enlarging is bilinear. `resample_mode::nearest` and `none` (the nearest size as it is) work too. Resized glyphs are 8-bit unless `scaled_depth()` says 4 or 1.
- `win_font_decoder`: .fon (every size in it) and .fnt, versions 2 and 3. Not PE .fon files or vector fonts. Codepoints go through a `text_encoder`: `code_page::cp437` or `cp1252` by the file's character set, or yours (`text_encoding::latin1` for raw bytes). 2.x used the codepoint as the byte, so accents came out wrong in OEM fonts. Checked against a separate Python parser on all 309 strikes in gfx_demo's fonts: every glyph identical.
- `vlw_font_decoder`: binary search over an 8-byte mark every 16 glyphs, where 2.x scanned the file per glyph. No real .vlw file was at hand, so it's tested on files the test makes: **try one**.
- `font_glyph_cache`: its own allocator, byte and entry limits, LRU, an internal hash table (no htcw_data). Native glyphs stay 1-bit in it. Glyphs are kept turned, or upright with `prerotate(false)`. When memory runs out it drops old glyphs; when that's not enough the glyph is drawn from the stream.
- Without a cache, glyphs are read through a `GFX_GLYPH_STACK_SIZE` stack buffer (256 bytes, 64 on AVR), a piece at a time if they're bigger. No heap.

**Text (`gfx_text.hpp`, `gfx_draw_text.hpp`).**
- `text_layout` pushes placed glyphs to a callback, rather than the proposal's cursor that callers step: a layout then keeps its own state for wrapping and justifying, as edge sources do. Rotation belongs to the layout.
- `default_text_layout`: nine justifications, wrap at words, characters or not at all, eight rotations, margins, tabs, size 0 (the largest size that fits), `measure()`, and an optional `text_layout_cache` (kerning pairs included).
- `draw::fast_text` (one color, whole pixels, clipped to its rectangle) and `draw::text` (any paint, transform and clip; the paint runs across the string).

**htcw_io.** Fixes sent to the user as a zip, to be 2.0.1: `const_buffer_stream` reads ordinary memory only (it read every buffer as flash on Arduino AVR and ESP8266, so RAM came out as garbage); a new `io::progmem_stream` with 32-bit sizes and far addresses (`IO_PROGMEM_ADDRESS`); UTF-8 from U+8000 up on 16-bit `int`. gfx builds and passes against it. Once it's released: move `GIT_TAG` in `gfx/CMakeLists.txt` (and `gfx/library.json`), and consider making `gfx::progmem_stream` an alias (gfx's own counts emulated reads for the tests).

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `-m32`, ASan/UBSan (with 400 damaged font files), gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` (no warnings from gfx), seven AVR programs, both benches build. Not checked: MSVC, xtensa, hardware, PlatformIO. The AVR paint program has 356 bytes of flash left: put new paint checks in another program.

## Session 19: font ids across threads, text benches and images, faster fast_text

- **Font ids.** `font::next_id()` was a plain counter, so fonts made on several threads at once could share an id, and a cache would then draw one's glyphs for the other's. It's an atomic increment now where the compiler has one: `__atomic_add_fetch` where it's lock-free and on ESP-IDF (which supplies it for the S2 and C3), `_InterlockedIncrement` on MSVC, plain otherwise (AVR, ESP8266, Cortex-M0, where the call may not link). `GFX_ATOMIC_INCREMENT(p)` in `gfx_conf.h` overrides it: an RP2040 using both cores needs that. Not the font's address, as the notes asked about: a new font made where an old one was would match the old one's glyphs in a cache. The test fails on the old code every run, and TSan is clean.
- **`test_fonts/test_fonts.hpp`:** two real files as arrays, for tests and benches: `fixed.fon` (public domain) and `NotoSansBold15.vlw` from TFT_eSPI (Noto Sans, OFL 1.1). First real `.vlw` tried: every glyph matches a separate Python parser.
- **Benches:** the `text` group, and text in `sram`, `fmt` and `gfx3`, with images. See `bench/README.md`. `BENCH_MAX_RESULTS` went from 160 to 256: gfx3's list had outgrown it, and **the committed gfx3 device CSVs stop at 160 rows** (the last few `gfx3` and `fmt` cases are missing). The reporter now says when results don't fit.
- **Test images:** `out/text_*.bmp` from `text_output_images`: justification, rotations, sizes, a gradient and a matrix.
- **`fast_text` was slower than 2.x in nearly every cached case (0.44x to 0.99x) and for uncached `.fon` text (0.35x to 0.5x).** Glyph rows are about 6 pixels, and went through code meant for wide icons. Now a 1-bit row up to `GFX_COVERAGE_CHUNK` wide in a solid color stores its set pixels straight into memory (`blend_row_cov`, so icons get it too), and an uncached glyph that fits the stack buffer is rendered there whole and drawn as a cached one is, not fetched through `point()`. Same pixels.
- **Now (desktop gcc, best of 5; no device runs yet):** uncached 1.25x to 1.6x for `.fon`, 10x to 21x for `.vlw`, 2.95x into a 1-bit bitmap. Cached: 0.87x to 0.99x, and 0.78x for the translucent `.fon` paragraph. What's left there is mostly the layout reading each line twice (to find where it breaks, then to place it); text that doesn't wrap skips that.
- **htcw_io 2.0.1 is released and in use** (`gfx/CMakeLists.txt`).

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, seven AVR programs; the font and icon tests with `-m32`, ASan/UBSan and TSan (ids); gcc and clang `-Wconversion -Wsign-conversion`, with and without `GFX_STRICT` (no warnings from gfx). Not checked: MSVC, xtensa, hardware, PlatformIO.

## Session 20: vector fonts, filled_rectangle

Decided with the user: `draw::text` uses cached glyphs when it has a glyph cache and no transform, and outlines otherwise; `text_edges` is for vector fonts only; whole pixels in `fast_text`, fractions along the line in `draw::text`'s outlines; text stays clipped to its rectangle.

- **`ttf_font_decoder` (`gfx_ttf_font.hpp`):** .ttf, .otf (CFF, CID included) and .ttc, written fresh (nothing from stb_truetype). It streams: no allocation per glyph, 32-byte cursors on the stack. The only heap is a list of kerning subtables (8 bytes each). Kerning is GPOS "kern" (both formats, extensions), else the kern table. cmap 0, 4, 6 and 12, symbol fonts. Not done: hinting, shaping, variations (a variable font draws its default), `seac`, point-matched composites, kern subtables after the first.
- **`vector_font` (`gfx_vector_font.hpp`):** over any `vector_font_decoder`, which sends outlines to an `outline_sink`. A size is the cell, as in every font; `em_size(16)` gives the size for 16 pixels to the em (2.x's default units). `depth()` picks 8, 4 or 1 bit pictures. `scratch(draw_cache&)` gives rendering memory, so each outline is read once.
- **`glyph_edges`, `text_edges(bounds, info, layout)`:** edge sources that stream, reading only glyphs in the band. They work with `rasterize`, `transform`, `clip_to`, `flatten` and (new) `draw::stroke`. A raster font gives `status()` `not_supported`.
- **Also new:** `font::outlines()` and `font::kern()`, `text_glyph::pen` (the unrounded pen), `draw::text` with a draw cache and no glyph cache. `text_layout_cache` keeps kerning pairs apart from glyphs. The curve cutters moved out of the geometry view (`helpers::curve_quad`, `curve_cubic`) and are shared.
- **`draw::filled_rectangle`:** anti-aliased, four forms, fractions as the other shapes take them. (`draw::rectangle`, the outline, was there from session 9.) 3x to 11x `fast_filled_rectangle`'s time, so use that for whole pixels.
- **Checked against others:** every glyph of 355 installed fonts (599,167) against FreeType's extents; outlines, cmap and kerning against fontTools and HarfBuzz. What differs from those two is theirs: fontTools' pen shifts components by their own bearings, HarfBuzz zeroes marks and halves old-style kerning. Rendered pixels are closer to a 16x supersampled reference than FreeType's (mean 0.6 to 1.2 of 255). stb_truetype, so 2.x, ignores the left side bearing: a few fonts sit to one side there.
- **Speed (desktop gcc, best of 5; no device runs):** uncached .ttf 31x to 45x faster than 2.x, uncached .otf even with it. Cached 0.89x to 1.04x, but 0.57x for the .otf paragraph with a 128-slot `text_layout_cache` (216 kerning pairs); about 0.95x with 1024 slots.
- **AVR:** Poppins drawn from flash on the ATmega1284, 112 KB of program with `--gc-sections`, same pixels as the desktop.
- **`test_fonts/`** has one real file of each kind, with licenses.

- **A crash on the Teensy 4.1, after the bench's "text ttf outlines rotated 10deg" (found and fixed the same day).** The next draw is a paragraph through `text_edges`, which wants 427 KB of `draw_cache`; the heap had about 360 KB. `draw_cache::reserve()` freed its block before asking for a bigger one, and when that failed `raster_rasterize_core` went on using the freed block. It was there before vector fonts (any shape too big for the heap, with a cache that already held memory). Now `reserve()` takes back as much as it had, and the rasterizer gets `data()` again after every `reserve()`, whatever it returned. `draw_cache_that_cannot_grow` covers it: under ASan it fails on the old code. Reproduced on the desktop with a capped allocator; the user confirmed the fix on the Teensy. Its stack is fine: a link of the bench leaves 58 KB.
- **Cap a `draw_cache` on a small heap.** The bench's text outlines use 32 KB. The paragraph through `text_edges`, desktop: 2.5 ms with no limit, 7 ms at 32 to 128 KB, 10 at 16, 20 at 8, about 115 with no cache at all (a walk for every couple of rows).

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, eight AVR programs; the font and geometry tests with `-m32` and ASan/UBSan; 6,000 damaged fonts under ASan/UBSan; gcc and clang `-Wconversion -Wsign-conversion`, with and without `GFX_STRICT` (no warnings from gfx). Not checked: MSVC, xtensa, hardware, PlatformIO.

## Session 21: dithering

Decided with the user: `dither(paint)` wraps any paint, and copies are `draw::copy(dst, loc, dither(photo))`; edges blend and dither by default, with `dither_edges::threshold` as the option; Bayer is the default and Floyd-Steinberg is there for pictures drawn whole, with its seams documented; shadows get a separate `draw::shadow` call.

- **`gfx_dither.hpp`:** a span renderer, so it runs inside the rasterizer's rows with no second pass. It covers every anti-aliased draw, text, icons, strokes and clips. It applies to indexed destinations and any with R, G, B or L channels under 8 bits (rgb565 included); elsewhere `dither()` is the paint itself.
- **Nothing is linked unless it's used,** and neither mode has a table: the 8x8 Bayer value is a few bit operations. So no `GFX_NO_DITHER`.
- **Bayer on channels** (1-bit, grays, 565): each channel rounds up or down by the threshold. **On a palette:** 16 entries whose average matches the color, each making up for the error so far, sorted by brightness and laid out through the matrix. (Mixing only the best two entries was tried first and looked bad on EGA and black/white/red.) A mix costs 16 nearest-color searches. The last 8 are kept, or 64 or 256 in the draw's cache (1.3 or 5 KB, at most a quarter of a fixed one): 10x faster on a gradient.
- **Floyd-Steinberg** needs one row of errors from the draw's cache (6 bytes a pixel of the clipped width, 2 for gray) and returns `out_of_memory` without it. It relies on the rasterizer going down the rows and left to right along each, bands and tiles included. Skipped pixels pass nothing on. Checked against a plain implementation, through a shape with gaps, at several cache sizes.
- **`draw_cache::hold_more()` / `release_to()`:** more than one thing can be held at the front (the error row or mixes, then a gradient's table).
- **Speed (desktop gcc):** 160x120 photo to EGA, Floyd-Steinberg: 0.73 ms, 1.4x faster than 2.x's `draw::dithered`. Bayer to EGA 1.7 ms, to 1-bit 0.16 ms. A 200x150 gradient on 565: 0.15 ms, 0.08 undithered. No device runs.
- **Looking at the pictures:** view `out/dither_*.bmp` at whole multiples of their size. Shrinking them changes the colors.
- The AVR paint program outgrew its flash, so it builds with `--gc-sections` now.

**Checked:** everything in the list under Session 20, with the whole suite under ASan/UBSan. Not checked: MSVC, xtensa, hardware.

## Session 22: shadows, RAM in the benches

Decided with the user: shadows are for the first-class draws only, no `fast_` ones; a style option for where the shadow stops at the shape, the fast way by default, with CSS's cut-out as the other; nothing kept between draws; inset shadows too. The RAM column was asked for mid-session.

**API (`gfx_draw_shadow.hpp`, `source/gfx_draw_shadow.cpp`).** `draw::shadow(dst, shape, paint, style, [cache], [clip])`, with `shape` any edge source, a rectangle, or a rectangle and radii (after the paint, as in `filled_rounded_rectangle`). `shadow_style(offset, blur, spread = 0, edge = shadow_edge::under)`, `.as_inset()`, and a `rule` field. The paint is an argument, as in every other draw, not a field of the style as the plan's sketch had it. No matrix overloads: pass `draw::transform(shape, m)`. `draw::shadow_bounds(shape, style, &rect)` gives the pixels to redraw. Outset: draw it before the shape. Inset: after.
- **`shadow_edge::under`** (default) runs the shadow under the edge pixels and skips the covered ones. This is LVGL's idea (it masks to the background shrunk by a pixel, or not at all under an opaque one). **`cutout`** is CSS: the complement of the shape's coverage. Under an opaque shape a cut-out lets a little background into the edge pixels, which is why it isn't the default.
- **`spread`** is for rectangles, rounded rectangles and ellipses; other shapes return `not_supported` unless it's 0 (it would take offsetting the outline).

**The look:** three box filters each as wide as the blur, which is what browsers use for CSS's Gaussian (deviation = blur / 2). It reaches 1.5 blurs. Both paths approximate that same kernel.

**Boxes and ellipses: a closed form (`shadow_box_field`).** Corners are cut into slices (at most an eighth of the reach along the arc); a slice's row is flat, so its blur is an exact vertical weight times a ramp, and a row is the sum. It is worked out at nodes 2^k pixels apart (at most blur / 8, never under a pixel) and interpolated, for one quarter by symmetry, two rows of nodes at a time.
- A first version worked at every pixel: slower than the mask on a button and 1.5 ms on a 240x160 ellipse. Nodes, one blend of the two node rows per row, a mirrored right side, and keeping each slice's ramp brought a button from about 800,000 instructions to 500,000 (callgrind), about a third of that the 565 blend.
- Error against an exact blur: 1 to 2 of 255 for a blur of 4 or more, under 4 at 1.5.
- Memory: 8 bytes a node, then the finished row and the slices' ramps if there's room. A typical button is under 1 KB; without a cache it uses `GFX_SHADOW_STACK_SIZE` (512) of stack.
- Known cost: more than 12 slices a corner (a radius over about twice the blur) works slices out as it goes, so big ellipses are the slow closed-form case.

**Everything else: a small mask (`shadow_mask_field`).** The shape is rasterized through a matrix into cells a quarter of the blur across, box-filtered there (4 cells a pass), and interpolated. The cell's own coverage and the interpolation add up to exactly the variance the narrower discrete filters lack. A blur under 4 uses fewer, pixel-sized cells; under 1 is a hard edge, pixel-identical to the fill, and boxes use this path for it.
- Error: 2 to 4 of 255 in general, up to about 8 where the blur is 3 or less on a big curve.
- It draws in tiles that fit the memory (`GFX_SHADOW_MASK_SIZE`, 8 KB, at most of a cache) on one grid, so the pixels are the same with any cache (tested). Each tile walks the shape twice: with only the stack a big path is over 10x slower. Give it a cache.

**In the rasterizer:** `raster_clip_side` (inside, outside, not_covered) on the clip cursor, and `raster_rasterize_clipped_core`. A clip shape works with every kind of shadow. Existing draws are unchanged (all the AVR hashes hold).

**RAM in the benches.** `context::run` calls each case once before timing it, with every cache released first, and reports the most heap it had (`bench/common/bench_ram.hpp`). gfx3's caches take their memory from a `stats_allocator` (on devices too); in the `sram` group that's an arena over the static buffer, so its cache now grows to what a draw asks for rather than starting at the full 8 KB. gfx 2.x calls `malloc()` directly in places, so on the desktop its whole build is compiled with `bench_malloc.h` included first; on devices its column is empty. Stack isn't counted. The CSV has a ninth field, `ram`; `collate.py` reads old files too.

**Tests:** `tests/src/test_shadow.cpp` (10): both paths against an exact blur, a hard edge against the fill, any cache, strips and tiles, both edges and inset, spread, bounds, clip shapes, paints and destinations, images (`shadow.bmp`). A tenth AVR program, `test_avr/avr_test_shadow.cpp`. The font AVR program is built without unused sections now: it links all of gfx's sources, and the new one put it over.

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `-m32`, ASan/UBSan, gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` with `GFX_STRICT` (no warnings from gfx), the ten AVR programs, both benches on the desktop, and the gfx3 device case list compiled as 32-bit with `BENCH_SRAM_ONLY` and for the Cortex-M7. On a Cortex-M0 at `-Os` the source is 6.4 KB, with 64-bit math only twice a mask tile. Not checked: MSVC (the `/FI` in `bench/CMakeLists.txt` included), xtensa, PlatformIO, hardware.

## Session 23: raster images, stack and device RAM in the benches

Decided with the user: an `image` base over decoders, as fonts have; `fast_image` takes one 16.16 scale, and 0 fits the image to the destination, centered; progressive jpgs are `not_supported`; the benches get image cases, a stack column, and 2.x's RAM on devices. Mid-session: `draw::image` has to be fast through a matrix that only scales or makes quarter turns (`matrix::create_fit_preserve` is the common case).

**Shared code (`gfx_compression.hpp`, internal).** `huffman_table` is one table builder and one decode loop for JPEG (bits from the top of each byte) and DEFLATE (from the bottom); its symbols go to 4095, enough for Brotli. `inflate_reader` is a pull-style zlib/raw decompressor over any source of bytes, so WOFF can use it as it is. `byte_reader` buffers a stream. `GFX_HUFFMAN_BITS` (9; 6 on AVR) and `GFX_STREAM_BUFFER_SIZE` trade RAM for speed.

**Framework (`gfx_image.hpp`).** `image` is what apps pass around: `dimensions()` (from the headers alone) and `raster()`, null for other kinds, as `font::outlines()` is. `raster_image` is over a `raster_image_decoder`, which pushes pieces of the picture (`image_block`) to an `image_sink` from the top down, only the window that's wanted, and stops after its last row. `detect_image()` looks at a stream's first bytes. `auto_image_decoder` (`gfx_auto_image.hpp`) reads either kind; it's opt-in, since it links both.
- **`raster_image::render(size, window, sink)`** is the streaming resizer both draws use: the decoder halves the picture as far as it can without distorting it, then pixels are averaged (or enlarged bilinearly) through a few rows. `block_height()` returning 0 means pieces are as wide as the window. A decoder that gets that wrong overruns a buffer.
- **`jpg_image_decoder`:** baseline and extended Huffman, 8 bits, gray, YCbCr and RGB, any 1/2/4 subsampling, restart markers. Not: progressive, arithmetic, 12 bits, CMYK, a scan for each component, more than two tables of a kind. The 4, 2 and 1 point transforms weaken each coefficient by what averaging would have done to it; without that they alias (rms error at 1/8: 3.4 without, 0.9 with). Chroma is decoded larger when the picture is halved, so 4:2:0 at 1/2 has full color detail.
- **`png_image_decoder`:** all types and depths, tRNS, interlacing (the window is held whole). DEFLATE's window is cut down when the picture is small. No CRC or Adler checks.
- EXIF orientation isn't applied; an app can pass a `rotation`. Not asked for, but phone photos have it.

**Draws (`gfx_draw_image.hpp`).**
- **`fast_image(dst, location, img, scale = 1, rotation = r0, clip)`:** any size, eight turns, alpha, any destination (a display's `copy_from()` gets stack-buffered tiles). A scale of 0 fits and centers in the box from `location` to the destination's far edges; the clip has no effect on the size, so redrawing in strips works. An animation that scales down to exactly 0 has to skip that frame.
- **`image(dst, location, img, [opacity], m, interpolation, [cache], clip)`, and with `dither(img)`.** A matrix that only scales, flips or turns by quarter turns goes the `fast_image` way (`image_upright()`), unless there's a clip shape or dithering. Its edges round to whole pixels: `create_fit_preserve` often centers on half a pixel (320x240 in 100x100 lands at y 12.5). `bilinear`, `bicubic` or a fractional location keep the fraction, by way of strips.
- **Strips:** anything else keeps 16 rows or so of the picture, plus the overlap sampling needs, and rasterizes the whole rectangle painted with one strip at a time. A pixel's strip depends on its position alone, so there are no seams: tests compare it with `draw::copy` of the whole picture, pixel for pixel, through rotations, skews, clip shapes and Bayer. One renderer lasts the draw, so Floyd-Steinberg carries across strips; it can't be turned or flipped upside down (`not_supported`).

**In the rasterizer:** the 512 byte stack buffer is in a frame only when it's used (`raster_memory`), so a cached draw takes 512 bytes less stack. Same pixels (every AVR hash holds), same speed (101 `aa` and `sram` cases, median 0.99x).

**Speed (desktop gcc, no device runs), against 2.x, opening the file on each call:** photo jpg 320x240 1.2-1.3x, at 1/2 2x, clipped to 100x60 6x, in 5 strips 3.9x; png 8.7x, clipped 9.8x, a 64x64 alpha sprite 11x. The matrix fast way is 1.2x to 4.6x faster than strips.

**Memory:** jpg 8.4 KB of heap at any size (2.x: 5.4 KB, and 1.5 KB of statics that aren't counted), png 38 KB for a 320x240 picture, `image` through a rotation about 27 KB. On the ATmega1284, 5.0 KB for a jpg and 3.8 KB for a 48x36 png. **Stack: 1.8 KB for `fast_image` and 3.9 to 4.9 KB for `draw::image` through strips on x86-64**, less on 32-bit parts (not measured): mind an ESP32 task's 8 KB.

**Flash:** on a Cortex-M0 at `-Os`: compression 3.1 KB, jpg 6.0, png 3.3, the resizer 2.9. No 64-bit math. On an ATmega1284 `draw::image` with both decoders doesn't fit in 128 KB; `fast_image` with both is 55 KB.

**Benches.** `bench_stack.hpp` paints the memory below the frame, runs the case once, and looks for the lowest byte that changed. The CSV has a tenth field, `stack`; `collate.py` reads old files. On devices 2.x's `malloc()` is counted through the linker's `--wrap` (`esp32/src/heap_count.cpp`), only while a case is measured, not while it's timed. New group `image`. `test_images/` has the files, as arrays too.

**The Teensy 4.1 bench outgrew RAM1** (the user's build: "program exceeds memory space"). Code runs from RAM1 there, in 32 KB banks, out of the same 512 KB as the variables; the linker doesn't notice an overflow, only `teensy_size` does. Session 22's was already about 9 KB over by the numbers here. Now the test fonts and images stay in flash (`TEST_FONTS_DATA`, `TEST_IMAGES_DATA`: a Teensy copies plain constants to RAM1), so text timings there aren't strictly comparable with older runs; the strip's buffer is 32 KB, not 48; and gfx3 is two builds, `gfx3-teensy41` (`BENCH_NO_IMAGES`) and `gfx3-teensy41-images` (`BENCH_IMAGES_ONLY`), which `collate.py` joins. The first has 386,060 bytes of code in twelve banks (393,216), and about 48 KB left for the stack: one more bank takes that to 15. After linking for a Teensy, add up `.text.itcm` (rounded up to 32 KB), `.data` and `.bss` against 524,288.

**Checked against others:** png against libpng (272 combinations of type, depth, interlacing, transparency and window: identical); jpg against libjpeg-turbo (7 samplings, 5 sizes, restart markers: identical at full size); resizing against exact weights. About 126,000 damaged files under ASan/UBSan: the third seed found a real overrun (a jpg that isn't subsampled, drawn at under 1/8), fixed, with a test. The harness for this isn't committed.

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `-m32`, ASan/UBSan (the whole suite), gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` with `GFX_STRICT`, eleven AVR programs, both desktop benches, and both Teensy 4.1 runners compiled and linked against Teensy's core. **Not checked:** MSVC (the C4702 fix included), xtensa, PlatformIO, hardware. The stack and heap counting on the ESP32 and ESP8266 has never been compiled: `heap_caps_get_allocated_size`, `pxTaskGetStackStart` and `g_pcont` are from memory.

**Next: vector images.** `image` needs a `vector_image` beside `raster_image`, and a virtual for it like `raster()`. A tvg or svg decoder would push shapes (a geometry, a paint, a stroke) to a sink as it reads them, as `outline_sink` does for glyphs. tvg first: it's binary, its coordinates are fixed point, and it settles that interface before svg's parser (htcw_ml 0.3.0). `detect_image()` already knows both. Open: what `fast_image` does with one, and memory for svg's group opacity.

## Session 24: the stack, tvg

**Asked for:** gfx3's stack down toward 2.x's wherever a draw has an allocator, draws without one listed first (then done, once decided); then tvg. The timing ratios are in the tables after all (the user had missed the column).

### The stack

Stack, x86-64 gcc, in bytes: lowest to highest over the bench's cases, and the median. This tracks the S3's own numbers within about 15% for most cases, so it's a fair stand-in, but **the devices haven't been rerun**.

| | before | after | 2.x |
| --- | --- | --- | --- |
| aa shapes, with a cache | 1367-2831 (1799) | 927-2063 (1127) | 207-679 (279) |
| .fon and .vlw text, cached | 1807-2191 (1903) | 1055-1711 (1055) | 671-679 |
| .ttf and .otf text, cached | 1295-4031 (3711) | 719-2623 (2495) | 1471 |
| paints and dithering, with a cache | 55-2991 (2423) | 55-2271 (1703) | 367 |
| shadows, with a cache | 1703-3527 (1831) | 1271-2647 (1383) | |
| images through `fast_image` | 127-1799 (1669) | 127-1621 (1359) | 47-1303 (1167) |
| images through strips | 2549-4423 (3215) | 1839-3615 (2578) | |

So **not parity**, except images. 2.x's canvas, the fairer match for the rasterizer, takes 1.1 to 1.9 KB on the S3.

What did it, in case it creeps back:
- **`raster_rasterize_core` wanted a cache of more than 512 bytes, and a growable one starts at exactly 512.** So small cached draws had the stack buffer as well.
- **The edge list is in steps, each a function that's never inlined:** `raster_gather_edges`, `raster_sort_edges`, `raster_sweep_edges`, `raster_edges_row`. The first calls the shape and the third the paint, and neither has the others' locals under it.
- **Glyphs:** `font::render_with(..., draw_cache& scratch)` (new, virtual, `render()` by default). `font_glyph_cache` gives it memory from its own allocator, back straight after, if the allocator's caps say it can take it back. A miss briefly takes about 1.5 KB more heap for a vector font. Turned glyphs are rendered upright whole first.
- **Shadows** work wholly in a cache that can give them 1 KB. **jpg**'s transform rows (256 bytes) are in the decode's block, and **strips**' object and renderer in the image's memory.
- **Paints** go a color at a time where they had a chunk of colors.

**Speed:** median 0.99x on the desktop, 278 cases. Cached filled rounded rectangles are 5 to 10% slower (a call a row), and cached .ttf labels perhaps as much; the rest is inside the noise. Pixels are the same: no existing test changed.

**Finding frames:** run a bench case under gdb twice: first to find the lowest byte it touched, then with a hardware watchpoint on it, and print each frame's size there. It beats `-fstack-usage`, which can't say which frames are live together.

### The draws with no cache

Decided with the user: they take scratch memory from the heap by default, as long as an app can stop them.

- Every uncached form of an anti-aliased draw, and `fast_text`, ends with **`allocator& scratch = GFX_DRAW_ALLOCATOR`**, after the clip. It's one rule for all of them. Nothing is allocated until the rasterizer needs it, at most `GFX_DRAW_SCRATCH_SIZE` (4 KB) is held, and it goes back when the draw ends. If the allocator has nothing, the draw works on the stack as before.
- **Keeping off the heap:** pass `draw_cache_none` or `no_allocator()` to a draw, or define `GFX_NO_DRAW_HEAP` before including gfx for all of them. `GFX_DRAW_ALLOCATOR` can be an expression for an app's own allocator. A default argument is worked out where the draw is called, so this works from a sketch, without build flags. AVR is `no_allocator()` already.
- `helpers::draw_scratch` is the cache such a draw has. `text_run::scratch` is for a vector font to render an uncached glyph in; raster fonts take none.
- Images don't have the argument: they have their own allocator.
- An uncached Floyd-Steinberg draw works now, if its row fits.
- **Stack (x86-64), without a cache, median:** aa shapes 1807 before the session, 1443 now; .ttf and .otf text 3463 and 2639; shadows 1943 and 1847; paints 2075 and 1795; .fon and .vlw text 1369 and 1445 (a little worse: they carry the scratch's object and don't use it).
- **Speed:** 1.3x at the median over the 52 cases that allocate, up to 8x (a path's shadow), as there are fewer bands. A Teensy or an ESP32's `malloc` costs more than a desktop's: look at the small shapes on devices.
- In the benches, `aa` in the aa and shadow groups is a draw with no cache, so its `ram` isn't 0 any more. In `sram` it's still one on the stack.

### Vector images

Decided with the user: `fast_image` draws them, anti-aliased, by the rules it has for the others.

- **`vector_image` over a `vector_image_decoder`** (`gfx_vector_image.hpp`), which pushes shapes to a `vector_image_sink`: `fill(geometry, vector_paint, rule)` and `stroke(geometry, vector_paint, stroke_style)`. A `vector_paint` is a color, or a pointer to a linear or radial gradient. svg should need nothing more, but for group opacity and clip paths.
- **The drawing is one copy, not a template** (`source/gfx_vector_image.cpp`). `helpers::shapes_target` is the only part made for each destination. `image::draw_shapes()` is virtual so a program with only pngs doesn't link the rasterizer's half, though every `fast_image` now has the small `shapes_put` in it. **What that costs in flash wasn't measured,** and matters most on AVR.
- With no cache, a draw takes its cells from the image's allocator: `GFX_VECTOR_IMAGE_CACHE_SIZE` (16 KB, 1 KB on AVR) at most. No 512-byte stack buffer unless that fails.
- Clips, strips, clip shapes, opacity, matrices and Bayer work. Floyd-Steinberg is `not_supported` (it can only go down a picture once).

**`tvg_image_decoder`:** all ten commands, all coordinate sizes and scales, every color format but custom. One shape is held at a time, in a `geometry` that's reused.
- **Coordinates** (the note asked about the file's own fixed point): a file with up to 8 fraction bits is exact in a geometry's 24.8. A finer one is decoded doubled up to 7 times and halved again in the matrix, while the picture stays under 4096 of those units (`doublings()`). No template per scale, no floats.
- **Line widths that change along a path** are stroked in steps, each at its own width. TinyVG's own renderer tapers between them, and 2.x ignores them.
- **Gradients** blend stored colors, as 2.x does and as gfx's do; TinyVG asks for linear light. That's most of the difference from the reference pictures.
- Not sure of: a width or height stored as 0 is read as 256 for 8-bit coordinates (2.x says 255).

**Checked against 2.x** (the user's, which passed TinyVG's tests) and TinyVG's reference pictures, on its five examples: the same shapes everywhere. Mean difference from 2.x 1 of 255 or less, and the same distance from the references as 2.x (4.57 and 4.55 on `everything`). What stands out is the changing line widths.

**Desktop, against 2.x's canvas:** the shield 1.02x, at 8x 1.23x, `everything` at 0.3 0.91x. Heap 6 to 18 KB (2.x: 14 to 43). Stack 2.0 to 2.8 KB (2.x: 2.8).

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, ASan/UBSan (the whole suite, 2,000 damaged tvgs in it), gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` with `GFX_STRICT` (no warnings from gfx), both desktop benches. **Not checked: the AVR programs** (`test_avr/run.sh`, and `run.ps1`, new, the same for Windows and never run: there was no PowerShell here; simavr can be in WSL: the toolchain couldn't be installed this session, and this session changed the rasterizer, so **run them first**; the image one may be short of flash), `-m32`, the Cortex-M0 check for 64-bit math (a tvg radial gradient has one 64-bit root), MSVC, xtensa, PlatformIO, hardware. A Teensy 4.1's images build is a little bigger: watch RAM1.

## Session 25: svg

**Asked for:** what 2.x's SVG does, plus text and embedded fonts, with where it is when something can't be parsed; htcw_ml 0.3.1 for the XML; still a peephole parser.

- **`svg_image_decoder`** (`gfx_svg_image.hpp`): one pass over the file for each draw. The markup comes 64 bytes at a time (`ml_reader_ex<64>`), a shape goes to the sink as its element ends and is forgotten, and left-aligned text goes a piece at a time. (Text that's centered, right-aligned or painted with a gradient waits for its end, as its width is needed first.)
- **What it remembers** is what a file refers back to: gradients, style rules (as text, parsed again for each element they match), fonts, and a `style` (about 200 bytes) for each level of nesting. Names are kept as 32-bit hashes (FNV-1a), so there are no strings in flash; a `switch` over names won't compile if two collide.
- **Order:** gradients, style sheets and fonts have to come before what uses them, as in 2.x.
- **Beyond 2.x:** clipPath, use, symbol and embedded images (see below), text and tspan (anchors, dx/dy, letter-spacing, kerning), `@font-face`, tag, `*` and tag.class selectors, `font`, visibility, nested svg, every attribute through an href chain, em and rem.
- **Not read:** mask, pattern, marker, filter (low hanging fruit only, the user says: this is embedded), textPath, linked files, or lists of x and y for each letter. A group's opacity goes on each of its shapes. 2.x's `dpi` is a setter.
- **Errors:** `has_error()` and `error_location()` (htcw_io's `text_location`: line, column, character, byte), after `initialize()` or a draw. It's the character that can't be used, even far into a long path. A bad attribute stops the draw, with what's before it drawn. A bad declaration in a style sheet or a style attribute is left out and the rest read on, as CSS says. `vector_image` doesn't know about any of it: ask the decoder.
- **No floats.** Numbers have 20 fraction bits in 64, transforms 20 in 32 (12 for the translation). A shape is kept so the picture's longer side is 512 to 1024 units (`fineness`), which holds a 1x1 viewBox and a potrace file's 0.01 scale alike.
- **What's embedded is opt-in,** for flash: `enable_embedded_fonts()` and `enable_embedded_images()`. Each is in a source file of its own (`gfx_svg_fonts.cpp`, `gfx_svg_images.cpp`) and hands over a pair of functions, so a program that doesn't name one doesn't link its decoders. `enable_embedded_raster_fonts()` is a third (`gfx_svg_raster_fonts.cpp`). A small program linked at -Os for a Cortex-M4: 107 KB, fonts 10 KB more, raster fonts 8, images 27 (14 of that is drawing them tilted or skewed: leave out `draw_through()` if it's ever too much).
- **Both are unpacked whole** into the `embed_allocator` (third constructor argument, for PSRAM) as they were in the file (a jpg stays a jpg), by doubling, then trimmed. They're kept until `deinitialize()`, and later draws **jump over their base64 in the file** (`tape::jump`), so drawing in strips doesn't read it each time. Working memory for a decode is the ordinary allocator's.
- **Fonts:** `detect_font()` (new, `gfx_font.hpp`) says what one is, whatever the file calls it; only TrueType and OpenType have outlines, so others are skipped. `fallback_font()` is for text whose font isn't there.
- **Raster fonts** go anywhere a font with outlines does: `fallback_font(font)`, and .fon, .fnt and .vlw in `@font-face`. A glyph is a mask on whatever paints it: the sink's `mask(vector_mask, paint)` has the renderer multiply coverage by it, so gradients and clips needed nothing new. It's rendered when it's placed, at the size it comes to on the destination, so the font does the resizing; upright, it's on whole pixels, as `draw::text()` has it, and otherwise it's sampled bilinearly. No strokes. font-size is the cell's height, as in all of gfx, where CSS means the em: raster decoders don't give one, so the text comes out a little smaller than a vector font's would. A glyph is read again for each draw: there's no glyph cache here.
- **Images:** png and jpg, streamed at the size they're drawn, with preserveAspectRatio, clips, opacity and quarter turns. At any other angle, or skewed, one is sampled in strips by the same code `draw::image` uses (`image_strips`, `image_strip_context`), through `vector_picture::draw_through()`, which only what has pictures links. A damaged one shows as far as it goes and isn't an error.
- **clipPath:** kept as one geometry, like a gradient. An upright rectangle (which exporters wrap everything in) is only a smaller clip rectangle, at whole pixels. **Clips don't nest** (decided with the user, for now): the innermost counts, and a shape inside an app's own `clip_to()` is `not_supported`. A clip's shapes share the first one's transform; objectBoundingBox ones are ignored.
- **use** reads its element again from the file, with a reader of its own (about 1 KB of heap each level, 8 levels at most, 10,000 uses in a draw). The first draw of a file with a `use` goes over it twice more, once for what they name and once for where that is, so targets can come later. Only those are remembered, 40 bytes each, until `deinitialize()`.

**The sink has four new calls,** which tvg never makes: `clip(geometry, rule)`, `mask(vector_mask, paint)`, `picture(vector_picture, from, to, opacity)`, and `transform(matrix, doublings)`, for the shapes, gradients and strokes after it. Strokes needed it: a pen is stretched as its shape is.

**`shape_renderer`:** a picture drawn small cuts its curves coarser to match (`basic_geometry_view::tolerance_raw()`), and a gradient that runs straight up or down is one color a row (`gradient_context::level()`). Both help tvg too.

**Checked against Chrome** (headless, screenshots) on twelve files: only edges' anti-aliasing differs, mean under 0.9 of 255. **Against 2.x, desktop:** `harbor.svg` about 1.4x as fast, `dial.svg` at 8x about even or a little better, and at 24x24 somewhat slower (small strokes, the known weak spot). Heap 8 to 23 KB (2.x: 16 to 44), stack 2.6 KB (2.x: 3.3). Parsing is about 65 of harbor's 400 us.
**Flash:** 39 KB at -Os for a Cortex-M4, some of it shared with whatever else draws geometries.

**Benches:** `BENCH_CSV_LIVE` (on in `embedded_bench/src/main.cpp`) prints each result as its CSV line and keeps none, so nothing's dumped at the end.

**Tests:** `test_svg.cpp`; 4,000 damaged files and every allocation failing in turn, under ASan and UBSan. `out/font_shadow.bmp` is the drop shadow on a vector font that was asked for; `out/svg.bmp` the svg one.

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `-Wconversion -Wsign-conversion` with `GFX_STRICT` on gcc and clang, a header of Arduino's macros (`word()` was one), Cortex-M4 and M0 builds, all eleven AVR programs (which clears session 24's), the desktop benches. **Not checked:** MSVC, xtensa, PlatformIO, hardware, `run.ps1` (edited for htcw_ml, never run).

### API changes (session 25, from the notes)

- **Decoders work alike:** `stream_decoder` (`gfx_core.hpp`) is the base of every one, fonts and images, with `initialize()`, `initialized()` and `deinitialize()`; then a kind says what's in its file, and **`decode()`** gives one thing of it (it was `read()` for a raster font's glyph and `outline()` for a vector one's). Sinks are named for what they take: `vector_outline_sink` (was `outline_sink`), `raster_image_sink` (was `image_sink`), `vector_image_sink`. A raster font's `decode()` still fills a buffer and doesn't push to a sink: a glyph is small, its size is known, and what asks for it wants a window of it. Flash didn't change by a byte.
- **`draw::text` may overhang its rectangle,** and says so (decided with the user); `fast_text` cuts it off. Pass the rectangle as the clip.
- **Rotations** are `none`, `rotate90`, `rotate180`, `rotate270`, `mirror`, `mirror_rotate90`, `mirror_rotate180`, `mirror_rotate270`. No aliases: 3.0 isn't out.
- **`gfx::draw` is only what draws.** `clip_to`, `transform`, `stroke`, `image_size` and `flatten_edges` (was `flatten`) are in `gfx`, and so is `shadow_dirty_rect` (was `draw::shadow_bounds`): what to redraw when a shadow changes.
- **Answered, nothing to change:** every draw that takes a path takes a `coord_path`, which any pathx (spath16, pathf, pathfx, PROGMEM...) converts to by itself, with nothing copied. The `fast_` ones take int16 only. Every `fast_` draw has a first-class one but `fast_point`. `shadow()` takes any edge source, so any shape. The sink has both fill and stroke so that an outline never has to be built and kept.
- Older sections of this file use the old names.

**Next: Espmon** in both benches (the note at the top; the user means to do it in session 26), then the performance slip in lines, then WOFF. The session 25 notes are all done. Build on MSVC and PlatformIO first if that hasn't happened: nothing since session 24 has been, and session 25 touched nearly every header.

## Session 26: faster

**Measuring.** `bench/qemu/run.sh` runs either bench as Cortex-M7 code (-O2) in QEMU and counts instructions: no board, no noise. Against the Teensy 4.1's own table its gfx2/gfx3 ratios correlate at 0.96, the S3's at 0.90. All the figures below are from it unless they say otherwise. **No device has run this session's code yet.**

**gfx 2.x stores 565 big endian** (the user confirmed it), and the benches gave gfx3 native order. `espmon_bench` joins 2.x with gfx3's big endian. It turns out not to matter: the blenders key on stored values, so the swap is within a few percent.

**Espmon** (`espmon_bench/`, see its README), 2.x's instructions over gfx3's:

| | before | now | heap before | now |
| --- | --- | --- | --- | --- |
| screen empty | 1.05x | 1.39x | 12.4 KB | 11.6 KB |
| screen full | 2.71x | 3.17x | 109 KB | 22 KB |
| screen scroll | 1.56x | 2.08x | 7.3 KB | 7.9 KB |
| full screen graph, empty | 0.91x | 1.42x | 0 | 0 |
| full screen graph, full | 3.42x | 4.18x | 137 KB | 12 KB |
| full screen graph, scroll | 1.50x | 1.89x | 11 KB | 1 KB |

**All head to head cases:** 150 of 156 at least level with 2.x (136 before), median 2.0x (1.59x).

**What changed:**
- **`mem_blender`** (`gfx_draw_common.hpp`): one color blended into pixels in memory, the same values as `blend_row()`. Three things are built on it. `GFX_NO_DIRECT_ROWS` leaves them out, for flash (AVR's default).
  - `solid_span_renderer::row()`: a dense row straight into the destination, with no span buffer and no calls between. Areas up to 32 columns take a plain loop over their pixels: for small shapes it was the work per row, not the setup, that cost (setup is 16% of the r8 circle).
  - `blend_cov_rect()`: a whole glyph or icon at once. Cached text is 1.4x to 1.8x what 2.x does.
  - `paint_span_renderer::easy_run()`: a gradient straight down is a fill a row, and one straight across copies the row above.
- **The edge list says how much memory it wants** (it goes on counting past what fits), so a growable cache is asked for that and not for a band of cells. On a Core2 the old request went to PSRAM.
- **Edge bands** (`raster_run_edge_bands`): a shape whose edges don't fit is swept a few rows at a time, not re-walked for every dense band. It gives up early when long edges make that pointless.
- **Inner joins** take one edge, not two through the vertex, where both segments are at least half a width long and the turn is 90 degrees or less. The one change to pixels: a few along the insides of curves and corners (38 in Espmon's graph), by a tenth or less mostly and a fifth at most. One AVR hash changed with it.
- **`text_layout::layout_visible()`** (new, virtual, `layout()` by default): lines that don't show aren't placed. Drawing a paragraph in strips costs 26% over drawing it whole (2.x: 42%).
- **Layouts** read ASCII without asking the encoder (utf8 and latin1 only), and the kerning cache holds 3 pairs a slot in less memory.
- **`fill_words()`**: fills are `memset()` where a byte repeats and eight words a turn where not.
- **Formats:** fast paths take channels in any order. New: argb and bgra 8888, xrgb, bgr888, rgb666, bgr565, and gray and mono of 1, 2 and 4 bits (`blend_bits`). Per format, 2x to 5x on what had been going through `point()`.

**Tried and dropped:** gradient tables filled as entries are needed (the test per pixel cost big gradients 8%, and saved small ones 6%); a `linear_gradient` for Espmon's gradient bar (the scrolling frame took 20% more than with a few dozen small fills).

**Costs:** about 5.7 KB of flash for a small UI's draws at -Os (32.1 to 37.9 KB on an M7), 3.5 KB of it `GFX_NO_DIRECT_ROWS`'s. The Teensy bench takes the same number of RAM1 blocks. A 24x24 tvg icon is 6% slower (in 3.7 KB, not 6). `rasterize(text_edges(...))` of a whole paragraph in a 32 KB cache is 7% slower.

**Still behind 2.x:** a 32 point polyline with no cache and no heap (0.20x), a small arc the same way (0.85x), the 200x150 ellipse outline (0.82x), the quarter arc outline (0.66x: 2.x does it in float), the 24x24 svg (0.95x), and reading a png's size. On the PC, the short line and the r8 circle too (about 0.8x).

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `GFX_NO_DIRECT_ROWS`, `-m32`, gcc and clang (`-Wpedantic`) `-Wconversion -Wsign-conversion` (nothing from gfx), the eleven AVR programs, and the Espmon bench and both of gfx3's linked for a Teensy 4.1. ASan/UBSan over all the tests. Not checked: MSVC, xtensa, PlatformIO, hardware.

## Session 27: thin lines, smaller text, and the Core2

The user ran the devices on session 26 (the `_new.md` files) and asked about two things: the no-cache polyline at a quarter of 2.x's speed (Core2, S3, and the Teensy at 0.15x), and the Teensy gaining less than hoped. Figures are QEMU's M7 instructions unless they say otherwise. **No device has run this session's code yet.** No public API changed.

**The polyline.** With no cache a draw has 512 bytes of stack. A dense row 300 pixels wide takes 1.2 KB, so the stroke went through cells, in tiles, and was made again 154 times. 2.x's "no cache" run takes 1.3 KB of heap for itself, and even with that much gfx3 would have been at 0.42x.

**`stroke_thin`** (`gfx_draw_stroke.hpp`): a line or a round-joined polyline up to 8 pixels wide, by each pixel's distance to the segments, a row of coverage bytes at a time. No edges, about 1 KB of stack in all. `GFX_NO_THIN_LINES` leaves it out.
- `stroke_thin::suits()` decides. Single lines: up to 4 wide, and not level or upright (the rasterizer is quicker at those). Polylines: when the cache can't hold the edge list, or there are more than 40 segments. No dashes, square caps, transforms or clip shapes: those go by edges.
- Distances are stepped from the segment's own start, so strips and clips give the same pixels (tested).
- Against the edges the coverage is within 3% over 400 random strokes. The most it's off is in the crotch where two strokes meet. A hairline that doubles back is truer than by its edges, which draw it over itself.

| | 2.x over gfx3, before | now |
| --- | --- | --- |
| polyline 32pt w3, strip, no cache | 0.20x | 1.40x |
| polyline 32pt w3, 320x240, no cache | 1.07x | 1.38x |
| line w3 20x6 | 1.0x | 1.6x |
| line w1 300x40, no cache | 3.3x | 8.3x |
| line w1 290x190 | 12.6x | 16.3x |

**Flash** (a small UI for the ESP32, -Os, Espressif's gcc 12.2): 36.1 KB before session 26, 42.4 after it, 37.6 now, 1.9 of it the thin lines. What was saved: one copy of the edge splitter for dense rows and bands (`raster_has_rows`), and `fast_text_draw` sending glyphs straight to `blend_cov_rect()`, with the color converted once a string. Cached text takes 7% to 18% fewer instructions too. Uncached turned text (r90) takes 28% more, since it goes a pixel at a time now: the glyph cache keeps glyphs turned, so cached it doesn't.

**Core2 text is slower for the flash cache, almost certainly, not the code.** By the reports in git, cached 8-bit text went up twice, only on the Core2: by 9% to 55% at 279973a ("feature complete"), which changed nothing but names in the text path, and again with session 26. The S3 ran the same code at 1.00x and then 0.76x. The Core2's board file has flash at 40 MHz DIO (the S3's: 80 MHz QIO), and one 32 KB cache holds the code, the constants and the PSRAM's data. As the library grows, hot functions land on the same cache lines, and every miss costs several microseconds. Other things on the Core2 move by 1.3x to 2x between builds in the same way (the r8 circle, uncached .fon). So compare Core2 runs with that in mind, and check against the S3 before looking for a slow line of code. To prove it: `board_build.f_flash = 80000000L` in the Core2's env.
- `-mfix-esp32-psram-cache-issue` isn't it: it adds one `memw` per pixel written, in every version.
- Putting the hot loops in internal RAM isn't open to templates: gcc ignores a section attribute on them (tested).

**`fill_words()`** is a plain loop for MSVC, which makes vector stores of that and, it's thought, not of eight stores a turn (the PC's 200x150 fill went from 1.6 to 4.5 us). Not built or timed on MSVC here. gcc is quicker with the eight.

**Still behind 2.x:** the small arc with no cache (0.85x), the 200x150 ellipse outline (0.82x), the quarter arc outline (0.66x), the 24x24 svg (0.95x), and reading a png's size.

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `GFX_NO_DIRECT_ROWS`, `-m32`, ASan/UBSan, gcc and clang `-Wconversion -Wsign-conversion` on the strokes (nothing from gfx), the eleven AVR programs, the Teensy 4.1 bench linked, and a small UI compiled for the ESP32. Not checked: PlatformIO, hardware. The user built it with MSVC, which gave C4702 (code after an `if constexpr` that returns): fixed with an `else`, to be confirmed.

## Session 28: LVGL compared, dashes without the memory

- **`bench_lvgl_cmp/`**: LVGL 9.6.1 and gfx3 drawing the same 42 cases in one program, on the Teensy 4.1, Core2 and S3 (see its README). It hasn't been on hardware or through PlatformIO yet. `cortex_m7_instructions.md` is QEMU's count.
- **Dashed strokes** go by distance (`stroke_thin`) where their edges would take over 48 KB or more than the cache can have, and for round-capped dashed lines always. The bench's 32 point zigzag took 122.9 KB, and now takes none: 0.87x the instructions with a cache, 0.19x without. Not for closed shapes, wide strokes (over 8), over 40 segments, miter or bevel joins, or dots under 3 wide: those take what they did. Solid lines are compiled apart (`Dashed`), so they cost what they did.
- **A surface that hangs off its target's top or left** ended every anti-aliased draw with `invalid_argument` at the first row off it. `draw_clip()` crops to `reachable_bounds()` now (`aa_surface_off_target`).
- **PNG `initialize()`** reads the signature, IHDR and next chunk's header at once: 729 instructions to 344. The ESP32s took far longer than that accounts for (5500 cycles on the Core2), and why isn't known.

What LVGL was well ahead at, and what was done about it. All by QEMU's instructions, LVGL over gfx3 (above 1 gfx3 is faster). Same pixels as before, by every route: the tests hold them to that.

- **Straight sides** (`sides()`, `raster_squeeze` in `gfx_draw_raster.hpp`): a rounded rectangle, filled or outlined, says which of its rows are all alike. Those rows are cut out, one is kept and drawn as rectangles (`f_rect`), and only the ends are rasterized. A window inside a big one: 0.12x to 1.57x. Rows only: squeezing columns too made small shapes slower. `GFX_NO_SQUEEZE` leaves it out, and `GFX_RASTER_SMALL` (AVR) does by itself.
- **Level and upright lines** (`stroke_bar`): butt and square caps, dashed or not, are drawn as rectangles. Dashed level line: 0.06x to 0.59x.
- **Polylines in a small window**: `stroke_thin` lists the segments that reach the area first. 101 points in a 48x48 window: 0.54x to 2.6x.
- **Blending one color over rgb565** (`mem_blender<..., blend_rgb565>::put_run`): the color times its alpha is worked out once a run, so a pixel is one multiply, two pixels a load and store, and a background that goes on is reused. 100x40 at 50%: 50.1 k to 16.2 k (LVGL 31.1 k). It was slower than LVGL's on a busy background too, and isn't now (80 k to 133 k), but on one in 3 pixel bands it's 0.92x.
- **argb8888 over rgb565** (`gfx_draw_copy.hpp`): a loop of its own. 0.83x to 0.90x.
- **Gradients**: level and upright ones don't make the 256 color table where the renderer takes rows, and short ones (under 32 pixels) are level or upright under any matrix. Screen: 0.41x to 0.62x.
- **Bilinear textures** (`texture_context::bilinear_rows`): columns are kept from pixel to pixel. Exactly what it was. 3x: 0.23x to 0.86x.
- Size: the whole of `bench/` is 17.8 KB more on the M7 (704 KB to 722 KB), and the AVR programs 100 to 650 bytes each.
- **LVGL still leads at:** circles, rings and small arcs (0.43x to 0.70x), small rounded rectangles and pills (0.6x), small upright gradients (0.49x), turned pictures (0.49x, though that isn't the same filter), and text with no glyph cache (about 0.5x). And at shadows if its shadow cache is on (0.3x to 0.76x). It's off by default.
- **A window wholly inside an ellipse** (`covers()`, asked by `rasterize()`): a rectangle, with no edges walked. 48x48 inside a circle of radius 70: 28.3 k to 1.8 k. The test is on the window's furthest corner, with a pixel to spare, so it only works for a convex shape. Any source can have a `covers()`. A window with an edge in it gains nothing from an inner rectangle: rows already go in as runs, and it's their ends that cost. Not for arcs, polygons or paths, or under a matrix.
- **The Teensy 4.1 bench outgrew RAM1 again** (the user's build of `gfx3-teensy41`: 428,632 bytes of code, 5,856 over). The `dither` group is in `gfx3-teensy41-images` now. Linked here: 410,888 to 383,688 bytes, and the images build 332,040 to 379,784 (the user's toolchain gave about 18 KB more for the first). Moving `fmt` too puts 99 KB on the images build, not 48.
- **Next: a shadow cache**, as an object of its own (`shadow_cache`, not in `draw_cache`: the user's choice). It keeps the blurred alpha of a corner, by size, radii, blur and spread.
- **MSVC:** the user's build gave C2131 in `bilinear_rows()` (an array sized by a constexpr local in a lambda: see Gotchas). Fixed, along with a C4702 it would have given next. To be confirmed.
- **Not tried:** hardware and PlatformIO, for any of session 28.

## Session 29: REVIEW.md

Everything on the list was done or answered. **gfx needs htcw_io 2.1.0** now (pinned in `gfx/CMakeLists.txt` and `library.json`), for the code pages: the user publishes it. To build before that: `-DFETCHCONTENT_SOURCE_DIR_HTCW_IO=<patched htcw_io>`. Older sections of this file use the old names.

**Renamed:** `pixel_format` (was `image_pixels`) and `format()` (was `pixels()`); the file's kind from an auto decoder is `file_format()`. `surface::target_bounds()` (was `rect()`). Float types end in r: `pointr`, `sizer`, `rectr`, `pathr` and the rest (was `pointf`...), `raster_xformr`, `geometry_arcr`. A transform parameter is `xform`. Out arguments start with `out_`, and `in_out_` is only for a value that goes in and comes back changed. `measure()`'s `out_size` is `out_font_size`. `font::render_with()` is an overload of `render()`.

**Changed:**
- **Spans are in pixels.** `gfx_span`, `gfx_cspan` and `gfx_pspan` have a `length` in pixels and a `bit_offset`, so every bitmap has them, whatever its pixels' size. Check `pixel_type::byte_aligned` before treating one as bytes. `buffer()` and `cbuffer()` give all of a bitmap's memory in bytes, as `gfx_buffer` and `gfx_cbuffer`. The length is 16 bits, which keeps a span at 8 bytes on a 32-bit chip. The sub-byte paths go through spans, so surfaces have them too: a fill or copy over a 1 or 4-bit surface is 3x to 110x as fast on the PC. Everything else: within 4% (faster) and 2% (slower) of what it was in QEMU, median 1.00, but 1-bit text at 5% slower.
- **`clear(bool release = false)`** on `basic_geometry`, `edge_list`, `font_glyph_cache` and `text_layout_cache`; their `release()` is gone. `draw_cache` and the arenas keep theirs: they have nothing to clear.
- **Gradients take points**, not x and y. Geometries and matrices take either.
- **`stream_decoder` is gone.** `image_decoder` and `font_decoder` each declare `initialize()`, `initialized()` and `deinitialize()`.
- **`auto_image_decoder` reads all four kinds,** so it's an `image_decoder` and links them all. The old one, png and jpg only, is `auto_raster_image_decoder`. `image_decoder` has `raster()` and `vector()`.
- **`image::open(stream, &img)`** fills in an `any_image`, which owns the decoder it made. `image::open(decoder, &img)` uses yours.
- **`svg_image_decoder::skip_unreadable(true)`** leaves out attributes that can't be read. (Elements it doesn't know were always passed over.)
- **`color<>` takes a draw target**, constexpr where the palette's type says its colors. `color_for(target, color)` is for the rest.
- **Dithering onto hsv, hsl, cmyk, yuv, ycbcr and rgbw** mixes whole pixels, as it does for palettes. It had dithered hsl's L as if it were a gray, and the others not at all or a channel at a time.
- **Shadows:** `shadow_style::like_lvgl()` and `shadow_edge::whole`. Measured against LVGL 9.6.1: a blur of 5/16 of its `shadow_width` (the best is from 0.23 to 0.37, by width), and it never draws a shadow under the box.
- **`filled_path()` takes any edge source.** `path()` can't: a stroke needs contours, which are gone once they're edges.
- **The code pages** are `text_encoding::cp437` and `cp1252`, in htcw_io.
- Also: `_v` for every trait, `rgb_pixel_be<16>` and the like, a `raster_font` over a pointer and a count.

**Answered, nothing to change:** `copy()` calls `copy_raster()` by itself. `transform()` takes any edge source and gives one. C++17 can't have a `size16` as a template argument. One `draw_cache` does for a whole application. `inflate_reader` with `zlib = false` reads a zip's entries (tested): a zip reader still needs the directory and a CRC-32. `glyf` is the TrueType table's tag.

**`tests/doc_lint.py`** (needs doxygen) lists what's public and undocumented: nothing, now. An override has its own copy of the comment, as editors don't show the base's.

**Checked:** release, PROGMEM emulate, `GFX_NO_FLOATING_POINT`, `GFX_NO_DIRECT_ROWS`, `-m32`, ASan/UBSan, `-Wconversion -Wsign-conversion -Wpedantic` with `GFX_STRICT` on gcc and clang, Arduino's macros, a Cortex-M0 build with a long `int32_t`, the eleven AVR programs, and that every bench compiles. The library is 0.4 KB bigger at -Os on a Cortex-M4 (of 209). Not checked: MSVC, xtensa, PlatformIO, hardware, `run.ps1`.

## Session 30: a clip on surfaces, small round shapes, rectangles, and uix 2

- **`uix/`** is uix 2: the package and a test harness so far. Its plan is `uix 2.0 plan.md`.
- **`surface` has a clip**, `surface(target, rect, clip)`: a second rectangle in the target's coordinates. For uix, so that a control in a panel stops at the panel, with one surface type at any depth. Docs: `draw_targets.md` 2.4, `clipping.md` 7.4, and the picture `surfaces.png`.
- **Small round shapes** (`raster_mirror` in `gfx_draw_raster.hpp`): a rounded rectangle, ellipse, or outline of either, with corners up to 40 pixels, is rasterized as its top left quarter in dense rows, and each row is drawn with its images across and below. `raster_sink_ref::quarters` tells a source which corners' chords to give. In QEMU's instructions, no cache, before and after (LVGL):

  | | before | after | LVGL |
  | --- | --- | --- | --- |
  | rrect 100x40 r8 | 28.7 k | 14.2 k | 16.7 k |
  | pill 50x24 | 31.3 k | 15.2 k | 18.0 k |
  | circle r8 | 18.2 k | 9.7 k | 11.6 k |
  | circle r20 | 49.2 k | 23.6 k | 27.3 k |
  | border 100x40 r8 w2 | 39.2 k | 16.8 k | 29.1 k |
  | ring r20 w3 | 77.7 k | 30.6 k | 31.6 k |

  The small ones take no heap now, and 230 to 850 bytes more stack. About 2 KB of flash, and 0.5 KB for each destination and color type. `GFX_NO_MIRROR` leaves it out, and `GFX_RASTER_SMALL` does by itself. Upright gradients in small shapes are still behind LVGL's (0.75x).
- **Pixels can be a step or two of 255 off** what they were, in about a third of 100,000 random shapes (a few pixels of each). Across, an edge's image is exact. Upside down it can round the other way, as edges are cut into rows from their upper end. (Taking both ends from the shape was exact, and about 30% slower. The user chose the image.) So a shape drawn by two routes (a transform, a clip shape, a window that cuts it upright) can differ that much, and the tests that compare routes use `test_near.hpp`. Horizontal strips still match exactly.
- **Whole-pixel rectangles** (`raster_square`): `filled_rectangle` and mitered `rectangle` outlines on whole pixels are one or four fills, clipped or not and in any paint. A 1 pixel outline: 578 to 56 ns on the desktop for 4x4, 1037 to about 125 for 60x60. Not under `GFX_RASTER_SMALL`: the AVR paint program has no room for it.
- **Would edges that know they're curves help?** (The user's question.) They're lines by the time the rasterizer sees them. In the 100x40 r8 case, making the chords and cutting them into rows is 23% of what's left, so a curve that cost nothing would save that much, and a real one perhaps half of it. Every sink, transform, clip and stroke would have to know about them. Not worth it now.
- **On the boards** (the user's runs, Dec 23; `*_lvgl_gfx3_bench_new.md`). gfx3 before and after, then LVGL, with caches:

  | | Core2 | S3 | Teensy 4.1 |
  | --- | --- | --- | --- |
  | rrect 100x40 r8 | 338 to 197 us (145) | 303 to 85 us (101) | 44 to 25 us (34) |
  | circle r20 | 375 to 224 us (231) | 258 to 141 us (165) | 78 to 41 us (62) |
  | border 100x40 r8 w2 | 409 to 194 us (286) | 341 to 109 us (183) | 55 to 27 us (66) |
  | strip group against LVGL, mean | 1.25x | 1.27x | 1.48x |

  - **Still behind LVGL:** the 100x40 r8 rrect on the Core2 (0.74x). Upright gradients in small shapes (0.59x to 0.81x). **A 48x48 window on a big rounded rectangle's corner: 0.38x on the Core2 and 0.63x on the S3.** That one is what redrawing a dirty area is, so uix needs it. `raster_mirror` won't take a window narrower than the shape: it could draw just the corner that shows. Arcs on the ESP32s (about 0.5x).
  - **Tiny draws got slower on the Core2** by about 6 us: rect 4x4 from 3.7 to 10 us, and to 6.9 in the cache column, which runs the same code. A 1 pixel level line, whose code didn't change, went from 3.4 to 9.7. So it looks like the flash cache rather than the work, but that isn't confirmed. The Teensy is 5 to 7% slower at shapes this didn't touch (lines, arcs, big circles), and QEMU's counts for those are within 1.5%, so that's probably how the code is laid out. Not confirmed either.

## Can it scroll? (session 31)

The user wants scrolling proven before the serious uix work, and gfx3 tested against LVGL with raster and vector fonts.

- **`bench_lvgl_cmp` has scroll groups:** two lists (settings rows, and cards with a border, an alpha picture, two lines of text and a switch), redrawn whole each frame and 5 pixels further each time, in five strips and into a whole bitmap. Each with gfx3's raster font and with TrueType outlines. LVGL draws its raster font in both.
- **Gradients that are level along a row keep the row's color** (`paint_span_renderer::find_row`), where each piece of a row worked it out again, and are drawn mirrored like solid colors.
- **`raster_mirror` takes windows narrower than the shape.** It works out only the columns that show, and hands the renderer the part of the row that's in sight (`raster_mirrored_row`, `cropped()`). Whole rows still go by `mirrored()`: one function for both cost whole shapes 5 to 10%.

Cortex-M7 instructions in QEMU, with caches (before, now, LVGL):

| | before | now | LVGL |
| --- | ---: | ---: | ---: |
| strip: rrect 100x40 r8 vertical gradient | 36.6 k | 25.2 k | 27.2 k |
| strips: rrect 200x150 r16 vertical gradient | 127.5 k | 104.9 k | 182.0 k |
| corner: rrect 200x150 r16 vertical gradient | 39.4 k | 27.6 k | 34.1 k |
| corner: rrect 200x150 r16 50% | 22.0 k | 21.1 k | 27.0 k |
| corner: rrect 200x150 r16 | 18.5 k | 18.4 k | 14.6 k |
| strip: rrect 100x40 r8 | 14.3 k | 14.5 k | 16.7 k |
| scroll: settings list | 694.3 k | 694.2 k | 698.8 k |
| scroll: settings list (gfx3 vector font) | 791.7 k | 791.7 k | 698.8 k |
| scroll: cards | 984.6 k | 990.2 k | 1056.8 k |
| scroll: cards (gfx3 vector font) | 1039.0 k | 1044.4 k | 1056.8 k |

- **The solid corner window is no better in instructions.** The Core2 took about 4 cycles for each of those, and about 2 for most cases, so the time was going somewhere a count doesn't show (flash cache misses, probably). The new path is different code, so it may do better or not: **only the boards can say.** If it doesn't, the next thing to try is keeping small corners' coverage between draws, as LVGL does with its circle cache. A list's rows all have the same corners.
- **A vector glyph costs about 27 k instructions the first time**, and about 3 k from the glyph cache. Without a cache, vector text can't scroll.
- What's left in a scroll frame is mostly blending: half of the settings list is glyph pixels, and the picture is the biggest thing in the cards. Neither loop has slack that I could see.
- **The vector font cases overflowed a Teensy's RAM1** (its code, and constants that aren't PROGMEM, are there, and code takes it 32 KB at a time). LVGL's pool went from 48 to 24 KB (it uses about 10 at most) and its unused Montserrat font was left out: 38 KB back, and nothing that's timed moved. QEMU's counts are the same. Linked against Teensy's own core and linker script with GCC 13, it now has room for one more 32 KB block of code than it needs. If it fills up again, make the vector font cases a project of their own.
- **On the boards** (Dec 24), a frame in strips with caches, against LVGL: settings list 6.5 ms (6.5) on the Core2, 4.8 (5.5) on the S3 and 1.2 (1.5) on the Teensy. Cards 11.9 (12.6), 10.9 (10.7) and 1.5 (2.0). With the vector font, 0.86x to 1.27x. So it scrolls as well as LVGL. The big rounded rectangle's corner went from 316 to 153 us on the Core2 (LVGL 122), 145 to 128 on the S3 (91) and 35 to 32 on the Teensy (32).

## uix 2's display, and Espmon's panels (session 31)

- **`uix/src/uix_display.hpp`** is step 2 of the plan. `display_base` has the buffers, the dirty areas and the flushes, and no template. `display<PixelType>` paints, through a callback until there are controls. `dirty_rects` is a fixed list.
- **Its tests run it against simulated panels** (`uix/tests/src/sim_panel.hpp`) that notice a buffer drawn in while it's being read, two transfers at once, a badly aligned area, and a wrong picture: 1,700 random setups of mode, 1 to 3 buffers, size, alignment, how transfers finish and what changes when. Breaking the code four ways on purpose, the tests caught all four.
- **The plan's frame rates for 2 and 3 buffers** come out of the real code against a 60 Hz clock: 60 and 60, 30 and 50, 30 and 33.
- **`espmon_panels/`** is Espmon's screen on real panels through it, on ESP-IDF. It was built here with ESP-IDF 5.5 for all eight boards, but by CMake and not PlatformIO, and **it hasn't been run**.
- **Espmon at the four sizes**, in `espmon_bench`. Memory for the small ones: about 50 KB at 240x135 and 106 KB at 320x240, for the buffer, the graph and the caches (one buffer: a second is 6 or 15 KB more).
- **`htcw_esp_panel` tells an application about vsync, but with bounce buffers that isn't when a frame buffer is free.** See `espmon_panels/README.md`. The library could register `on_frame_buf_complete`.
- **The RGB panels jumped about, illegibly** (Dec 24). Espmon's firmware doesn't, on the same boards, so `espmon_panels` now does what it does: it draws on the core that has the panel's interrupt, with `SPIRAM_XIP_FROM_PSRAM`, and without `LCD_RGB_RESTART_IN_VSYNC` or bigger caches. It had been drawing in PSRAM on the other core, which is what Espressif's docs say makes the interrupt late and the picture shift. **Not confirmed on a board yet.** Whatever example uix gets for RGB panels has to do the same.
- **Still jumping after that**, by the user's report, on `htcw_esp_panel` 0.14.4 as well (it isn't known whether that was with the core change). `retro_clock` works, with fewer settings, though maybe from another version. ESP-IDF 6's `rgb_panel_draw_bitmap_2d` does an `esp_cache_msync` of all it's given, with bounce buffers too, in one critical section; 5.5's doesn't. So `espmon_panels` writes back 4 rows at a time and gives the driver 1 row. It also tests the panel alone first and counts slips. **Cause not known yet.**
- **The same thing happened with Espmon on Dec 16**, on the 4.3", in "Python pip uninstall error". The released build worked, and only `boards.json` differed in the one that didn't. The one that was given out that day had `LCD_RGB_RESTART_IN_VSYNC` on, and so did the first `espmon_panels`. It's the best suspect. (`espmon_panels` won't build with it on now.)
- **uix has controls** (`uix_control.hpp`): `control`, `panel` and `display.root()`, and **`label`** (`uix_label.hpp`), the user's design: `font_size(0)` fits the text to the control, `autosize(true)` with a size fits the control to the text, and `text_orientation` turns it. It draws with `fast_text` and the display's glyph cache, turned or not.
- **Events and touch** (`uix_input.hpp`): `event`, `on_event_callback()` and `pointer_input`. A contact belongs to what it came down on until it's lifted or cancelled, and what's hidden, disabled, taken out or destroyed gets a cancel (but one that's destroyed itself just goes). `release_delay()` is for controllers that lose a finger. Controllers' own contact numbers are used where the driver has them; `htcw_esp_panel` doesn't pass them on, so there it's the nearest.
- The RGB boards are steady with `LCD_RGB_RESTART_IN_VSYNC` off, once `sdkconfig.<env>` was deleted (the user, Dec 24). The leftover "1" beside "CPU" at 320x240 was the benchmark scene's, whose "100C" was wider than its box; not gfx's, and not in `espmon/espmon.hpp`.
- **On the boards** (the user, Dec 24): the Core2 and CYD keep up with their SPI bus (32 to 33 fps), in about 23 KB and 28 KB of heap. The 4.3" has about 10 fps in 38 KB, and it's never done better with anything. The 4" has 21 in 36 KB, and the P4 21 to 30 in 50 KB. All smooth.
- **The control suite**: see uix's README. `control_theme` is normal, pressed and disabled, found through `parent()`. An icon in a label or a button is type-erased (`helpers::any_icon`), so only the kinds that are used are linked. The user's rule for memory: the stack or the control if it fits, and an allocator when it makes sense to use the heap.
- **uix 1's codes had bugs, so these are new ones:** its EAN-13 read past a table when the check digit was 0, and its QR code overran 256 byte buffers above version 7 or so and never checked that the text fitted. The new ones were read back by zxing: 640 QR codes and 403 barcodes.
- `uix_demo/` is the controls, on a page that scrolls: a project of its own (the user was right that it had no business being a flag in another one). `espmon_panels/` was `uix_panels/`.
- **Scrolling** (`uix_scroll.hpp`): `scroll_area` is what `scroll_panel` and `list` share. `pointer_input` decides who has a moving contact, once it's gone `UIX_SCROLL_DISTANCE`: the innermost area with somewhere to go that way, unless something inside `holds()` it. That contact sends no more events, and no click. A `ticker` is called between frames and never in one, so that a frame's strips are all of one moment; animations can be built on it. Whether a finger had stopped goes by when it was last *seen*: touches are read as far apart as frames are, and a flick was taken for a stop at 10 fps.
- A graph's cache differs from drawing it from nothing in its two leftmost columns: the lines go on out of it, rather than start there.
- **`espmon/espmon.hpp` is Espmon's app on uix 2**, with the public functions it had. `espmon_panels` drives it with made-up packets, in place of the benchmark's scene, whose sideways labels ran into the values at 320 pixels. Its text is measured to fit: the 80% in the old one was for measurements that were off. Partial, direct and whole redraws gave the same pixels for 190 or so packets each at 9 sizes.
- `espmon_panels` builds with ESP-IDF 6.1 as well for the three RGB boards. The P4 needs 5.5, as `htcw_esp_panel` 0.14.4 and `htcw_esp_lcd_st7703` 0.1.5 don't build with 6 for MIPI: `color_space`, `pixel_format` and `use_dma2d` are gone.
- `raster_sink_ref::quarters` has a default now. `gfx_vector_font.cpp` made one without it, so it was 0, for "no quarters". Nothing on that path looks at it.

## uix's API review, and its docs (session 32)

The user's review of uix, as far as they got without docs. Both libraries are unreleased, so all of this breaks things freely.

- **Member aliases that are types end in `_type`, in both, private and `helpers` too.** The self type is `type`, by the same rule (self is implied): they're there for the user, so keep them. The exceptions are the standard library's names: `iterator`, `const_iterator`, `reference`, `pointer`, `iterator_category`. **Alias templates aren't renamed** (`pixel::channel_by_name<>`, `channel_by_index<>`, `rebind_endian<>`): the rule is for what the user takes to be a hard type, and those are a way to get one. Public ones that changed: `pixel_channel::traits_type`, `gradient_base::stops_pointer_type`. Aliases inside functions (`using P = ...`) aren't members, and were left.
- **Iterators:** `forward_iterator_base` beside `random_access_iterator_base`, and both have `->` (a proxy holds the value where there's no element in memory). `range`, `array_view`, `progmem_array_view`, `coord_path` and the bitmap ranges have the usual members of a container. `range::size()` counts if it has to.
- **uix's containers:** `panel::controls()` returns a `control_collection`, a view that gives `control&`, and `add()`, `remove()` and `clear()` moved there from the panel as `push_back()`, `remove()` and `clear()`. The count is kept in `container_base`. `dirty_rects`, `graph::lines()`, `graph_line` (`add()` is `push_back()` now) and `list::items()` can be gone over too.
- **gfx's types have names in `uix`** (`uix_core.hpp`). Templates are brought in with a using-declaration and not an alias template, as C++17 can't work out arguments through one, and using both namespaces would be ambiguous. `color32` is gone: it's `uix_pixel`.
- **It costs nothing:** gfx's sources compile to the same bytes as before, and the AVR programs are the same size. uix's demo page draws the same pixels with 0.0007% more instructions, and a panel is a `size_t` bigger.
- **The web tools** (`gfx_web`) give none of the names that changed. What they generate for GFX 3 was compiled and run against both versions.
- **uix has docs**, without pictures so far. See `uix/NOTES.md`.

## A static heap, and uix's second review (session 33)

**gfx**

- **`heap_allocator`** (`gfx_memory.hpp`, `gfx_memory.cpp`): a TLSF heap over any buffer, with a `size_t` for each block and lists that are sized to the buffer (about 400 bytes for 64 KB on 32 bits). It's written for gfx, and isn't LVGL's copy. Where TLSF rounds a request up and refuses it, this looks through the list that the size itself is in, so all of an empty heap can be had in one block. 2 KB of flash on an M4.
- **`GFX_STATIC_HEAP=<bytes>`** makes one in static memory for `default_allocator()`, and **`GFX_DEFAULT_ALLOCATOR`** (new) replaces `default_allocator()` whatever else is defined. With either, gfx doesn't refer to `malloc`. `static_allocator()` and `static_heap()` are the heap itself. It has no lock until `GFX_STATIC_HEAP_LOCK()`/`UNLOCK()` are defined.
- The tests can be run on it: `GFX3_TEST_STATIC_HEAP` and `GFX3_TEST_OTHER_DEFAULT` in both test projects.
- Not tried on the real tools: the Kconfig settings (ESP-IDF's and Zephyr's), and `EXT_RAM_BSS_ATTR`.

**uix** (what each point of `UIX_REVIEW.md` came to. The ones that were only unclear in the docs are listed in `uix/NOTES.md`)

- **Renamed:** `orientation` is `uix_orientation`. `scroll_width()` and `scroll_height()` are `scroll_dimensions()`. A panel's and a label's `background_color()` is `background()`, as it's a paint. What's left with `background_color()` can only be a color.
- **`uix_paint`** is a color, a gradient that fits itself (as the plan had it), or a pointer to one of gfx's paints. `texture_paint` holds a bitmap with any pixel type. `in(bounds)` gives an `any_paint`, and controls take the color's own fast way when it's solid.
- **`box_style`** is a background, border, corners and shadow. `control_style` is one, with a foreground and an accent, and its `handle` is another. **Shadows are drawn by what a control's in** (`shadowed()`, `cast_shadow()`), and `invalidate()` with no area takes in the shadow of every state.
- **Themes** have `focused` and `hovered` as well. The first that applies: disabled, pressed, focused, hovered, normal.
- **Keys:** `key_source` is what `key_input` and `joypad_input` share. An event that nothing handles moves the focus. The focus only shows once a key's been used.
- **`gauge`**, apart from `knob`. `dial_control` is what they share.
- **No floating point in uix:** it builds and passes with `GFX_NO_FLOATING_POINT`. Public calls that take a number take gfx's `coord` or `angle`, so floats work where gfx has them. Scrolling is fixed point, and goes the same distances to within a pixel or so.
- **A freeze, from before this session:** taking a control out sends a `cancel`, and a handler could then put a panel into something that was on its way into it. The list went round, and painting never ended. `container_base::link()` looks again after each `unlink()` now. The random test only found it with clang, which works out a call's arguments in the other order: **run uix's tests with clang as well as gcc**. (CI does now.)
- **`list::items({"a", "b"})` doesn't compile any more.** It kept a pointer to the temporary array.
- `track_radius` in a style is for a switch's and a slider's track, apart from `radius`: a square handle needs it.
- **Flash, M4 at `-Os`,** for a label, a button, a slider and touch, with a TrueType font: 217.8 KB before, 252.4 now. Paints are 20.7 of that and shadows 11.4 (`UIX_NO_PAINTS`, `UIX_NO_SHADOWS`): without them it's 220.1.
- `uix_panels/` is gone: it was an old copy of what's in `espmon_panels/` and `uix_demo/`.

## WOFF and WOFF2 (planned; discussed at the end of session 20, nothing built)

For SVG's `@font-face`, where fonts arrive as base64 in the file. Order: images, then WOFF with them (it shares PNG's zlib), then WOFF2 when the SVG renderer needs it.

**Decided with the user:**
- **A converter, not a font decoder.** `woff_unpack` (names open) turns a .woff or .woff2 into an ordinary TTF/OTF, in memory from an allocator or into a stream (a file on an SD card, say). `ttf_font_decoder` then reads that as it does any font. A WOFF2 can't be read in place: all its tables are one Brotli stream, so there's no jumping to a glyph.
- **Memory comes from an `allocator&`, `default_allocator()` by default, as everywhere.** In practice it needs PSRAM or a desktop, and where the memory goes is the caller's choice. Without enough of it, it returns `out_of_memory`, cleanly.
- **Google's Brotli decoder (C, MIT) is acceptable as a dependency here, unless there's a flash or performance reason against it.** There is one: memory, below.
- **Opt-in:** nothing that doesn't unpack a WOFF2 may link Brotli's dictionary. Keep it in source files of its own.

**Measured** (google/brotli at 717514a, decoder and common only):
- **Flash (Cortex-M7, `-Os`):** 151 KB. The built-in dictionary is 123 KB of that, and the code and its tables 28 KB. The format lets any file refer to the dictionary, so it can't be left out. `BROTLI_EXTERNAL_DICTIONARY_DATA` with `BrotliSetDictionaryData()` lets it live elsewhere (a file loaded to PSRAM), if flash is tight.
- **RAM:** it decodes through a ring buffer of its own, a power of two at least as big as the output for a font, then copies out. While that buffer grows, the old and new ones are both held. This is on top of the output:

| font | .woff2 | as TTF/OTF | Brotli's output | decoder's own peak | its biggest block |
| --- | ---: | ---: | ---: | ---: | ---: |
| `Poppins-Regular.ttf` | 52 KB | 160 KB | 139 KB | 413 KB | 263 KB |
| `Inter-Regular.otf` | 169 KB | 605 KB | 605 KB | 1.53 MB | 1.05 MB |

So Inter takes about 2.1 MB at its peak to produce 605 KB: over half of a 4 MB PSRAM, in big contiguous blocks.

**Recommendation, to confirm with the user first:** a decoder of gfx's own that writes straight into the output buffer and uses that as its window. A WOFF2 says how big its output is, so the whole buffer can be allocated up front, and the ring buffer and the copy go away. What's left is the Huffman tables and context maps (tens of KB: an estimate, not measured). Take the dictionary and its transform table from Google's source as they are, with the MIT notice, and check the decoder against Google's on the desktop. If that turns out not to be worth writing, use Google's as it is: its `brotli_alloc_func`/`brotli_free_func` hooks fit an `allocator`, but free gets no size, so each block needs a small header to hold it.

**How it would go together:**
1. **Base64 as a stream:** a forward-only stream that decodes the `data:` URI as it's read. Brotli and zlib only read forward, so the compressed font never needs a buffer.
2. **Container:** the WOFF2 header and table directory (UIntBase128 lengths, known tags by number). A collection (`ttcf` flavor) can be `not_supported` at first.
3. **Decompress** into one allocation.
4. **Rebuild `glyf` and `loca`** from the transformed form (seven streams: contour counts, point counts, flags, coordinates, composites, boxes, instructions), and `hmtx` when its transform was used, which leaves out side bearings that equal xMin. CFF fonts skip this. Their tables only need padding to 4 bytes, so they can be spread out in place, from the last back, in a buffer of the final size.
5. **Write the table directory,** and free the scratch. TrueType fonts hold both the transformed data and the result for a while: about 300 KB for Poppins, plus the tables in 3.

**Checks to write:** fontTools makes .woff2 files (`flavor = "woff2"`, needs `pip install brotli`), so unpack every installed font and compare outlines, metrics and kerning with the original through `ttf_font_decoder`. Bytes won't match: WOFF2 doesn't keep them. Damaged files under ASan, with a limit on the size a file may claim. Test files: `test_fonts/` could take a .woff and a .woff2 of Poppins (OFL).

**Not known:** how common embedded fonts are in the SVGs the user cares about; whether any device SDK already carries Brotli, which would change the flash cost.

## Next steps

0. **Text, if wanted:** PE .fon files; a vertical (top to bottom) layout; fractional glyph positions in the glyph cache; GSUB ligatures.
0. **Rerun the devices, for session 27:** `embedded_bench` (the Core2 above all, then the Teensy 4.1 and the S3), the PC's fills on MSVC, and `espmon_bench` (never reported). Try the Core2 with 80 MHz flash (session 27). (`run.ps1` hasn't been run since session 26.)
0. **Decide:** whether the ellipse and quarter arc outlines are worth the flash of a tracer of their own (a few hundred bytes a destination type).
0. **Images (phase 9):** WOFF (`helpers::inflate_reader` is ready for it, and `gfx_svg_fonts.cpp` is where it goes), and later WOFF2 (see the section above). Rerun the devices for the `image` group and the stack column.
1. **Review session 13's API changes with the user**, then rebuild on MSVC (nothing since session 4 has been built there).
2. **Drop shadows:** done (session 22). Rerun the devices for the `shadow` group and the new ram column.
3. **Paint perf:** device runs of the paint cases, the focal radial above all (session 16 made it about 12x faster on desktop; the Core2 and S3 numbers predate it), and the first Teensy 4.1 run (`gfx2-teensy41`, `gfx3-teensy41`). The plain radial is 0.98x the canvas on the Core2, 0.54x on desktop. If the focal radial still loses on devices: entry tracking (as the plain radial does, testing t against an entry's bound with A t^2 - 2 B t + C instead of taking a root) is the next step.
4. **Icons and text:**
   - Icon follow-ups if wanted: bench cases in `bench/` (gfx2 `draw::icon` vs `fast_icon` at 8/4/1 bits); a mono/gray4 destination fast path (the `blend_tag` TODO); `draw::icon` taking a rotation without a matrix.
5. **Espmon on gfx3 + new UIX** (unchanged from before): port the graph and bar controls, then measure the whole frame on a device.
6. **Possible rasterizer perf work:** small shapes' per-call setup (short line, r8 circle, the 24x24 gradient rectangle); the per-row divides in `row()` on M0.

When convenient, not blocking:
- **Device runs of session 8:** the `aa` group's `filled path` cases on the Core2 and S3, with and without a cache.
- **Geometry follow-ups, if wanted:** SVG's "auto" rect radius is the parser's today; getting flattened points out into arrays isn't built.
- **Device runs:** `gfx2-esp01_1m` / `gfx3-esp01_1m` (never collated yet), and the S3 with PSRAM enabled (`board_build.arduino.memory_type = qio_opi`, `-DBOARD_HAS_PSRAM`) to confirm the scroll fix. Rerun the Core2 if its "new" run predates session 4.
- **Perf leftovers:** the ellipse outline and the 100x75 quarter arc (0.85x on desktop: `solid_writer`'s per-run overhead and the row loop; a midpoint-style outline would be the next step), and the Core2's `aa+cache` being slower than `aa` for the star (5.18 vs 4.09 ms in session 7: the heap cache is probably in PSRAM there).
- **AVR flash (session 17):** the first AVR program has 7.1 KB left (its shape-clip checks moved to the matrix program), the paint program 2.8 KB. New features go in new AVR programs, as sessions 7c-9 did.
- **gfx 2.x:** the fixes in `gfx2/` (the EGA PROGMEM read, running out of memory) aren't in the published library; `gfx2/CHANGES.md` lists them if a 2.11.10 is wanted.
- **htcw_io:** consider making `gfx::progmem_stream` an alias of 2.0.1's `io::progmem_stream`.
- **MSVC:** session 4's C4702 fixes and everything since haven't been built with MSVC. (htcw_io: see Session 18.) htcw_ml has been updated as well.

## draw::copy (session 3, round 5)

- **API:** `draw::copy(dst, location, src, src_rect = whole source, mode = copy_mode::blend, clip)` in `gfx_draw_copy.hpp`, 1:1 (mode before clip since session 7c, as in 2.x). Since session 13 it also takes clip shapes and transforms (see Session 13).
- **Decisions:** one call (not copy plus bitmap). Alpha sources blend by default; `copy_mode::replace` exists for restoring saved RGBA regions and for XRGB sources. No transparent color key. Scaling waits for the texture paint in 3b, with nearest/bilinear/bicubic samplers and a `draw::stretch` convenience.
- **Paths:**
  - `copy_from()` hook first, when nothing blends
  - same-type `memmove` rows (strides taken once), or bit rows for sub-byte bitmaps when memory doesn't overlap
  - convert rows, caching the last result only for palette conversions
  - blend per pixel through the `blend_*_px` helpers (shared with `blend_row`)
  - `point()` fallback
- **Overlap:** direction comes from span byte addresses, or from position when it's the same object.
- **Removed:** `bitmap::copy_to`, `surface::copy_to`, `helpers::copy_pixels`, `has_copy_to_v`.
- **Added:**
  - `has_copy_from_v`
  - `surface::copy_from` (pass-through, cropped to the target)
  - `surface::visible_bounds()`, which `draw::copy` uses to skip the part of a surface that hangs off its target
  - `bitmap_core::bit_offset()`
- **Conversion speed (all paths):**
  - 3-byte pixels load and store with shifts. `memcpy` into a temporary caused store-forwarding stalls and made 24-bit pixels about 2x slower everywhere.
  - Narrowing full-range channels keeps the top bits (`v >> (a - b)`).
  - Plain-channel same-model conversion builds the logical value without per-channel clamping.
  - `channel8()` on an 8-bit 0-255 channel is the value.
- **Desktop vs 2.x `draw::bitmap`:**
  - copies: 565 raw 1.4–2.8×, 888→565 3.7–6×, scrolls 1.3–2.2×, RGBA blend about 0.5–1.3× (noisy)
  - `convert` 2–4×

## Gotchas

- **MSVC compiles both branches of an `if constexpr`** in a non-template member of a class template. Guard type-dependent code with `if constexpr` inside the function body, or use always-valid indices.
- **MSVC C2131: `if constexpr` in a `[&]` lambda can't read a `constexpr` local** of the enclosing function ("read of a variable outside its lifetime", "see usage of 'this'"). Test the template parameter itself, or make it a static member. gcc and clang take either. The same goes for the size of an array in the lambda (`int a[channels]`: write `S::channels`).
- **MSVC C4101 on `$S3`:** a temporary MSVC makes for a bit-field aggregate built from a runtime value inside another initializer. Build it in a function.
- **MSVC C2660 / C2664 on a call that's right: a template's names are looked up again where it's instantiated** (its default, permissive mode). In `gfx::draw`, a class with the same name as a draw declared later has to be written `gfx::image`, not `image`. (Diagnosed from the log, not reproduced here.)
- **MSVC C4324 (padded due to alignment specifier):** any `alignas` that pads a class, even storage for an object built in place. Use a union of the types, which aligns itself.
- **MSVC C4702:** code after an `if constexpr` branch that always returns is "unreachable" in that instantiation. Put it in an `else`, or end with one shared return.
- **`fx_mul<Frac, uint32_t>` is a 64-bit multiply.** Use `fx_mul_narrow` when the product fits. Check hot paths with `arm-none-eabi-g++ -mcpu=cortex-m0 -Os -S` and grep for `__aeabi_lmul` / `uldivmod`.
- **Fold expressions:** don't pass a runtime counter (`i++`) to a constexpr helper; `-Os` won't fold it. Count a local down instead.
- **gcc's fortify check** follows pointer provenance through `base + (p - base)`. In the pool, the block is addressed by index.
- **MSVC C4146:** don't negate a value that might be unsigned, even in a branch that can't run. `math::abs`/`round_div` branch on `helpers::is_signed_v` with `if constexpr`.
- **Left shift of a negative value is undefined in C++17.** Multiply by `(1 << n)` instead; `fx_from_int`, `fx_rescale` and `fx_div` do.
- **MSVC treats `false` as a null pointer constant.** An overload taking a pointer where another takes a `bool` is viable for `false` there; with forwarding references elsewhere it can tie (C2666, session 15's `draw::icon` guard). Test such overload sets on gcc with a literal `0`, which converts to both everywhere.
- **Avoid the names `min`/`max` in headers:** Windows defines them as macros, and so does Teensy's `Arduino.h` (function-like: any `min(` or `max(` call breaks, `std::min(a, b)` included).
- **Arduino.h's macros take names from gfx's sources too** (htcw_io includes it): `degrees`, `radians`, `sq`, `bit`, `constrain`, `lowByte`, `PI`, `INPUT`, `DEFAULT`... A function of tvg's called `degrees()` broke the ESP32 build. A desktop build can find these: compile `gfx/source/*.cpp` with a header of those macros `-include`d.
- **`int32_t` is `long` on the ESP32s.** clang can check for it without a toolchain: `--target=arm-none-eabi -ffreestanding -fno-exceptions -nostdinc++ -DGFX_NO_STL -DIO_NO_FS`, `-U__INT32_TYPE__ -D__INT32_TYPE__=long` (and the unsigned one), and a folder of stub C headers.
- **gfx3's `bench_cases.hpp` goes before `gfx.hpp`:** it defines `GFX_DRAW_ALLOCATOR`, so draws' scratch memory is counted.
- **Most vexing parse:** `point16 p(uint16_t(x), uint16_t(y));` declares a function. Use braces.
- **Check warnings with a Release build.** gcc's `-Warray-bounds` and `-Wmaybe-uninitialized` only show up at -O2.
- **Commas inside `CHECK_EQ`** (`fx_mul<16, uint32_t>(...)`) split the macro arguments. Wrap that argument in parentheses.
- **Bitmaps never own memory.** Row alignment is a template parameter.
- **gcc 7 (AVR) rejects inline asm in any constexpr function body,** even in a discarded `if constexpr` branch. pgmspace reads are asm, so they live in non-constexpr helpers.
- **Functions behind `GFX_TABLE_CONSTEXPR` must stay `inline`** when they lose `constexpr`, or a second source file breaks the link.
- **Test the PROGMEM paths with `-DGFX3_TEST_PROGMEM_EMULATE=ON`** (its own build folder). In a normal desktop build the progmem types are the plain ones. For real AVR code, run `test_avr/run.sh` (needs gcc-avr, avr-libc, simavr).
- **`GFX_TABLE_AT` and `GFX_PROGMEM_ADDRESS` need the table's own name.** Through a pointer parameter they read the pointer. The emulated build catches it.
- **Don't put PROGMEM on inline variables.** Define flash tables once in a .cpp.
- **On AVR, `size_t` and `ptrdiff_t` are 16 bits.** Anything that counts pixels or bits, or measures iterator distance, uses `index_t` / `index_diff_t`. Also the AVR tests are overrunning flash and the tests may need to be split into multiple builds/runs/firmwares
- **Big generators templated on their sink multiply in flash.** Each sink type (the cells, the counting pass, a transform's mapper, a clip) instantiates its own copy. The stroke emitter was about 20 KB per copy on AVR. Type-erase the sink (`stroke_sink`, `stroke_pen_ref`) when the per-edge work dwarfs an indirect call.
- **Emit edges left to right within a row where you can.** The cell lists insert in O(1) from the row's hint only when the new cell is right of the last one touched. Order doesn't matter for correctness, so pick the cheap one.
- **Strokes skip what's outside the band, never what's outside the tile.** Edges left of a tile still add cover to its first column.
- **Clips are references (session 13).** A clip that may be null can't be passed as is: call the draw with `*clip` or without it (`test::with_clip` in the tests). A `const srect16*` or `nullptr` in the clip slot fails to compile, by design.
- **A transformed `draw::copy` takes `resample_mode` before the cache:** `copy(dst, loc, src, mode, m, resample_mode::automatic, cache, clip)`. Passing the cache straight after the matrix doesn't compile.
- **2.x's canvas samples textures nearest-neighbor.** Pair its texture benches with gfx3's `nearest`, not `bilinear`.
- **Doxygen checks:** its "parameters of member ... are not documented" warnings with `WARN_IF_DOC_ERROR` were false positives on overloaded templates here. Check the XML output instead (see Session 13).
- **`GFX_PAINT_SMALL` changes texture output** (rgba filtering instead of in place): AVR hashes are computed with it defined.
- **The user's preferences:**
  - C++17 only; `GFX_*` defines.
  - Doc comments on every public API.
  - Copy by default, with `_in_place` variants.
  - Stack is precious, and so is flash. Draw code allocates only through an `allocator`, and an app can always stop it (session 24).
  - No 64-bit divides on hot paths, and no 64-bit multiplies either where 32 bits will do: both are slow on the ESP32s (Xtensa) as well as the Cortex-M0. Check with an M0 `-Os` build: `__aeabi_lmul`/`uldivmod`/`ldivmod` calls show where 64-bit math remains.
  - Platform-agnostic public API (see Session 4).
  - Ask clarifying questions before big changes.
