# gfx 3.0 handoff (2026-12-18, session 2)

Repo: `codewitch-honey-crisis/gfx3_test`, a bare CMake harness with the gfx3 library under `gfx/`.
The plan doc is checked into the same repo. Read it first; it records the design decisions.
The 2.x reference is `codewitch-honey-crisis/gfx` (htcw_gfx 2.11.9). Comparisons and timings live in
the separate `gfx_bench` project, never in gfx3_test.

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

## Next steps

1. Rebuild on MSVC and fix anything it reports.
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
