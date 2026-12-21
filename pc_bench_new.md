## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 603 ns | 111 ns | 5.44x |
| sram | point x1000 |  | 7941 ns | 2348 ns | 3.38x |
| sram | line vertical 40 |  | 78 ns | 17 ns | 4.52x |
| sram | line diagonal 300x40 |  | 1744 ns | 716 ns | 2.44x |
| sram | rectangle 200x40 |  | 254 ns | 59 ns | 4.29x |
| sram | filled rectangle 200x40 |  | 501 ns | 439 ns | 1.14x |
| sram | filled rectangle 200x40 alpha |  | 9128 ns | 2154 ns | 4.24x |
| sram | ellipse 120x40 |  | 1896 ns | 800 ns | 2.37x |
| sram | filled ellipse 120x40 |  | 1890 ns | 670 ns | 2.82x |
| sram | filled ellipse 120x40 alpha |  | 5856 ns | 1806 ns | 3.24x |
| sram | rounded rectangle 200x40 r20x4 |  | 1080 ns | 220 ns | 4.91x |
| sram | filled rounded rect 200x40 r20x4 |  | 1470 ns | 670 ns | 2.19x |
| sram | arc quarter 60x20 |  | 659 ns | 330 ns | 2.00x |
| sram | filled arc quarter 60x20 |  | 1040 ns | 373 ns | 2.79x |
| sram | polygon star 10pt small |  | 2198 ns | 431 ns | 5.10x |
| sram | filled polygon star 10pt small evenodd |  | 3315 ns | 1273 ns | 2.60x |
| sram | aa line w1 300x40 | aa | 21.0 us | 8327 ns | 2.52x |
| sram | aa line w1 300x40 | aa+cache | 21.4 us | 3972 ns | 5.38x |
| sram | aa line w3 short 20x6 | aa | 740 ns | 1007 ns | 0.73x |
| sram | aa line w3 short 20x6 | aa+cache | 729 ns | 1011 ns | 0.72x |
| sram | aa polyline 32pt w3 round | aa | 44.1 us | 240.7 us | 0.18x |
| sram | aa polyline 32pt w3 round | aa+cache | 43.7 us | 49.3 us | 0.89x |
| sram | aa polygon star small w2 miter | aa | 11.3 us | 12.3 us | 0.92x |
| sram | aa polygon star small w2 miter | aa+cache | 11.0 us | 4782 ns | 2.30x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.6 us | 6745 ns | 2.91x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.5 us | 4075 ns | 4.80x |
| sram | aa arc 270deg r20 w4 | aa | 4998 ns | 11.0 us | 0.45x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4978 ns | 3884 ns | 1.28x |
| sram | aa filled circle r8 | aa | 939 ns | 1178 ns | 0.80x |
| sram | aa filled circle r8 | aa+cache | 920 ns | 1180 ns | 0.78x |
| sram | aa filled rrect 200x40 r12 | aa | 9474 ns | 2694 ns | 3.52x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9419 ns | 2446 ns | 3.85x |
| sram | ega 4bpp point x1000 |  | 58.2 us | 31.5 us | 1.85x |
| sram | ega 4bpp ellipse 120x40 |  | 14.6 us | 1395 ns | 10.50x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4603 ns | 1514 ns | 3.04x |
| sram | 1bpp point x1000 |  | 9366 ns | 2438 ns | 3.84x |
| sram | copy 565 to 565 64x40 |  | 188 ns | 100 ns | 1.89x |
| sram | copy 888 to 565 64x40 |  | 24.9 us | 1679 ns | 14.85x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4175 ns | 4160 ns | 1.00x |
| sram | copy scroll 300x40 within |  | 309 ns | 164 ns | 1.88x |
| draw | point x1000 |  | 8920 ns | 2580 ns | 3.46x |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.69x |
| draw | line vertical 220 |  | 257 ns | 59 ns | 4.38x |
| draw | line diagonal 290x190 |  | 6206 ns | 1354 ns | 4.58x |
| draw | line short 20x6 |  | 282 ns | 100 ns | 2.81x |
| draw | line mostly offscreen |  | 6793 ns | 1427 ns | 4.76x |
| draw | rectangle 200x150 |  | 480 ns | 117 ns | 4.11x |
| draw | filled rectangle 200x150 |  | 1815 ns | 1618 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.36x |
| draw | filled rectangle 320x240 |  | 2990 ns | 1890 ns | 1.58x |
| draw | filled rectangle 200x150 alpha |  | 34.3 us | 8220 ns | 4.17x |
| draw | ellipse 200x150 |  | 3817 ns | 2156 ns | 1.77x |
| draw | filled ellipse 200x150 |  | 7348 ns | 2622 ns | 2.80x |
| draw | filled ellipse 16x16 |  | 742 ns | 253 ns | 2.93x |
| draw | filled ellipse 200x150 clipped |  | 5134 ns | 1233 ns | 4.16x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 8230 ns | 3.92x |
| draw | rounded rectangle 200x150 r24x18 |  | 1547 ns | 633 ns | 2.44x |
| draw | filled rounded rect 200x150 r24x18 |  | 5430 ns | 2462 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1168 ns | 870 ns | 1.34x |
| draw | filled arc quarter 100x75 |  | 3771 ns | 1280 ns | 2.95x |
| draw | polygon star 10pt |  | 9541 ns | 2018 ns | 4.73x |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6642 ns | 2.58x |
| draw | copy 565 to 565 64x40 |  | 204 ns | 103 ns | 1.97x |
| draw | copy 888 to 565 64x40 |  | 25.3 us | 1658 ns | 15.24x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4135 ns | 4169 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1899 ns | 1584 ns | 1.20x |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns |  |  |
| fmt | 1bpp filled ellipse 200x150 |  | 6281 ns |  |  |
| fmt | 1bpp line diagonal 290x190 |  | 5909 ns |  |  |
| fmt | rgb888 filled rectangle 200x150 |  | 34.1 us |  |  |
| fmt | rgb888 filled ellipse 200x150 |  | 32.8 us |  |  |
| pixel | convert rgb888 to rgb565 x1024 |  | 6738 ns | 1002 ns | 6.72x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4144 ns | 2.57x |
| pixel | bitmap fill 320x240 |  | 2983 ns | 1880 ns | 1.59x |
| pixel | bitmap clear 320x240 |  | 2041 ns | 2048 ns | 1.00x |
| gfx3 | arc 270deg 200x150 |  |  | 2135 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2702 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1450 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4894 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4153 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6652 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3563 ns |  |
| gfx3 | math isqrt x1024 |  |  | 30.8 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 298 ns |  |
| aa | line w1 290x190 | aa | 87.3 us | 12.3 us | 7.08x |
| aa | line w1 290x190 | aa+cache | 87.6 us | 9069 ns | 9.66x |
| aa | line w1 290x190 | canvas | 15.3 us |  |  |
| aa | line w5 290x190 | aa | 96.3 us | 16.3 us | 5.89x |
| aa | line w5 290x190 | aa+cache | 95.6 us | 15.3 us | 6.26x |
| aa | line w5 290x190 | canvas | 19.3 us |  |  |
| aa | line w3 short 20x6 | aa | 752 ns | 1011 ns | 0.74x |
| aa | line w3 short 20x6 | aa+cache | 728 ns | 1006 ns | 0.72x |
| aa | line w3 short 20x6 | canvas | 1892 ns |  |  |
| aa | polyline 32pt w3 round | aa | 132.1 us | 587.3 us | 0.22x |
| aa | polyline 32pt w3 round | aa+cache | 132.7 us | 136.7 us | 0.97x |
| aa | polyline 32pt w3 round | canvas | 1.02 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.8 us | 299.6 us | 0.43x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.3 us | 42.0 us | 3.08x |
| aa | graph 101pt w4 bevel alpha | canvas | 94.4 us |  |  |
| aa | graph tail 5pt clipped | aa | 1741 ns | 1254 ns | 1.39x |
| aa | graph tail 5pt clipped | aa+cache | 1762 ns | 1249 ns | 1.41x |
| aa | graph tail 5pt clipped | canvas | 2619 ns |  |  |
| aa | polygon star w2 miter | aa | 52.1 us | 55.6 us | 0.94x |
| aa | polygon star w2 miter | aa+cache | 51.7 us | 20.6 us | 2.51x |
| aa | polygon star w2 miter | canvas | 66.2 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1576 ns | 1436 ns | 1.10x |
| aa | filled rrect 24x24 r6 | aa+cache | 1542 ns | 1433 ns | 1.08x |
| aa | filled rrect 24x24 r6 | canvas | 1510 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.5 us | 10.7 us | 2.09x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.4 us | 7458 ns | 3.01x |
| aa | filled rrect 200x150 r24 | canvas | 6888 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 70.3 us | 28.0 us | 2.51x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.3 us | 12.4 us | 5.58x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  |
| aa | filled circle r8 | aa | 941 ns | 1177 ns | 0.80x |
| aa | filled circle r8 | aa+cache | 909 ns | 1183 ns | 0.77x |
| aa | filled circle r8 | canvas | 1604 ns |  |  |
| aa | filled circle r100 | aa | 59.4 us | 28.2 us | 2.10x |
| aa | filled circle r100 | aa+cache | 59.3 us | 14.6 us | 4.06x |
| aa | filled circle r100 | canvas | 19.0 us |  |  |
| aa | filled arc 270deg r60 | aa | 39.8 us | 16.7 us | 2.38x |
| aa | filled arc 270deg r60 | aa+cache | 39.5 us | 8368 ns | 4.72x |
| aa | filled arc 270deg r60 | canvas | 9766 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 27.1 us | 45.3 us | 0.60x |
| aa | arc 270deg r60 w4 | aa+cache | 27.3 us | 10.8 us | 2.53x |
| aa | arc 270deg r60 w4 | canvas | 23.0 us |  |  |
| aa | filled polygon star 10pt | canvas | 25.6 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 25.8 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 303.4 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 314.9 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 353.9 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 315.8 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 450.2 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 304.6 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 371.1 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 9012 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.9 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 410.8 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 358.6 us | 6.46x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.51 ms | 1.12 ms | 6.68x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 455.2 us | 109.6 us | 4.15x |
| aa | filled path heart 2 cubics | canvas | 20.6 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.4 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.1 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.8 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.2 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.8 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.4 us |  |
| aa | paint rrect 200x150 linear | aa |  | 164.9 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 90.4 us |  |
| aa | paint rrect 200x150 radial | aa |  | 311.5 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 219.8 us |  |
| aa | paint rrect 200x150 texture | aa |  | 90.7 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 86.8 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 620.8 us |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 520.1 us |  |
| aa | paint rrect 200x150 conic | aa |  | 246.4 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 160.3 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 478.8 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 475.3 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 146.2 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 142.6 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 188.7 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 97.8 us |  |
| aa | paint circle r100 linear alpha | aa |  | 207.3 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 126.3 us |  |
| aa | paint rrect 24x24 linear | aa |  | 14.7 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.1 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 66.0 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 41.7 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 112.2 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.11 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 359.0 us |  |
| aa | stroke circle r100 w3 | aa |  | 75.0 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.4 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.19 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 342.0 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 115.4 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 23.7 us |  |
| aa | filled path heart 2 cubics | aa |  | 33.8 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.2 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.3 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.7 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.6 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8774 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.6 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 25.4 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.0 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.7 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9222 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.2 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.1 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9739 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.3 us | 87.6 us | 15.3 us | 12.3 us | 9069 ns | 7.08x | 9.66x | 1.69x |
| line w5 290x190 | 96.3 us | 95.6 us | 19.3 us | 16.3 us | 15.3 us | 5.89x | 6.26x | 1.26x |
| line w3 short 20x6 | 752 ns | 728 ns | 1892 ns | 1011 ns | 1006 ns | 0.74x | 0.72x | 1.88x |
| polyline 32pt w3 round | 132.1 us | 132.7 us | 1.02 ms | 587.3 us | 136.7 us | 0.22x | 0.97x | 7.44x |
| graph 101pt w4 bevel alpha | 129.8 us | 129.3 us | 94.4 us | 299.6 us | 42.0 us | 0.43x | 3.08x | 2.25x |
| graph tail 5pt clipped | 1741 ns | 1762 ns | 2619 ns | 1254 ns | 1249 ns | 1.39x | 1.41x | 2.10x |
| polygon star w2 miter | 52.1 us | 51.7 us | 66.2 us | 55.6 us | 20.6 us | 0.94x | 2.51x | 3.21x |
| filled rrect 24x24 r6 | 1576 ns | 1542 ns | 1510 ns | 1436 ns | 1433 ns | 1.10x | 1.08x | 1.05x |
| filled rrect 200x150 r24 | 22.5 us | 22.4 us | 6888 ns | 10.7 us | 7458 ns | 2.09x | 3.01x | 0.92x |
| rrect stroke 200x150 r24 w3 | 70.3 us | 69.3 us | 23.6 us | 28.0 us | 12.4 us | 2.51x | 5.58x | 1.90x |
| filled circle r8 | 941 ns | 909 ns | 1604 ns | 1177 ns | 1183 ns | 0.80x | 0.77x | 1.36x |
| filled circle r100 | 59.4 us | 59.3 us | 19.0 us | 28.2 us | 14.6 us | 2.10x | 4.06x | 1.30x |
| filled arc 270deg r60 | 39.8 us | 39.5 us | 9766 ns | 16.7 us | 8368 ns | 2.38x | 4.72x | 1.17x |
| arc 270deg r60 w4 | 27.1 us | 27.3 us | 23.0 us | 45.3 us | 10.8 us | 0.60x | 2.53x | 2.13x |
| filled polygon star 10pt |  |  | 25.6 us | 17.8 us | 16.2 us |  |  | 1.58x |
| filled polygon star 10pt evenodd |  |  | 25.8 us | 17.8 us | 16.4 us |  |  | 1.57x |
| paint rrect 200x150 linear |  |  | 303.4 us | 164.9 us | 90.4 us |  |  | 3.36x |
| paint rrect 200x150 radial |  |  | 314.9 us | 311.5 us | 219.8 us |  |  | 1.43x |
| paint rrect 200x150 texture |  |  | 353.9 us | 90.7 us | 86.8 us |  |  | 4.08x |
| paint rrect 200x150 radial focal |  |  | 315.8 us | 620.8 us | 520.1 us |  |  | 0.61x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 450.2 us | 146.2 us | 142.6 us |  |  | 3.16x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 304.6 us | 188.7 us | 97.8 us |  |  | 3.11x |
| paint circle r100 linear alpha |  |  | 371.1 us | 207.3 us | 126.3 us |  |  | 2.94x |
| paint rrect 24x24 linear |  |  | 9012 ns | 14.7 us | 14.1 us |  |  | 0.64x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.9 us | 66.0 us | 41.7 us |  |  | 2.35x |
| paint stretch 32x32 to 200x150 nearest | 455.2 us |  | 410.8 us | 109.6 us | 112.2 us | 4.15x |  | 3.66x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 358.6 us | 359.0 us | 6.46x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.51 ms |  |  | 1.12 ms | 1.11 ms | 6.68x |  |  |
| filled path heart 2 cubics |  |  | 20.6 us | 33.8 us | 12.2 us |  |  | 1.69x |
| filled path circle r100 2 arcs |  |  | 19.4 us | 28.3 us | 15.7 us |  |  | 1.23x |
| filled path cloud 7 quads |  |  | 11.1 us | 14.6 us | 8774 ns |  |  | 1.26x |
| paint rrect 200x150 conic |  |  |  | 246.4 us | 160.3 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 478.8 us | 475.3 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 75.0 us | 20.4 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.19 ms | 342.0 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 115.4 us | 23.7 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 25.4 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.0 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.7 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9222 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9739 ns |  |  |  |
