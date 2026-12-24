# Espmon bench

Espmon's screen (`espmon.zip`), drawn whole by gfx 2.x and by gfx3: labels, value readouts, bars
and the scrolling graph, at 320x240 in rgb565. It answers "is gfx3 faster for a real screen", where
`../bench` answers it a draw at a time.

uix isn't in it, since it doesn't run on gfx3 yet. `common/espmon_scene.hpp` has the layout, the graph's
sample mapping and ring buffer, and paints as uix does: into a 30 KB strip buffer, a dirty rectangle at
a time, everything a strip touches drawn again. Each library has a painter that draws its own best way
(`gfx2/bench_cases.hpp`, `gfx3/src/bench_cases.hpp`), so the pictures are alike, not identical.

| case | a call is |
| --- | --- |
| `screen empty` | the whole screen before there's any data |
| `screen full` | the whole screen with 101 samples a line, the graph's lines redrawn too |
| `screen scroll` | a data packet: the readouts, the bars, and the graph moved on by a sample |
| `graph ...` | the same for a graph as tall as the screen, with nothing else |
| `240x135 partial`, and the other sizes | the panels Espmon has to run on, `full` and `scroll`: strips of a tenth of a frame in internal RAM for the small ones, and straight into a PSRAM frame buffer for the big ones |
| `... lines` | only the graph's anti-aliased lines, into its backing bitmap |

The rows that join are big endian, how gfx 2.x stores 565 and how SPI panels take it. gfx3's `native` rows are
the machine's own byte order.

## Desktop

```
cmake -S . -B build
cmake --build build --config Release --target compare
```

Frames are saved in `build/out/` as `gfx2_<case>.bmp` and `gfx3_<case>.bmp`.

## Teensy 4.1 and ESP32

```
pio run -e gfx2-teensy41 -t upload -t monitor     (save the log)
pio run -e gfx3-teensy41 -t upload -t monitor     (save the log)
python ../bench/collate.py gfx2.log gfx3.log
```

The boards are `../embedded_bench`'s, but the ESP8266, which hasn't the memory. The runner is that folder's
too. It takes 30 KB of internal RAM for the strip and 150 KB for the graph's backing (PSRAM if it has to:
the target's name says so).

## Without a board

`../bench/qemu/run.sh espmon` counts instructions as Cortex-M7 code. The last results are in `../bench/qemu/espmon.md`.
