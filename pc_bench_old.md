## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 1238 ns | 111 ns | 11.13x |
| sram | point x1000 |  | 13.3 us | 2342 ns | 5.68x |
| sram | line vertical 40 |  | 146 ns | 19 ns | 7.64x |
| sram | line diagonal 300x40 |  | 2940 ns | 663 ns | 4.43x |
| sram | rectangle 200x40 |  | 480 ns | 60 ns | 8.07x |
| sram | filled rectangle 200x40 |  | 926 ns | 440 ns | 2.10x |
| sram | filled rectangle 200x40 alpha |  | 18.7 us | 2057 ns | 9.10x |
| sram | ellipse 120x40 |  | 3092 ns | 795 ns | 3.89x |
| sram | filled ellipse 120x40 |  | 3625 ns | 664 ns | 5.46x |
| sram | filled ellipse 120x40 alpha |  | 11.9 us | 1491 ns | 7.98x |
| sram | rounded rectangle 200x40 r20x4 |  | 1949 ns | 220 ns | 8.88x |
| sram | filled rounded rect 200x40 r20x4 |  | 2554 ns | 662 ns | 3.86x |
| sram | arc quarter 60x20 |  | 1142 ns | 330 ns | 3.46x |
| sram | filled arc quarter 60x20 |  | 1882 ns | 376 ns | 5.01x |
| sram | polygon star 10pt small |  | 3878 ns | 430 ns | 9.01x |
| sram | filled polygon star 10pt small evenodd |  | 6589 ns | 1263 ns | 5.22x |
| sram | aa line w1 300x40 | aa | 50.5 us | 8176 ns | 6.18x |
| sram | aa line w1 300x40 | aa+cache | 50.3 us | 5330 ns | 9.44x |
| sram | aa line w3 short 20x6 | aa | 1522 ns | 2118 ns | 0.72x |
| sram | aa line w3 short 20x6 | aa+cache | 1640 ns | 930 ns | 1.76x |
| sram | aa polyline 32pt w3 round | aa | 91.0 us | 232.2 us | 0.39x |
| sram | aa polyline 32pt w3 round | aa+cache | 118.8 us | 106.6 us | 1.11x |
| sram | aa polygon star small w2 miter | aa | 36.9 us | 11.4 us | 3.23x |
| sram | aa polygon star small w2 miter | aa+cache | 26.6 us | 5260 ns | 5.06x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 43.3 us | 6133 ns | 7.06x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 41.9 us | 3710 ns | 11.29x |
| sram | aa arc 270deg r20 w4 | aa | 12.5 us | 10.4 us | 1.20x |
| sram | aa arc 270deg r20 w4 | aa+cache | 12.0 us | 3980 ns | 3.02x |
| sram | aa filled circle r8 | aa | 1914 ns | 1136 ns | 1.69x |
| sram | aa filled circle r8 | aa+cache | 2180 ns | 1067 ns | 2.04x |
| sram | aa filled rrect 200x40 r12 | aa | 24.9 us | 2487 ns | 10.01x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 21.2 us | 2031 ns | 10.45x |
| sram | ega 4bpp point x1000 |  | 110.0 us | 31.7 us | 3.48x |
| sram | ega 4bpp ellipse 120x40 |  | 27.4 us | 1390 ns | 19.73x |
| sram | ega 4bpp filled ellipse 120x40 |  | 9133 ns | 1516 ns | 6.03x |
| sram | 1bpp point x1000 |  | 16.6 us | 2431 ns | 6.85x |
| sram | copy 565 to 565 64x40 |  | 384 ns | 102 ns | 3.77x |
| sram | copy 888 to 565 64x40 |  | 46.0 us | 1651 ns | 27.88x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 8543 ns | 4152 ns | 2.06x |
| sram | copy scroll 300x40 within |  | 759 ns | 163 ns | 4.66x |
| draw | point x1000 |  | 15.6 us | 2588 ns | 6.04x |
| draw | line horizontal 300 |  | 92 ns | 21 ns | 4.35x |
| draw | line vertical 220 |  | 487 ns | 61 ns | 7.98x |
| draw | line diagonal 290x190 |  | 10.7 us | 1321 ns | 8.13x |
| draw | line short 20x6 |  | 454 ns | 96 ns | 4.70x |
| draw | line mostly offscreen |  | 12.0 us | 1364 ns | 8.78x |
| draw | rectangle 200x150 |  | 940 ns | 118 ns | 7.96x |
| draw | filled rectangle 200x150 |  | 3341 ns | 1621 ns | 2.06x |
| draw | filled rectangle 4x4 (per-call cost) |  | 92 ns | 44 ns | 2.10x |
| draw | filled rectangle 320x240 |  | 7083 ns | 1888 ns | 3.75x |
| draw | filled rectangle 200x150 alpha |  | 70.7 us | 7753 ns | 9.12x |
| draw | ellipse 200x150 |  | 6166 ns | 2140 ns | 2.88x |
| draw | filled ellipse 200x150 |  | 13.7 us | 2621 ns | 5.23x |
| draw | filled ellipse 16x16 |  | 1259 ns | 256 ns | 4.91x |
| draw | filled ellipse 200x150 clipped |  | 10.0 us | 1242 ns | 8.08x |
| draw | filled ellipse 200x150 alpha |  | 65.0 us | 8049 ns | 8.07x |
| draw | rounded rectangle 200x150 r24x18 |  | 2731 ns | 619 ns | 4.42x |
| draw | filled rounded rect 200x150 r24x18 |  | 9546 ns | 2471 ns | 3.86x |
| draw | arc quarter 100x75 |  | 2059 ns | 871 ns | 2.36x |
| draw | filled arc quarter 100x75 |  | 6957 ns | 1295 ns | 5.37x |
| draw | polygon star 10pt |  | 17.0 us | 2037 ns | 8.37x |
| draw | filled polygon star 10pt evenodd |  | 33.4 us | 6564 ns | 5.09x |
| draw | copy 565 to 565 64x40 |  | 383 ns | 113 ns | 3.39x |
| draw | copy 888 to 565 64x40 |  | 44.8 us | 1651 ns | 27.13x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 8102 ns | 4200 ns | 1.93x |
| draw | copy scroll 300x200 within |  | 4020 ns | 1571 ns | 2.56x |
| fmt | 1bpp filled rectangle 200x150 |  | 445 ns | 406 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6251 ns | 2286 ns | 2.73x |
| fmt | 1bpp line diagonal 290x190 |  | 5848 ns | 2105 ns | 2.78x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.1 us | 3528 ns | 9.67x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.0 us | 4168 ns | 7.92x |
| pixel | convert rgb888 to rgb565 x1024 |  | 13.7 us | 1003 ns | 13.64x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 17.8 us | 4141 ns | 4.29x |
| pixel | bitmap fill 320x240 |  | 6159 ns | 1881 ns | 3.27x |
| pixel | bitmap clear 320x240 |  | 4069 ns | 2056 ns | 1.98x |
| gfx3 | arc 270deg 200x150 |  |  | 2164 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2709 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1459 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5490 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4035 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6580 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3526 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.8 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 292 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 2010 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1207 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2028 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1426 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5757 ns |  |
| aa | line w1 290x190 | aa | 213.3 us | 12.3 us | 17.34x |
| aa | line w1 290x190 | aa+cache | 211.6 us | 8702 ns | 24.32x |
| aa | line w1 290x190 | canvas | 30.8 us |  |  |
| aa | line w5 290x190 | aa | 225.3 us | 16.3 us | 13.82x |
| aa | line w5 290x190 | aa+cache | 207.8 us | 12.5 us | 16.67x |
| aa | line w5 290x190 | canvas | 39.3 us |  |  |
| aa | line w3 short 20x6 | aa | 1488 ns | 2110 ns | 0.71x |
| aa | line w3 short 20x6 | aa+cache | 1430 ns | 934 ns | 1.53x |
| aa | line w3 short 20x6 | canvas | 3258 ns |  |  |
| aa | polyline 32pt w3 round | aa | 230.9 us | 545.2 us | 0.42x |
| aa | polyline 32pt w3 round | aa+cache | 244.6 us | 160.1 us | 1.53x |
| aa | polyline 32pt w3 round | canvas | 1.81 ms |  |  |
| aa | polygon star w2 miter | aa | 93.4 us | 53.5 us | 1.75x |
| aa | polygon star w2 miter | aa+cache | 95.3 us | 24.3 us | 3.92x |
| aa | polygon star w2 miter | canvas | 119.8 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 2632 ns | 1174 ns | 2.24x |
| aa | filled rrect 24x24 r6 | aa+cache | 2599 ns | 1111 ns | 2.34x |
| aa | filled rrect 24x24 r6 | canvas | 2645 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 47.3 us | 9469 ns | 4.99x |
| aa | filled rrect 200x150 r24 | aa+cache | 47.5 us | 5970 ns | 7.96x |
| aa | filled rrect 200x150 r24 | canvas | 13.3 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 134.5 us | 24.3 us | 5.54x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 134.3 us | 9924 ns | 13.54x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 43.3 us |  |  |
| aa | filled circle r8 | aa | 1526 ns | 1125 ns | 1.36x |
| aa | filled circle r8 | aa+cache | 1525 ns | 1072 ns | 1.42x |
| aa | filled circle r8 | canvas | 3036 ns |  |  |
| aa | filled circle r100 | aa | 138.1 us | 23.2 us | 5.96x |
| aa | filled circle r100 | aa+cache | 138.9 us | 12.2 us | 11.36x |
| aa | filled circle r100 | canvas | 40.4 us |  |  |
| aa | filled arc 270deg r60 | aa | 81.1 us | 16.4 us | 4.95x |
| aa | filled arc 270deg r60 | aa+cache | 66.0 us | 6496 ns | 10.15x |
| aa | filled arc 270deg r60 | canvas | 9930 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 27.6 us | 43.2 us | 0.64x |
| aa | arc 270deg r60 w4 | aa+cache | 27.4 us | 10.4 us | 2.62x |
| aa | arc 270deg r60 w4 | canvas | 23.4 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.9 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.2 us |  |  |
| aa | filled path heart 2 cubics | canvas | 21.0 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.8 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.3 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.0 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 13.8 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.2 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 13.7 us |  |
| aa | stroke circle r100 w3 | aa |  | 60.5 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.1 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.06 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 521.4 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 112.3 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 30.3 us |  |
| aa | filled path heart 2 cubics | aa |  | 29.4 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 10.4 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 26.0 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 13.5 us |  |
| aa | filled path cloud 7 quads | aa |  | 13.4 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 7648 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 16.1 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 19.3 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 10.5 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 12.7 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 8762 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 13.8 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 13.1 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 13.3 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9467 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 213.3 us | 211.6 us | 30.8 us | 12.3 us | 8702 ns | 17.34x | 24.32x | 3.54x |
| line w5 290x190 | 225.3 us | 207.8 us | 39.3 us | 16.3 us | 12.5 us | 13.82x | 16.67x | 3.15x |
| line w3 short 20x6 | 1488 ns | 1430 ns | 3258 ns | 2110 ns | 934 ns | 0.71x | 1.53x | 3.49x |
| polyline 32pt w3 round | 230.9 us | 244.6 us | 1.81 ms | 545.2 us | 160.1 us | 0.42x | 1.53x | 11.31x |
| polygon star w2 miter | 93.4 us | 95.3 us | 119.8 us | 53.5 us | 24.3 us | 1.75x | 3.92x | 4.93x |
| filled rrect 24x24 r6 | 2632 ns | 2599 ns | 2645 ns | 1174 ns | 1111 ns | 2.24x | 2.34x | 2.38x |
| filled rrect 200x150 r24 | 47.3 us | 47.5 us | 13.3 us | 9469 ns | 5970 ns | 4.99x | 7.96x | 2.22x |
| rrect stroke 200x150 r24 w3 | 134.5 us | 134.3 us | 43.3 us | 24.3 us | 9924 ns | 5.54x | 13.54x | 4.37x |
| filled circle r8 | 1526 ns | 1525 ns | 3036 ns | 1125 ns | 1072 ns | 1.36x | 1.42x | 2.83x |
| filled circle r100 | 138.1 us | 138.9 us | 40.4 us | 23.2 us | 12.2 us | 5.96x | 11.36x | 3.31x |
| filled arc 270deg r60 | 81.1 us | 66.0 us | 9930 ns | 16.4 us | 6496 ns | 4.95x | 10.15x | 1.53x |
| arc 270deg r60 w4 | 27.6 us | 27.4 us | 23.4 us | 43.2 us | 10.4 us | 0.64x | 2.62x | 2.24x |
| filled polygon star 10pt |  |  | 26.9 us | 17.0 us | 13.8 us |  |  | 1.94x |
| filled polygon star 10pt evenodd |  |  | 27.2 us | 17.2 us | 13.7 us |  |  | 1.98x |
| filled path heart 2 cubics |  |  | 21.0 us | 29.4 us | 10.4 us |  |  | 2.02x |
| filled path circle r100 2 arcs |  |  | 19.8 us | 26.0 us | 13.5 us |  |  | 1.47x |
| filled path cloud 7 quads |  |  | 11.3 us | 13.4 us | 7648 ns |  |  | 1.48x |
| stroke circle r100 w3 |  |  |  | 60.5 us | 20.1 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.06 ms | 521.4 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 112.3 us | 30.3 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 16.1 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 19.3 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 10.5 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 12.7 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 8762 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 13.8 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 13.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 13.3 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9467 ns |  |  |  |
