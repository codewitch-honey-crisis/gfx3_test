## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 606 ns | 110 ns | 5.52x |
| sram | point x1000 |  | 7945 ns | 2382 ns | 3.34x |
| sram | line vertical 40 |  | 77 ns | 19 ns | 4.02x |
| sram | line diagonal 300x40 |  | 1755 ns | 671 ns | 2.62x |
| sram | rectangle 200x40 |  | 254 ns | 60 ns | 4.26x |
| sram | filled rectangle 200x40 |  | 501 ns | 440 ns | 1.14x |
| sram | filled rectangle 200x40 alpha |  | 9083 ns | 2211 ns | 4.11x |
| sram | ellipse 120x40 |  | 1899 ns | 813 ns | 2.34x |
| sram | filled ellipse 120x40 |  | 1883 ns | 672 ns | 2.80x |
| sram | filled ellipse 120x40 alpha |  | 5828 ns | 1803 ns | 3.23x |
| sram | rounded rectangle 200x40 r20x4 |  | 1088 ns | 220 ns | 4.94x |
| sram | filled rounded rect 200x40 r20x4 |  | 1456 ns | 672 ns | 2.17x |
| sram | arc quarter 60x20 |  | 660 ns | 333 ns | 1.98x |
| sram | filled arc quarter 60x20 |  | 1037 ns | 375 ns | 2.76x |
| sram | polygon star 10pt small |  | 2232 ns | 420 ns | 5.31x |
| sram | filled polygon star 10pt small evenodd |  | 3298 ns | 1287 ns | 2.56x |
| sram | ega 4bpp point x1000 |  | 58.0 us | 31.5 us | 1.84x |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1395 ns | 10.51x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4684 ns | 1519 ns | 3.08x |
| sram | 1bpp point x1000 |  | 9320 ns | 2443 ns | 3.81x |
| sram | copy 565 to 565 64x40 |  | 207 ns | 100 ns | 2.06x |
| sram | copy 888 to 565 64x40 |  | 25.4 us | 1656 ns | 15.34x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4270 ns | 4139 ns | 1.03x |
| sram | copy scroll 300x40 within |  | 305 ns | 160 ns | 1.91x |
| draw | point x1000 |  | 8797 ns | 2580 ns | 3.41x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.33x |
| draw | line vertical 220 |  | 246 ns | 62 ns | 3.99x |
| draw | line diagonal 290x190 |  | 6183 ns | 1316 ns | 4.70x |
| draw | line short 20x6 |  | 279 ns | 97 ns | 2.88x |
| draw | line mostly offscreen |  | 6802 ns | 1369 ns | 4.97x |
| draw | rectangle 200x150 |  | 617 ns | 116 ns | 5.31x |
| draw | filled rectangle 200x150 |  | 1819 ns | 1617 ns | 1.13x |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 45 ns | 1.32x |
| draw | filled rectangle 320x240 |  | 3029 ns | 1889 ns | 1.60x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 8347 ns | 4.08x |
| draw | ellipse 200x150 |  | 3796 ns | 2153 ns | 1.76x |
| draw | filled ellipse 200x150 |  | 7382 ns | 2616 ns | 2.82x |
| draw | filled ellipse 16x16 |  | 737 ns | 254 ns | 2.90x |
| draw | filled ellipse 200x150 clipped |  | 5144 ns | 1239 ns | 4.15x |
| draw | filled ellipse 200x150 alpha |  | 32.4 us | 8242 ns | 3.94x |
| draw | rounded rectangle 200x150 r24x18 |  | 1560 ns | 626 ns | 2.49x |
| draw | filled rounded rect 200x150 r24x18 |  | 5473 ns | 2458 ns | 2.23x |
| draw | arc quarter 100x75 |  | 1169 ns | 867 ns | 1.35x |
| draw | filled arc quarter 100x75 |  | 3768 ns | 1287 ns | 2.93x |
| draw | polygon star 10pt |  | 9682 ns | 1948 ns | 4.97x |
| draw | filled polygon star 10pt evenodd |  | 17.2 us | 6694 ns | 2.58x |
| draw | copy 565 to 565 64x40 |  | 208 ns | 111 ns | 1.87x |
| draw | copy 888 to 565 64x40 |  | 25.5 us | 1658 ns | 15.40x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4555 ns | 4198 ns | 1.08x |
| draw | copy scroll 300x200 within |  | 2098 ns | 1567 ns | 1.34x |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns | 405 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6242 ns | 2296 ns | 2.72x |
| fmt | 1bpp line diagonal 290x190 |  | 5812 ns | 2072 ns | 2.81x |
| fmt | rgb888 filled rectangle 200x150 |  | 33.9 us | 3582 ns | 9.48x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.8 us | 4186 ns | 7.84x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7167 ns | 1002 ns | 7.15x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.8 us | 4146 ns | 2.59x |
| pixel | bitmap fill 320x240 |  | 3008 ns | 1880 ns | 1.60x |
| pixel | bitmap clear 320x240 |  | 2086 ns | 2044 ns | 1.02x |
| gfx3 | arc 270deg 200x150 |  |  | 2117 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2696 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1452 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4512 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4190 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6710 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3549 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.1 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 293 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1976 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1208 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2016 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1431 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5721 ns |  |
| aa | line w1 290x190 | aa | 87.8 us | 12.2 us | 7.17x |
| aa | line w1 290x190 | aa+cache | 87.7 us | 8590 ns | 10.21x |
| aa | line w1 290x190 | canvas | 15.8 us |  |  |
| aa | line w5 290x190 | aa | 98.7 us | 15.9 us | 6.22x |
| aa | line w5 290x190 | aa+cache | 100.8 us | 12.4 us | 8.13x |
| aa | line w5 290x190 | canvas | 20.2 us |  |  |
| aa | line w3 short 20x6 | aa | 754 ns | 2104 ns | 0.36x |
| aa | line w3 short 20x6 | aa+cache | 733 ns | 920 ns | 0.80x |
| aa | line w3 short 20x6 | canvas | 1895 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.4 us | 553.7 us | 0.22x |
| aa | polyline 32pt w3 round | aa+cache | 118.9 us | 156.5 us | 0.76x |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | polygon star w2 miter | aa | 52.0 us | 53.7 us | 0.97x |
| aa | polygon star w2 miter | aa+cache | 51.4 us | 24.0 us | 2.14x |
| aa | polygon star w2 miter | canvas | 70.1 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1590 ns | 1184 ns | 1.34x |
| aa | filled rrect 24x24 r6 | aa+cache | 1555 ns | 1098 ns | 1.42x |
| aa | filled rrect 24x24 r6 | canvas | 1522 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 21.7 us | 9438 ns | 2.30x |
| aa | filled rrect 200x150 r24 | aa+cache | 21.5 us | 5911 ns | 3.65x |
| aa | filled rrect 200x150 r24 | canvas | 6900 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 67.9 us | 24.3 us | 2.79x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 67.9 us | 10.3 us | 6.60x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  |
| aa | filled circle r8 | aa | 832 ns | 1125 ns | 0.74x |
| aa | filled circle r8 | aa+cache | 811 ns | 1054 ns | 0.77x |
| aa | filled circle r8 | canvas | 1626 ns |  |  |
| aa | filled circle r100 | aa | 59.1 us | 23.3 us | 2.54x |
| aa | filled circle r100 | aa+cache | 59.4 us | 12.2 us | 4.86x |
| aa | filled circle r100 | canvas | 19.5 us |  |  |
| aa | filled arc 270deg r60 | aa | 41.2 us | 16.5 us | 2.50x |
| aa | filled arc 270deg r60 | aa+cache | 41.4 us | 6536 ns | 6.34x |
| aa | filled arc 270deg r60 | canvas | 9992 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 25.7 us | 43.0 us | 0.60x |
| aa | arc 270deg r60 w4 | aa+cache | 25.5 us | 10.5 us | 2.44x |
| aa | arc 270deg r60 w4 | canvas | 23.3 us |  |  |
| aa | filled polygon star 10pt | canvas | 28.0 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.3 us |  |  |
| aa | filled path heart 2 cubics | canvas | 21.0 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.4 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.7 us |  |  |
| aa | filled polygon star 10pt | aa |  | 17.3 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 13.7 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.4 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 13.8 us |  |
| aa | stroke circle r100 w3 | aa |  | 63.8 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.6 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.04 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 529.2 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 114.0 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 33.1 us |  |
| aa | filled path heart 2 cubics | aa |  | 29.4 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 10.3 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 25.7 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 13.5 us |  |
| aa | filled path cloud 7 quads | aa |  | 13.1 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 7467 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 17.1 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 19.8 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 10.3 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 12.5 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 8887 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 13.9 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 13.1 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 13.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9451 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.8 us | 87.7 us | 15.8 us | 12.2 us | 8590 ns | 7.17x | 10.21x | 1.84x |
| line w5 290x190 | 98.7 us | 100.8 us | 20.2 us | 15.9 us | 12.4 us | 6.22x | 8.13x | 1.63x |
| line w3 short 20x6 | 754 ns | 733 ns | 1895 ns | 2104 ns | 920 ns | 0.36x | 0.80x | 2.06x |
| polyline 32pt w3 round | 119.4 us | 118.9 us | 1.09 ms | 553.7 us | 156.5 us | 0.22x | 0.76x | 6.96x |
| polygon star w2 miter | 52.0 us | 51.4 us | 70.1 us | 53.7 us | 24.0 us | 0.97x | 2.14x | 2.92x |
| filled rrect 24x24 r6 | 1590 ns | 1555 ns | 1522 ns | 1184 ns | 1098 ns | 1.34x | 1.42x | 1.39x |
| filled rrect 200x150 r24 | 21.7 us | 21.5 us | 6900 ns | 9438 ns | 5911 ns | 2.30x | 3.65x | 1.17x |
| rrect stroke 200x150 r24 w3 | 67.9 us | 67.9 us | 23.6 us | 24.3 us | 10.3 us | 2.79x | 6.60x | 2.30x |
| filled circle r8 | 832 ns | 811 ns | 1626 ns | 1125 ns | 1054 ns | 0.74x | 0.77x | 1.54x |
| filled circle r100 | 59.1 us | 59.4 us | 19.5 us | 23.3 us | 12.2 us | 2.54x | 4.86x | 1.60x |
| filled arc 270deg r60 | 41.2 us | 41.4 us | 9992 ns | 16.5 us | 6536 ns | 2.50x | 6.34x | 1.53x |
| arc 270deg r60 w4 | 25.7 us | 25.5 us | 23.3 us | 43.0 us | 10.5 us | 0.60x | 2.44x | 2.23x |
| filled polygon star 10pt |  |  | 28.0 us | 17.3 us | 13.7 us |  |  | 2.05x |
| filled polygon star 10pt evenodd |  |  | 27.3 us | 17.4 us | 13.8 us |  |  | 1.99x |
| filled path heart 2 cubics |  |  | 21.0 us | 29.4 us | 10.3 us |  |  | 2.03x |
| filled path circle r100 2 arcs |  |  | 20.4 us | 25.7 us | 13.5 us |  |  | 1.52x |
| filled path cloud 7 quads |  |  | 11.7 us | 13.1 us | 7467 ns |  |  | 1.57x |
| stroke circle r100 w3 |  |  |  | 63.8 us | 20.6 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.04 ms | 529.2 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 114.0 us | 33.1 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 17.1 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 19.8 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 10.3 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 12.5 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 8887 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 13.9 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 13.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 13.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9451 ns |  |  |  |
