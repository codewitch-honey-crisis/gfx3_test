## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5772 ns | 5432 ns | 1.06x |
| sram | line diagonal 300x40 |  | 82.8 us | 59.9 us | 1.38x |
| sram | rectangle 200x40 |  | 17.2 us | 13.1 us | 1.31x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 145.2 us | 85.0 us | 1.71x |
| sram | filled ellipse 120x40 |  | 111.7 us | 71.0 us | 1.57x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.6 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 110.6 us | 28.0 us | 3.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.1 us | 69.0 us | 1.62x |
| sram | arc quarter 60x20 |  | 66.9 us | 39.9 us | 1.68x |
| sram | filled arc quarter 60x20 |  | 59.6 us | 36.5 us | 1.64x |
| sram | polygon star 10pt small |  | 108.8 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 361.0 us | 192.2 us | 1.88x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.2 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.3 us | 1.73x |
| sram | 1bpp point x1000 |  | 443.5 us | 330.4 us | 1.34x |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.6 us | 602.3 us | 1.09x |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x |
| sram | aa line w1 300x40 | aa |  | 1.19 ms |  |
| sram | aa line w1 300x40 | aa+cache |  | 623.5 us |  |
| sram | aa line w3 short 20x6 | aa |  | 332.8 us |  |
| sram | aa line w3 short 20x6 | aa+cache |  | 332.9 us |  |
| sram | aa polyline 32pt w3 round | aa |  | 28.92 ms |  |
| sram | aa polyline 32pt w3 round | aa+cache |  | 4.35 ms |  |
| sram | aa polygon star small w2 miter | aa |  | 1.53 ms |  |
| sram | aa polygon star small w2 miter | aa+cache |  | 729.0 us |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa |  | 966.6 us |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache |  | 669.5 us |  |
| sram | aa arc 270deg r20 w4 | aa |  | 1.47 ms |  |
| sram | aa arc 270deg r20 w4 | aa+cache |  | 914.6 us |  |
| sram | aa filled circle r8 | aa |  | 431.8 us |  |
| sram | aa filled circle r8 | aa+cache |  | 434.8 us |  |
| sram | aa filled rrect 200x40 r12 | aa |  | 385.5 us |  |
| sram | aa filled rrect 200x40 r12 | aa+cache |  | 905.8 us |  |
| draw | point x1000 |  | 1.13 ms | 1.01 ms | 1.11x |
| draw | line horizontal 300 |  | 3120 ns | 2232 ns | 1.40x |
| draw | line vertical 220 |  | 25.1 us | 27.4 us | 0.92x |
| draw | line diagonal 290x190 |  | 265.3 us | 146.2 us | 1.82x |
| draw | line short 20x6 |  | 11.9 us | 7390 ns | 1.61x |
| draw | line mostly offscreen |  | 296.5 us | 163.9 us | 1.81x |
| draw | rectangle 200x150 |  | 42.1 us | 38.5 us | 1.09x |
| draw | filled rectangle 200x150 |  | 4.71 ms | 4.74 ms | 0.99x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1490 ns | 1603 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.81 ms | 10.85 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.93 ms | 8.07 ms | 1.23x |
| draw | ellipse 200x150 |  | 377.0 us | 386.2 us | 0.98x |
| draw | filled ellipse 200x150 |  | 3.53 ms | 3.44 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 34.5 us | 21.3 us | 1.62x |
| draw | filled ellipse 200x150 clipped |  | 286.8 us | 159.7 us | 1.80x |
| draw | filled ellipse 200x150 alpha |  | 7.65 ms | 6.04 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 169.9 us | 109.9 us | 1.55x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.80 ms | 4.76 ms | 1.01x |
| draw | arc quarter 100x75 |  | 114.4 us | 126.5 us | 0.90x |
| draw | filled arc quarter 100x75 |  | 198.5 us | 132.3 us | 1.50x |
| draw | polygon star 10pt |  | 672.4 us | 462.7 us | 1.45x |
| draw | filled polygon star 10pt evenodd |  | 2.81 ms | 2.00 ms | 1.41x |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.0 us | 1.28x |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.7 us | 602.3 us | 1.10x |
| draw | copy scroll 300x200 within |  | 9.14 ms | 9.07 ms | 1.01x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 77.3 us | 1.00x |
| fmt | 1bpp filled ellipse 200x150 |  | 383.3 us | 283.8 us | 1.35x |
| fmt | 1bpp line diagonal 290x190 |  | 294.3 us | 192.4 us | 1.53x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.50 ms | 6.74 ms | 2.15x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.60 ms | 5.66 ms | 2.05x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.93 ms | 10.85 ms | 1.01x |
| pixel | bitmap clear 320x240 |  | 10.82 ms | 10.86 ms | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 337.9 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.06 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 322.0 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.76 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 702.1 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.49 ms |  |
| gfx3 | math isqrt x1024 |  |  | 868.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 201.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 666.9 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 744.2 us |  |
| gfx3 | math sin_deg x1024 |  |  | 183.7 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.61 ms | 1.83 ms | 9.61x |
| aa | line w1 290x190 | aa+cache | 17.60 ms | 1.44 ms | 12.21x |
| aa | line w1 290x190 | canvas | 3.40 ms |  |  |
| aa | line w5 290x190 | aa | 18.56 ms | 2.26 ms | 8.20x |
| aa | line w5 290x190 | aa+cache | 18.55 ms | 5.50 ms | 3.38x |
| aa | line w5 290x190 | canvas | 4.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us | 320.6 us | 0.51x |
| aa | line w3 short 20x6 | aa+cache | 153.0 us | 321.1 us | 0.48x |
| aa | line w3 short 20x6 | canvas | 419.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 22.72 ms | 73.99 ms | 0.31x |
| aa | polyline 32pt w3 round | aa+cache | 22.70 ms | 17.33 ms | 1.31x |
| aa | polyline 32pt w3 round | canvas | 119.56 ms |  |  |
| aa | polygon star w2 miter | aa | 7.49 ms | 7.07 ms | 1.06x |
| aa | polygon star w2 miter | aa+cache | 7.47 ms | 3.31 ms | 2.26x |
| aa | polygon star w2 miter | canvas | 14.61 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 560.2 us | 506.5 us | 1.11x |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 509.6 us | 1.08x |
| aa | filled rrect 24x24 r6 | canvas | 381.9 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.69 ms | 5.95 ms | 2.13x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.73 ms | 7.32 ms | 1.74x |
| aa | filled rrect 200x150 r24 | canvas | 12.97 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.37 ms | 4.07 ms | 5.25x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.39 ms | 1.96 ms | 10.90x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.78 ms |  |  |
| aa | filled circle r8 | aa | 224.0 us | 428.6 us | 0.52x |
| aa | filled circle r8 | aa+cache | 213.1 us | 429.3 us | 0.50x |
| aa | filled circle r8 | canvas | 321.9 us |  |  |
| aa | filled circle r100 | aa | 16.70 ms | 8.56 ms | 1.95x |
| aa | filled circle r100 | aa+cache | 16.75 ms | 11.22 ms | 1.49x |
| aa | filled circle r100 | canvas | 16.26 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.13 ms | 2.18 ms | 4.19x |
| aa | filled arc 270deg r60 | aa+cache | 9.16 ms | 3.26 ms | 2.81x |
| aa | filled arc 270deg r60 | canvas | 4.73 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.72 ms | 5.74 ms | 1.00x |
| aa | arc 270deg r60 w4 | aa+cache | 5.71 ms | 2.05 ms | 2.79x |
| aa | arc 270deg r60 w4 | canvas | 4.46 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.45 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.50 ms |  |  |
| aa | filled path heart 2 cubics | canvas | 9.99 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.41 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.46 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 3.82 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 6.82 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 3.87 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 5.63 ms |  |
| aa | graph 101pt w4 bevel alpha | aa |  | 19.65 ms |  |
| aa | graph 101pt w4 bevel alpha | aa+cache |  | 4.14 ms |  |
| aa | graph tail 5pt clipped | aa |  | 183.7 us |  |
| aa | graph tail 5pt clipped | aa+cache |  | 184.3 us |  |
| aa | paint rrect 200x150 linear | aa |  | 29.00 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 31.44 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 40.72 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 41.50 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 25.35 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 25.15 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 127.25 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 128.13 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 36.34 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 36.04 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 137.73 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 137.66 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa |  | 431.51 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 431.82 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa |  | 129.21 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 129.50 ms |  |
| aa | stroke circle r100 w3 | aa |  | 9.87 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 3.33 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 416.10 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.44 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.15 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.61 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.24 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 6.10 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 8.83 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 11.31 ms |  |
| aa | filled path cloud 7 quads | aa |  | 3.40 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 5.22 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 4.94 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 10.34 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 6.51 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 11.26 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.67 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 7.71 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 10.67 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 10.79 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.93 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.61 ms | 17.60 ms | 3.40 ms | 1.83 ms | 1.44 ms | 9.61x | 12.21x | 2.36x |
| line w5 290x190 | 18.56 ms | 18.55 ms | 4.70 ms | 2.26 ms | 5.50 ms | 8.20x | 3.38x | 0.86x |
| line w3 short 20x6 | 163.9 us | 153.0 us | 419.4 us | 320.6 us | 321.1 us | 0.51x | 0.48x | 1.31x |
| polyline 32pt w3 round | 22.72 ms | 22.70 ms | 119.56 ms | 73.99 ms | 17.33 ms | 0.31x | 1.31x | 6.90x |
| polygon star w2 miter | 7.49 ms | 7.47 ms | 14.61 ms | 7.07 ms | 3.31 ms | 1.06x | 2.26x | 4.42x |
| filled rrect 24x24 r6 | 560.2 us | 549.2 us | 381.9 us | 506.5 us | 509.6 us | 1.11x | 1.08x | 0.75x |
| filled rrect 200x150 r24 | 12.69 ms | 12.73 ms | 12.97 ms | 5.95 ms | 7.32 ms | 2.13x | 1.74x | 1.77x |
| rrect stroke 200x150 r24 w3 | 21.37 ms | 21.39 ms | 4.78 ms | 4.07 ms | 1.96 ms | 5.25x | 10.90x | 2.43x |
| filled circle r8 | 224.0 us | 213.1 us | 321.9 us | 428.6 us | 429.3 us | 0.52x | 0.50x | 0.75x |
| filled circle r100 | 16.70 ms | 16.75 ms | 16.26 ms | 8.56 ms | 11.22 ms | 1.95x | 1.49x | 1.45x |
| filled arc 270deg r60 | 9.13 ms | 9.16 ms | 4.73 ms | 2.18 ms | 3.26 ms | 4.19x | 2.81x | 1.45x |
| arc 270deg r60 w4 | 5.72 ms | 5.71 ms | 4.46 ms | 5.74 ms | 2.05 ms | 1.00x | 2.79x | 2.18x |
| filled polygon star 10pt |  |  | 11.45 ms | 3.82 ms | 6.82 ms |  |  | 1.68x |
| filled polygon star 10pt evenodd |  |  | 11.50 ms | 3.87 ms | 5.63 ms |  |  | 2.04x |
| filled path heart 2 cubics |  |  | 9.99 ms | 6.24 ms | 6.10 ms |  |  | 1.64x |
| filled path circle r100 2 arcs |  |  | 16.41 ms | 8.83 ms | 11.31 ms |  |  | 1.45x |
| filled path cloud 7 quads |  |  | 8.46 ms | 3.40 ms | 5.22 ms |  |  | 1.62x |
| graph 101pt w4 bevel alpha |  |  |  | 19.65 ms | 4.14 ms |  |  |  |
| graph tail 5pt clipped |  |  |  | 183.7 us | 184.3 us |  |  |  |
| paint rrect 200x150 linear |  |  |  | 29.00 ms | 31.44 ms |  |  |  |
| paint rrect 200x150 radial |  |  |  | 40.72 ms | 41.50 ms |  |  |  |
| paint rrect 200x150 texture |  |  |  | 25.35 ms | 25.15 ms |  |  |  |
| paint rrect 200x150 radial focal |  |  |  | 127.25 ms | 128.13 ms |  |  |  |
| paint rrect 200x150 conic |  |  |  | 36.34 ms | 36.04 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 137.73 ms | 137.66 ms |  |  |  |
| paint stretch 32x32 to 200x150 bicubic |  |  |  | 431.51 ms | 431.82 ms |  |  |  |
| paint stretch 32x32 to 200x150 bilinear |  |  |  | 129.21 ms | 129.50 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 9.87 ms | 3.33 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 416.10 ms | 48.44 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.15 ms | 3.61 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 4.94 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.34 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 6.51 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 11.26 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.67 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 7.71 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 10.67 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 10.79 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.93 ms |  |  |  |

