## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 600 ns | 111 ns | 5.39x |
| sram | point x1000 |  | 7980 ns | 2345 ns | 3.40x |
| sram | line vertical 40 |  | 76 ns | 19 ns | 3.96x |
| sram | line diagonal 300x40 |  | 1726 ns | 707 ns | 2.44x |
| sram | rectangle 200x40 |  | 254 ns | 62 ns | 4.12x |
| sram | filled rectangle 200x40 |  | 506 ns | 440 ns | 1.15x |
| sram | filled rectangle 200x40 alpha |  | 9072 ns | 2175 ns | 4.17x |
| sram | ellipse 120x40 |  | 1900 ns | 804 ns | 2.36x |
| sram | filled ellipse 120x40 |  | 1885 ns | 668 ns | 2.82x |
| sram | filled ellipse 120x40 alpha |  | 5893 ns | 1595 ns | 3.69x |
| sram | rounded rectangle 200x40 r20x4 |  | 1087 ns | 221 ns | 4.91x |
| sram | filled rounded rect 200x40 r20x4 |  | 1456 ns | 665 ns | 2.19x |
| sram | arc quarter 60x20 |  | 651 ns | 333 ns | 1.95x |
| sram | filled arc quarter 60x20 |  | 1034 ns | 375 ns | 2.76x |
| sram | polygon star 10pt small |  | 2205 ns | 422 ns | 5.23x |
| sram | filled polygon star 10pt small evenodd |  | 3320 ns | 1266 ns | 2.62x |
| sram | aa line w1 300x40 | aa | 21.2 us | 8211 ns | 2.58x |
| sram | aa line w1 300x40 | aa+cache | 21.0 us | 3992 ns | 5.26x |
| sram | aa line w3 short 20x6 | aa | 729 ns | 1013 ns | 0.72x |
| sram | aa line w3 short 20x6 | aa+cache | 703 ns | 1015 ns | 0.69x |
| sram | aa polyline 32pt w3 round | aa | 38.9 us | 242.3 us | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 39.1 us | 52.6 us | 0.74x |
| sram | aa polygon star small w2 miter | aa | 11.4 us | 11.9 us | 0.96x |
| sram | aa polygon star small w2 miter | aa+cache | 11.3 us | 4755 ns | 2.37x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.6 us | 7035 ns | 2.79x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.4 us | 4043 ns | 4.80x |
| sram | aa arc 270deg r20 w4 | aa | 4739 ns | 11.0 us | 0.43x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4617 ns | 3958 ns | 1.17x |
| sram | aa filled circle r8 | aa | 967 ns | 1180 ns | 0.82x |
| sram | aa filled circle r8 | aa+cache | 924 ns | 1184 ns | 0.78x |
| sram | aa filled rrect 200x40 r12 | aa | 9301 ns | 2749 ns | 3.38x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9197 ns | 2424 ns | 3.79x |
| sram | ega 4bpp point x1000 |  | 58.1 us | 32.5 us | 1.79x |
| sram | ega 4bpp ellipse 120x40 |  | 14.8 us | 1390 ns | 10.61x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4663 ns | 1522 ns | 3.06x |
| sram | 1bpp point x1000 |  | 9258 ns | 2428 ns | 3.81x |
| sram | copy 565 to 565 64x40 |  | 206 ns | 99 ns | 2.07x |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1653 ns | 15.21x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4213 ns | 4151 ns | 1.01x |
| sram | copy scroll 300x40 within |  | 304 ns | 176 ns | 1.73x |
| draw | point x1000 |  | 8791 ns | 2517 ns | 3.49x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.33x |
| draw | line vertical 220 |  | 240 ns | 62 ns | 3.90x |
| draw | line diagonal 290x190 |  | 6174 ns | 1343 ns | 4.60x |
| draw | line short 20x6 |  | 278 ns | 100 ns | 2.79x |
| draw | line mostly offscreen |  | 6817 ns | 1383 ns | 4.93x |
| draw | rectangle 200x150 |  | 481 ns | 117 ns | 4.13x |
| draw | filled rectangle 200x150 |  | 1813 ns | 1621 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 44 ns | 1.35x |
| draw | filled rectangle 320x240 |  | 2976 ns | 1892 ns | 1.57x |
| draw | filled rectangle 200x150 alpha |  | 34.2 us | 8064 ns | 4.24x |
| draw | ellipse 200x150 |  | 3784 ns | 2128 ns | 1.78x |
| draw | filled ellipse 200x150 |  | 7311 ns | 2612 ns | 2.80x |
| draw | filled ellipse 16x16 |  | 737 ns | 254 ns | 2.90x |
| draw | filled ellipse 200x150 clipped |  | 5125 ns | 1234 ns | 4.15x |
| draw | filled ellipse 200x150 alpha |  | 32.6 us | 8209 ns | 3.97x |
| draw | rounded rectangle 200x150 r24x18 |  | 1539 ns | 622 ns | 2.47x |
| draw | filled rounded rect 200x150 r24x18 |  | 5434 ns | 2456 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1168 ns | 867 ns | 1.35x |
| draw | filled arc quarter 100x75 |  | 3747 ns | 1280 ns | 2.93x |
| draw | polygon star 10pt |  | 9587 ns | 1976 ns | 4.85x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6681 ns | 2.59x |
| draw | copy 565 to 565 64x40 |  | 206 ns | 99 ns | 2.07x |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1669 ns | 15.02x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4263 ns | 4148 ns | 1.03x |
| draw | copy scroll 300x200 within |  | 1937 ns | 1570 ns | 1.23x |
| fmt | 1bpp filled rectangle 200x150 |  | 445 ns | 409 ns | 1.09x |
| fmt | 1bpp filled ellipse 200x150 |  | 6261 ns | 2292 ns | 2.73x |
| fmt | 1bpp line diagonal 290x190 |  | 5820 ns | 2087 ns | 2.79x |
| fmt | rgb888 filled rectangle 200x150 |  | 33.9 us | 3509 ns | 9.67x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.1 us | 4352 ns | 7.60x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6620 ns | 1005 ns | 6.59x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4143 ns | 2.56x |
| pixel | bitmap fill 320x240 |  | 2978 ns | 1875 ns | 1.59x |
| pixel | bitmap clear 320x240 |  | 2012 ns | 1961 ns | 1.03x |
| gfx3 | arc 270deg 200x150 |  |  | 2120 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2705 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1465 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4839 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4042 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6663 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3560 ns |  |
| gfx3 | math isqrt x1024 |  |  | 28.2 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 296 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1986 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1213 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2020 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1455 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5757 ns |  |
| aa | line w1 290x190 | aa | 87.5 us | 12.3 us | 7.12x |
| aa | line w1 290x190 | aa+cache | 86.9 us | 9140 ns | 9.51x |
| aa | line w1 290x190 | canvas | 16.3 us |  |  |
| aa | line w5 290x190 | aa | 96.8 us | 16.4 us | 5.92x |
| aa | line w5 290x190 | aa+cache | 96.9 us | 15.7 us | 6.16x |
| aa | line w5 290x190 | canvas | 20.6 us |  |  |
| aa | line w3 short 20x6 | aa | 732 ns | 1019 ns | 0.72x |
| aa | line w3 short 20x6 | aa+cache | 699 ns | 1029 ns | 0.68x |
| aa | line w3 short 20x6 | canvas | 1912 ns |  |  |
| aa | polyline 32pt w3 round | aa | 118.2 us | 588.7 us | 0.20x |
| aa | polyline 32pt w3 round | aa+cache | 118.2 us | 140.3 us | 0.84x |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 130.6 us | 276.4 us | 0.47x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 132.4 us | 40.1 us | 3.30x |
| aa | graph 101pt w4 bevel alpha | canvas | 88.3 us |  |  |
| aa | graph tail 5pt clipped | aa | 1737 ns | 1264 ns | 1.37x |
| aa | graph tail 5pt clipped | aa+cache | 1705 ns | 1273 ns | 1.34x |
| aa | graph tail 5pt clipped | canvas | 2677 ns |  |  |
| aa | polygon star w2 miter | aa | 54.8 us | 55.5 us | 0.99x |
| aa | polygon star w2 miter | aa+cache | 55.2 us | 22.2 us | 2.49x |
| aa | polygon star w2 miter | canvas | 70.8 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1653 ns | 1446 ns | 1.14x |
| aa | filled rrect 24x24 r6 | aa+cache | 1595 ns | 1440 ns | 1.11x |
| aa | filled rrect 24x24 r6 | canvas | 1552 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.1 us | 11.2 us | 1.98x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.1 us | 7600 ns | 2.90x |
| aa | filled rrect 200x150 r24 | canvas | 6958 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.3 us | 29.7 us | 2.34x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 68.4 us | 12.3 us | 5.56x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.9 us |  |  |
| aa | filled circle r8 | aa | 970 ns | 1184 ns | 0.82x |
| aa | filled circle r8 | aa+cache | 923 ns | 1198 ns | 0.77x |
| aa | filled circle r8 | canvas | 1652 ns |  |  |
| aa | filled circle r100 | aa | 59.5 us | 29.8 us | 2.00x |
| aa | filled circle r100 | aa+cache | 59.7 us | 14.5 us | 4.11x |
| aa | filled circle r100 | canvas | 19.7 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.5 us | 16.7 us | 2.43x |
| aa | filled arc 270deg r60 | aa+cache | 39.8 us | 8482 ns | 4.70x |
| aa | filled arc 270deg r60 | canvas | 9999 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 25.3 us | 46.6 us | 0.54x |
| aa | arc 270deg r60 w4 | aa+cache | 25.3 us | 11.2 us | 2.26x |
| aa | arc 270deg r60 w4 | canvas | 23.5 us |  |  |
| aa | filled polygon star 10pt | canvas | 27.2 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.1 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 302.1 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 315.1 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 360.3 us |  |  |
| aa | filled path heart 2 cubics | canvas | 21.0 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.0 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.6 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.7 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.1 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 18.0 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.7 us |  |
| aa | paint rrect 200x150 linear | aa |  | 123.9 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 123.4 us |  |
| aa | paint rrect 200x150 radial | aa |  | 299.5 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 295.6 us |  |
| aa | paint rrect 200x150 texture | aa |  | 90.5 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 85.2 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 3.06 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 3.06 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 233.1 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 228.9 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 1.25 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 1.27 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa |  | 4.51 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 4.43 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa |  | 1.19 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 1.19 ms |  |
| aa | stroke circle r100 w3 | aa |  | 80.6 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 21.1 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.16 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 344.2 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 118.0 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.4 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.6 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.3 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 29.1 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.8 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.7 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8703 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.6 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 25.1 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.3 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 15.2 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9515 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.9 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.2 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.9 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9789 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.5 us | 86.9 us | 16.3 us | 12.3 us | 9140 ns | 7.12x | 9.51x | 1.78x |
| line w5 290x190 | 96.8 us | 96.9 us | 20.6 us | 16.4 us | 15.7 us | 5.92x | 6.16x | 1.31x |
| line w3 short 20x6 | 732 ns | 699 ns | 1912 ns | 1019 ns | 1029 ns | 0.72x | 0.68x | 1.86x |
| polyline 32pt w3 round | 118.2 us | 118.2 us | 1.09 ms | 588.7 us | 140.3 us | 0.20x | 0.84x | 7.77x |
| graph 101pt w4 bevel alpha | 130.6 us | 132.4 us | 88.3 us | 276.4 us | 40.1 us | 0.47x | 3.30x | 2.20x |
| graph tail 5pt clipped | 1737 ns | 1705 ns | 2677 ns | 1264 ns | 1273 ns | 1.37x | 1.34x | 2.10x |
| polygon star w2 miter | 54.8 us | 55.2 us | 70.8 us | 55.5 us | 22.2 us | 0.99x | 2.49x | 3.19x |
| filled rrect 24x24 r6 | 1653 ns | 1595 ns | 1552 ns | 1446 ns | 1440 ns | 1.14x | 1.11x | 1.08x |
| filled rrect 200x150 r24 | 22.1 us | 22.1 us | 6958 ns | 11.2 us | 7600 ns | 1.98x | 2.90x | 0.92x |
| rrect stroke 200x150 r24 w3 | 69.3 us | 68.4 us | 23.9 us | 29.7 us | 12.3 us | 2.34x | 5.56x | 1.95x |
| filled circle r8 | 970 ns | 923 ns | 1652 ns | 1184 ns | 1198 ns | 0.82x | 0.77x | 1.38x |
| filled circle r100 | 59.5 us | 59.7 us | 19.7 us | 29.8 us | 14.5 us | 2.00x | 4.11x | 1.36x |
| filled arc 270deg r60 | 40.5 us | 39.8 us | 9999 ns | 16.7 us | 8482 ns | 2.43x | 4.70x | 1.18x |
| arc 270deg r60 w4 | 25.3 us | 25.3 us | 23.5 us | 46.6 us | 11.2 us | 0.54x | 2.26x | 2.10x |
| filled polygon star 10pt |  |  | 27.2 us | 17.7 us | 16.1 us |  |  | 1.69x |
| filled polygon star 10pt evenodd |  |  | 27.1 us | 18.0 us | 16.7 us |  |  | 1.63x |
| paint rrect 200x150 linear |  |  | 302.1 us | 123.9 us | 123.4 us |  |  | 2.45x |
| paint rrect 200x150 radial |  |  | 315.1 us | 299.5 us | 295.6 us |  |  | 1.07x |
| paint rrect 200x150 texture |  |  | 360.3 us | 90.5 us | 85.2 us |  |  | 4.23x |
| filled path heart 2 cubics |  |  | 21.0 us | 34.6 us | 12.3 us |  |  | 1.71x |
| filled path circle r100 2 arcs |  |  | 20.0 us | 29.1 us | 15.8 us |  |  | 1.27x |
| filled path cloud 7 quads |  |  | 11.6 us | 14.7 us | 8703 ns |  |  | 1.34x |
| paint rrect 200x150 radial focal |  |  |  | 3.06 ms | 3.06 ms |  |  |  |
| paint rrect 200x150 conic |  |  |  | 233.1 us | 228.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 1.25 ms | 1.27 ms |  |  |  |
| paint stretch 32x32 to 200x150 bicubic |  |  |  | 4.51 ms | 4.43 ms |  |  |  |
| paint stretch 32x32 to 200x150 bilinear |  |  |  | 1.19 ms | 1.19 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 80.6 us | 21.1 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.16 ms | 344.2 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 118.0 us | 24.4 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 25.1 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.3 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 15.2 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9515 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.9 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.9 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9789 ns |  |  |  |
