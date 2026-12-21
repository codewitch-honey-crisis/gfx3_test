## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 596 ns | 111 ns | 5.35x |
| sram | point x1000 |  | 7878 ns | 2455 ns | 3.21x |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.45x |
| sram | line diagonal 300x40 |  | 1711 ns | 710 ns | 2.41x |
| sram | rectangle 200x40 |  | 254 ns | 59 ns | 4.31x |
| sram | filled rectangle 200x40 |  | 501 ns | 444 ns | 1.13x |
| sram | filled rectangle 200x40 alpha |  | 9201 ns | 2093 ns | 4.40x |
| sram | ellipse 120x40 |  | 1903 ns | 944 ns | 2.02x |
| sram | filled ellipse 120x40 |  | 1880 ns | 1414 ns | 1.33x |
| sram | filled ellipse 120x40 alpha |  | 5832 ns | 4249 ns | 1.37x |
| sram | rounded rectangle 200x40 r20x4 |  | 1083 ns | 408 ns | 2.66x |
| sram | filled rounded rect 200x40 r20x4 |  | 1454 ns | 1320 ns | 1.10x |
| sram | arc quarter 60x20 |  | 650 ns | 665 ns | 0.98x |
| sram | filled arc quarter 60x20 |  | 1034 ns | 774 ns | 1.34x |
| sram | polygon star 10pt small |  | 2188 ns | 422 ns | 5.18x |
| sram | filled polygon star 10pt small evenodd |  | 3338 ns | 1269 ns | 2.63x |
| sram | aa line w1 300x40 | aa | 21.0 us | 8229 ns | 2.55x |
| sram | aa line w1 300x40 | aa+cache | 21.0 us | 3986 ns | 5.27x |
| sram | aa line w3 short 20x6 | aa | 735 ns | 1035 ns | 0.71x |
| sram | aa line w3 short 20x6 | aa+cache | 716 ns | 1032 ns | 0.69x |
| sram | aa polyline 32pt w3 round | aa | 39.7 us | 238.8 us | 0.17x |
| sram | aa polyline 32pt w3 round | aa+cache | 39.3 us | 52.7 us | 0.75x |
| sram | aa polygon star small w2 miter | aa | 11.4 us | 12.0 us | 0.95x |
| sram | aa polygon star small w2 miter | aa+cache | 11.3 us | 8450 ns | 1.34x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 21.6 us | 8724 ns | 2.48x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 21.7 us | 7386 ns | 2.94x |
| sram | aa arc 270deg r20 w4 | aa | 4938 ns | 22.5 us | 0.22x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4887 ns | 4017 ns | 1.22x |
| sram | aa filled circle r8 | aa | 858 ns | 1182 ns | 0.73x |
| sram | aa filled circle r8 | aa+cache | 820 ns | 1196 ns | 0.69x |
| sram | aa filled rrect 200x40 r12 | aa | 8760 ns | 2732 ns | 3.21x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 8705 ns | 2525 ns | 3.45x |
| sram | ega 4bpp point x1000 |  | 59.6 us | 31.8 us | 1.87x |
| sram | ega 4bpp ellipse 120x40 |  | 15.1 us | 1406 ns | 10.73x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4683 ns | 1537 ns | 3.05x |
| sram | 1bpp point x1000 |  | 9299 ns | 2434 ns | 3.82x |
| sram | copy 565 to 565 64x40 |  | 196 ns | 106 ns | 1.85x |
| sram | copy 888 to 565 64x40 |  | 24.9 us | 1657 ns | 15.05x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4091 ns | 4160 ns | 0.98x |
| sram | copy scroll 300x40 within |  | 338 ns | 181 ns | 1.87x |
| draw | point x1000 |  | 8854 ns | 2706 ns | 3.27x |
| draw | line horizontal 300 |  | 49 ns | 19 ns | 2.60x |
| draw | line vertical 220 |  | 239 ns | 59 ns | 4.05x |
| draw | line diagonal 290x190 |  | 6091 ns | 1338 ns | 4.55x |
| draw | line short 20x6 |  | 278 ns | 100 ns | 2.79x |
| draw | line mostly offscreen |  | 6740 ns | 1392 ns | 4.84x |
| draw | rectangle 200x150 |  | 476 ns | 118 ns | 4.04x |
| draw | filled rectangle 200x150 |  | 1817 ns | 1646 ns | 1.10x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.32x |
| draw | filled rectangle 320x240 |  | 2980 ns | 1914 ns | 1.56x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 7964 ns | 4.28x |
| draw | ellipse 200x150 |  | 3770 ns | 2124 ns | 1.78x |
| draw | filled ellipse 200x150 |  | 7261 ns | 2624 ns | 2.77x |
| draw | filled ellipse 16x16 |  | 731 ns | 256 ns | 2.86x |
| draw | filled ellipse 200x150 clipped |  | 5098 ns | 1237 ns | 4.12x |
| draw | filled ellipse 200x150 alpha |  | 32.5 us | 8020 ns | 4.05x |
| draw | rounded rectangle 200x150 r24x18 |  | 1539 ns | 618 ns | 2.49x |
| draw | filled rounded rect 200x150 r24x18 |  | 5443 ns | 2496 ns | 2.18x |
| draw | arc quarter 100x75 |  | 1167 ns | 867 ns | 1.35x |
| draw | filled arc quarter 100x75 |  | 3709 ns | 1283 ns | 2.89x |
| draw | polygon star 10pt |  | 9581 ns | 2006 ns | 4.78x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6695 ns | 2.58x |
| draw | copy 565 to 565 64x40 |  | 198 ns | 99 ns | 1.99x |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1658 ns | 15.14x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4151 ns | 4194 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1938 ns | 1574 ns | 1.23x |
| fmt | 1bpp filled rectangle 200x150 |  | 1665 ns |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 11.5 us |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 10.7 us |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 34.2 us |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 32.9 us |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 7017 ns | 1014 ns | 6.92x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4166 ns | 2.55x |
| pixel | bitmap fill 320x240 |  | 2997 ns | 1902 ns | 1.58x |
| pixel | bitmap clear 320x240 |  | 1923 ns | 2024 ns | 0.95x |
| gfx3 | arc 270deg 200x150 |  |  | 2127 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2691 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1467 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4896 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4063 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6618 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3524 ns |  |
| gfx3 | math isqrt x1024 |  |  | 28.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 291 ns |  |
| aa | line w1 290x190 | aa | 87.3 us | 12.1 us | 7.21x |
| aa | line w1 290x190 | aa+cache | 87.9 us | 9122 ns | 9.64x |
| aa | line w1 290x190 | canvas | 15.8 us |  |  |
| aa | line w5 290x190 | aa | 97.1 us | 16.0 us | 6.07x |
| aa | line w5 290x190 | aa+cache | 96.9 us | 15.3 us | 6.33x |
| aa | line w5 290x190 | canvas | 20.5 us |  |  |
| aa | line w3 short 20x6 | aa | 746 ns | 1031 ns | 0.72x |
| aa | line w3 short 20x6 | aa+cache | 725 ns | 1026 ns | 0.71x |
| aa | line w3 short 20x6 | canvas | 1915 ns |  |  |
| aa | polyline 32pt w3 round | aa | 120.0 us | 578.1 us | 0.21x |
| aa | polyline 32pt w3 round | aa+cache | 120.0 us | 143.2 us | 0.84x |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 131.5 us | 267.9 us | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.9 us | 40.2 us | 3.23x |
| aa | graph 101pt w4 bevel alpha | canvas | 90.0 us |  |  |
| aa | graph tail 5pt clipped | aa | 1744 ns | 1288 ns | 1.35x |
| aa | graph tail 5pt clipped | aa+cache | 1696 ns | 1289 ns | 1.32x |
| aa | graph tail 5pt clipped | canvas | 2651 ns |  |  |
| aa | polygon star w2 miter | aa | 52.7 us | 52.7 us | 1.00x |
| aa | polygon star w2 miter | aa+cache | 52.6 us | 21.4 us | 2.46x |
| aa | polygon star w2 miter | canvas | 71.3 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1564 ns | 1466 ns | 1.07x |
| aa | filled rrect 24x24 r6 | aa+cache | 1515 ns | 1479 ns | 1.02x |
| aa | filled rrect 24x24 r6 | canvas | 1526 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 38.5 us | 10.7 us | 3.59x |
| aa | filled rrect 200x150 r24 | aa+cache | 39.2 us | 7677 ns | 5.11x |
| aa | filled rrect 200x150 r24 | canvas | 12.7 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 132.7 us | 28.1 us | 4.72x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 134.2 us | 12.3 us | 10.92x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 41.3 us |  |  |
| aa | filled circle r8 | aa | 1524 ns | 1191 ns | 1.28x |
| aa | filled circle r8 | aa+cache | 1480 ns | 1172 ns | 1.26x |
| aa | filled circle r8 | canvas | 3561 ns |  |  |
| aa | filled circle r100 | aa | 137.4 us | 28.7 us | 4.78x |
| aa | filled circle r100 | aa+cache | 136.2 us | 14.6 us | 9.30x |
| aa | filled circle r100 | canvas | 41.4 us |  |  |
| aa | filled arc 270deg r60 | aa | 88.3 us | 16.8 us | 5.25x |
| aa | filled arc 270deg r60 | aa+cache | 75.9 us | 8310 ns | 9.14x |
| aa | filled arc 270deg r60 | canvas | 19.6 us |  |  |
| aa | arc 270deg r60 w4 | aa | 52.7 us | 44.9 us | 1.17x |
| aa | arc 270deg r60 w4 | aa+cache | 37.2 us | 10.9 us | 3.40x |
| aa | arc 270deg r60 w4 | canvas | 23.7 us |  |  |
| aa | filled polygon star 10pt | canvas | 27.1 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.3 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 295.1 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 310.4 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 355.8 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 315.0 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 443.4 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 294.2 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 365.5 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 9060 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.1 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 395.0 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.32 ms | 360.3 us | 6.45x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.48 ms | 1.12 ms | 6.69x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 454.0 us | 85.2 us | 5.33x |
| aa | filled path heart 2 cubics | canvas | 40.4 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 39.8 us |  |  |
| aa | filled path cloud 7 quads | canvas | 23.0 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.4 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.3 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.2 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.4 us |  |
| aa | paint rrect 200x150 linear | aa |  | 158.8 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 78.6 us |  |
| aa | paint rrect 200x150 radial | aa |  | 304.4 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 215.5 us |  |
| aa | paint rrect 200x150 texture | aa |  | 89.7 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 87.7 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 632.4 us |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 527.8 us |  |
| aa | paint rrect 200x150 conic | aa |  | 237.1 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 159.9 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 478.8 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 476.1 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 138.5 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 135.4 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 186.2 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 92.7 us |  |
| aa | paint circle r100 linear alpha | aa |  | 201.4 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 113.7 us |  |
| aa | paint rrect 24x24 linear | aa |  | 14.8 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.1 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 65.7 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 38.8 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 89.1 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.11 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 363.3 us |  |
| aa | stroke circle r100 w3 | aa |  | 75.2 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.7 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.13 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 342.7 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 115.8 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.8 us |  |
| aa | filled path heart 2 cubics | aa |  | 33.7 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.2 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.8 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.5 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8717 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 21.7 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 23.5 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.2 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.9 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9145 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.4 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.1 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9464 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.3 us | 87.9 us | 15.8 us | 12.1 us | 9122 ns | 7.21x | 9.64x | 1.73x |
| line w5 290x190 | 97.1 us | 96.9 us | 20.5 us | 16.0 us | 15.3 us | 6.07x | 6.33x | 1.34x |
| line w3 short 20x6 | 746 ns | 725 ns | 1915 ns | 1031 ns | 1026 ns | 0.72x | 0.71x | 1.87x |
| polyline 32pt w3 round | 120.0 us | 120.0 us | 1.09 ms | 578.1 us | 143.2 us | 0.21x | 0.84x | 7.58x |
| graph 101pt w4 bevel alpha | 131.5 us | 129.9 us | 90.0 us | 267.9 us | 40.2 us | 0.49x | 3.23x | 2.24x |
| graph tail 5pt clipped | 1744 ns | 1696 ns | 2651 ns | 1288 ns | 1289 ns | 1.35x | 1.32x | 2.06x |
| polygon star w2 miter | 52.7 us | 52.6 us | 71.3 us | 52.7 us | 21.4 us | 1.00x | 2.46x | 3.32x |
| filled rrect 24x24 r6 | 1564 ns | 1515 ns | 1526 ns | 1466 ns | 1479 ns | 1.07x | 1.02x | 1.03x |
| filled rrect 200x150 r24 | 38.5 us | 39.2 us | 12.7 us | 10.7 us | 7677 ns | 3.59x | 5.11x | 1.65x |
| rrect stroke 200x150 r24 w3 | 132.7 us | 134.2 us | 41.3 us | 28.1 us | 12.3 us | 4.72x | 10.92x | 3.35x |
| filled circle r8 | 1524 ns | 1480 ns | 3561 ns | 1191 ns | 1172 ns | 1.28x | 1.26x | 3.04x |
| filled circle r100 | 137.4 us | 136.2 us | 41.4 us | 28.7 us | 14.6 us | 4.78x | 9.30x | 2.83x |
| filled arc 270deg r60 | 88.3 us | 75.9 us | 19.6 us | 16.8 us | 8310 ns | 5.25x | 9.14x | 2.36x |
| arc 270deg r60 w4 | 52.7 us | 37.2 us | 23.7 us | 44.9 us | 10.9 us | 1.17x | 3.40x | 2.17x |
| filled polygon star 10pt |  |  | 27.1 us | 17.4 us | 16.3 us |  |  | 1.66x |
| filled polygon star 10pt evenodd |  |  | 27.3 us | 17.2 us | 16.4 us |  |  | 1.67x |
| paint rrect 200x150 linear |  |  | 295.1 us | 158.8 us | 78.6 us |  |  | 3.76x |
| paint rrect 200x150 radial |  |  | 310.4 us | 304.4 us | 215.5 us |  |  | 1.44x |
| paint rrect 200x150 texture |  |  | 355.8 us | 89.7 us | 87.7 us |  |  | 4.06x |
| paint rrect 200x150 radial focal |  |  | 315.0 us | 632.4 us | 527.8 us |  |  | 0.60x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 443.4 us | 138.5 us | 135.4 us |  |  | 3.28x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 294.2 us | 186.2 us | 92.7 us |  |  | 3.17x |
| paint circle r100 linear alpha |  |  | 365.5 us | 201.4 us | 113.7 us |  |  | 3.22x |
| paint rrect 24x24 linear |  |  | 9060 ns | 14.8 us | 14.1 us |  |  | 0.64x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.1 us | 65.7 us | 38.8 us |  |  | 2.50x |
| paint stretch 32x32 to 200x150 nearest | 454.0 us |  | 395.0 us | 85.2 us | 89.1 us | 5.33x |  | 4.43x |
| paint stretch 32x32 to 200x150 bilinear | 2.32 ms |  |  | 360.3 us | 363.3 us | 6.45x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.48 ms |  |  | 1.12 ms | 1.11 ms | 6.69x |  |  |
| filled path heart 2 cubics |  |  | 40.4 us | 33.7 us | 12.1 us |  |  | 3.35x |
| filled path circle r100 2 arcs |  |  | 39.8 us | 28.2 us | 15.8 us |  |  | 2.52x |
| filled path cloud 7 quads |  |  | 23.0 us | 14.5 us | 8717 ns |  |  | 2.64x |
| paint rrect 200x150 conic |  |  |  | 237.1 us | 159.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 478.8 us | 476.1 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 75.2 us | 20.7 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.13 ms | 342.7 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 115.8 us | 24.8 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 21.7 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.5 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.2 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.9 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9145 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.4 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9464 ns |  |  |  |
