# gfx_bench

Times gfx 2.x against gfx3, and gfx3 on its own, on desktop and on ESP32. The output can be
collated into one table.

gfx 2.x (2.11.9, fetched) and gfx3 (this repository's `gfx/` folder, so always the working
tree) both use the `gfx` namespace, so they can't link into one program. They build as
separate programs from the same layout:

| | gfx 2.x | gfx3 |
| --- | --- | --- |
| desktop project | `bench/` (CMakeLists.txt, src/main.cpp) | `bench/gfx3/` |
| cases | `src/bench_cases.hpp` | `gfx3/src/bench_cases.hpp` |
| ESP32 envs | `gfx2-<board>` | `gfx3-<board>` |

Both use `common/bench_report.hpp` (the timer and the report) and print the same rows.

## The cases

All drawing goes into a 320x240 RGB565 bitmap unless the name says otherwise. Results join
on group + case + variant.

| group | what | in |
| --- | --- | --- |
| `draw` | 2.x's aliased draws against gfx3's `fast_*`: points, lines, rectangles, ellipses, rounded rectangles, quarter arcs and polygons, opaque, translucent and clipped. | both |
| `fmt` | The same draws into 1-bit and 24-bit bitmaps. | both |
| `pixel` | Pixel conversion (plain, and composited over a background) and bitmap fill and clear. | both |
| `gfx3` | gfx3 only: arbitrary-angle arcs, polyline, non-zero fill, drawing through a surface, an indexed EGA target, and `gfx::math` throughput. | gfx3 |
| `aa` | 2.x only: the `aa_` distance-field routines, with and without a `mask_draw_cache`, against the canvas (plutovg's FreeType-derived rasterizer). | gfx2 |

The `draw` pairs compare like with like (the same kind of shape at the same size), not pixel
for pixel. 2.x rounded corners are a ratio of the size, which gfx3 gets as radii, and a 2.x arc
is a quarter ellipse, which gfx3 draws as 90 degrees of the full ellipse.

Timing: one warm-up call, then five rounds, each repeating the call in doubling batches for a fifth
of the time budget. The result is the best round's nanoseconds per call. Anything that interrupts a
round (other load, the OS, an ISR) only adds time, so the fastest round is the steadiest figure.

## Desktop

Run both programs from the same folder, so their CSVs and images land side by side in `out/`:

```
cmake -S . -B build            && cmake --build build --config Release
cmake -S gfx3 -B gfx3/build    && cmake --build gfx3/build --config Release
build/gfx_bench                (Visual Studio: build\Release\gfx_bench.exe)
gfx3/build/gfx3_bench          (Visual Studio: gfx3\build\Release\gfx3_bench.exe)
python collate.py out/bench_gfx2.csv out/bench_gfx3.csv -o out/bench.md
```

Optional arguments to either program: milliseconds per case (default 300), then a filter (only cases
whose group or name contains it run, e.g. `gfx3_bench 300 fill`). Always time a Release build.

Each program also saves an image of every case drawn into the RGB565 bitmap:
`out/gfx2_<case>.bmp` and `out/gfx3_<case>.bmp`, so the pairs can be checked by eye. The aa
cases are saved as `_aa` and `_canvas`.

## ESP32 (PlatformIO, Arduino)

```
cd esp32
pio run -e gfx2-esp32-s3-devkitc-1 -t upload -t monitor     (save the log)
pio run -e gfx3-esp32-s3-devkitc-1 -t upload -t monitor     (save the log)
python ../collate.py gfx2-s3.log gfx3-s3.log
```

- **Envs:** gfx2 and gfx3 for each of `esp-wrover-kit`, `m5stack-core2` (classic with PSRAM), `esp32-s3-devkitc-1`, `esp32-c3-devkitm-1` and `esp32-c6-devkitc-1` (pioarduino). There's also a commented P4 template (pioarduino; set your board id).
- **One runner:** both libraries use `esp32/src/main.cpp`. The env's include path picks the case list.
- **gfx3 from the working tree:** gfx3 is linked in with `symlink://../../gfx`, using `gfx/library.json`.
- **Output:** the table, then the CSV rows between `--- csv` markers. `collate.py` reads the `bench,` lines straight out of a saved monitor log.
- **Target names:** the target name includes the chip, the clock, and `-psram` when the bitmap had to go in PSRAM, so only runs measured the same way are joined.
- **Memory:** the 320x240 bitmap needs 150 KiB contiguous. A classic ESP32 without PSRAM can't provide that, and the bench says so.
- **Stack use:** builds use `-fstack-usage`, so each function's frame size is in a `.su` file under `.pio/build/<env>/`, next to its object file.
- **USB-CDC S3 boards:** add `-DARDUINO_USB_CDC_ON_BOOT=1` to the board's `board_flags`.

## collate.py

```
python collate.py [-o out.md] [--order gfx2,gfx3] INPUT...
```

- **Inputs** are any mix of the CSV files and serial logs. You get one markdown table per target, with one column per library.
- **Ratio column:** with exactly two columns there is a ratio (first / second; above 1 means the second is faster).
- **Before and after:** two runs of the same library on the same target become separate columns named `lib:file`. So `collate.py before.csv after.csv` shows a regression or an improvement directly.

The CSV row format is `bench,lib,target,group,case,variant,ns_per_call,calls`.
