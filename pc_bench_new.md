## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 601 ns | 112 ns | 5.37x |
| sram | point x1000 |  | 8090 ns | 2511 ns | 3.22x |
| sram | line vertical 40 |  | 80 ns | 20 ns | 4.09x |
| sram | line diagonal 300x40 |  | 1722 ns | 663 ns | 2.60x |
| sram | rectangle 200x40 |  | 256 ns | 60 ns | 4.29x |
| sram | filled rectangle 200x40 |  | 505 ns | 440 ns | 1.15x |
| sram | filled rectangle 200x40 alpha |  | 9120 ns | 2077 ns | 4.39x |
| sram | ellipse 120x40 |  | 1923 ns | 803 ns | 2.39x |
| sram | filled ellipse 120x40 |  | 1912 ns | 672 ns | 2.84x |
| sram | filled ellipse 120x40 alpha |  | 5958 ns | 1536 ns | 3.88x |
| sram | rounded rectangle 200x40 r20x4 |  | 1079 ns | 219 ns | 4.93x |
| sram | filled rounded rect 200x40 r20x4 |  | 1456 ns | 672 ns | 2.17x |
| sram | arc quarter 60x20 |  | 653 ns | 329 ns | 1.99x |
| sram | filled arc quarter 60x20 |  | 1048 ns | 375 ns | 2.80x |
| sram | polygon star 10pt small |  | 2202 ns | 438 ns | 5.03x |
| sram | filled polygon star 10pt small evenodd |  | 3355 ns | 1272 ns | 2.64x |
| sram | ega 4bpp point x1000 |  | 59.4 us | 32.5 us | 1.83x |
| sram | ega 4bpp ellipse 120x40 |  | 14.9 us | 1399 ns | 10.65x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4703 ns | 1515 ns | 3.10x |
| sram | 1bpp point x1000 |  | 9294 ns | 2443 ns | 3.80x |
| sram | copy 565 to 565 64x40 |  | 204 ns | 102 ns | 2.01x |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1673 ns | 15.03x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4138 ns | 4277 ns | 0.97x |
| sram | copy scroll 300x40 within |  | 311 ns | 165 ns | 1.89x |
| draw | point x1000 |  | 8835 ns | 2581 ns | 3.42x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.33x |
| draw | line vertical 220 |  | 242 ns | 62 ns | 3.88x |
| draw | line diagonal 290x190 |  | 6103 ns | 1314 ns | 4.64x |
| draw | line short 20x6 |  | 281 ns | 97 ns | 2.91x |
| draw | line mostly offscreen |  | 6810 ns | 1353 ns | 5.03x |
| draw | rectangle 200x150 |  | 483 ns | 115 ns | 4.21x |
| draw | filled rectangle 200x150 |  | 1832 ns | 1624 ns | 1.13x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.35x |
| draw | filled rectangle 320x240 |  | 2982 ns | 1901 ns | 1.57x |
| draw | filled rectangle 200x150 alpha |  | 34.4 us | 7817 ns | 4.40x |
| draw | ellipse 200x150 |  | 3811 ns | 2159 ns | 1.77x |
| draw | filled ellipse 200x150 |  | 7386 ns | 2654 ns | 2.78x |
| draw | filled ellipse 16x16 |  | 732 ns | 256 ns | 2.86x |
| draw | filled ellipse 200x150 clipped |  | 5117 ns | 1244 ns | 4.11x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 8061 ns | 4.00x |
| draw | rounded rectangle 200x150 r24x18 |  | 1556 ns | 654 ns | 2.38x |
| draw | filled rounded rect 200x150 r24x18 |  | 5487 ns | 2483 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1171 ns | 860 ns | 1.36x |
| draw | filled arc quarter 100x75 |  | 3722 ns | 1293 ns | 2.88x |
| draw | polygon star 10pt |  | 9563 ns | 1962 ns | 4.87x |
| draw | filled polygon star 10pt evenodd |  | 17.4 us | 6690 ns | 2.60x |
| draw | copy 565 to 565 64x40 |  | 206 ns | 104 ns | 1.98x |
| draw | copy 888 to 565 64x40 |  | 25.6 us | 1660 ns | 15.45x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4161 ns | 4193 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1891 ns | 1578 ns | 1.20x |
| fmt | 1bpp filled rectangle 200x150 |  | 443 ns | 405 ns | 1.09x |
| fmt | 1bpp filled ellipse 200x150 |  | 6244 ns | 2309 ns | 2.70x |
| fmt | 1bpp line diagonal 290x190 |  | 5998 ns | 2096 ns | 2.86x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3500 ns | 9.71x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.3 us | 4131 ns | 8.05x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7139 ns | 1020 ns | 7.00x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4260 ns | 2.50x |
| pixel | bitmap fill 320x240 |  | 3006 ns | 1902 ns | 1.58x |
| pixel | bitmap clear 320x240 |  | 2008 ns | 1982 ns | 1.01x |
| gfx3 | arc 270deg 200x150 |  |  | 2118 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2722 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1460 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5326 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4232 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6735 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3590 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.9 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 297 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1977 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1217 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2025 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1447 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5742 ns |  |
| aa | line w1 290x190 | aa | 87.5 us |  |  |
| aa | line w1 290x190 | aa+cache | 88.0 us |  |  |
| aa | line w1 290x190 | canvas | 15.8 us |  |  |
| aa | line w5 290x190 | aa | 94.6 us |  |  |
| aa | line w5 290x190 | aa+cache | 94.7 us |  |  |
| aa | line w5 290x190 | canvas | 19.9 us |  |  |
| aa | line w3 short 20x6 | aa | 686 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 680 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1943 ns |  |  |
| aa | polyline 32pt w3 round | aa | 118.3 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 118.6 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | polygon star w2 miter | aa | 54.9 us |  |  |
| aa | polygon star w2 miter | aa+cache | 54.9 us |  |  |
| aa | polygon star w2 miter | canvas | 68.7 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1580 ns | 1126 ns | 1.40x |
| aa | filled rrect 24x24 r6 | aa+cache | 1501 ns | 1066 ns | 1.41x |
| aa | filled rrect 24x24 r6 | canvas | 1521 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.4 us | 9271 ns | 2.42x |
| aa | filled rrect 200x150 r24 | aa+cache | 21.9 us | 5808 ns | 3.77x |
| aa | filled rrect 200x150 r24 | canvas | 7008 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 70.1 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 70.1 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  |
| aa | filled circle r8 | aa | 964 ns | 1107 ns | 0.87x |
| aa | filled circle r8 | aa+cache | 946 ns | 1042 ns | 0.91x |
| aa | filled circle r8 | canvas | 1632 ns |  |  |
| aa | filled circle r100 | aa | 59.8 us | 22.9 us | 2.62x |
| aa | filled circle r100 | aa+cache | 60.1 us | 12.1 us | 4.96x |
| aa | filled circle r100 | canvas | 19.3 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.1 us | 17.2 us | 2.34x |
| aa | filled arc 270deg r60 | aa+cache | 40.2 us | 6419 ns | 6.26x |
| aa | filled arc 270deg r60 | canvas | 9937 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 25.0 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 25.1 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 23.1 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.5 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.8 us |  |  |
| aa | filled polygon star 10pt | aa |  | 21.3 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 14.5 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 21.2 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 14.7 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 17.7 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 19.2 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 8942 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 13.7 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 12.9 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 12.8 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9548 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw yet (gfx3 strokes come later; 2.x has no clip shapes or matrices on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.5 us | 88.0 us | 15.8 us |  |  |  |  |  |
| line w5 290x190 | 94.6 us | 94.7 us | 19.9 us |  |  |  |  |  |
| line w3 short 20x6 | 686 ns | 680 ns | 1943 ns |  |  |  |  |  |
| polyline 32pt w3 round | 118.3 us | 118.6 us | 1.09 ms |  |  |  |  |  |
| polygon star w2 miter | 54.9 us | 54.9 us | 68.7 us |  |  |  |  |  |
| filled rrect 24x24 r6 | 1580 ns | 1501 ns | 1521 ns | 1126 ns | 1066 ns | 1.40x | 1.41x | 1.43x |
| filled rrect 200x150 r24 | 22.4 us | 21.9 us | 7008 ns | 9271 ns | 5808 ns | 2.42x | 3.77x | 1.21x |
| rrect stroke 200x150 r24 w3 | 70.1 us | 70.1 us | 23.6 us |  |  |  |  |  |
| filled circle r8 | 964 ns | 946 ns | 1632 ns | 1107 ns | 1042 ns | 0.87x | 0.91x | 1.57x |
| filled circle r100 | 59.8 us | 60.1 us | 19.3 us | 22.9 us | 12.1 us | 2.62x | 4.96x | 1.59x |
| filled arc 270deg r60 | 40.1 us | 40.2 us | 9937 ns | 17.2 us | 6419 ns | 2.34x | 6.26x | 1.55x |
| arc 270deg r60 w4 | 25.0 us | 25.1 us | 23.1 us |  |  |  |  |  |
| filled polygon star 10pt |  |  | 26.5 us | 21.3 us | 14.5 us |  |  | 1.83x |
| filled polygon star 10pt evenodd |  |  | 26.8 us | 21.2 us | 14.7 us |  |  | 1.83x |
| filled polygon star 10pt alpha |  |  |  |  | 17.7 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 19.2 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 8942 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 13.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 12.9 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 12.8 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9548 ns |  |  |  |
