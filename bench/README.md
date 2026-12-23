# gfx_bench

Times gfx 2.x against gfx3, and gfx3 on its own, on desktop and on ESP32.

**Quick start (desktop):**

```
cmake -S . -B build
cmake --build build --config Release --target compare
```

That builds both programs, runs both, and prints the side-by-side table. The table is also saved as
`build/out/bench.md`, and `collate.py` needs Python 3. Running one program alone measures one
library only.

| | gfx 2.x | gfx3 |
| --- | --- | --- |
| program | `gfx2_bench` | `gfx3_bench` |
| source | `src/` | `gfx3/src/` |
| library | this repository's `gfx2/`: 2.11.9 with its out-of-memory crashes fixed | this repository's `gfx/` (always the working tree) |
| ESP32 envs | `gfx2-<board>` | `gfx3-<board>` |

Why two programs: the libraries share the `gfx` namespace and the `htcw_gfx` CMake target name.
So `gfx3_bench` is its own CMake project (`gfx3/`). The top-level project builds it as an external
project in `build/gfx3/`, and you never configure it yourself. Both programs print the same rows
(`common/bench_report.hpp`), and `collate.py` joins them.

**Out of memory:** 2.x's canvas allocates as it draws, and the 32-point polyline's spans take
256 KB. Where a canvas case doesn't fit, the bench prints `out of memory, skipped` and the row
stays empty.

## The cases

All drawing goes into a 320x240 RGB565 bitmap unless the name says otherwise. Results join
on group + case + variant.

