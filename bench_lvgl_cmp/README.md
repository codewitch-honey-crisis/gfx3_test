# LVGL 9.6 against gfx3

The same shapes, drawn by both libraries into the same rgb565 memory, on the same board, in one program.
LVGL is the reference: where it's faster, the tables say so.

## Running it

```
pio run -e teensy41 -t upload -t monitor            (also m5stack-core2, esp32-s3-devkitc-1)
python collate.py teensy41.log core2.log s3.log -o results.md
```

Save each monitor log and give them all to `collate.py`. Boards, ports and flags are `embedded_bench`'s.
Ratios are LVGL's time over gfx3's: above 1 means gfx3 is faster, below 1 that LVGL is.

To see the pictures, on a PC: `cmake -S . -B build && cmake --build build && cd build && ./bench_lvgl_cmp`, then look in `out/`.
To count instructions as Cortex-M7 code with no board: `qemu.sh` (what `cortex_m7_instructions.md` came from).

## What's measured

| group | |
|---|---|
| strip | small shapes, whole, in a 320x48 strip (30 KB) of internal RAM |
| strips | big shapes over a 320x240 screen in 5 such strips: a full redraw with no PSRAM |
| corner, middle | the same shapes through one 48x48 window (4.6 KB), most of the shape outside it |
| screen | the same into a whole 320x240 bitmap: PSRAM on an ESP32, RAM2 on a Teensy. Left out if there's no room |

Both get the whole shape in screen coordinates and clip it to the window themselves.

- **lvgl**: `lv_draw_rect()` and the rest on its software renderer, as its widgets call them. That includes adding the task and dispatching it.
- **gfx3**: the draws as they come. An anti-aliased one takes up to 4 KB from the heap, and gives it back.
- **gfx3+cache**: with a `draw_cache` (8 KB at most), and for text a glyph and a layout cache, all kept.

## What's fair, and what isn't quite

- LVGL's settings are its defaults (`include/lv_conf.h`), but for `memcpy()` from the toolchain and formats nothing here uses. `LV_ATTRIBUTE_FAST_MEM` is empty, and gfx3 isn't in fast memory either.
- LVGL has SIMD for some chips. None of it is for these three, in its own source: Espressif's for the S3 is a separate component.
- **The background is flat**, and both are quicker at blending over that than over a picture. LVGL loses more by a busy one.
- **Shadows aren't the same algorithm.** gfx3's blur is 5/16 of LVGL's `shadow_width`, which is what looks closest. Both skip what an opaque box will cover.
- **LVGL can cache a shadow**, and by default doesn't. `-DBENCH_LV_SHADOW_CACHE=48` turns it on, for about 2.3 KB. Give LVGL's best figure if you quote shadows, buttons or cards.
- **Resized and turned pictures aren't the same filter.** LVGL mixes in one neighbor across and one down, and leaves the outline jagged. gfx3 is bilinear over four, with a smooth outline.
- Text is the same glyphs, 8 bits a pixel (`tools/make_lv_font.py` makes LVGL's from the `.vlw`). LVGL's fonts are usually 4 bits, so there's a case for that.
- LVGL's ram is its pool's peak in a draw. The pool itself is 48 KB here and 64 KB by default, always taken.
- LVGL only dashes level and upright lines, so that's the dashed case. gfx3's dashes take any path.
