# gfx_bench

Comparison bench, kept separate from `gfx3_test`. It currently measures gfx 2.11.9 only:
the `draw::aa_*` distance-field routines against the canvas (plutovg's FreeType-derived cell
rasterizer and stroker), on the same shapes, into a 320x240 RGB565 bitmap.

Each case is timed three ways: aa with no cache, aa with a reused `mask_draw_cache`, and canvas.
Timing is adaptive: calls repeat in doubling batches until a time budget has passed.

The cases live in `src/bench_cases.hpp`, shared by both runners below.

## Desktop

```
cmake -S . -B build
cmake --build build --config Release
cd build && Release\gfx_bench.exe      (Visual Studio generator)
cd build && ./gfx_bench                (Ninja / make)
```

Optional argument: milliseconds per measurement (default 300). Always time a Release build:
with Visual Studio, `--config Release` and run the exe from `Release\`.
The desktop runner also writes `out/<case>_aa.bmp` and `out/<case>_canvas.bmp` to compare by eye.

## ESP32 (PlatformIO, Arduino)

```
cd esp32
pio run -e esp32-s3-devkitc-1 -t upload -t monitor
```

Envs: `esp-wrover-kit`, `m5stack-core2` (classic + PSRAM), `esp32-s3-devkitc-1`,
`esp32-c3-devkitm-1`, `esp32-c6-devkitc-1` (pioarduino), and a commented P4 template
(pioarduino; set your board id). Output is the same table over serial, plus the target,
CPU clock and whether the bitmap landed in internal RAM or PSRAM.

The 320x240 bitmap needs 150 KiB contiguous; a classic ESP32 without PSRAM can't provide
that and the bench says so. On a USB-CDC S3 board, enable `-DARDUINO_USB_CDC_ON_BOOT=1`
(commented in the ini) so output reaches the USB port.

gfx3 cases will be added next to the 2.x ones as phases land.
