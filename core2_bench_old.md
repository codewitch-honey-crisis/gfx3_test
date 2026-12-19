## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.2 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5772 ns | 5465 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.2 us | 13.2 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 85.0 us | 1.71x |
| sram | filled ellipse 120x40 |  | 111.7 us | 71.0 us | 1.57x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.6 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 28.0 us | 3.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 69.0 us | 1.63x |
| sram | arc quarter 60x20 |  | 66.9 us | 39.9 us | 1.68x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 36.5 us | 1.63x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 361.0 us | 189.2 us | 1.91x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.3 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.3 us | 1.73x |
| sram | 1bpp point x1000 |  | 443.5 us | 330.4 us | 1.34x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.5 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 602.3 us | 1.09x |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x |
| draw | point x1000 |  | 1.13 ms | 1.02 ms | 1.11x |
| draw | line horizontal 300 |  | 3120 ns | 2232 ns | 1.40x |
| draw | line vertical 220 |  | 25.1 us | 27.2 us | 0.92x |
| draw | line diagonal 290x190 |  | 265.3 us | 145.3 us | 1.83x |
| draw | line short 20x6 |  | 11.9 us | 7390 ns | 1.61x |
| draw | line mostly offscreen |  | 296.5 us | 162.9 us | 1.82x |
| draw | rectangle 200x150 |  | 42.1 us | 38.7 us | 1.09x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.76 ms | 0.99x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1603 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.81 ms | 10.90 ms | 0.99x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.10 ms | 1.23x |
| draw | ellipse 200x150 |  | 377.0 us | 382.7 us | 0.99x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.47 ms | 1.02x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.3 us | 1.62x |
| draw | filled ellipse 200x150 clipped |  | 286.8 us | 138.9 us | 2.06x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.07 ms | 1.26x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.9 us | 110.0 us | 1.54x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.78 ms | 1.00x |
| draw | arc quarter 100x75 |  | 114.4 us | 126.5 us | 0.90x |
| draw | filled arc quarter 100x75 |  | 198.5 us | 132.8 us | 1.49x |
| draw | polygon star 10pt |  | 672.4 us | 458.3 us | 1.47x |
| draw | filled polygon star 10pt evenodd |  | 2.81 ms | 2.00 ms | 1.41x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.2 us | 1.27x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 436.0 us | 4.32x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 605.8 us | 1.09x |
| draw | copy scroll 300x200 within |  | 9.14 ms | 9.10 ms | 1.00x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 77.3 us | 1.00x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 283.7 us | 1.35x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 194.3 us | 1.51x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.50 ms | 6.75 ms | 2.15x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.60 ms | 5.66 ms | 2.05x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.93 ms | 10.90 ms | 1.00x |
| pixel | bitmap clear 320x240 |  | 10.82 ms | 10.91 ms | 0.99x |
| gfx3 | arc 270deg 200x150 |  |  | 339.6 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.07 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 189.4 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.77 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 695.3 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.51 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 744.2 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.61 ms | 2.02 ms | 8.74x |
| aa | line w1 290x190 | aa+cache | 17.60 ms | 2.02 ms | 8.70x |
| aa | line w1 290x190 | canvas | 3.40 ms |  |  |
| aa | line w5 290x190 | aa | 18.56 ms | 2.46 ms | 7.55x |
| aa | line w5 290x190 | aa+cache | 18.55 ms | 2.79 ms | 6.65x |
| aa | line w5 290x190 | canvas | 4.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us | 368.7 us | 0.44x |
| aa | line w3 short 20x6 | aa+cache | 153.0 us | 214.1 us | 0.71x |
| aa | line w3 short 20x6 | canvas | 419.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.72 ms | 73.96 ms | 0.31x |
| aa | polyline 32pt w3 round | aa+cache | 22.70 ms | 42.61 ms | 0.53x |
| aa | polyline 32pt w3 round | canvas | 119.56 ms |  |  |
| aa | polygon star w2 miter | aa | 7.49 ms | 7.67 ms | 0.98x |
| aa | polygon star w2 miter | aa+cache | 7.47 ms | 6.59 ms | 1.13x |
| aa | polygon star w2 miter | canvas | 14.61 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 176.9 us | 3.17x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 168.9 us | 3.25x |
| aa | filled rrect 24x24 r6 | canvas | 381.9 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms | 5.92 ms | 2.14x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.73 ms | 5.75 ms | 2.21x |
| aa | filled rrect 200x150 r24 | canvas | 12.97 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms | 4.08 ms | 5.23x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.39 ms | 2.49 ms | 8.59x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.78 ms |  |  |
| aa | filled circle r8 | aa | 224.0 us | 225.0 us | 1.00x |
| aa | filled circle r8 | aa+cache | 213.1 us | 198.8 us | 1.07x |
| aa | filled circle r8 | canvas | 321.9 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 8.75 ms | 1.91x |
| aa | filled circle r100 | aa+cache | 16.75 ms | 7.67 ms | 2.18x |
| aa | filled circle r100 | canvas | 16.26 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.13 ms | 2.12 ms | 4.30x |
| aa | filled arc 270deg r60 | aa+cache | 9.16 ms | 1.61 ms | 5.69x |
| aa | filled arc 270deg r60 | canvas | 4.73 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.72 ms | 6.07 ms | 0.94x |
| aa | arc 270deg r60 w4 | aa+cache | 5.71 ms | 1.99 ms | 2.87x |
| aa | arc 270deg r60 w4 | canvas | 4.46 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.45 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.50 ms |  |  |
| aa | filled path heart 2 cubics | canvas | 9.99 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.41 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.46 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 3.99 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 5.30 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 4.00 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 5.33 ms |  |
| aa | stroke circle r100 w3 | aa |  | 10.04 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 5.56 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 383.85 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 81.38 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.43 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 5.67 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.10 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 4.39 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 8.67 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.75 ms |  |
| aa | filled path cloud 7 quads | aa |  | 3.40 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 3.45 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 6.86 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 11.07 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 4.39 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 7.71 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.71 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 5.35 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 7.67 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 7.72 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.98 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.61 ms | 17.60 ms | 3.40 ms | 2.02 ms | 2.02 ms | 8.74x | 8.70x | 1.68x |
| line w5 290x190 | 18.56 ms | 18.55 ms | 4.70 ms | 2.46 ms | 2.79 ms | 7.55x | 6.65x | 1.68x |
| line w3 short 20x6 | 163.9 us | 153.0 us | 419.4 us | 368.7 us | 214.1 us | 0.44x | 0.71x | 1.96x |
| polyline 32pt w3 round | 22.72 ms | 22.70 ms | 119.56 ms | 73.96 ms | 42.61 ms | 0.31x | 0.53x | 2.81x |
| polygon star w2 miter | 7.49 ms | 7.47 ms | 14.61 ms | 7.67 ms | 6.59 ms | 0.98x | 1.13x | 2.22x |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 381.9 us | 176.9 us | 168.9 us | 3.17x | 3.25x | 2.26x |
| filled rrect 200x150 r24 | 12.69 ms | 12.73 ms | 12.97 ms | 5.92 ms | 5.75 ms | 2.14x | 2.21x | 2.26x |
| rrect stroke 200x150 r24 w3 | 21.37 ms | 21.39 ms | 4.78 ms | 4.08 ms | 2.49 ms | 5.23x | 8.59x | 1.92x |
| filled circle r8 | 224.0 us | 213.1 us | 321.9 us | 225.0 us | 198.8 us | 1.00x | 1.07x | 1.62x |
| filled circle r100 | 16.70 ms | 16.75 ms | 16.26 ms | 8.75 ms | 7.67 ms | 1.91x | 2.18x | 2.12x |
| filled arc 270deg r60 | 9.13 ms | 9.16 ms | 4.73 ms | 2.12 ms | 1.61 ms | 4.30x | 5.69x | 2.94x |
| arc 270deg r60 w4 | 5.72 ms | 5.71 ms | 4.46 ms | 6.07 ms | 1.99 ms | 0.94x | 2.87x | 2.24x |
| filled polygon star 10pt |  |  | 11.45 ms | 3.99 ms | 5.30 ms |  |  | 2.16x |
| filled polygon star 10pt evenodd |  |  | 11.50 ms | 4.00 ms | 5.33 ms |  |  | 2.16x |
| filled path heart 2 cubics |  |  | 9.99 ms | 6.10 ms | 4.39 ms |  |  | 2.28x |
| filled path circle r100 2 arcs |  |  | 16.41 ms | 8.67 ms | 7.75 ms |  |  | 2.12x |
| filled path cloud 7 quads |  |  | 8.46 ms | 3.40 ms | 3.45 ms |  |  | 2.45x |
| stroke circle r100 w3 |  |  |  | 10.04 ms | 5.56 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 383.85 ms | 81.38 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.43 ms | 5.67 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 6.86 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 11.07 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 4.39 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 7.71 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.71 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 5.35 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 7.67 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 7.72 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.98 ms |  |  |  |

