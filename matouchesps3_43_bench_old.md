## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 65.0 us | 1.08x |
| sram | point x1000 |  | 318.5 us | 230.5 us | 1.38x |
| sram | line vertical 40 |  | 4006 ns | 3071 ns | 1.30x |
| sram | line diagonal 300x40 |  | 67.6 us | 49.4 us | 1.37x |
| sram | rectangle 200x40 |  | 12.8 us | 8408 ns | 1.52x |
| sram | filled rectangle 200x40 |  | 38.6 us | 38.6 us | 1.00x |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x |
| sram | ellipse 120x40 |  | 109.3 us | 67.5 us | 1.62x |
| sram | filled ellipse 120x40 |  | 87.2 us | 61.2 us | 1.42x |
| sram | filled ellipse 120x40 alpha |  | 564.1 us | 369.8 us | 1.53x |
| sram | rounded rectangle 200x40 r20x4 |  | 91.3 us | 20.7 us | 4.40x |
| sram | filled rounded rect 200x40 r20x4 |  | 98.3 us | 62.1 us | 1.58x |
| sram | arc quarter 60x20 |  | 54.0 us | 32.0 us | 1.69x |
| sram | filled arc quarter 60x20 |  | 48.0 us | 30.2 us | 1.59x |
| sram | polygon star 10pt small |  | 84.1 us | 45.4 us | 1.85x |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 121.1 us | 1.90x |
| sram | ega 4bpp point x1000 |  | 3.58 ms | 3.58 ms | 1.00x |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 149.1 us | 6.54x |
| sram | ega 4bpp filled ellipse 120x40 |  | 338.1 us | 179.4 us | 1.88x |
| sram | 1bpp point x1000 |  | 343.5 us | 293.2 us | 1.17x |
| sram | copy 565 to 565 64x40 |  | 29.2 us | 22.4 us | 1.30x |
| sram | copy 888 to 565 64x40 |  | 1.55 ms | 279.7 us | 5.55x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 505.9 us | 470.3 us | 1.08x |
| sram | copy scroll 300x40 within |  | 78.4 us | 71.7 us | 1.09x |
| draw | point x1000 |  | 318.5 us | 234.7 us | 1.36x |
| draw | line horizontal 300 |  | 2677 ns | 2044 ns | 1.31x |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x |
| draw | line diagonal 290x190 |  | 209.5 us | 120.0 us | 1.75x |
| draw | line short 20x6 |  | 9507 ns | 6112 ns | 1.56x |
| draw | line mostly offscreen |  | 234.1 us | 133.6 us | 1.75x |
| draw | rectangle 200x150 |  | 29.4 us | 21.3 us | 1.38x |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1211 ns | 1261 ns | 0.96x |
| draw | filled rectangle 320x240 |  | 348.4 us | 322.4 us | 1.08x |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x |
| draw | ellipse 200x150 |  | 217.6 us | 230.5 us | 0.94x |
| draw | filled ellipse 200x150 |  | 338.2 us | 257.5 us | 1.31x |
| draw | filled ellipse 16x16 |  | 26.1 us | 17.5 us | 1.49x |
| draw | filled ellipse 200x150 clipped |  | 222.1 us | 114.3 us | 1.94x |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x |
| draw | rounded rectangle 200x150 r24x18 |  | 125.6 us | 69.8 us | 1.80x |
| draw | filled rounded rect 200x150 r24x18 |  | 289.6 us | 231.3 us | 1.25x |
| draw | arc quarter 100x75 |  | 92.1 us | 101.3 us | 0.91x |
| draw | filled arc quarter 100x75 |  | 158.4 us | 111.1 us | 1.43x |
| draw | polygon star 10pt |  | 370.0 us | 213.3 us | 1.73x |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 644.6 us | 1.85x |
| draw | copy 565 to 565 64x40 |  | 29.2 us | 22.4 us | 1.30x |
| draw | copy 888 to 565 64x40 |  | 1.55 ms | 279.7 us | 5.55x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 505.9 us | 470.3 us | 1.08x |
| draw | copy scroll 300x200 within |  | 387.8 us | 351.7 us | 1.10x |
| fmt | 1bpp filled rectangle 200x150 |  | 66.6 us | 64.6 us | 1.03x |
| fmt | 1bpp filled ellipse 200x150 |  | 293.1 us | 233.9 us | 1.25x |
| fmt | 1bpp line diagonal 290x190 |  | 232.9 us | 163.1 us | 1.43x |
| fmt | rgb888 filled rectangle 200x150 |  | 5.84 ms | 338.6 us | 17.26x |
| fmt | rgb888 filled ellipse 200x150 |  | 4.81 ms | 459.1 us | 10.49x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.2 us | 90.1 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 453.0 us | 315.9 us | 1.43x |
| pixel | bitmap fill 320x240 |  | 671.3 us | 322.1 us | 2.08x |
| pixel | bitmap clear 320x240 |  | 251.2 us | 252.2 us | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 234.5 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 249.2 us |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 144.3 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 664.6 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 424.0 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 640.5 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 292.4 us |  |
| gfx3 | math isqrt x1024 |  |  | 719.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 175.9 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 606.3 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 72.9 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 701.9 us |  |
| gfx3 | math sin_deg x1024 |  |  | 154.9 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.2 us |  |
| aa | line w1 290x190 | aa | 12.37 ms |  |  |
| aa | line w1 290x190 | aa+cache | 12.36 ms |  |  |
| aa | line w1 290x190 | canvas | 2.16 ms |  |  |
| aa | line w5 290x190 | aa | 13.01 ms |  |  |
| aa | line w5 290x190 | aa+cache | 13.00 ms |  |  |
| aa | line w5 290x190 | canvas | 2.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 127.5 us |  |  |
| aa | line w3 short 20x6 | aa+cache | 115.6 us |  |  |
| aa | line w3 short 20x6 | canvas | 526.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 13.90 ms |  |  |
| aa | polyline 32pt w3 round | aa+cache | 13.88 ms |  |  |
| aa | polyline 32pt w3 round | canvas | 79.58 ms |  |  |
| aa | polygon star w2 miter | aa | 5.30 ms |  |  |
| aa | polygon star w2 miter | aa+cache | 5.29 ms |  |  |
| aa | polygon star w2 miter | canvas | 8.67 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 482.0 us | 130.1 us | 3.70x |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 124.0 us | 3.79x |
| aa | filled rrect 24x24 r6 | canvas | 298.6 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 1.09 ms | 6.40x |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 706.8 us | 9.86x |
| aa | filled rrect 200x150 r24 | canvas | 6.47 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 17.52 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 17.51 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.87 ms |  |  |
| aa | filled circle r8 | aa | 180.6 us | 133.3 us | 1.35x |
| aa | filled circle r8 | aa+cache | 168.7 us | 126.6 us | 1.33x |
| aa | filled circle r8 | canvas | 234.9 us |  |  |
| aa | filled circle r100 | aa | 8.17 ms | 2.68 ms | 3.04x |
| aa | filled circle r100 | aa+cache | 8.15 ms | 1.56 ms | 5.23x |
| aa | filled circle r100 | canvas | 8.05 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 4.66 ms |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 4.65 ms |  |  |
| aa | arc 270deg r60 w4 | canvas | 3.21 ms |  |  |
| aa | filled polygon star 10pt | canvas | 5.49 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.51 ms |  |  |
| aa | filled arc 270deg r60 | aa |  | 1.62 ms |  |
| aa | filled arc 270deg r60 | aa+cache |  | 769.3 us |  |
| aa | filled polygon star 10pt | aa |  | 2.28 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 1.72 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 2.31 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.75 ms |  |
| aa | filled path heart 2 cubics | aa |  | 3.59 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 1.33 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 3.19 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.73 ms |  |
| aa | filled path cloud 7 quads | aa |  | 1.62 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 970.7 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.91 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 4.09 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.34 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.60 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.10 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.72 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.68 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.67 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.17 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw yet (gfx3 strokes come later; 2.x has no clip shapes or matrices on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.16 ms |  |  |  |  |  |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.70 ms |  |  |  |  |  |
| line w3 short 20x6 | 127.5 us | 115.6 us | 526.4 us |  |  |  |  |  |
| polyline 32pt w3 round | 13.90 ms | 13.88 ms | 79.58 ms |  |  |  |  |  |
| polygon star w2 miter | 5.30 ms | 5.29 ms | 8.67 ms |  |  |  |  |  |
| filled rrect 24x24 r6 | 482.0 us | 470.0 us | 298.6 us | 130.1 us | 124.0 us | 3.70x | 3.79x | 2.41x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.47 ms | 1.09 ms | 706.8 us | 6.40x | 9.86x | 9.15x |
| rrect stroke 200x150 r24 w3 | 17.52 ms | 17.51 ms | 2.87 ms |  |  |  |  |  |
| filled circle r8 | 180.6 us | 168.7 us | 234.9 us | 133.3 us | 126.6 us | 1.35x | 1.33x | 1.86x |
| filled circle r100 | 8.17 ms | 8.15 ms | 8.05 ms | 2.68 ms | 1.56 ms | 3.04x | 5.23x | 5.16x |
| arc 270deg r60 w4 | 4.66 ms | 4.65 ms | 3.21 ms |  |  |  |  |  |
| filled polygon star 10pt |  |  | 5.49 ms | 2.28 ms | 1.72 ms |  |  | 3.19x |
| filled polygon star 10pt evenodd |  |  | 5.51 ms | 2.31 ms | 1.75 ms |  |  | 3.15x |
| filled arc 270deg r60 |  |  |  | 1.62 ms | 769.3 us |  |  |  |
| filled path heart 2 cubics |  |  |  | 3.59 ms | 1.33 ms |  |  |  |
| filled path circle r100 2 arcs |  |  |  | 3.19 ms | 1.73 ms |  |  |  |
| filled path cloud 7 quads |  |  |  | 1.62 ms | 970.7 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.91 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.09 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.34 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.60 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.10 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.72 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.68 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.67 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.17 ms |  |  |  |

