## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.2 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5772 ns | 5461 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.2 us | 13.2 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 85.0 us | 1.71x |
| sram | filled ellipse 120x40 |  | 111.7 us | 71.0 us | 1.57x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.6 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 28.0 us | 3.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 69.0 us | 1.63x |
| sram | arc quarter 60x20 |  | 66.9 us | 52.1 us | 1.29x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 36.4 us | 1.64x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 361.0 us | 189.2 us | 1.91x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.3 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.3 us | 1.73x |
| sram | 1bpp point x1000 |  | 443.5 us | 330.4 us | 1.34x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 602.3 us | 1.09x |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x |
| sram | aa line w1 300x40 | aa |  | 1.20 ms |  |
| sram | aa line w1 300x40 | aa+cache |  | 1.42 ms |  |
| sram | aa line w3 short 20x6 | aa |  | 481.6 us |  |
| sram | aa line w3 short 20x6 | aa+cache |  | 477.6 us |  |
| sram | aa polyline 32pt w3 round | aa |  | 27.57 ms |  |
| sram | aa polyline 32pt w3 round | aa+cache |  | 4.38 ms |  |
| sram | aa polygon star small w2 miter | aa |  | 1.54 ms |  |
| sram | aa polygon star small w2 miter | aa+cache |  | 1.47 ms |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa |  | 957.5 us |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache |  | 1.13 ms |  |
| sram | aa arc 270deg r20 w4 | aa |  | 1.53 ms |  |
| sram | aa arc 270deg r20 w4 | aa+cache |  | 1.33 ms |  |
| sram | aa filled circle r8 | aa |  | 552.6 us |  |
| sram | aa filled circle r8 | aa+cache |  | 554.8 us |  |
| sram | aa filled rrect 200x40 r12 | aa |  | 385.5 us |  |
| sram | aa filled rrect 200x40 r12 | aa+cache |  | 983.0 us |  |
| draw | point x1000 |  | 1.13 ms | 1.02 ms | 1.10x |
| draw | line horizontal 300 |  | 3120 ns | 2228 ns | 1.40x |
| draw | line vertical 220 |  | 25.1 us | 26.3 us | 0.95x |
| draw | line diagonal 290x190 |  | 265.3 us | 147.9 us | 1.79x |
| draw | line short 20x6 |  | 11.9 us | 7386 ns | 1.61x |
| draw | line mostly offscreen |  | 296.5 us | 165.6 us | 1.79x |
| draw | rectangle 200x150 |  | 42.1 us | 38.7 us | 1.09x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.74 ms | 0.99x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1598 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.81 ms | 10.84 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.08 ms | 1.23x |
| draw | ellipse 200x150 |  | 377.0 us | 383.8 us | 0.98x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.45 ms | 1.02x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.3 us | 1.62x |
| draw | filled ellipse 200x150 clipped |  | 286.8 us | 136.5 us | 2.10x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.06 ms | 1.26x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.9 us | 113.7 us | 1.50x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.76 ms | 1.01x |
| draw | arc quarter 100x75 |  | 114.4 us | 126.5 us | 0.90x |
| draw | filled arc quarter 100x75 |  | 198.5 us | 133.2 us | 1.49x |
| draw | polygon star 10pt |  | 672.4 us | 459.0 us | 1.46x |
| draw | filled polygon star 10pt evenodd |  | 2.81 ms | 2.03 ms | 1.39x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.0 us | 1.28x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 602.3 us | 1.10x |
| draw | copy scroll 300x200 within |  | 9.14 ms | 9.05 ms | 1.01x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 77.3 us | 1.00x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 283.8 us | 1.35x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 192.4 us | 1.53x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.50 ms | 6.73 ms | 2.15x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.60 ms | 5.65 ms | 2.05x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.93 ms | 10.84 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.82 ms | 10.84 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 339.6 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.10 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 205.9 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.77 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 696.4 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.02 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.50 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 761.3 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.61 ms | 1.85 ms | 9.51x |
| aa | line w1 290x190 | aa+cache | 17.60 ms | 3.93 ms | 4.48x |
| aa | line w1 290x190 | canvas | 3.40 ms |  |  |
| aa | line w5 290x190 | aa | 18.56 ms | 2.42 ms | 7.68x |
| aa | line w5 290x190 | aa+cache | 18.55 ms | 7.08 ms | 2.62x |
| aa | line w5 290x190 | canvas | 4.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us | 461.1 us | 0.36x |
| aa | line w3 short 20x6 | aa+cache | 153.0 us | 463.6 us | 0.33x |
| aa | line w3 short 20x6 | canvas | 419.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.72 ms | 72.63 ms | 0.31x |
| aa | polyline 32pt w3 round | aa+cache | 22.70 ms | 17.39 ms | 1.31x |
| aa | polyline 32pt w3 round | canvas | 119.56 ms |  |  |
| aa | polygon star w2 miter | aa | 7.49 ms | 7.21 ms | 1.04x |
| aa | polygon star w2 miter | aa+cache | 7.47 ms | 7.00 ms | 1.07x |
| aa | polygon star w2 miter | canvas | 14.61 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 725.3 us | 0.77x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 721.4 us | 0.76x |
| aa | filled rrect 24x24 r6 | canvas | 381.9 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms | 5.95 ms | 2.13x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.73 ms | 7.80 ms | 1.63x |
| aa | filled rrect 200x150 r24 | canvas | 12.97 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms | 4.06 ms | 5.26x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.39 ms | 2.64 ms | 8.11x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.78 ms |  |  |
| aa | filled circle r8 | aa | 224.0 us | 558.8 us | 0.40x |
| aa | filled circle r8 | aa+cache | 213.1 us | 555.5 us | 0.38x |
| aa | filled circle r8 | canvas | 321.9 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 8.56 ms | 1.95x |
| aa | filled circle r100 | aa+cache | 16.75 ms | 10.57 ms | 1.59x |
| aa | filled circle r100 | canvas | 16.26 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.13 ms | 2.21 ms | 4.13x |
| aa | filled arc 270deg r60 | aa+cache | 9.16 ms | 3.19 ms | 2.87x |
| aa | filled arc 270deg r60 | canvas | 4.73 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.72 ms | 5.82 ms | 0.98x |
| aa | arc 270deg r60 w4 | aa+cache | 5.71 ms | 3.02 ms | 1.89x |
| aa | arc 270deg r60 w4 | canvas | 4.46 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.45 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.50 ms |  |  |
| aa | filled path heart 2 cubics | canvas | 9.99 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.41 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.46 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 3.85 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 7.63 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 3.89 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 4.26 ms |  |
| aa | graph 101pt w4 bevel alpha | aa |  | 19.58 ms |  |
| aa | graph 101pt w4 bevel alpha | aa+cache |  | 7.31 ms |  |
| aa | graph tail 5pt clipped | aa |  | 452.4 us |  |
| aa | graph tail 5pt clipped | aa+cache |  | 459.0 us |  |
| aa | stroke circle r100 w3 | aa |  | 9.89 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 4.78 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 383.65 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.52 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.14 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 5.70 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.49 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 6.14 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 9.09 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 10.59 ms |  |
| aa | filled path cloud 7 quads | aa |  | 4.22 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 5.08 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 8.41 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 13.47 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 6.45 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 10.66 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.66 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 8.53 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 12.40 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 12.42 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.00 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.61 ms | 17.60 ms | 3.40 ms | 1.85 ms | 3.93 ms | 9.51x | 4.48x | 0.86x |
| line w5 290x190 | 18.56 ms | 18.55 ms | 4.70 ms | 2.42 ms | 7.08 ms | 7.68x | 2.62x | 0.66x |
| line w3 short 20x6 | 163.9 us | 153.0 us | 419.4 us | 461.1 us | 463.6 us | 0.36x | 0.33x | 0.90x |
| polyline 32pt w3 round | 22.72 ms | 22.70 ms | 119.56 ms | 72.63 ms | 17.39 ms | 0.31x | 1.31x | 6.88x |
| polygon star w2 miter | 7.49 ms | 7.47 ms | 14.61 ms | 7.21 ms | 7.00 ms | 1.04x | 1.07x | 2.09x |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 381.9 us | 725.3 us | 721.4 us | 0.77x | 0.76x | 0.53x |
| filled rrect 200x150 r24 | 12.69 ms | 12.73 ms | 12.97 ms | 5.95 ms | 7.80 ms | 2.13x | 1.63x | 1.66x |
| rrect stroke 200x150 r24 w3 | 21.37 ms | 21.39 ms | 4.78 ms | 4.06 ms | 2.64 ms | 5.26x | 8.11x | 1.81x |
| filled circle r8 | 224.0 us | 213.1 us | 321.9 us | 558.8 us | 555.5 us | 0.40x | 0.38x | 0.58x |
| filled circle r100 | 16.70 ms | 16.75 ms | 16.26 ms | 8.56 ms | 10.57 ms | 1.95x | 1.59x | 1.54x |
| filled arc 270deg r60 | 9.13 ms | 9.16 ms | 4.73 ms | 2.21 ms | 3.19 ms | 4.13x | 2.87x | 1.48x |
| arc 270deg r60 w4 | 5.72 ms | 5.71 ms | 4.46 ms | 5.82 ms | 3.02 ms | 0.98x | 1.89x | 1.48x |
| filled polygon star 10pt |  |  | 11.45 ms | 3.85 ms | 7.63 ms |  |  | 1.50x |
| filled polygon star 10pt evenodd |  |  | 11.50 ms | 3.89 ms | 4.26 ms |  |  | 2.70x |
| filled path heart 2 cubics |  |  | 9.99 ms | 6.49 ms | 6.14 ms |  |  | 1.63x |
| filled path circle r100 2 arcs |  |  | 16.41 ms | 9.09 ms | 10.59 ms |  |  | 1.55x |
| filled path cloud 7 quads |  |  | 8.46 ms | 4.22 ms | 5.08 ms |  |  | 1.66x |
| graph 101pt w4 bevel alpha |  |  |  | 19.58 ms | 7.31 ms |  |  |  |
| graph tail 5pt clipped |  |  |  | 452.4 us | 459.0 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 9.89 ms | 4.78 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 383.65 ms | 48.52 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.14 ms | 5.70 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 8.41 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 13.47 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 6.45 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 10.66 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.66 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 8.53 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 12.40 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 12.42 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.00 ms |  |  |  |

