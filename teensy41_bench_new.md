## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 27.2 us | 25.8 us | 1.05x |
| sram | point x1000 |  | 78.4 us | 33.4 us | 2.35x |
| sram | line vertical 40 |  | 1179 ns | 592 ns | 1.99x |
| sram | line diagonal 300x40 |  | 17.5 us | 13.9 us | 1.26x |
| sram | rectangle 200x40 |  | 4132 ns | 2087 ns | 1.98x |
| sram | filled rectangle 200x40 |  | 14.8 us | 14.4 us | 1.03x |
| sram | filled rectangle 200x40 alpha |  | 246.0 us | 111.5 us | 2.21x |
| sram | ellipse 120x40 |  | 32.3 us | 21.8 us | 1.48x |
| sram | filled ellipse 120x40 |  | 29.6 us | 19.6 us | 1.51x |
| sram | filled ellipse 120x40 alpha |  | 141.9 us | 66.1 us | 2.15x |
| sram | rounded rectangle 200x40 r20x4 |  | 23.5 us | 6883 ns | 3.42x |
| sram | filled rounded rect 200x40 r20x4 |  | 31.7 us | 21.0 us | 1.51x |
| sram | arc quarter 60x20 |  | 15.0 us | 11.2 us | 1.34x |
| sram | filled arc quarter 60x20 |  | 16.6 us | 10.4 us | 1.59x |
| sram | polygon star 10pt small |  | 27.7 us | 17.0 us | 1.63x |
| sram | filled polygon star 10pt small evenodd |  | 77.8 us | 34.0 us | 2.28x |
| sram | aa line w1 300x40 | aa | 517.1 us | 252.6 us | 2.05x |
| sram | aa line w1 300x40 | aa+cache | 516.7 us | 130.3 us | 3.97x |
| sram | aa line w3 short 20x6 | aa | 21.2 us | 32.4 us | 0.65x |
| sram | aa line w3 short 20x6 | aa+cache | 20.8 us | 32.5 us | 0.64x |
| sram | aa polyline 32pt w3 round | aa | 1.19 ms | 7.48 ms | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 1.19 ms | 954.4 us | 1.25x |
| sram | aa polygon star small w2 miter | aa | 340.1 us | 386.8 us | 0.88x |
| sram | aa polygon star small w2 miter | aa+cache | 339.6 us | 149.0 us | 2.28x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 807.8 us | 239.3 us | 3.38x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 807.3 us | 120.0 us | 6.73x |
| sram | aa arc 270deg r20 w4 | aa | 177.6 us | 367.3 us | 0.48x |
| sram | aa arc 270deg r20 w4 | aa+cache | 177.1 us | 124.9 us | 1.42x |
| sram | aa filled circle r8 | aa | 27.8 us | 42.8 us | 0.65x |
| sram | aa filled circle r8 | aa+cache | 27.4 us | 42.9 us | 0.64x |
| sram | aa filled rrect 200x40 r12 | aa | 277.0 us | 106.6 us | 2.60x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 276.7 us | 99.1 us | 2.79x |
| sram | ega 4bpp point x1000 |  | 850.1 us | 833.4 us | 1.02x |
| sram | ega 4bpp ellipse 120x40 |  | 271.3 us | 34.5 us | 7.87x |
| sram | ega 4bpp filled ellipse 120x40 |  | 74.2 us | 23.8 us | 3.12x |
| sram | 1bpp point x1000 |  | 85.0 us | 46.7 us | 1.82x |
| sram | copy 565 to 565 64x40 |  | 6448 ns | 4599 ns | 1.40x |
| sram | copy 888 to 565 64x40 |  | 378.0 us | 61.8 us | 6.12x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 130.3 us | 104.9 us | 1.24x |
| sram | copy scroll 300x40 within |  | 15.3 us | 13.5 us | 1.13x |
| draw | point x1000 |  | 78.4 us | 33.4 us | 2.35x |
| draw | line horizontal 300 |  | 1093 ns | 722 ns | 1.51x |
| draw | line vertical 220 |  | 4164 ns | 2132 ns | 1.95x |
| draw | line diagonal 290x190 |  | 65.7 us | 42.5 us | 1.54x |
| draw | line short 20x6 |  | 2916 ns | 2054 ns | 1.42x |
| draw | line mostly offscreen |  | 72.9 us | 47.4 us | 1.54x |
| draw | rectangle 200x150 |  | 8527 ns | 5903 ns | 1.44x |
| draw | filled rectangle 200x150 |  | 65.5 us | 64.8 us | 1.01x |
| draw | filled rectangle 4x4 (per-call cost) |  | 405 ns | 346 ns | 1.17x |
| draw | filled rectangle 320x240 |  | 209.9 us | 211.2 us | 0.99x |
| draw | filled rectangle 200x150 alpha |  | 966.9 us | 466.2 us | 2.07x |
| draw | ellipse 200x150 |  | 63.6 us | 72.5 us | 0.88x |
| draw | filled ellipse 200x150 |  | 127.5 us | 86.0 us | 1.48x |
| draw | filled ellipse 16x16 |  | 9489 ns | 6192 ns | 1.53x |
| draw | filled ellipse 200x150 clipped |  | 71.9 us | 36.3 us | 1.98x |
| draw | filled ellipse 200x150 alpha |  | 840.0 us | 404.5 us | 2.08x |
| draw | rounded rectangle 200x150 r24x18 |  | 33.0 us | 20.5 us | 1.60x |
| draw | filled rounded rect 200x150 r24x18 |  | 112.7 us | 88.8 us | 1.27x |
| draw | arc quarter 100x75 |  | 26.3 us | 33.2 us | 0.79x |
| draw | filled arc quarter 100x75 |  | 56.9 us | 37.1 us | 1.53x |
| draw | polygon star 10pt |  | 112.5 us | 70.5 us | 1.60x |
| draw | filled polygon star 10pt evenodd |  | 403.0 us | 183.4 us | 2.20x |
| draw | copy 565 to 565 64x40 |  | 6444 ns | 4620 ns | 1.39x |
| draw | copy 888 to 565 64x40 |  | 373.8 us | 61.7 us | 6.05x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 131.3 us | 104.9 us | 1.25x |
| draw | copy scroll 300x200 within |  | 222.4 us | 213.8 us | 1.04x |
| fmt | 1bpp filled rectangle 200x150 |  | 18.7 us |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 105.8 us |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 65.4 us |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 229.0 us |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 259.0 us |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 51.2 us | 27.3 us | 1.87x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 163.1 us | 62.9 us | 2.59x |
| pixel | bitmap fill 320x240 |  | 214.7 us | 222.7 us | 0.96x |
| pixel | bitmap clear 320x240 |  | 205.2 us | 211.0 us | 0.97x |
| gfx3 | arc 270deg 200x150 |  |  | 81.7 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 84.8 us |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 63.4 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 172.4 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 103.6 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 183.0 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 102.9 us |  |
| gfx3 | math isqrt x1024 |  |  | 209.7 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 22.2 us |  |
| aa | line w1 290x190 | aa | 2.16 ms | 407.1 us | 5.31x |
| aa | line w1 290x190 | aa+cache | 2.16 ms | 318.2 us | 6.80x |
| aa | line w1 290x190 | canvas | 500.5 us |  |  |
| aa | line w5 290x190 | aa | 2.29 ms | 563.5 us | 4.06x |
| aa | line w5 290x190 | aa+cache | 2.29 ms | 505.9 us | 4.52x |
| aa | line w5 290x190 | canvas | 586.4 us |  |  |
| aa | line w3 short 20x6 | aa | 21.2 us | 32.4 us | 0.65x |
| aa | line w3 short 20x6 | aa+cache | 20.8 us | 32.5 us | 0.64x |
| aa | line w3 short 20x6 | canvas | 54.8 us |  |  |
| aa | polyline 32pt w3 round | aa | 3.60 ms | 17.85 ms | 0.20x |
| aa | polyline 32pt w3 round | aa+cache | 3.60 ms | 2.62 ms | 1.38x |
| aa | polyline 32pt w3 round | canvas | 16.87 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.91 ms | 5.41 ms | 0.54x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.91 ms | 864.3 us | 3.37x |
| aa | graph 101pt w4 bevel alpha | canvas | 2.16 ms |  |  |
| aa | graph tail 5pt clipped | aa | 59.6 us | 45.9 us | 1.30x |
| aa | graph tail 5pt clipped | aa+cache | 59.2 us | 46.0 us | 1.29x |
| aa | graph tail 5pt clipped | canvas | 71.1 us |  |  |
| aa | polygon star w2 miter | aa | 1.32 ms | 1.70 ms | 0.77x |
| aa | polygon star w2 miter | aa+cache | 1.32 ms | 638.4 us | 2.07x |
| aa | polygon star w2 miter | canvas | 1.80 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 51.2 us | 51.2 us | 1.00x |
| aa | filled rrect 24x24 r6 | aa+cache | 50.9 us | 51.3 us | 0.99x |
| aa | filled rrect 24x24 r6 | canvas | 47.0 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 760.0 us | 425.0 us | 1.79x |
| aa | filled rrect 200x150 r24 | aa+cache | 759.7 us | 322.0 us | 2.36x |
| aa | filled rrect 200x150 r24 | canvas | 273.8 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.84 ms | 991.1 us | 2.87x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.84 ms | 349.0 us | 8.14x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 568.1 us |  |  |
| aa | filled circle r8 | aa | 27.8 us | 42.8 us | 0.65x |
| aa | filled circle r8 | aa+cache | 27.5 us | 42.9 us | 0.64x |
| aa | filled circle r8 | canvas | 53.3 us |  |  |
| aa | filled circle r100 | aa | 1.57 ms | 1.06 ms | 1.47x |
| aa | filled circle r100 | aa+cache | 1.56 ms | 555.5 us | 2.82x |
| aa | filled circle r100 | canvas | 654.5 us |  |  |
| aa | filled arc 270deg r60 | aa | 1.09 ms | 598.9 us | 1.82x |
| aa | filled arc 270deg r60 | aa+cache | 1.09 ms | 283.8 us | 3.84x |
| aa | filled arc 270deg r60 | canvas | 279.2 us |  |  |
| aa | arc 270deg r60 w4 | aa | 868.8 us | 1.50 ms | 0.58x |
| aa | arc 270deg r60 w4 | aa+cache | 868.4 us | 323.8 us | 2.68x |
| aa | arc 270deg r60 w4 | canvas | 712.6 us |  |  |
| aa | filled polygon star 10pt | canvas | 755.7 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 764.0 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 3.14 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 4.88 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 4.08 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 4.88 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 7.51 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 3.34 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 4.68 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 160.9 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.61 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 7.17 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 63.17 ms | 18.20 ms | 3.47x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 162.58 ms | 62.88 ms | 2.59x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 7.26 ms | 2.97 ms | 2.45x |
| aa | filled path heart 2 cubics | canvas | 542.7 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 665.8 us |  |  |
| aa | filled path cloud 7 quads | canvas | 404.4 us |  |  |
| aa | filled polygon star 10pt | aa |  | 676.1 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 550.7 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 689.3 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 573.5 us |  |
| aa | paint rrect 200x150 linear | aa |  | 4.66 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 2.23 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 6.37 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 4.15 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 3.15 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 3.05 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 9.07 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 6.69 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 6.76 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 4.49 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 21.89 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 21.79 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 3.89 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 3.81 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 4.97 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 2.37 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 6.42 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 3.48 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 192.3 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 155.5 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 2.25 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 1.19 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 3.05 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 62.94 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 18.24 ms |  |
| aa | stroke circle r100 w3 | aa |  | 2.55 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 600.9 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 89.05 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 5.75 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 2.72 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 684.6 us |  |
| aa | filled path heart 2 cubics | aa |  | 1.17 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 431.7 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 1.01 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 579.6 us |  |
| aa | filled path cloud 7 quads | aa |  | 535.0 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 316.0 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 757.6 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 995.6 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 435.2 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 566.1 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 429.6 us |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 575.5 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 606.9 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 611.8 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 402.9 us |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.16 ms | 2.16 ms | 500.5 us | 407.1 us | 318.2 us | 5.31x | 6.80x | 1.57x |
| line w5 290x190 | 2.29 ms | 2.29 ms | 586.4 us | 563.5 us | 505.9 us | 4.06x | 4.52x | 1.16x |
| line w3 short 20x6 | 21.2 us | 20.8 us | 54.8 us | 32.4 us | 32.5 us | 0.65x | 0.64x | 1.69x |
| polyline 32pt w3 round | 3.60 ms | 3.60 ms | 16.87 ms | 17.85 ms | 2.62 ms | 0.20x | 1.38x | 6.45x |
| graph 101pt w4 bevel alpha | 2.91 ms | 2.91 ms | 2.16 ms | 5.41 ms | 864.3 us | 0.54x | 3.37x | 2.50x |
| graph tail 5pt clipped | 59.6 us | 59.2 us | 71.1 us | 45.9 us | 46.0 us | 1.30x | 1.29x | 1.55x |
| polygon star w2 miter | 1.32 ms | 1.32 ms | 1.80 ms | 1.70 ms | 638.4 us | 0.77x | 2.07x | 2.82x |
| filled rrect 24x24 r6 | 51.2 us | 50.9 us | 47.0 us | 51.2 us | 51.3 us | 1.00x | 0.99x | 0.92x |
| filled rrect 200x150 r24 | 760.0 us | 759.7 us | 273.8 us | 425.0 us | 322.0 us | 1.79x | 2.36x | 0.85x |
| rrect stroke 200x150 r24 w3 | 2.84 ms | 2.84 ms | 568.1 us | 991.1 us | 349.0 us | 2.87x | 8.14x | 1.63x |
| filled circle r8 | 27.8 us | 27.5 us | 53.3 us | 42.8 us | 42.9 us | 0.65x | 0.64x | 1.24x |
| filled circle r100 | 1.57 ms | 1.56 ms | 654.5 us | 1.06 ms | 555.5 us | 1.47x | 2.82x | 1.18x |
| filled arc 270deg r60 | 1.09 ms | 1.09 ms | 279.2 us | 598.9 us | 283.8 us | 1.82x | 3.84x | 0.98x |
| arc 270deg r60 w4 | 868.8 us | 868.4 us | 712.6 us | 1.50 ms | 323.8 us | 0.58x | 2.68x | 2.20x |
| filled polygon star 10pt |  |  | 755.7 us | 676.1 us | 550.7 us |  |  | 1.37x |
| filled polygon star 10pt evenodd |  |  | 764.0 us | 689.3 us | 573.5 us |  |  | 1.33x |
| paint rrect 200x150 linear |  |  | 3.14 ms | 4.66 ms | 2.23 ms |  |  | 1.41x |
| paint rrect 200x150 radial |  |  | 4.88 ms | 6.37 ms | 4.15 ms |  |  | 1.18x |
| paint rrect 200x150 texture |  |  | 4.08 ms | 3.15 ms | 3.05 ms |  |  | 1.34x |
| paint rrect 200x150 radial focal |  |  | 4.88 ms | 9.07 ms | 6.69 ms |  |  | 0.73x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 7.51 ms | 3.89 ms | 3.81 ms |  |  | 1.97x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 3.34 ms | 4.97 ms | 2.37 ms |  |  | 1.41x |
| paint circle r100 linear alpha |  |  | 4.68 ms | 6.42 ms | 3.48 ms |  |  | 1.34x |
| paint rrect 24x24 linear |  |  | 160.9 us | 192.3 us | 155.5 us |  |  | 1.03x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.61 ms | 2.25 ms | 1.19 ms |  |  | 1.36x |
| paint stretch 32x32 to 200x150 nearest | 7.26 ms |  | 7.17 ms | 2.97 ms | 3.05 ms | 2.45x |  | 2.35x |
| paint stretch 32x32 to 200x150 bilinear | 63.17 ms |  |  | 18.20 ms | 18.24 ms | 3.47x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 162.58 ms |  |  | 62.88 ms | 62.94 ms | 2.59x |  |  |
| filled path heart 2 cubics |  |  | 542.7 us | 1.17 ms | 431.7 us |  |  | 1.26x |
| filled path circle r100 2 arcs |  |  | 665.8 us | 1.01 ms | 579.6 us |  |  | 1.15x |
| filled path cloud 7 quads |  |  | 404.4 us | 535.0 us | 316.0 us |  |  | 1.28x |
| paint rrect 200x150 conic |  |  |  | 6.76 ms | 4.49 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 21.89 ms | 21.79 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.55 ms | 600.9 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 89.05 ms | 5.75 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 2.72 ms | 684.6 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 757.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 995.6 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 435.2 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 566.1 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 429.6 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 575.5 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 606.9 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 611.8 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 402.9 us |  |  |  |

