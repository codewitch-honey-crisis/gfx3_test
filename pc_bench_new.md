## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 605 ns | 111 ns | 5.46x |
| sram | point x1000 |  | 8054 ns | 2364 ns | 3.41x |
| sram | line vertical 40 |  | 78 ns | 20 ns | 3.98x |
| sram | line diagonal 300x40 |  | 1766 ns | 669 ns | 2.64x |
| sram | rectangle 200x40 |  | 256 ns | 60 ns | 4.29x |
| sram | filled rectangle 200x40 |  | 513 ns | 440 ns | 1.17x |
| sram | filled rectangle 200x40 alpha |  | 9144 ns | 2086 ns | 4.38x |
| sram | ellipse 120x40 |  | 1922 ns | 810 ns | 2.37x |
| sram | filled ellipse 120x40 |  | 1897 ns | 671 ns | 2.83x |
| sram | filled ellipse 120x40 alpha |  | 5887 ns | 1510 ns | 3.90x |
| sram | rounded rectangle 200x40 r20x4 |  | 1093 ns | 220 ns | 4.96x |
| sram | filled rounded rect 200x40 r20x4 |  | 1491 ns | 674 ns | 2.21x |
| sram | arc quarter 60x20 |  | 655 ns | 329 ns | 1.99x |
| sram | filled arc quarter 60x20 |  | 1061 ns | 373 ns | 2.84x |
| sram | polygon star 10pt small |  | 2230 ns | 432 ns | 5.16x |
| sram | filled polygon star 10pt small evenodd |  | 3394 ns | 1262 ns | 2.69x |
| sram | aa line w1 300x40 | aa | 21.2 us | 8165 ns | 2.59x |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 4021 ns | 5.24x |
| sram | aa line w3 short 20x6 | aa | 734 ns | 1019 ns | 0.72x |
| sram | aa line w3 short 20x6 | aa+cache | 719 ns | 1013 ns | 0.71x |
| sram | aa polyline 32pt w3 round | aa | 43.6 us | 234.6 us | 0.19x |
| sram | aa polyline 32pt w3 round | aa+cache | 43.5 us | 52.9 us | 0.82x |
| sram | aa polygon star small w2 miter | aa | 11.1 us | 12.1 us | 0.92x |
| sram | aa polygon star small w2 miter | aa+cache | 11.1 us | 4736 ns | 2.33x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.8 us | 6662 ns | 2.97x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.7 us | 4025 ns | 4.89x |
| sram | aa arc 270deg r20 w4 | aa | 5022 ns | 11.0 us | 0.46x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4938 ns | 3952 ns | 1.25x |
| sram | aa filled circle r8 | aa | 941 ns | 1183 ns | 0.80x |
| sram | aa filled circle r8 | aa+cache | 912 ns | 1183 ns | 0.77x |
| sram | aa filled rrect 200x40 r12 | aa | 9395 ns | 2745 ns | 3.42x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9283 ns | 2431 ns | 3.82x |
| sram | ega 4bpp point x1000 |  | 57.9 us | 31.9 us | 1.81x |
| sram | ega 4bpp ellipse 120x40 |  | 14.6 us | 1395 ns | 10.46x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4587 ns | 1521 ns | 3.02x |
| sram | 1bpp point x1000 |  | 9234 ns | 2435 ns | 3.79x |
| sram | copy 565 to 565 64x40 |  | 205 ns | 100 ns | 2.05x |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1659 ns | 15.10x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4117 ns | 4154 ns | 0.99x |
| sram | copy scroll 300x40 within |  | 308 ns | 162 ns | 1.90x |
| draw | point x1000 |  | 8783 ns | 2575 ns | 3.41x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.31x |
| draw | line vertical 220 |  | 250 ns | 62 ns | 4.07x |
| draw | line diagonal 290x190 |  | 6158 ns | 1303 ns | 4.73x |
| draw | line short 20x6 |  | 277 ns | 97 ns | 2.86x |
| draw | line mostly offscreen |  | 6918 ns | 1366 ns | 5.07x |
| draw | rectangle 200x150 |  | 478 ns | 114 ns | 4.18x |
| draw | filled rectangle 200x150 |  | 1851 ns | 1616 ns | 1.15x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.36x |
| draw | filled rectangle 320x240 |  | 3028 ns | 1890 ns | 1.60x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 7870 ns | 4.33x |
| draw | ellipse 200x150 |  | 3772 ns | 2150 ns | 1.75x |
| draw | filled ellipse 200x150 |  | 7259 ns | 2636 ns | 2.75x |
| draw | filled ellipse 16x16 |  | 730 ns | 255 ns | 2.86x |
| draw | filled ellipse 200x150 clipped |  | 5095 ns | 1244 ns | 4.10x |
| draw | filled ellipse 200x150 alpha |  | 32.7 us | 7766 ns | 4.21x |
| draw | rounded rectangle 200x150 r24x18 |  | 1538 ns | 633 ns | 2.43x |
| draw | filled rounded rect 200x150 r24x18 |  | 5448 ns | 2457 ns | 2.22x |
| draw | arc quarter 100x75 |  | 1166 ns | 868 ns | 1.34x |
| draw | filled arc quarter 100x75 |  | 3741 ns | 1277 ns | 2.93x |
| draw | polygon star 10pt |  | 9647 ns | 2017 ns | 4.78x |
| draw | filled polygon star 10pt evenodd |  | 17.2 us | 6589 ns | 2.61x |
| draw | copy 565 to 565 64x40 |  | 206 ns | 105 ns | 1.97x |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1679 ns | 14.98x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4093 ns | 4130 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1904 ns | 1560 ns | 1.22x |
| fmt | 1bpp filled rectangle 200x150 |  | 442 ns | 401 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6272 ns | 2289 ns | 2.74x |
| fmt | 1bpp line diagonal 290x190 |  | 5895 ns | 2080 ns | 2.83x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.1 us | 3539 ns | 9.62x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.7 us | 4194 ns | 7.80x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6667 ns | 1006 ns | 6.62x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4186 ns | 2.54x |
| pixel | bitmap fill 320x240 |  | 2999 ns | 1893 ns | 1.58x |
| pixel | bitmap clear 320x240 |  | 2055 ns | 2023 ns | 1.02x |
| gfx3 | arc 270deg 200x150 |  |  | 2127 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2701 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1460 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5652 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4247 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6570 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3581 ns |  |
| gfx3 | math isqrt x1024 |  |  | 30.8 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 296 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 2007 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1208 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2025 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1439 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5709 ns |  |
| aa | line w1 290x190 | aa | 87.4 us | 12.5 us | 7.01x |
| aa | line w1 290x190 | aa+cache | 87.3 us | 9251 ns | 9.44x |
| aa | line w1 290x190 | canvas | 15.2 us |  |  |
| aa | line w5 290x190 | aa | 95.8 us | 16.3 us | 5.87x |
| aa | line w5 290x190 | aa+cache | 95.5 us | 15.7 us | 6.08x |
| aa | line w5 290x190 | canvas | 19.4 us |  |  |
| aa | line w3 short 20x6 | aa | 737 ns | 1017 ns | 0.73x |
| aa | line w3 short 20x6 | aa+cache | 729 ns | 1013 ns | 0.72x |
| aa | line w3 short 20x6 | canvas | 1880 ns |  |  |
| aa | polyline 32pt w3 round | aa | 133.1 us | 582.3 us | 0.23x |
| aa | polyline 32pt w3 round | aa+cache | 131.6 us | 140.6 us | 0.94x |
| aa | polyline 32pt w3 round | canvas | 1.02 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.2 us | 264.2 us | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 130.4 us | 41.3 us | 3.16x |
| aa | graph 101pt w4 bevel alpha | canvas | 102.5 us |  |  |
| aa | graph tail 5pt clipped | aa | 1745 ns | 1210 ns | 1.44x |
| aa | graph tail 5pt clipped | aa+cache | 1707 ns | 1215 ns | 1.40x |
| aa | graph tail 5pt clipped | canvas | 2656 ns |  |  |
| aa | polygon star w2 miter | aa | 51.9 us | 54.3 us | 0.95x |
| aa | polygon star w2 miter | aa+cache | 51.8 us | 21.6 us | 2.40x |
| aa | polygon star w2 miter | canvas | 66.3 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1590 ns | 1428 ns | 1.11x |
| aa | filled rrect 24x24 r6 | aa+cache | 1540 ns | 1434 ns | 1.07x |
| aa | filled rrect 24x24 r6 | canvas | 1502 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.5 us | 10.8 us | 2.08x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.4 us | 7474 ns | 3.00x |
| aa | filled rrect 200x150 r24 | canvas | 6847 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.7 us | 28.1 us | 2.48x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.0 us | 12.1 us | 5.70x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.3 us |  |  |
| aa | filled circle r8 | aa | 936 ns | 1192 ns | 0.79x |
| aa | filled circle r8 | aa+cache | 906 ns | 1188 ns | 0.76x |
| aa | filled circle r8 | canvas | 1591 ns |  |  |
| aa | filled circle r100 | aa | 59.2 us | 28.2 us | 2.10x |
| aa | filled circle r100 | aa+cache | 59.2 us | 14.5 us | 4.08x |
| aa | filled circle r100 | canvas | 19.0 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.0 us | 16.8 us | 2.39x |
| aa | filled arc 270deg r60 | aa+cache | 40.0 us | 8252 ns | 4.84x |
| aa | filled arc 270deg r60 | canvas | 9716 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 27.0 us | 45.2 us | 0.60x |
| aa | arc 270deg r60 w4 | aa+cache | 27.1 us | 10.9 us | 2.48x |
| aa | arc 270deg r60 w4 | canvas | 22.8 us |  |  |
| aa | filled polygon star 10pt | canvas | 25.8 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 25.9 us |  |  |
| aa | filled path heart 2 cubics | canvas | 20.4 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.4 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.2 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.3 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.1 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.3 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.7 us |  |
| aa | stroke circle r100 w3 | aa |  | 75.9 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.6 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.12 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 350.5 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 114.0 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.3 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.0 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.4 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.8 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.3 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8733 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.3 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 23.4 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.9 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9234 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.3 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.7 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9567 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.4 us | 87.3 us | 15.2 us | 12.5 us | 9251 ns | 7.01x | 9.44x | 1.65x |
| line w5 290x190 | 95.8 us | 95.5 us | 19.4 us | 16.3 us | 15.7 us | 5.87x | 6.08x | 1.24x |
| line w3 short 20x6 | 737 ns | 729 ns | 1880 ns | 1017 ns | 1013 ns | 0.73x | 0.72x | 1.86x |
| polyline 32pt w3 round | 133.1 us | 131.6 us | 1.02 ms | 582.3 us | 140.6 us | 0.23x | 0.94x | 7.25x |
| graph 101pt w4 bevel alpha | 129.2 us | 130.4 us | 102.5 us | 264.2 us | 41.3 us | 0.49x | 3.16x | 2.49x |
| graph tail 5pt clipped | 1745 ns | 1707 ns | 2656 ns | 1210 ns | 1215 ns | 1.44x | 1.40x | 2.18x |
| polygon star w2 miter | 51.9 us | 51.8 us | 66.3 us | 54.3 us | 21.6 us | 0.95x | 2.40x | 3.07x |
| filled rrect 24x24 r6 | 1590 ns | 1540 ns | 1502 ns | 1428 ns | 1434 ns | 1.11x | 1.07x | 1.05x |
| filled rrect 200x150 r24 | 22.5 us | 22.4 us | 6847 ns | 10.8 us | 7474 ns | 2.08x | 3.00x | 0.92x |
| rrect stroke 200x150 r24 w3 | 69.7 us | 69.0 us | 23.3 us | 28.1 us | 12.1 us | 2.48x | 5.70x | 1.92x |
| filled circle r8 | 936 ns | 906 ns | 1591 ns | 1192 ns | 1188 ns | 0.79x | 0.76x | 1.34x |
| filled circle r100 | 59.2 us | 59.2 us | 19.0 us | 28.2 us | 14.5 us | 2.10x | 4.08x | 1.31x |
| filled arc 270deg r60 | 40.0 us | 40.0 us | 9716 ns | 16.8 us | 8252 ns | 2.39x | 4.84x | 1.18x |
| arc 270deg r60 w4 | 27.0 us | 27.1 us | 22.8 us | 45.2 us | 10.9 us | 0.60x | 2.48x | 2.08x |
| filled polygon star 10pt |  |  | 25.8 us | 17.3 us | 16.1 us |  |  | 1.61x |
| filled polygon star 10pt evenodd |  |  | 25.9 us | 17.3 us | 16.7 us |  |  | 1.55x |
| filled path heart 2 cubics |  |  | 20.4 us | 34.0 us | 12.1 us |  |  | 1.69x |
| filled path circle r100 2 arcs |  |  | 19.4 us | 28.4 us | 15.8 us |  |  | 1.23x |
| filled path cloud 7 quads |  |  | 11.2 us | 14.3 us | 8733 ns |  |  | 1.29x |
| stroke circle r100 w3 |  |  |  | 75.9 us | 20.6 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.12 ms | 350.5 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 114.0 us | 24.3 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.3 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.4 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.1 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.9 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9234 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9567 ns |  |  |  |
