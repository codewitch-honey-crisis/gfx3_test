## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x |
| sram | point x1000 |  | 318.5 us | 230.5 us | 1.38x |
| sram | line vertical 40 |  | 4006 ns | 3059 ns | 1.31x |
| sram | line diagonal 300x40 |  | 67.6 us | 49.4 us | 1.37x |
| sram | rectangle 200x40 |  | 12.8 us | 8396 ns | 1.53x |
| sram | filled rectangle 200x40 |  | 38.6 us | 38.6 us | 1.00x |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x |
| sram | ellipse 120x40 |  | 109.3 us | 67.5 us | 1.62x |
| sram | filled ellipse 120x40 |  | 87.2 us | 61.2 us | 1.42x |
| sram | filled ellipse 120x40 alpha |  | 564.1 us | 369.7 us | 1.53x |
| sram | rounded rectangle 200x40 r20x4 |  | 91.3 us | 20.7 us | 4.41x |
| sram | filled rounded rect 200x40 r20x4 |  | 98.3 us | 62.1 us | 1.58x |
| sram | arc quarter 60x20 |  | 54.0 us | 31.9 us | 1.69x |
| sram | filled arc quarter 60x20 |  | 48.0 us | 30.1 us | 1.59x |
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
| sram | aa line w1 300x40 | aa |  | 864.7 us |  |
| sram | aa line w1 300x40 | aa+cache |  | 466.9 us |  |
| sram | aa line w3 short 20x6 | aa |  | 102.5 us |  |
| sram | aa line w3 short 20x6 | aa+cache |  | 107.1 us |  |
| sram | aa polyline 32pt w3 round | aa |  | 21.71 ms |  |
| sram | aa polyline 32pt w3 round | aa+cache |  | 3.36 ms |  |
| sram | aa polygon star small w2 miter | aa |  | 1.16 ms |  |
| sram | aa polygon star small w2 miter | aa+cache |  | 507.3 us |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa |  | 722.8 us |  |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache |  | 405.5 us |  |
| sram | aa arc 270deg r20 w4 | aa |  | 1.17 ms |  |
| sram | aa arc 270deg r20 w4 | aa+cache |  | 456.0 us |  |
| sram | aa filled circle r8 | aa |  | 120.4 us |  |
| sram | aa filled circle r8 | aa+cache |  | 120.2 us |  |
| sram | aa filled rrect 200x40 r12 | aa |  | 302.4 us |  |
| sram | aa filled rrect 200x40 r12 | aa+cache |  | 278.9 us |  |
| draw | point x1000 |  | 318.5 us | 234.7 us | 1.36x |
| draw | line horizontal 300 |  | 2677 ns | 2048 ns | 1.31x |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x |
| draw | line diagonal 290x190 |  | 209.5 us | 120.0 us | 1.75x |
| draw | line short 20x6 |  | 9507 ns | 6117 ns | 1.55x |
| draw | line mostly offscreen |  | 234.1 us | 133.6 us | 1.75x |
| draw | rectangle 200x150 |  | 29.4 us | 21.3 us | 1.38x |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1211 ns | 1265 ns | 0.96x |
| draw | filled rectangle 320x240 |  | 348.4 us | 322.4 us | 1.08x |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x |
| draw | ellipse 200x150 |  | 217.6 us | 230.5 us | 0.94x |
| draw | filled ellipse 200x150 |  | 338.2 us | 257.5 us | 1.31x |
| draw | filled ellipse 16x16 |  | 26.1 us | 17.5 us | 1.49x |
| draw | filled ellipse 200x150 clipped |  | 222.1 us | 114.3 us | 1.94x |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x |
| draw | rounded rectangle 200x150 r24x18 |  | 125.6 us | 69.8 us | 1.80x |
| draw | filled rounded rect 200x150 r24x18 |  | 289.6 us | 231.3 us | 1.25x |
| draw | arc quarter 100x75 |  | 92.1 us | 101.2 us | 0.91x |
| draw | filled arc quarter 100x75 |  | 158.4 us | 111.0 us | 1.43x |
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
| gfx3 | filled arc 30deg 200x150 |  |  | 136.1 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 664.6 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 424.0 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 640.5 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 292.4 us |  |
| gfx3 | math isqrt x1024 |  |  | 719.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 175.9 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 606.3 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 72.9 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 714.7 us |  |
| gfx3 | math sin_deg x1024 |  |  | 154.9 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.3 us |  |
| aa | line w1 290x190 | aa | 12.37 ms | 1.36 ms | 9.09x |
| aa | line w1 290x190 | aa+cache | 12.36 ms | 1.09 ms | 11.32x |
| aa | line w1 290x190 | canvas | 2.16 ms |  |  |
| aa | line w5 290x190 | aa | 13.01 ms | 1.69 ms | 7.70x |
| aa | line w5 290x190 | aa+cache | 13.00 ms | 1.49 ms | 8.74x |
| aa | line w5 290x190 | canvas | 2.70 ms |  |  |
| aa | line w3 short 20x6 | aa | 127.5 us | 102.5 us | 1.24x |
| aa | line w3 short 20x6 | aa+cache | 115.6 us | 107.1 us | 1.08x |
| aa | line w3 short 20x6 | canvas | 526.4 us |  |  |
| aa | polyline 32pt w3 round | aa | 13.90 ms | 52.86 ms | 0.26x |
| aa | polyline 32pt w3 round | aa+cache | 13.88 ms | 9.09 ms | 1.53x |
| aa | polyline 32pt w3 round | canvas | 79.58 ms |  |  |
| aa | polygon star w2 miter | aa | 5.30 ms | 5.13 ms | 1.03x |
| aa | polygon star w2 miter | aa+cache | 5.29 ms | 2.17 ms | 2.44x |
| aa | polygon star w2 miter | canvas | 8.67 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 482.0 us | 137.3 us | 3.51x |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 136.4 us | 3.45x |
| aa | filled rrect 24x24 r6 | canvas | 298.6 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 1.16 ms | 6.00x |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 851.9 us | 8.18x |
| aa | filled rrect 200x150 r24 | canvas | 6.47 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 17.52 ms | 2.98 ms | 5.89x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 17.51 ms | 1.19 ms | 14.67x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.87 ms |  |  |
| aa | filled circle r8 | aa | 180.6 us | 119.5 us | 1.51x |
| aa | filled circle r8 | aa+cache | 168.7 us | 119.6 us | 1.41x |
| aa | filled circle r8 | canvas | 234.9 us |  |  |
| aa | filled circle r100 | aa | 8.17 ms | 3.00 ms | 2.72x |
| aa | filled circle r100 | aa+cache | 8.15 ms | 1.53 ms | 5.32x |
| aa | filled circle r100 | canvas | 8.05 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 4.66 ms | 4.52 ms | 1.03x |
| aa | arc 270deg r60 w4 | aa+cache | 4.65 ms | 1.09 ms | 4.26x |
| aa | arc 270deg r60 w4 | canvas | 3.21 ms |  |  |
| aa | filled polygon star 10pt | canvas | 5.49 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.51 ms |  |  |
| aa | filled arc 270deg r60 | aa |  | 1.69 ms |  |
| aa | filled arc 270deg r60 | aa+cache |  | 793.8 us |  |
| aa | filled polygon star 10pt | aa |  | 2.04 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 1.56 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 2.07 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.60 ms |  |
| aa | graph 101pt w4 bevel alpha | aa |  | 15.06 ms |  |
| aa | graph 101pt w4 bevel alpha | aa+cache |  | 2.93 ms |  |
| aa | graph tail 5pt clipped | aa |  | 143.4 us |  |
| aa | graph tail 5pt clipped | aa+cache |  | 143.1 us |  |
| aa | paint rrect 200x150 linear | aa |  | 22.08 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.69 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 30.47 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.77 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 15.51 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.21 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 113.61 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 104.66 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 28.29 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 19.28 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 107.41 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 107.23 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa |  | 344.54 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 344.71 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa |  | 100.53 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 100.70 ms |  |
| aa | stroke circle r100 w3 | aa |  | 7.45 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 1.99 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 282.77 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.89 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 8.53 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.34 ms |  |
| aa | filled path heart 2 cubics | aa |  | 3.88 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 1.26 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 3.34 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.78 ms |  |
| aa | filled path cloud 7 quads | aa |  | 1.68 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 954.3 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.78 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 4.09 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.27 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.58 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.13 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.67 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.70 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.70 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.17 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.16 ms | 1.36 ms | 1.09 ms | 9.09x | 11.32x | 1.98x |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.70 ms | 1.69 ms | 1.49 ms | 7.70x | 8.74x | 1.82x |
| line w3 short 20x6 | 127.5 us | 115.6 us | 526.4 us | 102.5 us | 107.1 us | 1.24x | 1.08x | 4.91x |
| polyline 32pt w3 round | 13.90 ms | 13.88 ms | 79.58 ms | 52.86 ms | 9.09 ms | 0.26x | 1.53x | 8.75x |
| polygon star w2 miter | 5.30 ms | 5.29 ms | 8.67 ms | 5.13 ms | 2.17 ms | 1.03x | 2.44x | 3.99x |
| filled rrect 24x24 r6 | 482.0 us | 470.0 us | 298.6 us | 137.3 us | 136.4 us | 3.51x | 3.45x | 2.19x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.47 ms | 1.16 ms | 851.9 us | 6.00x | 8.18x | 7.59x |
| rrect stroke 200x150 r24 w3 | 17.52 ms | 17.51 ms | 2.87 ms | 2.98 ms | 1.19 ms | 5.89x | 14.67x | 2.40x |
| filled circle r8 | 180.6 us | 168.7 us | 234.9 us | 119.5 us | 119.6 us | 1.51x | 1.41x | 1.96x |
| filled circle r100 | 8.17 ms | 8.15 ms | 8.05 ms | 3.00 ms | 1.53 ms | 2.72x | 5.32x | 5.25x |
| arc 270deg r60 w4 | 4.66 ms | 4.65 ms | 3.21 ms | 4.52 ms | 1.09 ms | 1.03x | 4.26x | 2.94x |
| filled polygon star 10pt |  |  | 5.49 ms | 2.04 ms | 1.56 ms |  |  | 3.52x |
| filled polygon star 10pt evenodd |  |  | 5.51 ms | 2.07 ms | 1.60 ms |  |  | 3.45x |
| filled arc 270deg r60 |  |  |  | 1.69 ms | 793.8 us |  |  |  |
| graph 101pt w4 bevel alpha |  |  |  | 15.06 ms | 2.93 ms |  |  |  |
| graph tail 5pt clipped |  |  |  | 143.4 us | 143.1 us |  |  |  |
| paint rrect 200x150 linear |  |  |  | 22.08 ms | 12.69 ms |  |  |  |
| paint rrect 200x150 radial |  |  |  | 30.47 ms | 21.77 ms |  |  |  |
| paint rrect 200x150 texture |  |  |  | 15.51 ms | 15.21 ms |  |  |  |
| paint rrect 200x150 radial focal |  |  |  | 113.61 ms | 104.66 ms |  |  |  |
| paint rrect 200x150 conic |  |  |  | 28.29 ms | 19.28 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 107.41 ms | 107.23 ms |  |  |  |
| paint stretch 32x32 to 200x150 bicubic |  |  |  | 344.54 ms | 344.71 ms |  |  |  |
| paint stretch 32x32 to 200x150 bilinear |  |  |  | 100.53 ms | 100.70 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 7.45 ms | 1.99 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 282.77 ms | 22.89 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 8.53 ms | 2.34 ms |  |  |  |
| filled path heart 2 cubics |  |  |  | 3.88 ms | 1.26 ms |  |  |  |
| filled path circle r100 2 arcs |  |  |  | 3.34 ms | 1.78 ms |  |  |  |
| filled path cloud 7 quads |  |  |  | 1.68 ms | 954.3 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.78 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.09 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.27 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.58 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.13 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.67 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.70 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.70 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.17 ms |  |  |  |

