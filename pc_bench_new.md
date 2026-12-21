## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 503 ns | 111 ns | 4.52x |
| sram | point x1000 |  | 7886 ns | 2348 ns | 3.36x |
| sram | line vertical 40 |  | 77 ns | 19 ns | 4.01x |
| sram | line diagonal 300x40 |  | 1718 ns | 669 ns | 2.57x |
| sram | rectangle 200x40 |  | 260 ns | 60 ns | 4.31x |
| sram | filled rectangle 200x40 |  | 501 ns | 443 ns | 1.13x |
| sram | filled rectangle 200x40 alpha |  | 9084 ns | 2179 ns | 4.17x |
| sram | ellipse 120x40 |  | 1918 ns | 800 ns | 2.40x |
| sram | filled ellipse 120x40 |  | 1900 ns | 668 ns | 2.85x |
| sram | filled ellipse 120x40 alpha |  | 5914 ns | 1832 ns | 3.23x |
| sram | rounded rectangle 200x40 r20x4 |  | 1091 ns | 222 ns | 4.91x |
| sram | filled rounded rect 200x40 r20x4 |  | 1454 ns | 670 ns | 2.17x |
| sram | arc quarter 60x20 |  | 650 ns | 332 ns | 1.96x |
| sram | filled arc quarter 60x20 |  | 1036 ns | 376 ns | 2.76x |
| sram | polygon star 10pt small |  | 2197 ns | 458 ns | 4.79x |
| sram | filled polygon star 10pt small evenodd |  | 3330 ns | 1288 ns | 2.58x |
| sram | aa line w1 300x40 | aa | 21.1 us | 8268 ns | 2.55x |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 4058 ns | 5.21x |
| sram | aa line w3 short 20x6 | aa | 729 ns | 1020 ns | 0.71x |
| sram | aa line w3 short 20x6 | aa+cache | 712 ns | 1037 ns | 0.69x |
| sram | aa polyline 32pt w3 round | aa | 39.0 us | 243.1 us | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 38.7 us | 49.2 us | 0.79x |
| sram | aa polygon star small w2 miter | aa | 11.4 us | 12.0 us | 0.95x |
| sram | aa polygon star small w2 miter | aa+cache | 11.6 us | 4782 ns | 2.42x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.5 us | 7118 ns | 2.74x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.6 us | 4142 ns | 4.73x |
| sram | aa arc 270deg r20 w4 | aa | 4665 ns | 11.1 us | 0.42x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4615 ns | 3932 ns | 1.17x |
| sram | aa filled circle r8 | aa | 960 ns | 1160 ns | 0.83x |
| sram | aa filled circle r8 | aa+cache | 925 ns | 1192 ns | 0.78x |
| sram | aa filled rrect 200x40 r12 | aa | 9453 ns | 2754 ns | 3.43x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9292 ns | 2405 ns | 3.86x |
| sram | ega 4bpp point x1000 |  | 59.0 us | 32.3 us | 1.82x |
| sram | ega 4bpp ellipse 120x40 |  | 14.8 us | 1396 ns | 10.59x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4739 ns | 1519 ns | 3.12x |
| sram | 1bpp point x1000 |  | 9322 ns | 2406 ns | 3.88x |
| sram | copy 565 to 565 64x40 |  | 206 ns | 99 ns | 2.07x |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 1673 ns | 14.96x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4222 ns | 4224 ns | 1.00x |
| sram | copy scroll 300x40 within |  | 320 ns | 167 ns | 1.91x |
| draw | point x1000 |  | 9042 ns | 2658 ns | 3.40x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.36x |
| draw | line vertical 220 |  | 241 ns | 62 ns | 3.88x |
| draw | line diagonal 290x190 |  | 6138 ns | 1300 ns | 4.72x |
| draw | line short 20x6 |  | 280 ns | 96 ns | 2.90x |
| draw | line mostly offscreen |  | 6824 ns | 1347 ns | 5.07x |
| draw | rectangle 200x150 |  | 482 ns | 118 ns | 4.07x |
| draw | filled rectangle 200x150 |  | 1814 ns | 1629 ns | 1.11x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.32x |
| draw | filled rectangle 320x240 |  | 3046 ns | 1905 ns | 1.60x |
| draw | filled rectangle 200x150 alpha |  | 35.5 us | 8208 ns | 4.33x |
| draw | ellipse 200x150 |  | 3828 ns | 2155 ns | 1.78x |
| draw | filled ellipse 200x150 |  | 7324 ns | 2658 ns | 2.75x |
| draw | filled ellipse 16x16 |  | 737 ns | 258 ns | 2.86x |
| draw | filled ellipse 200x150 clipped |  | 5191 ns | 1261 ns | 4.12x |
| draw | filled ellipse 200x150 alpha |  | 32.6 us | 8427 ns | 3.86x |
| draw | rounded rectangle 200x150 r24x18 |  | 1548 ns | 630 ns | 2.46x |
| draw | filled rounded rect 200x150 r24x18 |  | 5463 ns | 2492 ns | 2.19x |
| draw | arc quarter 100x75 |  | 1172 ns | 864 ns | 1.36x |
| draw | filled arc quarter 100x75 |  | 3747 ns | 1300 ns | 2.88x |
| draw | polygon star 10pt |  | 9710 ns | 2030 ns | 4.78x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6672 ns | 2.59x |
| draw | copy 565 to 565 64x40 |  | 218 ns | 104 ns | 2.10x |
| draw | copy 888 to 565 64x40 |  | 25.3 us | 1664 ns | 15.21x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4248 ns | 4247 ns | 1.00x |
| draw | copy scroll 300x200 within |  | 2090 ns | 1586 ns | 1.32x |
| fmt | 1bpp filled rectangle 200x150 |  | 443 ns | 401 ns | 1.11x |
| fmt | 1bpp filled ellipse 200x150 |  | 6243 ns | 2285 ns | 2.73x |
| fmt | 1bpp line diagonal 290x190 |  | 5820 ns | 2079 ns | 2.80x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3584 ns | 9.48x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.8 us | 4236 ns | 7.74x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6709 ns | 1022 ns | 6.56x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 11.0 us | 4176 ns | 2.63x |
| pixel | bitmap fill 320x240 |  | 3032 ns | 1880 ns | 1.61x |
| pixel | bitmap clear 320x240 |  | 2009 ns | 2064 ns | 0.97x |
| gfx3 | arc 270deg 200x150 |  |  | 2159 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2700 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1449 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5466 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4150 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6682 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3561 ns |  |
| gfx3 | math isqrt x1024 |  |  | 33.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 300 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 2018 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1208 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2024 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1495 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5804 ns |  |
| aa | line w1 290x190 | aa | 87.6 us | 12.2 us | 7.16x |
| aa | line w1 290x190 | aa+cache | 87.0 us | 8976 ns | 9.69x |
| aa | line w1 290x190 | canvas | 15.9 us |  |  |
| aa | line w5 290x190 | aa | 98.2 us | 16.1 us | 6.11x |
| aa | line w5 290x190 | aa+cache | 98.2 us | 15.5 us | 6.34x |
| aa | line w5 290x190 | canvas | 20.2 us |  |  |
| aa | line w3 short 20x6 | aa | 742 ns | 1017 ns | 0.73x |
| aa | line w3 short 20x6 | aa+cache | 710 ns | 1016 ns | 0.70x |
| aa | line w3 short 20x6 | canvas | 1897 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.1 us | 593.3 us | 0.20x |
| aa | polyline 32pt w3 round | aa+cache | 118.1 us | 136.5 us | 0.87x |
| aa | polyline 32pt w3 round | canvas | 1.08 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.7 us | 266.8 us | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.9 us | 45.6 us | 2.85x |
| aa | graph 101pt w4 bevel alpha | canvas | 90.3 us |  |  |
| aa | graph tail 5pt clipped | aa | 1772 ns | 1226 ns | 1.45x |
| aa | graph tail 5pt clipped | aa+cache | 1727 ns | 1249 ns | 1.38x |
| aa | graph tail 5pt clipped | canvas | 2660 ns |  |  |
| aa | polygon star w2 miter | aa | 55.6 us | 54.5 us | 1.02x |
| aa | polygon star w2 miter | aa+cache | 56.4 us | 20.5 us | 2.75x |
| aa | polygon star w2 miter | canvas | 71.1 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1658 ns | 1467 ns | 1.13x |
| aa | filled rrect 24x24 r6 | aa+cache | 1609 ns | 1457 ns | 1.10x |
| aa | filled rrect 24x24 r6 | canvas | 1523 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.2 us | 11.1 us | 1.99x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.1 us | 7432 ns | 2.97x |
| aa | filled rrect 200x150 r24 | canvas | 6921 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 68.7 us | 29.5 us | 2.33x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.5 us | 12.3 us | 5.66x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 24.0 us |  |  |
| aa | filled circle r8 | aa | 983 ns | 1158 ns | 0.85x |
| aa | filled circle r8 | aa+cache | 932 ns | 1174 ns | 0.79x |
| aa | filled circle r8 | canvas | 1631 ns |  |  |
| aa | filled circle r100 | aa | 60.7 us | 29.6 us | 2.05x |
| aa | filled circle r100 | aa+cache | 59.3 us | 14.8 us | 4.01x |
| aa | filled circle r100 | canvas | 19.4 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.2 us | 16.7 us | 2.40x |
| aa | filled arc 270deg r60 | aa+cache | 40.2 us | 8393 ns | 4.79x |
| aa | filled arc 270deg r60 | canvas | 10.2 us |  |  |
| aa | arc 270deg r60 w4 | aa | 25.4 us | 45.8 us | 0.56x |
| aa | arc 270deg r60 w4 | aa+cache | 25.3 us | 10.8 us | 2.34x |
| aa | arc 270deg r60 w4 | canvas | 23.9 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.9 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.1 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 302.6 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 318.8 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 363.3 us |  |  |
| aa | filled path heart 2 cubics | canvas | 21.2 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.3 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.4 us |  |  |
| aa | filled polygon star 10pt | aa |  | 18.0 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.2 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 18.1 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.6 us |  |
| aa | paint rrect 200x150 linear | aa |  | 167.1 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 87.3 us |  |
| aa | paint rrect 200x150 radial | aa |  | 291.4 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 200.7 us |  |
| aa | paint rrect 200x150 texture | aa |  | 89.4 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 86.2 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 3.07 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 2.97 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 246.1 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 165.9 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 1.25 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 1.27 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa |  | 4.54 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 4.43 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa |  | 1.18 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 1.20 ms |  |
| aa | stroke circle r100 w3 | aa |  | 79.6 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 21.0 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.16 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 343.4 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 116.6 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.2 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.3 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 29.1 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.7 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.7 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8787 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.6 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 25.0 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.2 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.8 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9398 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.5 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.3 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9884 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.6 us | 87.0 us | 15.9 us | 12.2 us | 8976 ns | 7.16x | 9.69x | 1.77x |
| line w5 290x190 | 98.2 us | 98.2 us | 20.2 us | 16.1 us | 15.5 us | 6.11x | 6.34x | 1.31x |
| line w3 short 20x6 | 742 ns | 710 ns | 1897 ns | 1017 ns | 1016 ns | 0.73x | 0.70x | 1.87x |
| polyline 32pt w3 round | 119.1 us | 118.1 us | 1.08 ms | 593.3 us | 136.5 us | 0.20x | 0.87x | 7.92x |
| graph 101pt w4 bevel alpha | 129.7 us | 129.9 us | 90.3 us | 266.8 us | 45.6 us | 0.49x | 2.85x | 1.98x |
| graph tail 5pt clipped | 1772 ns | 1727 ns | 2660 ns | 1226 ns | 1249 ns | 1.45x | 1.38x | 2.13x |
| polygon star w2 miter | 55.6 us | 56.4 us | 71.1 us | 54.5 us | 20.5 us | 1.02x | 2.75x | 3.47x |
| filled rrect 24x24 r6 | 1658 ns | 1609 ns | 1523 ns | 1467 ns | 1457 ns | 1.13x | 1.10x | 1.05x |
| filled rrect 200x150 r24 | 22.2 us | 22.1 us | 6921 ns | 11.1 us | 7432 ns | 1.99x | 2.97x | 0.93x |
| rrect stroke 200x150 r24 w3 | 68.7 us | 69.5 us | 24.0 us | 29.5 us | 12.3 us | 2.33x | 5.66x | 1.95x |
| filled circle r8 | 983 ns | 932 ns | 1631 ns | 1158 ns | 1174 ns | 0.85x | 0.79x | 1.39x |
| filled circle r100 | 60.7 us | 59.3 us | 19.4 us | 29.6 us | 14.8 us | 2.05x | 4.01x | 1.31x |
| filled arc 270deg r60 | 40.2 us | 40.2 us | 10.2 us | 16.7 us | 8393 ns | 2.40x | 4.79x | 1.22x |
| arc 270deg r60 w4 | 25.4 us | 25.3 us | 23.9 us | 45.8 us | 10.8 us | 0.56x | 2.34x | 2.20x |
| filled polygon star 10pt |  |  | 26.9 us | 18.0 us | 16.2 us |  |  | 1.66x |
| filled polygon star 10pt evenodd |  |  | 27.1 us | 18.1 us | 16.6 us |  |  | 1.64x |
| paint rrect 200x150 linear |  |  | 302.6 us | 167.1 us | 87.3 us |  |  | 3.47x |
| paint rrect 200x150 radial |  |  | 318.8 us | 291.4 us | 200.7 us |  |  | 1.59x |
| paint rrect 200x150 texture |  |  | 363.3 us | 89.4 us | 86.2 us |  |  | 4.22x |
| filled path heart 2 cubics |  |  | 21.2 us | 34.3 us | 12.1 us |  |  | 1.75x |
| filled path circle r100 2 arcs |  |  | 20.3 us | 29.1 us | 15.7 us |  |  | 1.29x |
| filled path cloud 7 quads |  |  | 11.4 us | 14.7 us | 8787 ns |  |  | 1.30x |
| paint rrect 200x150 radial focal |  |  |  | 3.07 ms | 2.97 ms |  |  |  |
| paint rrect 200x150 conic |  |  |  | 246.1 us | 165.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 1.25 ms | 1.27 ms |  |  |  |
| paint stretch 32x32 to 200x150 bicubic |  |  |  | 4.54 ms | 4.43 ms |  |  |  |
| paint stretch 32x32 to 200x150 bilinear |  |  |  | 1.18 ms | 1.20 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 79.6 us | 21.0 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.16 ms | 343.4 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 116.6 us | 24.2 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 25.0 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.2 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.8 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9398 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.5 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9884 ns |  |  |  |
