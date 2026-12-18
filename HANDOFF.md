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

- **Two programs:** `bench/` builds gfx 2.11.9 and `bench/gfx3/` builds gfx3 from `gfx/`. They share the `gfx` namespace, so they can't be one program.
- **Shared code:** `bench/common/bench_report.hpp` holds the timer and the reporter. Every result is a `bench,lib,target,group,case,variant,ns,calls` row.
- **Collating:** `bench/collate.py` joins CSVs or raw serial logs per target, with a ratio column when there are two inputs. It also compares before and after runs of one library.
- **ESP32:** one PIO project with `gfx2-<board>` and `gfx3-<board>` envs and one runner. The include path picks the case list. gfx3 comes in via `symlink://../../gfx` and the new `gfx/library.json`.
  - These envs were not built in session 3: the PIO registry is blocked from that workspace.
  - The device runner was compiled 32-bit (`-m32`, gcc and clang) against stub Arduino headers, for both libraries.
  - The gfx3 test suite passes as 32-bit code.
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

**Still slower than 2.x:**

| What | gfx3 vs 2.x | Likely cause |
| --- | --- | --- |
| Outlines: ellipse, rounded rectangle | about 0.3× | About 300 tiny runs, each through `solid_writer` → `fill_rect` → `bitmap::fill` with its intersect/crop/normalize (about 25 ns per run). Needs a cheaper per-run path for bitmaps. |
| Quarter arcs | 0.16–0.44× | Walks every row of the full ellipse with two binary searches. Cull to the sector's bounding box first. |
| Translucent fills | 0.4–0.6× | The per-pixel blend goes through the Q16 RGBA intermediate. Needs a same-type 565 blend fast path. |
| 1-bit filled rectangle | about 0.9× | About 1 ns per row in near-identical loops. Re-check on ESP32. |

## Next steps

1. Rebuild on MSVC (tests and both bench programs) and fix anything it reports. Build the ESP32 bench envs and run gfx2 and gfx3 on a board.
2. Draw-level bitmap blit/copy: source → destination with clip, using `copy_to` fast paths when they apply. Ask about the API first (see the open questions).
3. Phase 2: the allocator implementations and `draw_cache`.
4. Common cell rasterizer, solid paint and compositor (565 fast paths), then the AA integer overloads, then paints. Use `math::fixed` and the `fx_` functions there; don't add new local fixed-point helpers.
5. Update the plan doc's phase list as phases land.

## Open questions for the blit (not yet asked)

- Name and shape: `draw::bitmap(dst, dst_rect, src, src_rect, clip)` as in 2.x, or split into `draw::copy` (no conversion or blend) and `draw::bitmap` (converts and blends with source alpha)?
- Scaling: 2.x `draw::bitmap` resized with nearest or bilinear. Is resizing in 3a (`fast_`) or deferred to the textured paint in 3b?
- Transparent color key (2.x `transparent_color`): keep it?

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
