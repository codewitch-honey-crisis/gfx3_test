## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 597 ns | 111 ns | 5.36x |
| sram | point x1000 |  | 7922 ns | 2402 ns | 3.30x |
| sram | line vertical 40 |  | 77 ns | 17 ns | 4.40x |
| sram | line diagonal 300x40 |  | 1720 ns | 675 ns | 2.55x |
| sram | rectangle 200x40 |  | 254 ns | 59 ns | 4.27x |
| sram | filled rectangle 200x40 |  | 501 ns | 440 ns | 1.14x |
| sram | filled rectangle 200x40 alpha |  | 9124 ns | 2203 ns | 4.14x |
| sram | ellipse 120x40 |  | 1900 ns | 794 ns | 2.39x |
| sram | filled ellipse 120x40 |  | 1870 ns | 677 ns | 2.76x |
| sram | filled ellipse 120x40 alpha |  | 5784 ns | 1599 ns | 3.62x |
| sram | rounded rectangle 200x40 r20x4 |  | 1076 ns | 220 ns | 4.90x |
| sram | filled rounded rect 200x40 r20x4 |  | 1452 ns | 671 ns | 2.16x |
| sram | arc quarter 60x20 |  | 650 ns | 330 ns | 1.97x |
| sram | filled arc quarter 60x20 |  | 1027 ns | 373 ns | 2.75x |
| sram | polygon star 10pt small |  | 2206 ns | 417 ns | 5.29x |
| sram | filled polygon star 10pt small evenodd |  | 3349 ns | 1264 ns | 2.65x |
| sram | aa line w1 300x40 | aa | 21.1 us | 8467 ns | 2.49x |
| sram | aa line w1 300x40 | aa+cache | 21.0 us | 3949 ns | 5.32x |
| sram | aa line w3 short 20x6 | aa | 900 ns | 1005 ns | 0.89x |
| sram | aa line w3 short 20x6 | aa+cache | 714 ns | 1013 ns | 0.71x |
| sram | aa polyline 32pt w3 round | aa | 39.1 us | 251.1 us | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 39.1 us | 52.3 us | 0.75x |
| sram | aa polygon star small w2 miter | aa | 11.2 us | 12.1 us | 0.93x |
| sram | aa polygon star small w2 miter | aa+cache | 11.2 us | 4718 ns | 2.38x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 21.6 us | 6855 ns | 3.15x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 21.5 us | 3972 ns | 5.42x |
| sram | aa arc 270deg r20 w4 | aa | 4877 ns | 11.1 us | 0.44x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4817 ns | 3908 ns | 1.23x |
| sram | aa filled circle r8 | aa | 854 ns | 1190 ns | 0.72x |
| sram | aa filled circle r8 | aa+cache | 831 ns | 1189 ns | 0.70x |
| sram | aa filled rrect 200x40 r12 | aa | 8629 ns | 2761 ns | 3.12x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 8670 ns | 2422 ns | 3.58x |
| sram | ega 4bpp point x1000 |  | 59.8 us | 31.7 us | 1.89x |
| sram | ega 4bpp ellipse 120x40 |  | 15.2 us | 1395 ns | 10.90x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4643 ns | 1533 ns | 3.03x |
| sram | 1bpp point x1000 |  | 9247 ns | 2427 ns | 3.81x |
| sram | copy 565 to 565 64x40 |  | 196 ns | 102 ns | 1.92x |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1678 ns | 14.93x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4089 ns | 4260 ns | 0.96x |
| sram | copy scroll 300x40 within |  | 337 ns | 166 ns | 2.03x |
| draw | point x1000 |  | 8786 ns | 2572 ns | 3.42x |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.69x |
| draw | line vertical 220 |  | 239 ns | 58 ns | 4.09x |
| draw | line diagonal 290x190 |  | 6052 ns | 1312 ns | 4.61x |
| draw | line short 20x6 |  | 276 ns | 96 ns | 2.86x |
| draw | line mostly offscreen |  | 6737 ns | 1366 ns | 4.93x |
| draw | rectangle 200x150 |  | 475 ns | 115 ns | 4.14x |
| draw | filled rectangle 200x150 |  | 1814 ns | 1623 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.35x |
| draw | filled rectangle 320x240 |  | 2970 ns | 1898 ns | 1.56x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 8499 ns | 4.01x |
| draw | ellipse 200x150 |  | 3798 ns | 2142 ns | 1.77x |
| draw | filled ellipse 200x150 |  | 7334 ns | 2638 ns | 2.78x |
| draw | filled ellipse 16x16 |  | 731 ns | 255 ns | 2.87x |
| draw | filled ellipse 200x150 clipped |  | 5119 ns | 1253 ns | 4.09x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 7607 ns | 4.24x |
| draw | rounded rectangle 200x150 r24x18 |  | 1543 ns | 618 ns | 2.50x |
| draw | filled rounded rect 200x150 r24x18 |  | 5488 ns | 2484 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1160 ns | 875 ns | 1.33x |
| draw | filled arc quarter 100x75 |  | 3717 ns | 1283 ns | 2.90x |
| draw | polygon star 10pt |  | 9593 ns | 1973 ns | 4.86x |
| draw | filled polygon star 10pt evenodd |  | 17.2 us | 6591 ns | 2.61x |
| draw | copy 565 to 565 64x40 |  | 196 ns | 102 ns | 1.91x |
| draw | copy 888 to 565 64x40 |  | 25.0 us | 1664 ns | 15.01x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4118 ns | 4265 ns | 0.97x |
| draw | copy scroll 300x200 within |  | 1944 ns | 1560 ns | 1.25x |
| fmt | 1bpp filled rectangle 200x150 |  | 524 ns |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 6315 ns |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 5840 ns |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 34.6 us |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 33.3 us |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 7055 ns | 1011 ns | 6.98x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4146 ns | 2.58x |
| pixel | bitmap fill 320x240 |  | 2994 ns | 1881 ns | 1.59x |
| pixel | bitmap clear 320x240 |  | 2061 ns | 2025 ns | 1.02x |
| gfx3 | arc 270deg 200x150 |  |  | 2118 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2721 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1445 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4579 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4204 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6577 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3546 ns |  |
| gfx3 | math isqrt x1024 |  |  | 30.4 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 293 ns |  |
| aa | line w1 290x190 | aa | 87.8 us | 12.4 us | 7.11x |
| aa | line w1 290x190 | aa+cache | 87.0 us | 8996 ns | 9.67x |
| aa | line w1 290x190 | canvas | 15.8 us |  |  |
| aa | line w5 290x190 | aa | 96.2 us | 16.8 us | 5.72x |
| aa | line w5 290x190 | aa+cache | 95.7 us | 15.6 us | 6.14x |
| aa | line w5 290x190 | canvas | 20.4 us |  |  |
| aa | line w3 short 20x6 | aa | 731 ns | 1015 ns | 0.72x |
| aa | line w3 short 20x6 | aa+cache | 717 ns | 1005 ns | 0.71x |
| aa | line w3 short 20x6 | canvas | 1900 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.4 us | 618.6 us | 0.19x |
| aa | polyline 32pt w3 round | aa+cache | 119.7 us | 139.6 us | 0.86x |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 131.4 us | 270.6 us | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.7 us | 39.9 us | 3.25x |
| aa | graph 101pt w4 bevel alpha | canvas | 87.4 us |  |  |
| aa | graph tail 5pt clipped | aa | 1760 ns | 1208 ns | 1.46x |
| aa | graph tail 5pt clipped | aa+cache | 1701 ns | 1214 ns | 1.40x |
| aa | graph tail 5pt clipped | canvas | 2630 ns |  |  |
| aa | polygon star w2 miter | aa | 52.1 us | 54.9 us | 0.95x |
| aa | polygon star w2 miter | aa+cache | 52.2 us | 20.5 us | 2.55x |
| aa | polygon star w2 miter | canvas | 70.9 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1562 ns | 1467 ns | 1.06x |
| aa | filled rrect 24x24 r6 | aa+cache | 1526 ns | 1440 ns | 1.06x |
| aa | filled rrect 24x24 r6 | canvas | 1535 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 21.9 us | 11.0 us | 1.99x |
| aa | filled rrect 200x150 r24 | aa+cache | 21.8 us | 7614 ns | 2.86x |
| aa | filled rrect 200x150 r24 | canvas | 6940 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 73.1 us | 28.6 us | 2.56x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 73.3 us | 11.7 us | 6.27x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 24.1 us |  |  |
| aa | filled circle r8 | aa | 855 ns | 1189 ns | 0.72x |
| aa | filled circle r8 | aa+cache | 829 ns | 1186 ns | 0.70x |
| aa | filled circle r8 | canvas | 1640 ns |  |  |
| aa | filled circle r100 | aa | 58.8 us | 29.4 us | 2.00x |
| aa | filled circle r100 | aa+cache | 59.0 us | 14.4 us | 4.09x |
| aa | filled circle r100 | canvas | 19.7 us |  |  |
| aa | filled arc 270deg r60 | aa | 43.3 us | 16.8 us | 2.58x |
| aa | filled arc 270deg r60 | aa+cache | 43.5 us | 8349 ns | 5.20x |
| aa | filled arc 270deg r60 | canvas | 9959 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 26.6 us | 45.6 us | 0.58x |
| aa | arc 270deg r60 w4 | aa+cache | 25.9 us | 10.6 us | 2.46x |
| aa | arc 270deg r60 w4 | canvas | 23.8 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.9 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.2 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 298.1 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 307.4 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 356.8 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 307.7 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 438.5 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 296.7 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 366.7 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 9043 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.8 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 391.2 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 369.8 us | 6.24x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.47 ms | 1.13 ms | 6.60x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 455.8 us | 91.0 us | 5.01x |
| aa | filled path heart 2 cubics | canvas | 20.8 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.9 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.3 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.3 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.3 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.4 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.6 us |  |
| aa | paint rrect 200x150 linear | aa |  | 156.7 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 78.8 us |  |
| aa | paint rrect 200x150 radial | aa |  | 304.5 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 212.8 us |  |
| aa | paint rrect 200x150 texture | aa |  | 89.2 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 85.6 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 3.04 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 2.94 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 246.3 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 160.8 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 482.3 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 478.4 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 139.8 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 135.7 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 185.0 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 94.3 us |  |
| aa | paint circle r100 linear alpha | aa |  | 201.6 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 113.2 us |  |
| aa | paint rrect 24x24 linear | aa |  | 15.0 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.4 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 67.1 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 39.7 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 89.9 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.16 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 368.2 us |  |
| aa | stroke circle r100 w3 | aa |  | 76.7 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.1 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.15 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 344.1 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 117.8 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.4 us |  |
| aa | filled path heart 2 cubics | aa |  | 33.9 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.0 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.6 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.6 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.7 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8572 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.4 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 24.5 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.0 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.7 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9363 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.3 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.3 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9552 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.8 us | 87.0 us | 15.8 us | 12.4 us | 8996 ns | 7.11x | 9.67x | 1.75x |
| line w5 290x190 | 96.2 us | 95.7 us | 20.4 us | 16.8 us | 15.6 us | 5.72x | 6.14x | 1.31x |
| line w3 short 20x6 | 731 ns | 717 ns | 1900 ns | 1015 ns | 1005 ns | 0.72x | 0.71x | 1.89x |
| polyline 32pt w3 round | 119.4 us | 119.7 us | 1.09 ms | 618.6 us | 139.6 us | 0.19x | 0.86x | 7.78x |
| graph 101pt w4 bevel alpha | 131.4 us | 129.7 us | 87.4 us | 270.6 us | 39.9 us | 0.49x | 3.25x | 2.19x |
| graph tail 5pt clipped | 1760 ns | 1701 ns | 2630 ns | 1208 ns | 1214 ns | 1.46x | 1.40x | 2.17x |
| polygon star w2 miter | 52.1 us | 52.2 us | 70.9 us | 54.9 us | 20.5 us | 0.95x | 2.55x | 3.46x |
| filled rrect 24x24 r6 | 1562 ns | 1526 ns | 1535 ns | 1467 ns | 1440 ns | 1.06x | 1.06x | 1.07x |
| filled rrect 200x150 r24 | 21.9 us | 21.8 us | 6940 ns | 11.0 us | 7614 ns | 1.99x | 2.86x | 0.91x |
| rrect stroke 200x150 r24 w3 | 73.1 us | 73.3 us | 24.1 us | 28.6 us | 11.7 us | 2.56x | 6.27x | 2.06x |
| filled circle r8 | 855 ns | 829 ns | 1640 ns | 1189 ns | 1186 ns | 0.72x | 0.70x | 1.38x |
| filled circle r100 | 58.8 us | 59.0 us | 19.7 us | 29.4 us | 14.4 us | 2.00x | 4.09x | 1.36x |
| filled arc 270deg r60 | 43.3 us | 43.5 us | 9959 ns | 16.8 us | 8349 ns | 2.58x | 5.20x | 1.19x |
| arc 270deg r60 w4 | 26.6 us | 25.9 us | 23.8 us | 45.6 us | 10.6 us | 0.58x | 2.46x | 2.25x |
| filled polygon star 10pt |  |  | 26.9 us | 17.3 us | 16.3 us |  |  | 1.65x |
| filled polygon star 10pt evenodd |  |  | 27.2 us | 17.4 us | 16.6 us |  |  | 1.64x |
| paint rrect 200x150 linear |  |  | 298.1 us | 156.7 us | 78.8 us |  |  | 3.78x |
| paint rrect 200x150 radial |  |  | 307.4 us | 304.5 us | 212.8 us |  |  | 1.45x |
| paint rrect 200x150 texture |  |  | 356.8 us | 89.2 us | 85.6 us |  |  | 4.17x |
| paint rrect 200x150 radial focal |  |  | 307.7 us | 3.04 ms | 2.94 ms |  |  | 0.10x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 438.5 us | 139.8 us | 135.7 us |  |  | 3.23x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 296.7 us | 185.0 us | 94.3 us |  |  | 3.14x |
| paint circle r100 linear alpha |  |  | 366.7 us | 201.6 us | 113.2 us |  |  | 3.24x |
| paint rrect 24x24 linear |  |  | 9043 ns | 15.0 us | 14.4 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.8 us | 67.1 us | 39.7 us |  |  | 2.46x |
| paint stretch 32x32 to 200x150 nearest | 455.8 us |  | 391.2 us | 91.0 us | 89.9 us | 5.01x |  | 4.35x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 369.8 us | 368.2 us | 6.24x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.47 ms |  |  | 1.13 ms | 1.16 ms | 6.60x |  |  |
| filled path heart 2 cubics |  |  | 20.8 us | 33.9 us | 12.0 us |  |  | 1.73x |
| filled path circle r100 2 arcs |  |  | 19.9 us | 28.6 us | 15.6 us |  |  | 1.28x |
| filled path cloud 7 quads |  |  | 11.3 us | 14.7 us | 8572 ns |  |  | 1.32x |
| paint rrect 200x150 conic |  |  |  | 246.3 us | 160.8 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 482.3 us | 478.4 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 76.7 us | 20.1 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.15 ms | 344.1 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 117.8 us | 24.4 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.4 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 24.5 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.0 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.7 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9363 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9552 ns |  |  |  |
