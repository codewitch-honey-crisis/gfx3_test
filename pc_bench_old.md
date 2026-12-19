## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 600 ns | 111 ns | 5.39x |
| sram | point x1000 |  | 7952 ns | 2378 ns | 3.34x |
| sram | line vertical 40 |  | 76 ns | 20 ns | 3.92x |
| sram | line diagonal 300x40 |  | 1730 ns | 653 ns | 2.65x |
| sram | rectangle 200x40 |  | 258 ns | 61 ns | 4.24x |
| sram | filled rectangle 200x40 |  | 504 ns | 444 ns | 1.14x |
| sram | filled rectangle 200x40 alpha |  | 9121 ns | 2163 ns | 4.22x |
| sram | ellipse 120x40 |  | 1904 ns | 806 ns | 2.36x |
| sram | filled ellipse 120x40 |  | 1889 ns | 672 ns | 2.81x |
| sram | filled ellipse 120x40 alpha |  | 5954 ns | 1748 ns | 3.41x |
| sram | rounded rectangle 200x40 r20x4 |  | 1087 ns | 221 ns | 4.91x |
| sram | filled rounded rect 200x40 r20x4 |  | 1460 ns | 676 ns | 2.16x |
| sram | arc quarter 60x20 |  | 660 ns | 329 ns | 2.01x |
| sram | filled arc quarter 60x20 |  | 1043 ns | 380 ns | 2.75x |
| sram | polygon star 10pt small |  | 2206 ns | 444 ns | 4.97x |
| sram | filled polygon star 10pt small evenodd |  | 3303 ns | 1270 ns | 2.60x |
| sram | ega 4bpp point x1000 |  | 59.2 us | 33.4 us | 1.77x |
| sram | ega 4bpp ellipse 120x40 |  | 15.0 us | 1410 ns | 10.60x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4697 ns | 1510 ns | 3.11x |
| sram | 1bpp point x1000 |  | 9243 ns | 2464 ns | 3.75x |
| sram | copy 565 to 565 64x40 |  | 204 ns | 92 ns | 2.22x |
| sram | copy 888 to 565 64x40 |  | 25.2 us | 1650 ns | 15.27x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4147 ns | 4224 ns | 0.98x |
| sram | copy scroll 300x40 within |  | 304 ns | 149 ns | 2.04x |
| draw | point x1000 |  | 8810 ns | 2510 ns | 3.51x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.33x |
| draw | line vertical 220 |  | 248 ns | 60 ns | 4.12x |
| draw | line diagonal 290x190 |  | 6159 ns | 1335 ns | 4.61x |
| draw | line short 20x6 |  | 278 ns | 97 ns | 2.88x |
| draw | line mostly offscreen |  | 6792 ns | 1360 ns | 5.00x |
| draw | rectangle 200x150 |  | 477 ns | 118 ns | 4.06x |
| draw | filled rectangle 200x150 |  | 1816 ns | 1631 ns | 1.11x |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 45 ns | 1.32x |
| draw | filled rectangle 320x240 |  | 2626 ns | 1889 ns | 1.39x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 8394 ns | 4.06x |
| draw | ellipse 200x150 |  | 3813 ns | 2133 ns | 1.79x |
| draw | filled ellipse 200x150 |  | 7350 ns | 2640 ns | 2.78x |
| draw | filled ellipse 16x16 |  | 740 ns | 255 ns | 2.91x |
| draw | filled ellipse 200x150 clipped |  | 5126 ns | 1255 ns | 4.08x |
| draw | filled ellipse 200x150 alpha |  | 32.2 us | 8362 ns | 3.86x |
| draw | rounded rectangle 200x150 r24x18 |  | 1550 ns | 629 ns | 2.46x |
| draw | filled rounded rect 200x150 r24x18 |  | 5527 ns | 2480 ns | 2.23x |
| draw | arc quarter 100x75 |  | 1178 ns | 864 ns | 1.36x |
| draw | filled arc quarter 100x75 |  | 3763 ns | 1292 ns | 2.91x |
| draw | polygon star 10pt |  | 9574 ns | 2045 ns | 4.68x |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6664 ns | 2.57x |
| draw | copy 565 to 565 64x40 |  | 205 ns | 91 ns | 2.25x |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1654 ns | 15.18x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4151 ns | 4220 ns | 0.98x |
| draw | copy scroll 300x200 within |  | 1906 ns | 1563 ns | 1.22x |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns | 405 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6265 ns | 2289 ns | 2.74x |
| fmt | 1bpp line diagonal 290x190 |  | 5966 ns | 2081 ns | 2.87x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.4 us | 3543 ns | 9.70x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.0 us | 4180 ns | 7.88x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7075 ns | 1016 ns | 6.96x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4153 ns | 2.59x |
| pixel | bitmap fill 320x240 |  | 2619 ns | 1885 ns | 1.39x |
| pixel | bitmap clear 320x240 |  | 2001 ns | 2054 ns | 0.97x |
| gfx3 | arc 270deg 200x150 |  |  | 2117 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2746 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1455 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5818 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4149 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6640 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3574 ns |  |
| gfx3 | math isqrt x1024 |  |  | 30.7 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 296 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1976 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1206 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2039 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1453 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5775 ns |  |
| aa | line w1 290x190 | aa | 88.2 us |  |  |
| aa | line w1 290x190 | aa+cache | 89.1 us |  |  |
| aa | line w1 290x190 | canvas | 15.7 us |  |  |
| aa | line w5 290x190 | aa | 94.3 us |  |  |
| aa | line w5 290x190 | aa+cache | 93.7 us |  |  |
| aa | line w5 290x190 | canvas | 19.8 us |  |  |
| aa | line w3 short 20x6 | aa | 696 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 680 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1922 ns |  |  |
| aa | polyline 32pt w3 round | aa | 118.8 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 120.5 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.08 ms |  |  |
| aa | polygon star w2 miter | aa | 55.1 us |  |  |
| aa | polygon star w2 miter | aa+cache | 55.0 us |  |  |
| aa | polygon star w2 miter | canvas | 68.5 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1571 ns | 1147 ns | 1.37x |
| aa | filled rrect 24x24 r6 | aa+cache | 1508 ns | 1090 ns | 1.38x |
| aa | filled rrect 24x24 r6 | canvas | 1546 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.2 us | 9316 ns | 2.38x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.0 us | 6006 ns | 3.67x |
| aa | filled rrect 200x150 r24 | canvas | 6920 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.7 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.7 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  |
| aa | filled circle r8 | aa | 947 ns | 1122 ns | 0.84x |
| aa | filled circle r8 | aa+cache | 920 ns | 1039 ns | 0.89x |
| aa | filled circle r8 | canvas | 1620 ns |  |  |
| aa | filled circle r100 | aa | 59.6 us | 22.5 us | 2.65x |
| aa | filled circle r100 | aa+cache | 59.8 us | 12.2 us | 4.90x |
| aa | filled circle r100 | canvas | 19.3 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.1 us | 17.1 us | 2.35x |
| aa | filled arc 270deg r60 | aa+cache | 40.0 us | 6392 ns | 6.26x |
| aa | filled arc 270deg r60 | canvas | 9991 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 24.8 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 24.9 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 23.1 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.3 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.6 us |  |  |
| aa | filled polygon star 10pt | aa |  | 21.2 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 14.5 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 21.1 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 14.6 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 17.8 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 19.4 us |  |
