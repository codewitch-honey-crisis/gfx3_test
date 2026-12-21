## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 597 ns | 111 ns | 5.37x |
| sram | point x1000 |  | 7902 ns | 2345 ns | 3.37x |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.50x |
| sram | line diagonal 300x40 |  | 1716 ns | 673 ns | 2.55x |
| sram | rectangle 200x40 |  | 255 ns | 59 ns | 4.29x |
| sram | filled rectangle 200x40 |  | 501 ns | 454 ns | 1.10x |
| sram | filled rectangle 200x40 alpha |  | 9125 ns | 2229 ns | 4.09x |
| sram | ellipse 120x40 |  | 1902 ns | 799 ns | 2.38x |
| sram | filled ellipse 120x40 |  | 1882 ns | 668 ns | 2.82x |
| sram | filled ellipse 120x40 alpha |  | 5797 ns | 1595 ns | 3.63x |
| sram | rounded rectangle 200x40 r20x4 |  | 1076 ns | 217 ns | 4.96x |
| sram | filled rounded rect 200x40 r20x4 |  | 1452 ns | 666 ns | 2.18x |
| sram | arc quarter 60x20 |  | 650 ns | 329 ns | 1.97x |
| sram | filled arc quarter 60x20 |  | 1030 ns | 375 ns | 2.75x |
| sram | polygon star 10pt small |  | 2188 ns | 418 ns | 5.24x |
| sram | filled polygon star 10pt small evenodd |  | 3338 ns | 1260 ns | 2.65x |
| sram | aa line w1 300x40 | aa | 21.1 us | 8402 ns | 2.51x |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 3951 ns | 5.35x |
| sram | aa line w3 short 20x6 | aa | 904 ns | 1011 ns | 0.89x |
| sram | aa line w3 short 20x6 | aa+cache | 708 ns | 1014 ns | 0.70x |
| sram | aa polyline 32pt w3 round | aa | 39.1 us | 251.1 us | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 39.1 us | 51.9 us | 0.75x |
| sram | aa polygon star small w2 miter | aa | 11.3 us | 12.1 us | 0.93x |
| sram | aa polygon star small w2 miter | aa+cache | 11.2 us | 4685 ns | 2.39x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 21.5 us | 6873 ns | 3.13x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 21.4 us | 3911 ns | 5.48x |
| sram | aa arc 270deg r20 w4 | aa | 4878 ns | 11.1 us | 0.44x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4851 ns | 3852 ns | 1.26x |
| sram | aa filled circle r8 | aa | 848 ns | 1177 ns | 0.72x |
| sram | aa filled circle r8 | aa+cache | 830 ns | 1192 ns | 0.70x |
| sram | aa filled rrect 200x40 r12 | aa | 8713 ns | 2771 ns | 3.14x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 8635 ns | 2421 ns | 3.57x |
| sram | ega 4bpp point x1000 |  | 59.3 us | 32.0 us | 1.85x |
| sram | ega 4bpp ellipse 120x40 |  | 15.0 us | 1403 ns | 10.71x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4664 ns | 1515 ns | 3.08x |
| sram | 1bpp point x1000 |  | 9469 ns | 2422 ns | 3.91x |
| sram | copy 565 to 565 64x40 |  | 195 ns | 100 ns | 1.96x |
| sram | copy 888 to 565 64x40 |  | 25.7 us | 1653 ns | 15.52x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4196 ns | 4233 ns | 0.99x |
| sram | copy scroll 300x40 within |  | 355 ns | 161 ns | 2.20x |
| draw | point x1000 |  | 9189 ns | 2506 ns | 3.67x |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.68x |
| draw | line vertical 220 |  | 240 ns | 58 ns | 4.10x |
| draw | line diagonal 290x190 |  | 6141 ns | 1360 ns | 4.51x |
| draw | line short 20x6 |  | 280 ns | 97 ns | 2.89x |
| draw | line mostly offscreen |  | 6758 ns | 1374 ns | 4.92x |
| draw | rectangle 200x150 |  | 477 ns | 117 ns | 4.07x |
| draw | filled rectangle 200x150 |  | 1827 ns | 1617 ns | 1.13x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.36x |
| draw | filled rectangle 320x240 |  | 2583 ns | 1889 ns | 1.37x |
| draw | filled rectangle 200x150 alpha |  | 34.2 us | 8326 ns | 4.11x |
| draw | ellipse 200x150 |  | 3798 ns | 2124 ns | 1.79x |
| draw | filled ellipse 200x150 |  | 7660 ns | 2612 ns | 2.93x |
| draw | filled ellipse 16x16 |  | 741 ns | 255 ns | 2.91x |
| draw | filled ellipse 200x150 clipped |  | 5118 ns | 1247 ns | 4.11x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 7612 ns | 4.25x |
| draw | rounded rectangle 200x150 r24x18 |  | 1538 ns | 615 ns | 2.50x |
| draw | filled rounded rect 200x150 r24x18 |  | 5429 ns | 2453 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1160 ns | 863 ns | 1.34x |
| draw | filled arc quarter 100x75 |  | 3727 ns | 1278 ns | 2.92x |
| draw | polygon star 10pt |  | 9614 ns | 1967 ns | 4.89x |
| draw | filled polygon star 10pt evenodd |  | 17.6 us | 6580 ns | 2.68x |
| draw | copy 565 to 565 64x40 |  | 197 ns | 102 ns | 1.93x |
| draw | copy 888 to 565 64x40 |  | 25.5 us | 1652 ns | 15.45x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4174 ns | 4217 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1904 ns | 1576 ns | 1.21x |
| fmt | 1bpp filled rectangle 200x150 |  | 445 ns |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 6346 ns |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 5857 ns |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 32.7 us |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 7003 ns | 1007 ns | 6.95x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4154 ns | 2.57x |
| pixel | bitmap fill 320x240 |  | 2561 ns | 1889 ns | 1.36x |
| pixel | bitmap clear 320x240 |  | 2005 ns | 2010 ns | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 2132 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2689 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1460 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4619 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4071 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6572 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3548 ns |  |
| gfx3 | math isqrt x1024 |  |  | 30.4 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 294 ns |  |
| aa | line w1 290x190 | aa | 87.1 us | 12.4 us | 7.05x |
| aa | line w1 290x190 | aa+cache | 87.2 us | 9007 ns | 9.68x |
| aa | line w1 290x190 | canvas | 16.0 us |  |  |
| aa | line w5 290x190 | aa | 96.5 us | 16.8 us | 5.76x |
| aa | line w5 290x190 | aa+cache | 97.0 us | 15.5 us | 6.27x |
| aa | line w5 290x190 | canvas | 20.5 us |  |  |
| aa | line w3 short 20x6 | aa | 747 ns | 1015 ns | 0.74x |
| aa | line w3 short 20x6 | aa+cache | 718 ns | 1012 ns | 0.71x |
| aa | line w3 short 20x6 | canvas | 1910 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.0 us | 617.4 us | 0.19x |
| aa | polyline 32pt w3 round | aa+cache | 120.0 us | 139.5 us | 0.86x |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 131.2 us | 270.6 us | 0.48x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 132.2 us | 40.2 us | 3.29x |
| aa | graph 101pt w4 bevel alpha | canvas | 88.6 us |  |  |
| aa | graph tail 5pt clipped | aa | 1745 ns | 1222 ns | 1.43x |
| aa | graph tail 5pt clipped | aa+cache | 1700 ns | 1225 ns | 1.39x |
| aa | graph tail 5pt clipped | canvas | 2653 ns |  |  |
| aa | polygon star w2 miter | aa | 52.0 us | 55.1 us | 0.94x |
| aa | polygon star w2 miter | aa+cache | 52.3 us | 20.3 us | 2.58x |
| aa | polygon star w2 miter | canvas | 71.4 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1574 ns | 1436 ns | 1.10x |
| aa | filled rrect 24x24 r6 | aa+cache | 1518 ns | 1446 ns | 1.05x |
| aa | filled rrect 24x24 r6 | canvas | 1532 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 21.9 us | 11.0 us | 1.99x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.0 us | 7734 ns | 2.85x |
| aa | filled rrect 200x150 r24 | canvas | 6954 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 73.8 us | 28.4 us | 2.60x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 73.2 us | 11.7 us | 6.27x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.8 us |  |  |
| aa | filled circle r8 | aa | 849 ns | 1187 ns | 0.72x |
| aa | filled circle r8 | aa+cache | 823 ns | 1187 ns | 0.69x |
| aa | filled circle r8 | canvas | 1684 ns |  |  |
| aa | filled circle r100 | aa | 59.5 us | 29.8 us | 2.00x |
| aa | filled circle r100 | aa+cache | 59.1 us | 14.6 us | 4.05x |
| aa | filled circle r100 | canvas | 19.6 us |  |  |
| aa | filled arc 270deg r60 | aa | 43.2 us | 17.0 us | 2.55x |
| aa | filled arc 270deg r60 | aa+cache | 43.7 us | 8478 ns | 5.16x |
| aa | filled arc 270deg r60 | canvas | 10.1 us |  |  |
| aa | arc 270deg r60 w4 | aa | 26.2 us | 45.5 us | 0.58x |
| aa | arc 270deg r60 w4 | aa+cache | 26.2 us | 10.5 us | 2.49x |
| aa | arc 270deg r60 w4 | canvas | 23.7 us |  |  |
| aa | filled polygon star 10pt | canvas | 27.3 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.9 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 297.9 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 310.4 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 355.6 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 309.3 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 436.9 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 293.3 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 363.7 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 9176 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.7 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 400.5 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 362.9 us | 6.36x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.37 ms | 1.15 ms | 6.40x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 456.4 us | 89.9 us | 5.07x |
| aa | filled path heart 2 cubics | canvas | 21.2 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.0 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.5 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.4 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.4 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.9 us |  |
| aa | paint rrect 200x150 linear | aa |  | 155.2 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 78.4 us |  |
| aa | paint rrect 200x150 radial | aa |  | 301.5 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 217.3 us |  |
| aa | paint rrect 200x150 texture | aa |  | 90.3 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 86.0 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 3.04 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 2.95 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 246.8 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 159.9 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 487.5 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 477.6 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 141.6 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 135.9 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 185.3 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 94.1 us |  |
| aa | paint circle r100 linear alpha | aa |  | 201.2 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 113.1 us |  |
| aa | paint rrect 24x24 linear | aa |  | 14.9 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.5 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 65.9 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 39.8 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 90.6 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.15 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 364.7 us |  |
| aa | stroke circle r100 w3 | aa |  | 76.5 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 19.8 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.11 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 344.5 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 118.3 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 23.8 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.2 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.0 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.7 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.6 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.7 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8632 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.3 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 24.7 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.0 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.8 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9250 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.0 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 15.9 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9447 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.1 us | 87.2 us | 16.0 us | 12.4 us | 9007 ns | 7.05x | 9.68x | 1.78x |
| line w5 290x190 | 96.5 us | 97.0 us | 20.5 us | 16.8 us | 15.5 us | 5.76x | 6.27x | 1.33x |
| line w3 short 20x6 | 747 ns | 718 ns | 1910 ns | 1015 ns | 1012 ns | 0.74x | 0.71x | 1.89x |
| polyline 32pt w3 round | 119.0 us | 120.0 us | 1.09 ms | 617.4 us | 139.5 us | 0.19x | 0.86x | 7.80x |
| graph 101pt w4 bevel alpha | 131.2 us | 132.2 us | 88.6 us | 270.6 us | 40.2 us | 0.48x | 3.29x | 2.20x |
| graph tail 5pt clipped | 1745 ns | 1700 ns | 2653 ns | 1222 ns | 1225 ns | 1.43x | 1.39x | 2.17x |
| polygon star w2 miter | 52.0 us | 52.3 us | 71.4 us | 55.1 us | 20.3 us | 0.94x | 2.58x | 3.51x |
| filled rrect 24x24 r6 | 1574 ns | 1518 ns | 1532 ns | 1436 ns | 1446 ns | 1.10x | 1.05x | 1.06x |
| filled rrect 200x150 r24 | 21.9 us | 22.0 us | 6954 ns | 11.0 us | 7734 ns | 1.99x | 2.85x | 0.90x |
| rrect stroke 200x150 r24 w3 | 73.8 us | 73.2 us | 23.8 us | 28.4 us | 11.7 us | 2.60x | 6.27x | 2.04x |
| filled circle r8 | 849 ns | 823 ns | 1684 ns | 1187 ns | 1187 ns | 0.72x | 0.69x | 1.42x |
| filled circle r100 | 59.5 us | 59.1 us | 19.6 us | 29.8 us | 14.6 us | 2.00x | 4.05x | 1.34x |
| filled arc 270deg r60 | 43.2 us | 43.7 us | 10.1 us | 17.0 us | 8478 ns | 2.55x | 5.16x | 1.19x |
| arc 270deg r60 w4 | 26.2 us | 26.2 us | 23.7 us | 45.5 us | 10.5 us | 0.58x | 2.49x | 2.25x |
| filled polygon star 10pt |  |  | 27.3 us | 17.4 us | 16.0 us |  |  | 1.70x |
| filled polygon star 10pt evenodd |  |  | 27.9 us | 17.4 us | 16.9 us |  |  | 1.65x |
| paint rrect 200x150 linear |  |  | 297.9 us | 155.2 us | 78.4 us |  |  | 3.80x |
| paint rrect 200x150 radial |  |  | 310.4 us | 301.5 us | 217.3 us |  |  | 1.43x |
| paint rrect 200x150 texture |  |  | 355.6 us | 90.3 us | 86.0 us |  |  | 4.14x |
| paint rrect 200x150 radial focal |  |  | 309.3 us | 3.04 ms | 2.95 ms |  |  | 0.10x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 436.9 us | 141.6 us | 135.9 us |  |  | 3.22x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 293.3 us | 185.3 us | 94.1 us |  |  | 3.12x |
| paint circle r100 linear alpha |  |  | 363.7 us | 201.2 us | 113.1 us |  |  | 3.22x |
| paint rrect 24x24 linear |  |  | 9176 ns | 14.9 us | 14.5 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.7 us | 65.9 us | 39.8 us |  |  | 2.46x |
| paint stretch 32x32 to 200x150 nearest | 456.4 us |  | 400.5 us | 89.9 us | 90.6 us | 5.07x |  | 4.42x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 362.9 us | 364.7 us | 6.36x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.37 ms |  |  | 1.15 ms | 1.15 ms | 6.40x |  |  |
| filled path heart 2 cubics |  |  | 21.2 us | 34.2 us | 12.0 us |  |  | 1.77x |
| filled path circle r100 2 arcs |  |  | 20.0 us | 28.7 us | 15.6 us |  |  | 1.28x |
| filled path cloud 7 quads |  |  | 11.5 us | 14.7 us | 8632 ns |  |  | 1.33x |
| paint rrect 200x150 conic |  |  |  | 246.8 us | 159.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 487.5 us | 477.6 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 76.5 us | 19.8 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.11 ms | 344.5 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 118.3 us | 23.8 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.3 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 24.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.0 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.8 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9250 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.0 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 15.9 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9447 ns |  |  |  |