| group | what | in |
| --- | --- | --- |
| `sram` | The same kinds of draw into a 320x48 RGB565 strip (30 KiB, a uix back buffer's size), plus the per-pixel fallback: points and ellipses on a 4-bit EGA indexed strip (a palette search per point) and points on a 1-bit strip. On ESP32 the strip is always in internal RAM, so it shows draw speed where the big bitmap's results are capped by PSRAM bandwidth. Runs first. | both |
| `draw` | 2.x's aliased draws against gfx3's `fast_*`: points, lines, rectangles, ellipses, rounded rectangles, quarter arcs and polygons, opaque, translucent and clipped. | both |
| `text` | 2.x's `draw::text` against `fast_text`: a label and a paragraph in a 1-bit `.fon`, an 8-bit `.vlw`, and a `.ttf` and `.otf` at 16 pixels to the em, solid, translucent and clipped. The plain rows have no caches; `cached` has each library's two (2.x: `font_draw_cache` and `font_measure_cache`; gfx3: `font_glyph_cache` and `text_layout_cache`), warm. The strip's are in `sram`, one 1-bit bitmap case is in `fmt`, and what 2.x can't do (word wrap, centering, rotation, resizing, a gradient, outlines and `text_edges`) is in `gfx3`. The `.otf` kerns 216 different pairs in the paragraph, more than the 128-slot layout cache remembers: with 1024 slots its cached time drops by a third. | both |
| `strips` | Five draws `whole` and again as five clipped `strips`, as uix paints with a back buffer (everything a strip touches is drawn again, the caches kept). `whole` is a direct mode frame. | both |
| `image` | 2.x's `draw::image` against `fast_image`: a 320x240 photo as a jpg (whole, at 1/2 and 1/8, clipped, a 48 line strip at a time) and a png, and a png sprite with alpha; and three TinyVG draws, against 2.x's canvas. Then what only gfx3 does: any scale, quarter turns, a fit through a matrix, rotation, a clip shape, dithering. Each call opens the file as well, so its memory is counted. The files are in `../test_images/`. | both |
| `dither` | A 160x120 rgb888 picture (worked out in `common/bench_photo.hpp`) onto EGA, 1-bit and rgb565: 2.x's `draw::dithered` (Floyd-Steinberg) against `draw::copy` with `dither()`, and gfx3's Bayer, with gradients and a color for comparison. It needs 58 KB of heap besides the bitmap. The tests save pictures of all of it (`out/dither_*.bmp`). | both |
| `fmt` | The same draws into 1-bit and 24-bit bitmaps. | both |
| `pixel` | Pixel conversion (plain, and composited over a background) and bitmap fill and clear. | both |
| `gfx3` | gfx3 only: arbitrary-angle arcs, polyline, non-zero fill, drawing through a surface, an indexed EGA target, and `gfx::math` throughput. | gfx3 |
| `shadow` | gfx3 only: `draw::shadow` of a button (soft, cut out, inset, hard), a card (whole, and a 48 line strip at a time), an ellipse and a path, with no cache (`aa`) and with one (`aa+cache`). Two more are in `sram`. | gfx3 |
| `aa` | 2.x's `aa_` distance-field routines, with and without a `mask_draw_cache`, against its canvas (plutovg's FreeType-derived rasterizer), and gfx3's cell rasterizer under the same case names where it has the shape. gfx3's `aa` variant passes no cache (it takes scratch memory from the heap; in `sram` it's kept off it) and `aa+cache` a heap-backed `draw_cache`. Its circles, rounded rectangles and the 270 degree pie are the shape generators (`filled_ellipse`, `filled_rounded_rectangle`, `filled_arc`); its stroke cases (lines, the polyline, the star outline, the rounded-rectangle stroke and the 270 degree arc) are `gfx_draw_stroke.hpp`'s draws on 2.x's boxes, with the center line through the edge pixels' centers where 2.x's `aa_` shapes stroke inward from their bounds (the same size within half the width), plus gfx3-only strokes (a circle, a dashed polyline, a geometry); 2.x has no `aa_` filled polygon, so the star's 2.x number is the canvas. The main table joins rows on the variant, so the canvas never shares a row with gfx3; `collate.py` adds a second table after each target's, **"aa: gfx3 against each 2.x rasterizer"**, with one row per shape and gfx3 timed against 2.x's `aa_`, `aa_` with a cache, and the canvas. | both |

The `draw` pairs compare like with like (the same kind of shape at the same size), not pixel
for pixel. 2.x rounded corners are a ratio of the size, which gfx3 gets as radii, and a 2.x arc
is a quarter ellipse, which gfx3 draws as 90 degrees of the full ellipse.

The text is `common/bench_text.hpp`, and the fonts are the files in `../test_fonts/test_fonts.hpp`. Its
lines are broken by hand, because 2.x starts a wrapped line with the space it broke at. The `.fon`
pictures match pixel for pixel, but for a step of blue in how each library rounds the ink to 565. 2.x
draws the `.vlw` 4 pixels lower: it puts the baseline at the bottom of the cell, where gfx3 (and
TFT_eSPI) use the file's ascent. The vector fonts' pictures aren't compared pixel for pixel: the rasterizers differ. The text cases aren't built for the ESP8266, which has no RAM for
the fonts.

Timing: one warm-up call, then five rounds, each repeating the call in doubling batches for a fifth
of the time budget. The result is the best round's nanoseconds per call. Anything that interrupts a
round (other load, the OS, an ISR) only adds time, so the fastest round is the steadiest figure.

RAM: before a case is timed, every cache is released and the case runs once. The `ram` column is the
most heap it had at any moment, so a cached case counts its cache, at the size that case needs. `0 B`
is a draw that needs no heap. gfx3 counts with its `stats_allocator`, on devices too. gfx 2.x is counted
on the desktop by compiling it with a counting `malloc()` (`common/bench_malloc.h`), and on devices by
having the linker wrap `malloc()` (`../embedded_bench/src/heap_count.cpp`), which sees the sizes the heap gave
rather than those asked for, so a little more. The bitmaps drawn into, the fonts and static buffers
(2.x's jpg decoder has 1.5 KB) aren't included.

Stack: in that same run, the memory below the case is filled with a pattern first, and the `stack`
column is how far down it changed (`common/bench_stack.hpp`). A 64-bit desktop's frames are bigger than a
microcontroller's. On a device an interrupt in the middle can add a little.

## Desktop

```
cmake -S . -B build
cmake --build build --config Release                      builds gfx2_bench and gfx3_bench
cmake --build build --config Release --target compare     runs both, then collate.py
```

- **Settings:** the `compare` target reads two cache variables. `BENCH_MS` is milliseconds per case (default 300). `BENCH_FILTER` keeps only cases whose group or name contains it. Example: `cmake -B build -DBENCH_FILTER=fill`, then build `compare` again.
- **Release builds:** always time a Release build. With Visual Studio, pass `--config Release`.
- **Output:** everything goes to `build/out/`:
  - `bench_gfx2.csv` and `bench_gfx3.csv`
  - `bench.md`, the joined table
  - an image of every case drawn into the RGB565 bitmap (`gfx2_<case>.bmp`, `gfx3_<case>.bmp`), so the pairs can be checked by eye. The aa cases are saved as `_aa` and `_canvas`.

Either program also runs alone, with the same optional arguments: `gfx3_bench [ms [filter]]`.
The programs are in `build/` and `build/gfx3/`, or `build/Release/` and `build/gfx3/Release/` with
Visual Studio. Each writes into `out/` under the folder you run it from.

## Instruction counts, without a board

`qemu/run.sh [bench|espmon] [filter]` builds either bench as Cortex-M7 code (gcc -O2, as on a Teensy 4.1), runs it in
QEMU and counts instructions: about a minute and a half, and the same numbers every time. Its header has the packages it needs.
It has no caches, wait states or dual issue, so it says what code costs and not how long a board takes, but it's a
good guide: over the 156 cases both libraries have, its ratios and the Teensy 4.1's correlate at 0.96 (the ESP32-S3's at 0.90).
The last results are `qemu/bench.md` and `qemu/espmon.md`.

## ESP32 and ESP8266 (PlatformIO, Arduino)

The device project is the repository's `embedded_bench/` folder (next to `bench/`, not inside it). From the repository:

```
cd embedded_bench
pio run -e gfx2-esp32-s3-devkitc-1 -t upload -t monitor     (save the log)
pio run -e gfx3-esp32-s3-devkitc-1 -t upload -t monitor     (save the log)
python ../bench/collate.py gfx2-s3.log gfx3-s3.log
```

ESP-01:

```
pio run -e gfx2-esp01_1m -t upload -t monitor     (save the log)
pio run -e gfx3-esp01_1m -t upload -t monitor     (save the log)
python ../bench/collate.py gfx2-esp01.log gfx3-esp01.log
```

- **Envs:** gfx2 and gfx3 for each of `esp-wrover-kit`, `m5stack-core2` (classic with PSRAM), `esp32-s3-devkitc-1`, `esp32-c3-devkitm-1`, `esp32-c6-devkitc-1` (pioarduino) and `esp01_1m` (ESP8266, ESP-01 with 1 MB flash, at 160 MHz). There's also a commented P4 template (pioarduino; set your board id).
- **ESP8266:** about 50 KB of free RAM, so only the `sram` group runs. The env defines `BENCH_SRAM_ONLY`, which leaves the other groups out of the build, and `BENCH_MAX_RESULTS=48`. ESP-01 adapters vary: if uploads fail, set `upload_speed = 115200` in `[esp01_1m]`. This is also the chip where gfx3 reads PROGMEM through `pgm_read_*` / `memcpy_P`. (Stock gfx 2.11.9 crashed there on the three EGA cases; the copy in `gfx2/` is fixed, so both runners run them.)
- **One runner:** both libraries use `embedded_bench/src/main.cpp` (repository root). The env's include path picks the case list from `bench/src` or `bench/gfx3/src`, and `bench/common`.
- **gfx3 from the working tree:** gfx3 is linked in with `symlink://../gfx`, using `gfx/library.json`.
- **Output:** a CSV row for each result, as it's measured (`BENCH_CSV_LIVE`): there's no table, and nothing to print at the end. `collate.py` reads the `bench,` lines straight out of a saved monitor log.
- **Target names:** the target name includes the chip, the clock, and `-psram` when the bitmap had to go in PSRAM, so only runs measured the same way are joined.
- **Memory:** the three 64x40 copy sprites share one 10 KiB buffer, filled before each copy case (outside the timing). The 320x240 bitmap needs 150 KiB contiguous. A classic ESP32 without PSRAM can't provide that. The bench says so, then runs the `sram` group only.
- **The `sram` group:** its strip (30 KiB) is allocated in internal RAM first, before the big bitmap. On a classic ESP32 with PSRAM (Core2, WROVER), that's the group that shows draw speed, since the big bitmap's results top out at PSRAM bandwidth.
- **Anti-aliased draws in the strip (`sram` cases named `aa ...`):** lines, the 32-point polyline, the star outline, a rounded-rectangle stroke, a 270 degree arc, a small filled circle and a filled rounded rectangle, drawn the way UI code draws on SPI panels (into an internal-RAM back buffer). Variants: `aa`, with no cache (2.x needs none; gfx3 uses its `GFX_DRAW_CACHE_STACK_SIZE` stack buffer), and `aa+cache` (2.x: its `mask_draw_cache`; gfx3: a draw_cache over a static `BENCH_SRAM_CACHE_BYTES` buffer, 8 KiB, or 4 KiB under `BENCH_SRAM_ONLY`, so internal RAM). The `aa` group's draws into the big bitmap mostly measure PSRAM on boards that have it, and on the Core2 gfx3's heap cache lands in PSRAM too.
- **Stack use:** builds use `-fstack-usage`, so each function's frame size is in a `.su` file under `.pio/build/<env>/`, next to its object file.
- **Teensy 4.1:** it runs its code from RAM1, 512 KB shared with its variables, and all of gfx3's cases don't fit at once. Run `gfx3-teensy41` (everything but the `image` and `dither` groups) and `gfx3-teensy41-images`, and give `collate.py` both logs with gfx2's.
- **USB-CDC S3 boards:** add `-DARDUINO_USB_CDC_ON_BOOT=1` to the board's `board_flags`.

## collate.py

```
python collate.py [-o out.md] [--order gfx2,gfx3] INPUT...
```

- **Inputs** are any mix of the CSV files and serial logs. You get one markdown table per target, with one column per library.
- **Ratio column:** with exactly two columns there is a ratio (first / second; above 1 means the second is faster).
- **A run in parts:** files for the same library and target with no case in common share a column (the Teensy's two gfx3 builds).
- **Before and after:** two runs of the same library on the same target become separate columns named `lib:file`. So `collate.py before.csv after.csv` shows a regression or an improvement directly.

The CSV row format is `bench,lib,target,group,case,variant,ns_per_call,calls,ram,stack` (bytes; empty when
they weren't counted). Files from before the `ram` and `stack` fields still work.
