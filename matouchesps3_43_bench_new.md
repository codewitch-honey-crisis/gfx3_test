## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x |
| sram | line vertical 40 |  | 3977 ns | 3054 ns | 1.30x |
| sram | line diagonal 300x40 |  | 67.6 us | 49.4 us | 1.37x |
| sram | rectangle 200x40 |  | 12.8 us | 8274 ns | 1.55x |
| sram | filled rectangle 200x40 |  | 38.5 us | 38.6 us | 1.00x |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x |
| sram | ellipse 120x40 |  | 110.0 us | 67.4 us | 1.63x |
| sram | filled ellipse 120x40 |  | 87.4 us | 61.1 us | 1.43x |
| sram | filled ellipse 120x40 alpha |  | 563.5 us | 369.8 us | 1.52x |
| sram | rounded rectangle 200x40 r20x4 |  | 94.3 us | 20.6 us | 4.57x |
| sram | filled rounded rect 200x40 r20x4 |  | 98.4 us | 62.0 us | 1.59x |
| sram | arc quarter 60x20 |  | 56.0 us | 31.9 us | 1.75x |
| sram | filled arc quarter 60x20 |  | 48.1 us | 30.1 us | 1.60x |
| sram | polygon star 10pt small |  | 84.0 us | 45.4 us | 1.85x |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 121.1 us | 1.90x |
| sram | aa line w1 300x40 | aa | 2.91 ms | 865.0 us | 3.37x |
| sram | aa line w1 300x40 | aa+cache | 2.90 ms | 466.8 us | 6.22x |
| sram | aa line w3 short 20x6 | aa | 127.5 us | 100.8 us | 1.26x |
| sram | aa line w3 short 20x6 | aa+cache | 115.5 us | 111.6 us | 1.03x |
| sram | aa polyline 32pt w3 round | aa | 5.30 ms | 21.64 ms | 0.25x |
| sram | aa polyline 32pt w3 round | aa+cache | 5.29 ms | 3.35 ms | 1.58x |
| sram | aa polygon star small w2 miter | aa | 1.28 ms | 1.13 ms | 1.13x |
| sram | aa polygon star small w2 miter | aa+cache | 1.27 ms | 498.1 us | 2.54x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.13 ms | 723.1 us | 8.48x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.12 ms | 388.8 us | 15.74x |
| sram | aa arc 270deg r20 w4 | aa | 1.23 ms | 1.19 ms | 1.03x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.22 ms | 488.1 us | 2.51x |
| sram | aa filled circle r8 | aa | 180.6 us | 120.0 us | 1.50x |
| sram | aa filled circle r8 | aa+cache | 168.7 us | 120.2 us | 1.40x |
| sram | aa filled rrect 200x40 r12 | aa | 2.41 ms | 302.3 us | 7.96x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.39 ms | 277.9 us | 8.61x |
| sram | ega 4bpp point x1000 |  | 3.58 ms | 3.58 ms | 1.00x |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 149.0 us | 6.55x |
| sram | ega 4bpp filled ellipse 120x40 |  | 338.1 us | 179.3 us | 1.89x |
| sram | 1bpp point x1000 |  | 343.5 us | 301.5 us | 1.14x |
| sram | copy 565 to 565 64x40 |  | 30.0 us | 22.4 us | 1.34x |
| sram | copy 888 to 565 64x40 |  | 1.57 ms | 279.7 us | 5.63x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 503.0 us | 468.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 79.2 us | 71.7 us | 1.11x |
| draw | point x1000 |  | 318.5 us | 234.7 us | 1.36x |
| draw | line horizontal 300 |  | 2673 ns | 2044 ns | 1.31x |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x |
| draw | line diagonal 290x190 |  | 209.5 us | 120.0 us | 1.75x |
| draw | line short 20x6 |  | 9502 ns | 6113 ns | 1.55x |
| draw | line mostly offscreen |  | 234.1 us | 133.6 us | 1.75x |
| draw | rectangle 200x150 |  | 29.4 us | 21.2 us | 1.39x |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1207 ns | 1261 ns | 0.96x |
| draw | filled rectangle 320x240 |  | 348.3 us | 322.4 us | 1.08x |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x |
| draw | ellipse 200x150 |  | 219.1 us | 230.4 us | 0.95x |
| draw | filled ellipse 200x150 |  | 338.7 us | 257.4 us | 1.32x |
| draw | filled ellipse 16x16 |  | 26.2 us | 17.4 us | 1.50x |
| draw | filled ellipse 200x150 clipped |  | 222.6 us | 114.1 us | 1.95x |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x |
| draw | rounded rectangle 200x150 r24x18 |  | 127.8 us | 69.8 us | 1.83x |
| draw | filled rounded rect 200x150 r24x18 |  | 290.1 us | 231.2 us | 1.25x |
| draw | arc quarter 100x75 |  | 94.6 us | 101.2 us | 0.93x |
| draw | filled arc quarter 100x75 |  | 158.4 us | 111.0 us | 1.43x |
| draw | polygon star 10pt |  | 370.0 us | 213.3 us | 1.73x |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 644.6 us | 1.85x |
| draw | copy 565 to 565 64x40 |  | 30.0 us | 22.4 us | 1.34x |
| draw | copy 888 to 565 64x40 |  | 1.57 ms | 279.7 us | 5.63x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 503.0 us | 468.2 us | 1.07x |
| draw | copy scroll 300x200 within |  | 392.0 us | 351.7 us | 1.11x |
| fmt | 1bpp filled rectangle 200x150 |  | 66.6 us |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 293.1 us |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 232.9 us |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 7.10 ms |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 4.81 ms |  |  |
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
| gfx3 | surface filled ellipse 200x150 |  |  | 293.0 us |  |
| gfx3 | math isqrt x1024 |  |  | 719.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 175.9 us |  |
| aa | line w1 290x190 | aa | 12.37 ms | 1.36 ms | 9.09x |
| aa | line w1 290x190 | aa+cache | 12.36 ms | 1.09 ms | 11.33x |
| aa | line w1 290x190 | canvas | 2.19 ms |  |  |
| aa | line w5 290x190 | aa | 13.01 ms | 1.69 ms | 7.70x |
| aa | line w5 290x190 | aa+cache | 13.00 ms | 1.49 ms | 8.70x |
| aa | line w5 290x190 | canvas | 2.75 ms |  |  |
| aa | line w3 short 20x6 | aa | 127.5 us | 100.8 us | 1.27x |
| aa | line w3 short 20x6 | aa+cache | 115.5 us | 110.6 us | 1.05x |
| aa | line w3 short 20x6 | canvas | 529.3 us |  |  |
| aa | polyline 32pt w3 round | aa | 14.32 ms | 52.79 ms | 0.27x |
| aa | polyline 32pt w3 round | aa+cache | 14.31 ms | 9.08 ms | 1.58x |
| aa | polyline 32pt w3 round | canvas | 79.57 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.65 ms | 14.94 ms | 0.85x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.65 ms | 2.94 ms | 4.30x |
| aa | graph 101pt w4 bevel alpha | canvas | 8.75 ms |  |  |
| aa | graph tail 5pt clipped | aa | 236.6 us | 142.5 us | 1.66x |
| aa | graph tail 5pt clipped | aa+cache | 222.2 us | 142.8 us | 1.56x |
| aa | graph tail 5pt clipped | canvas | 560.1 us |  |  |
| aa | polygon star w2 miter | aa | 5.47 ms | 5.06 ms | 1.08x |
| aa | polygon star w2 miter | aa+cache | 5.46 ms | 2.17 ms | 2.52x |
| aa | polygon star w2 miter | canvas | 8.69 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 481.9 us | 137.1 us | 3.52x |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 137.2 us | 3.43x |
| aa | filled rrect 24x24 r6 | canvas | 307.2 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 1.16 ms | 6.00x |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 854.7 us | 8.15x |
| aa | filled rrect 200x150 r24 | canvas | 6.48 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 20.98 ms | 2.98 ms | 7.05x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 20.97 ms | 1.17 ms | 17.98x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.93 ms |  |  |
| aa | filled circle r8 | aa | 180.6 us | 120.0 us | 1.50x |
| aa | filled circle r8 | aa+cache | 168.7 us | 120.2 us | 1.40x |
| aa | filled circle r8 | canvas | 236.5 us |  |  |
| aa | filled circle r100 | aa | 8.17 ms | 3.00 ms | 2.72x |
| aa | filled circle r100 | aa+cache | 8.15 ms | 1.53 ms | 5.32x |
| aa | filled circle r100 | canvas | 8.06 ms |  |  |
| aa | filled arc 270deg r60 | aa | 6.44 ms | 1.70 ms | 3.80x |
| aa | filled arc 270deg r60 | aa+cache | 6.43 ms | 813.2 us | 7.91x |
| aa | filled arc 270deg r60 | canvas | 2.65 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.59 ms | 4.58 ms | 1.22x |
| aa | arc 270deg r60 w4 | aa+cache | 5.58 ms | 1.16 ms | 4.81x |
| aa | arc 270deg r60 w4 | canvas | 3.26 ms |  |  |
| aa | filled polygon star 10pt | canvas | 5.48 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.50 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 15.03 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 26.39 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 18.10 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 26.36 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 28.70 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 16.27 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 21.58 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 795.9 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 7.05 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 28.37 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1148.50 ms | 67.56 ms | 17.00x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1541.53 ms | 221.79 ms | 6.95x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.73 ms | 15.27 ms | 2.01x |
| aa | filled path heart 2 cubics | canvas | 5.05 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 8.22 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 4.53 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 2.04 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 1.56 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 2.07 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.60 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 22.07 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.67 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 30.48 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.76 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 15.61 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.29 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 104.56 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 95.59 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 28.29 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 19.30 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.52 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.29 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.27 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 16.96 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 23.26 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 13.43 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 28.86 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 17.18 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 810.1 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 689.7 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 7.86 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 4.52 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.42 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 221.96 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.71 ms |  |
| aa | stroke circle r100 w3 | aa |  | 7.45 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 1.98 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 282.42 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.80 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 8.54 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.37 ms |  |
| aa | filled path heart 2 cubics | aa |  | 3.87 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 1.26 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 3.34 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.78 ms |  |
| aa | filled path cloud 7 quads | aa |  | 1.64 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 946.3 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.78 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 4.08 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.26 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.58 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.13 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.64 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.76 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.67 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.16 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.19 ms | 1.36 ms | 1.09 ms | 9.09x | 11.33x | 2.00x |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.75 ms | 1.69 ms | 1.49 ms | 7.70x | 8.70x | 1.84x |
| line w3 short 20x6 | 127.5 us | 115.5 us | 529.3 us | 100.8 us | 110.6 us | 1.27x | 1.05x | 4.79x |
| polyline 32pt w3 round | 14.32 ms | 14.31 ms | 79.57 ms | 52.79 ms | 9.08 ms | 0.27x | 1.58x | 8.77x |
| graph 101pt w4 bevel alpha | 12.65 ms | 12.65 ms | 8.75 ms | 14.94 ms | 2.94 ms | 0.85x | 4.30x | 2.97x |
| graph tail 5pt clipped | 236.6 us | 222.2 us | 560.1 us | 142.5 us | 142.8 us | 1.66x | 1.56x | 3.92x |
| polygon star w2 miter | 5.47 ms | 5.46 ms | 8.69 ms | 5.06 ms | 2.17 ms | 1.08x | 2.52x | 4.01x |
| filled rrect 24x24 r6 | 481.9 us | 470.0 us | 307.2 us | 137.1 us | 137.2 us | 3.52x | 3.43x | 2.24x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.48 ms | 1.16 ms | 854.7 us | 6.00x | 8.15x | 7.58x |
| rrect stroke 200x150 r24 w3 | 20.98 ms | 20.97 ms | 2.93 ms | 2.98 ms | 1.17 ms | 7.05x | 17.98x | 2.51x |
| filled circle r8 | 180.6 us | 168.7 us | 236.5 us | 120.0 us | 120.2 us | 1.50x | 1.40x | 1.97x |
| filled circle r100 | 8.17 ms | 8.15 ms | 8.06 ms | 3.00 ms | 1.53 ms | 2.72x | 5.32x | 5.26x |
| filled arc 270deg r60 | 6.44 ms | 6.43 ms | 2.65 ms | 1.70 ms | 813.2 us | 3.80x | 7.91x | 3.26x |
| arc 270deg r60 w4 | 5.59 ms | 5.58 ms | 3.26 ms | 4.58 ms | 1.16 ms | 1.22x | 4.81x | 2.81x |
| filled polygon star 10pt |  |  | 5.48 ms | 2.04 ms | 1.56 ms |  |  | 3.52x |
| filled polygon star 10pt evenodd |  |  | 5.50 ms | 2.07 ms | 1.60 ms |  |  | 3.44x |
| paint rrect 200x150 linear |  |  | 15.03 ms | 22.07 ms | 12.67 ms |  |  | 1.19x |
| paint rrect 200x150 radial |  |  | 26.39 ms | 30.48 ms | 21.76 ms |  |  | 1.21x |
| paint rrect 200x150 texture |  |  | 18.10 ms | 15.61 ms | 15.29 ms |  |  | 1.18x |
| paint rrect 200x150 radial focal |  |  | 26.36 ms | 104.56 ms | 95.59 ms |  |  | 0.28x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.70 ms | 17.27 ms | 16.96 ms |  |  | 1.69x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.27 ms | 23.26 ms | 13.43 ms |  |  | 1.21x |
| paint circle r100 linear alpha |  |  | 21.58 ms | 28.86 ms | 17.18 ms |  |  | 1.26x |
| paint rrect 24x24 linear |  |  | 795.9 us | 810.1 us | 689.7 us |  |  | 1.15x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.05 ms | 7.86 ms | 4.52 ms |  |  | 1.56x |
| paint stretch 32x32 to 200x150 nearest | 30.73 ms |  | 28.37 ms | 15.27 ms | 15.42 ms | 2.01x |  | 1.84x |
| paint stretch 32x32 to 200x150 bilinear | 1148.50 ms |  |  | 67.56 ms | 67.71 ms | 17.00x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1541.53 ms |  |  | 221.79 ms | 221.96 ms | 6.95x |  |  |
| filled path heart 2 cubics |  |  | 5.05 ms | 3.87 ms | 1.26 ms |  |  | 4.01x |
| filled path circle r100 2 arcs |  |  | 8.22 ms | 3.34 ms | 1.78 ms |  |  | 4.63x |
| filled path cloud 7 quads |  |  | 4.53 ms | 1.64 ms | 946.3 us |  |  | 4.79x |
| paint rrect 200x150 conic |  |  |  | 28.29 ms | 19.30 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.52 ms | 76.29 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 7.45 ms | 1.98 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 282.42 ms | 22.80 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 8.54 ms | 2.37 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.78 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.08 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.26 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.58 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.13 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.64 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.76 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.67 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.16 ms |  |  |  |

