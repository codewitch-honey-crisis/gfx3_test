## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.2 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5772 ns | 5457 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.2 us | 13.1 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 85.0 us | 1.71x |
| sram | filled ellipse 120x40 |  | 111.7 us | 71.0 us | 1.57x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.6 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 28.0 us | 3.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 69.0 us | 1.63x |
| sram | arc quarter 60x20 |  | 66.9 us | 39.9 us | 1.68x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 36.4 us | 1.64x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 361.0 us | 189.2 us | 1.91x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.2 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.2 us | 1.73x |
| sram | 1bpp point x1000 |  | 443.5 us | 330.4 us | 1.34x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.5 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 602.3 us | 1.09x |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x |
| draw | point x1000 |  | 1.13 ms | 1.03 ms | 1.10x |
| draw | line horizontal 300 |  | 3120 ns | 2232 ns | 1.40x |
| draw | line vertical 220 |  | 25.1 us | 26.8 us | 0.94x |
| draw | line diagonal 290x190 |  | 265.3 us | 147.2 us | 1.80x |
| draw | line short 20x6 |  | 11.9 us | 7390 ns | 1.61x |
| draw | line mostly offscreen |  | 296.5 us | 164.6 us | 1.80x |
| draw | rectangle 200x150 |  | 42.1 us | 39.6 us | 1.06x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.73 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1603 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.81 ms | 10.82 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.07 ms | 1.23x |
| draw | ellipse 200x150 |  | 377.0 us | 379.3 us | 0.99x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.44 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.3 us | 1.62x |
| draw | filled ellipse 200x150 clipped |  | 286.8 us | 138.9 us | 2.06x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.04 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.9 us | 112.7 us | 1.51x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.75 ms | 1.01x |
| draw | arc quarter 100x75 |  | 114.4 us | 126.5 us | 0.90x |
| draw | filled arc quarter 100x75 |  | 198.5 us | 133.1 us | 1.49x |
| draw | polygon star 10pt |  | 672.4 us | 457.5 us | 1.47x |
| draw | filled polygon star 10pt evenodd |  | 2.81 ms | 1.98 ms | 1.42x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.2 us | 1.27x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 436.0 us | 4.33x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 605.8 us | 1.09x |
| draw | copy scroll 300x200 within |  | 9.14 ms | 9.02 ms | 1.01x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 77.3 us | 1.00x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 283.8 us | 1.35x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 193.3 us | 1.52x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.50 ms | 6.72 ms | 2.16x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.60 ms | 5.62 ms | 2.06x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.93 ms | 10.82 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.82 ms | 10.82 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 338.9 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.08 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 188.5 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.75 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 694.5 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 1.98 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.49 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 761.3 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.61 ms |  |  |
| aa | line w1 290x190 | aa+cache | 17.60 ms |  |  |
| aa | line w1 290x190 | canvas | 3.40 ms |  |  |
| aa | line w5 290x190 | aa | 18.56 ms |  |  |
| aa | line w5 290x190 | aa+cache | 18.55 ms |  |  |
| aa | line w5 290x190 | canvas | 4.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us |  |  |
| aa | line w3 short 20x6 | aa+cache | 153.0 us |  |  |
| aa | line w3 short 20x6 | canvas | 419.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.72 ms |  |  |
| aa | polyline 32pt w3 round | aa+cache | 22.70 ms |  |  |
| aa | polyline 32pt w3 round | canvas | 119.56 ms |  |  |
| aa | polygon star w2 miter | aa | 7.49 ms |  |  |
| aa | polygon star w2 miter | aa+cache | 7.47 ms |  |  |
| aa | polygon star w2 miter | canvas | 14.61 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 174.0 us | 3.22x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 166.3 us | 3.30x |
| aa | filled rrect 24x24 r6 | canvas | 381.9 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms | 5.87 ms | 2.16x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.73 ms | 5.68 ms | 2.24x |
| aa | filled rrect 200x150 r24 | canvas | 12.97 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.39 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.78 ms |  |  |
| aa | filled circle r8 | aa | 224.0 us | 228.1 us | 0.98x |
| aa | filled circle r8 | aa+cache | 213.1 us | 232.3 us | 0.92x |
| aa | filled circle r8 | canvas | 321.9 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 8.33 ms | 2.00x |
| aa | filled circle r100 | aa+cache | 16.75 ms | 7.65 ms | 2.19x |
| aa | filled circle r100 | canvas | 16.26 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.13 ms | 2.11 ms | 4.33x |
| aa | filled arc 270deg r60 | aa+cache | 9.16 ms | 1.61 ms | 5.70x |
| aa | filled arc 270deg r60 | canvas | 4.73 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.72 ms |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 5.71 ms |  |  |
| aa | arc 270deg r60 w4 | canvas | 4.46 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.45 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.50 ms |  |  |
| aa | filled path heart 2 cubics | canvas | 9.99 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.41 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.46 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 4.17 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 5.22 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 4.20 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 5.25 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.00 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 4.37 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 8.76 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.79 ms |  |
| aa | filled path cloud 7 quads | aa |  | 3.43 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 3.43 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 6.80 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 11.00 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 4.37 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 7.63 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.69 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 5.19 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 7.58 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 7.56 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.29 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw yet (gfx3 strokes come later; 2.x has no clip shapes or matrices on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.61 ms | 17.60 ms | 3.40 ms |  |  |  |  |  |
| line w5 290x190 | 18.56 ms | 18.55 ms | 4.70 ms |  |  |  |  |  |
| line w3 short 20x6 | 163.9 us | 153.0 us | 419.4 us |  |  |  |  |  |
| polyline 32pt w3 round | 22.72 ms | 22.70 ms | 119.56 ms |  |  |  |  |  |
| polygon star w2 miter | 7.49 ms | 7.47 ms | 14.61 ms |  |  |  |  |  |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 381.9 us | 174.0 us | 166.3 us | 3.22x | 3.30x | 2.30x |
| filled rrect 200x150 r24 | 12.69 ms | 12.73 ms | 12.97 ms | 5.87 ms | 5.68 ms | 2.16x | 2.24x | 2.28x |
| rrect stroke 200x150 r24 w3 | 21.37 ms | 21.39 ms | 4.78 ms |  |  |  |  |  |
| filled circle r8 | 224.0 us | 213.1 us | 321.9 us | 228.1 us | 232.3 us | 0.98x | 0.92x | 1.39x |
| filled circle r100 | 16.70 ms | 16.75 ms | 16.26 ms | 8.33 ms | 7.65 ms | 2.00x | 2.19x | 2.13x |
| filled arc 270deg r60 | 9.13 ms | 9.16 ms | 4.73 ms | 2.11 ms | 1.61 ms | 4.33x | 5.70x | 2.94x |
| arc 270deg r60 w4 | 5.72 ms | 5.71 ms | 4.46 ms |  |  |  |  |  |
| filled polygon star 10pt |  |  | 11.45 ms | 4.17 ms | 5.22 ms |  |  | 2.20x |
| filled polygon star 10pt evenodd |  |  | 11.50 ms | 4.20 ms | 5.25 ms |  |  | 2.19x |
| filled path heart 2 cubics |  |  | 9.99 ms | 6.00 ms | 4.37 ms |  |  | 2.29x |
| filled path circle r100 2 arcs |  |  | 16.41 ms | 8.76 ms | 7.79 ms |  |  | 2.11x |
| filled path cloud 7 quads |  |  | 8.46 ms | 3.43 ms | 3.43 ms |  |  | 2.46x |
| filled polygon star 10pt alpha |  |  |  |  | 6.80 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 11.00 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 4.37 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 7.63 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.69 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 5.19 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 7.58 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 7.56 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.29 ms |  |  |  |

