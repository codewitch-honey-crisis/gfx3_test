# gfx 3.0 handoff (2026-12-18, sessions 2-3)

Repo: `codewitch-honey-crisis/gfx3_test`, a bare CMake harness with the gfx3 library under `gfx/`.
The plan doc is checked into the same repo. Read it first; it records the design decisions.
The 2.x reference is `codewitch-honey-crisis/gfx` (htcw_gfx 2.11.9). Comparisons and timings live in
`bench/` (gfx_bench), never in the test program; see `bench/README.md`.

Changes reach the user as a zip of the changed files at their repo paths, or as a git patch (plus the
command to apply it from the gfx3_test folder) when files are removed.

## Where it stands

| Phase | State |
| --- | --- |
| 0 Harness | Done. |
| 1 Core, positioning, pixel, color, palette, target, bitmap, surface | Done. |
| 1b `gfx_math.hpp` | Done (this session). |
| 2 Allocators + draw_cache | Not started (deferred). |
| 3a `draw::fast_*` | Done except blits: arcs landed this session. |
| 3b Common rasterizer, paints, AA draws, path_builder, fonts, images | Not started. |
| Bench (`bench/`) | gfx2 vs gfx3 head to head, plus gfx3-only cases. Desktop and ESP32, with collatable CSV (session 3). |

Tests: 41 tests, 12,234 checks, 0 failures. The gfx headers have no warnings on:
- gcc Release
- clang -Wpedantic
- ASan/UBSan
- `GFX_NO_FLOATING_POINT`
- `-Wconversion -Wsign-conversion` on gcc and clang (the only warnings come from htcw_bits)
- `GFX_STRICT`

MSVC was clean on session 1's code. This session's code hasn't been built on MSVC yet. C4146 was
guarded against ahead of time (see Gotchas).

## Settled this session

- **Arcs:** `fast_arc(dst, bounds, start_angle, end_angle, color, clip)` and `fast_filled_arc` (a pie wedge).
  - The angle convention is 2.x `aa_arc`'s. Angles are int16 whole degrees, 0 is east, and the arc sweeps clockwise from start to end. A sweep of 0 or less draws nothing; 360 or more draws the whole ellipse.
  - The bounds can be any size, so the shape is an ellipse. On an ellipse the angles are parametric (SVG/canvas).
  - A pixel belongs to the arc when its center is in [start, end). Arcs that split 360° therefore tile the ellipse exactly, and the center pixel counts as east (0°).
  - The ring segment (thick arc) waits for the AA stroke in 3b.
- **`gfx_math.hpp` (`gfx::math`)** holds all the generalizable integer and fixed-point math:
  - Free `fx_*<Frac>` functions on plain ints, plus a `fixed<T, Frac>` type on top (`fixed16_16`, `fixed24_8`, `ufixed16`).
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

## Next steps

1. Rebuild on MSVC (tests and both bench programs) and fix anything it reports. Build the ESP32 bench envs and run gfx2 and gfx3 on a board.
2. Run the Core2 envs again for the new copy cases. RGBA8888-over-565 copies are about at parity on desktop; 2.x has a hand-written loop for that pair, so watch it on the device.
3. Phase 2: the allocator implementations and `draw_cache`.
4. Common cell rasterizer, solid paint and compositor (565 fast paths), then the AA integer overloads, then paints. Use `math::fixed` and the `fx_` functions there; don't add new local fixed-point helpers.
5. Update the plan doc's phase list as phases land.

## draw::copy (session 3, round 5)

- **API:** `draw::copy(dst, location, src, src_rect = whole source, clip = nullptr, mode = copy_mode::blend)` in `gfx_draw_copy.hpp`, 1:1.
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
- **MSVC C4146:** don't negate a value that might be unsigned, even in a branch that can't run. `math::abs`/`round_div` branch on `helpers::is_signed_v` with `if constexpr`.
- **Left shift of a negative value is undefined in C++17.** Multiply by `(1 << n)` instead; `fx_from_int`, `fx_rescale` and `fx_div` do.
- **Avoid the names `min`/`max` in headers:** Windows defines them as macros.
- **Most vexing parse:** `point16 p(uint16_t(x), uint16_t(y));` declares a function. Use braces.
- **Check warnings with a Release build.** gcc's `-Warray-bounds` and `-Wmaybe-uninitialized` only show up at -O2.
- **Commas inside `CHECK_EQ`** (`fx_mul<16, uint32_t>(...)`) split the macro arguments. Wrap that argument in parentheses.
- **Bitmaps never own memory.** Row alignment is a template parameter.
- **The user's preferences:**
  - C++17 only; `GFX_*` defines.
  - Doc comments on every public API.
  - Copy by default, with `_in_place` variants.
  - Stack is precious, and so is flash; no dynamic allocation in draw code.
  - No 64-bit divides on hot paths.
  - Ask clarifying questions before big changes.
