## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 599 ns | 110 ns | 5.46x |
| sram | point x1000 |  | 7998 ns | 2339 ns | 3.42x |
| sram | line vertical 40 |  | 76 ns | 20 ns | 3.92x |
| sram | line diagonal 300x40 |  | 1734 ns | 660 ns | 2.63x |
| sram | rectangle 200x40 |  | 255 ns | 61 ns | 4.18x |
| sram | filled rectangle 200x40 |  | 507 ns | 440 ns | 1.15x |
| sram | filled rectangle 200x40 alpha |  | 9116 ns | 2168 ns | 4.20x |
| sram | ellipse 120x40 |  | 1900 ns | 797 ns | 2.38x |
| sram | filled ellipse 120x40 |  | 1893 ns | 666 ns | 2.84x |
| sram | filled ellipse 120x40 alpha |  | 5853 ns | 1831 ns | 3.20x |
| sram | rounded rectangle 200x40 r20x4 |  | 1088 ns | 223 ns | 4.87x |
| sram | filled rounded rect 200x40 r20x4 |  | 1462 ns | 672 ns | 2.18x |
| sram | arc quarter 60x20 |  | 650 ns | 328 ns | 1.98x |
| sram | filled arc quarter 60x20 |  | 1050 ns | 373 ns | 2.81x |
| sram | polygon star 10pt small |  | 2200 ns | 460 ns | 4.78x |
| sram | filled polygon star 10pt small evenodd |  | 3377 ns | 1283 ns | 2.63x |
| sram | aa line w1 300x40 | aa | 21.2 us | 8197 ns | 2.59x |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 4003 ns | 5.28x |
| sram | aa line w3 short 20x6 | aa | 734 ns | 1013 ns | 0.72x |
| sram | aa line w3 short 20x6 | aa+cache | 709 ns | 1011 ns | 0.70x |
| sram | aa polyline 32pt w3 round | aa | 39.0 us | 237.9 us | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 38.9 us | 49.2 us | 0.79x |
| sram | aa polygon star small w2 miter | aa | 11.7 us | 12.0 us | 0.97x |
| sram | aa polygon star small w2 miter | aa+cache | 11.5 us | 4734 ns | 2.43x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.5 us | 7068 ns | 2.76x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.9 us | 4078 ns | 4.87x |
| sram | aa arc 270deg r20 w4 | aa | 4712 ns | 11.1 us | 0.42x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4694 ns | 3925 ns | 1.20x |
| sram | aa filled circle r8 | aa | 972 ns | 1165 ns | 0.83x |
| sram | aa filled circle r8 | aa+cache | 929 ns | 1168 ns | 0.79x |
| sram | aa filled rrect 200x40 r12 | aa | 9298 ns | 2800 ns | 3.32x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9416 ns | 2419 ns | 3.89x |
| sram | ega 4bpp point x1000 |  | 58.7 us | 32.2 us | 1.82x |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1394 ns | 10.57x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4680 ns | 1526 ns | 3.07x |
| sram | 1bpp point x1000 |  | 9334 ns | 2422 ns | 3.85x |
| sram | copy 565 to 565 64x40 |  | 208 ns | 98 ns | 2.12x |
| sram | copy 888 to 565 64x40 |  | 25.3 us | 1650 ns | 15.34x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4242 ns | 4210 ns | 1.01x |
| sram | copy scroll 300x40 within |  | 338 ns | 171 ns | 1.98x |
| draw | point x1000 |  | 8879 ns | 2638 ns | 3.37x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.33x |
| draw | line vertical 220 |  | 239 ns | 62 ns | 3.85x |
| draw | line diagonal 290x190 |  | 6183 ns | 1306 ns | 4.73x |
| draw | line short 20x6 |  | 279 ns | 101 ns | 2.76x |
| draw | line mostly offscreen |  | 6826 ns | 1366 ns | 5.00x |
| draw | rectangle 200x150 |  | 478 ns | 117 ns | 4.08x |
| draw | filled rectangle 200x150 |  | 1810 ns | 1617 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.33x |
| draw | filled rectangle 320x240 |  | 3005 ns | 1890 ns | 1.59x |
| draw | filled rectangle 200x150 alpha |  | 34.6 us | 8454 ns | 4.10x |
| draw | ellipse 200x150 |  | 3831 ns | 2142 ns | 1.79x |
| draw | filled ellipse 200x150 |  | 7275 ns | 2609 ns | 2.79x |
| draw | filled ellipse 16x16 |  | 739 ns | 254 ns | 2.91x |
| draw | filled ellipse 200x150 clipped |  | 5171 ns | 1240 ns | 4.17x |
| draw | filled ellipse 200x150 alpha |  | 32.7 us | 8375 ns | 3.90x |
| draw | rounded rectangle 200x150 r24x18 |  | 1550 ns | 627 ns | 2.47x |
| draw | filled rounded rect 200x150 r24x18 |  | 5531 ns | 2500 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1161 ns | 862 ns | 1.35x |
| draw | filled arc quarter 100x75 |  | 3756 ns | 1279 ns | 2.94x |
| draw | polygon star 10pt |  | 9570 ns | 1985 ns | 4.82x |
| draw | filled polygon star 10pt evenodd |  | 17.4 us | 7453 ns | 2.33x |
| draw | copy 565 to 565 64x40 |  | 207 ns | 111 ns | 1.87x |
| draw | copy 888 to 565 64x40 |  | 25.0 us | 1663 ns | 15.03x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4221 ns | 4186 ns | 1.01x |
| draw | copy scroll 300x200 within |  | 1923 ns | 1576 ns | 1.22x |
| fmt | 1bpp filled rectangle 200x150 |  | 448 ns | 402 ns | 1.12x |
| fmt | 1bpp filled ellipse 200x150 |  | 6265 ns | 2293 ns | 2.73x |
| fmt | 1bpp line diagonal 290x190 |  | 5882 ns | 2070 ns | 2.84x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.2 us | 3575 ns | 9.58x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.7 us | 4240 ns | 7.72x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6716 ns | 1007 ns | 6.67x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4157 ns | 2.57x |
| pixel | bitmap fill 320x240 |  | 2984 ns | 1881 ns | 1.59x |
| pixel | bitmap clear 320x240 |  | 2022 ns | 1916 ns | 1.06x |
| gfx3 | arc 270deg 200x150 |  |  | 2108 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2687 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1451 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5375 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4181 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6669 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3577 ns |  |
| gfx3 | math isqrt x1024 |  |  | 32.8 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 298 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1976 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1206 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2015 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1483 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5694 ns |  |
| aa | line w1 290x190 | aa | 88.6 us | 12.2 us | 7.23x |
| aa | line w1 290x190 | aa+cache | 88.3 us | 9025 ns | 9.78x |
| aa | line w1 290x190 | canvas | 16.2 us |  |  |
| aa | line w5 290x190 | aa | 96.9 us | 16.1 us | 6.02x |
| aa | line w5 290x190 | aa+cache | 97.1 us | 15.2 us | 6.39x |
| aa | line w5 290x190 | canvas | 20.7 us |  |  |
| aa | line w3 short 20x6 | aa | 737 ns | 1017 ns | 0.72x |
| aa | line w3 short 20x6 | aa+cache | 715 ns | 1012 ns | 0.71x |
| aa | line w3 short 20x6 | canvas | 1910 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.4 us | 598.3 us | 0.20x |
| aa | polyline 32pt w3 round | aa+cache | 119.7 us | 135.0 us | 0.89x |
| aa | polyline 32pt w3 round | canvas | 1.11 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 132.1 us | 267.4 us | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.2 us | 45.1 us | 2.86x |
| aa | graph 101pt w4 bevel alpha | canvas | 88.7 us |  |  |
| aa | graph tail 5pt clipped | aa | 1749 ns | 1220 ns | 1.43x |
| aa | graph tail 5pt clipped | aa+cache | 1720 ns | 1231 ns | 1.40x |
| aa | graph tail 5pt clipped | canvas | 2690 ns |  |  |
| aa | polygon star w2 miter | aa | 55.9 us | 54.4 us | 1.03x |
| aa | polygon star w2 miter | aa+cache | 55.9 us | 20.3 us | 2.75x |
| aa | polygon star w2 miter | canvas | 71.3 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1677 ns | 1442 ns | 1.16x |
| aa | filled rrect 24x24 r6 | aa+cache | 1631 ns | 1442 ns | 1.13x |
| aa | filled rrect 24x24 r6 | canvas | 1573 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.1 us | 11.1 us | 2.00x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.0 us | 7492 ns | 2.94x |
| aa | filled rrect 200x150 r24 | canvas | 6968 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.5 us | 29.4 us | 2.36x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.8 us | 12.2 us | 5.70x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.7 us |  |  |
| aa | filled circle r8 | aa | 972 ns | 1155 ns | 0.84x |
| aa | filled circle r8 | aa+cache | 925 ns | 1167 ns | 0.79x |
| aa | filled circle r8 | canvas | 1664 ns |  |  |
| aa | filled circle r100 | aa | 59.5 us | 29.4 us | 2.02x |
| aa | filled circle r100 | aa+cache | 60.1 us | 14.4 us | 4.16x |
| aa | filled circle r100 | canvas | 19.6 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.1 us | 16.8 us | 2.40x |
| aa | filled arc 270deg r60 | aa+cache | 40.0 us | 8336 ns | 4.80x |
| aa | filled arc 270deg r60 | canvas | 10.2 us |  |  |
| aa | arc 270deg r60 w4 | aa | 25.7 us | 45.4 us | 0.57x |
| aa | arc 270deg r60 w4 | aa+cache | 25.6 us | 10.8 us | 2.36x |
| aa | arc 270deg r60 w4 | canvas | 23.2 us |  |  |
| aa | filled polygon star 10pt | canvas | 27.5 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.3 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 301.3 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 313.4 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 363.8 us |  |  |
| aa | filled path heart 2 cubics | canvas | 21.1 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.5 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.4 us |  |  |
| aa | filled polygon star 10pt | aa |  | 18.0 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.9 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.3 us |  |
| aa | paint rrect 200x150 linear | aa |  | 164.8 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 86.3 us |  |
| aa | paint rrect 200x150 radial | aa |  | 289.1 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 200.1 us |  |
| aa | paint rrect 200x150 texture | aa |  | 88.5 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 85.5 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 3.06 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 3.03 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 241.3 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 164.9 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 1.27 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 1.25 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa |  | 4.42 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 4.44 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa |  | 1.19 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 1.19 ms |  |
| aa | stroke circle r100 w3 | aa |  | 78.7 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.7 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.13 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 339.9 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 116.1 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 23.4 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.0 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.2 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.7 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.8 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.7 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8707 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.2 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 24.7 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.0 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.8 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9402 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.2 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.0 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 15.9 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9942 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.6 us | 88.3 us | 16.2 us | 12.2 us | 9025 ns | 7.23x | 9.78x | 1.80x |
| line w5 290x190 | 96.9 us | 97.1 us | 20.7 us | 16.1 us | 15.2 us | 6.02x | 6.39x | 1.36x |
| line w3 short 20x6 | 737 ns | 715 ns | 1910 ns | 1017 ns | 1012 ns | 0.72x | 0.71x | 1.89x |
| polyline 32pt w3 round | 119.4 us | 119.7 us | 1.11 ms | 598.3 us | 135.0 us | 0.20x | 0.89x | 8.24x |
| graph 101pt w4 bevel alpha | 132.1 us | 129.2 us | 88.7 us | 267.4 us | 45.1 us | 0.49x | 2.86x | 1.97x |
| graph tail 5pt clipped | 1749 ns | 1720 ns | 2690 ns | 1220 ns | 1231 ns | 1.43x | 1.40x | 2.19x |
| polygon star w2 miter | 55.9 us | 55.9 us | 71.3 us | 54.4 us | 20.3 us | 1.03x | 2.75x | 3.51x |
| filled rrect 24x24 r6 | 1677 ns | 1631 ns | 1573 ns | 1442 ns | 1442 ns | 1.16x | 1.13x | 1.09x |
| filled rrect 200x150 r24 | 22.1 us | 22.0 us | 6968 ns | 11.1 us | 7492 ns | 2.00x | 2.94x | 0.93x |
| rrect stroke 200x150 r24 w3 | 69.5 us | 69.8 us | 23.7 us | 29.4 us | 12.2 us | 2.36x | 5.70x | 1.94x |
| filled circle r8 | 972 ns | 925 ns | 1664 ns | 1155 ns | 1167 ns | 0.84x | 0.79x | 1.43x |
| filled circle r100 | 59.5 us | 60.1 us | 19.6 us | 29.4 us | 14.4 us | 2.02x | 4.16x | 1.36x |
| filled arc 270deg r60 | 40.1 us | 40.0 us | 10.2 us | 16.8 us | 8336 ns | 2.40x | 4.80x | 1.23x |
| arc 270deg r60 w4 | 25.7 us | 25.6 us | 23.2 us | 45.4 us | 10.8 us | 0.57x | 2.36x | 2.14x |
| filled polygon star 10pt |  |  | 27.5 us | 18.0 us | 16.0 us |  |  | 1.71x |
| filled polygon star 10pt evenodd |  |  | 27.3 us | 17.9 us | 16.3 us |  |  | 1.67x |
| paint rrect 200x150 linear |  |  | 301.3 us | 164.8 us | 86.3 us |  |  | 3.49x |
| paint rrect 200x150 radial |  |  | 313.4 us | 289.1 us | 200.1 us |  |  | 1.57x |
| paint rrect 200x150 texture |  |  | 363.8 us | 88.5 us | 85.5 us |  |  | 4.25x |
| filled path heart 2 cubics |  |  | 21.1 us | 34.0 us | 12.2 us |  |  | 1.73x |
| filled path circle r100 2 arcs |  |  | 20.5 us | 28.7 us | 15.8 us |  |  | 1.30x |
| filled path cloud 7 quads |  |  | 11.4 us | 14.7 us | 8707 ns |  |  | 1.31x |
| paint rrect 200x150 radial focal |  |  |  | 3.06 ms | 3.03 ms |  |  |  |
| paint rrect 200x150 conic |  |  |  | 241.3 us | 164.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 1.27 ms | 1.25 ms |  |  |  |
| paint stretch 32x32 to 200x150 bicubic |  |  |  | 4.42 ms | 4.44 ms |  |  |  |
| paint stretch 32x32 to 200x150 bilinear |  |  |  | 1.19 ms | 1.19 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 78.7 us | 20.7 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.13 ms | 339.9 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 116.1 us | 23.4 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.2 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 24.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.0 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.8 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9402 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.0 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 15.9 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9942 ns |  |  |  |
