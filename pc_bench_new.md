## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 609 ns | 111 ns | 5.47x |
| sram | point x1000 |  | 7905 ns | 2346 ns | 3.37x |
| sram | line vertical 40 |  | 77 ns | 20 ns | 3.96x |
| sram | line diagonal 300x40 |  | 1738 ns | 683 ns | 2.55x |
| sram | rectangle 200x40 |  | 254 ns | 61 ns | 4.13x |
| sram | filled rectangle 200x40 |  | 507 ns | 441 ns | 1.15x |
| sram | filled rectangle 200x40 alpha |  | 9171 ns | 7460 ns | 1.23x |
| sram | ellipse 120x40 |  | 1905 ns | 771 ns | 2.47x |
| sram | filled ellipse 120x40 |  | 1884 ns | 672 ns | 2.80x |
| sram | filled ellipse 120x40 alpha |  | 5796 ns | 4029 ns | 1.44x |
| sram | rounded rectangle 200x40 r20x4 |  | 1077 ns | 213 ns | 5.05x |
| sram | filled rounded rect 200x40 r20x4 |  | 1469 ns | 666 ns | 2.20x |
| sram | arc quarter 60x20 |  | 651 ns | 440 ns | 1.48x |
| sram | filled arc quarter 60x20 |  | 1033 ns | 475 ns | 2.17x |
| sram | polygon star 10pt small |  | 2209 ns | 423 ns | 5.22x |
| sram | filled polygon star 10pt small evenodd |  | 3336 ns | 1255 ns | 2.66x |
| sram | ega 4bpp point x1000 |  | 58.8 us | 31.7 us | 1.86x |
| sram | ega 4bpp ellipse 120x40 |  | 14.8 us | 1387 ns | 10.66x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4612 ns | 1556 ns | 2.96x |
| sram | 1bpp point x1000 |  | 9248 ns | 2427 ns | 3.81x |
| sram | copy 565 to 565 64x40 |  | 206 ns | 93 ns | 2.21x |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 1661 ns | 15.04x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4225 ns | 4191 ns | 1.01x |
| sram | copy scroll 300x40 within |  | 335 ns | 148 ns | 2.26x |
| draw | point x1000 |  | 8787 ns | 2510 ns | 3.50x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.32x |
| draw | line vertical 220 |  | 254 ns | 60 ns | 4.22x |
| draw | line diagonal 290x190 |  | 6135 ns | 1310 ns | 4.68x |
| draw | line short 20x6 |  | 278 ns | 96 ns | 2.89x |
| draw | line mostly offscreen |  | 6820 ns | 1344 ns | 5.07x |
| draw | rectangle 200x150 |  | 474 ns | 119 ns | 3.99x |
| draw | filled rectangle 200x150 |  | 1848 ns | 1620 ns | 1.14x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.33x |
| draw | filled rectangle 320x240 |  | 3027 ns | 1890 ns | 1.60x |
| draw | filled rectangle 200x150 alpha |  | 34.2 us | 28.0 us | 1.22x |
| draw | ellipse 200x150 |  | 3788 ns | 1977 ns | 1.92x |
| draw | filled ellipse 200x150 |  | 7282 ns | 2615 ns | 2.78x |
| draw | filled ellipse 16x16 |  | 736 ns | 258 ns | 2.85x |
| draw | filled ellipse 200x150 clipped |  | 5138 ns | 1250 ns | 4.11x |
| draw | filled ellipse 200x150 alpha |  | 32.4 us | 23.7 us | 1.37x |
| draw | rounded rectangle 200x150 r24x18 |  | 1542 ns | 580 ns | 2.66x |
| draw | filled rounded rect 200x150 r24x18 |  | 5456 ns | 2474 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1162 ns | 1256 ns | 0.93x |
| draw | filled arc quarter 100x75 |  | 3747 ns | 1578 ns | 2.37x |
| draw | polygon star 10pt |  | 9621 ns | 2000 ns | 4.81x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6628 ns | 2.60x |
| draw | copy 565 to 565 64x40 |  | 207 ns | 93 ns | 2.23x |
| draw | copy 888 to 565 64x40 |  | 25.3 us | 1660 ns | 15.23x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4242 ns | 4243 ns | 1.00x |
| draw | copy scroll 300x200 within |  | 1909 ns | 1546 ns | 1.23x |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns | 403 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6238 ns | 2412 ns | 2.59x |
| fmt | 1bpp line diagonal 290x190 |  | 5820 ns | 2084 ns | 2.79x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3570 ns | 9.53x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.9 us | 4401 ns | 7.48x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6962 ns | 1004 ns | 6.93x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4252 ns | 2.50x |
| pixel | bitmap fill 320x240 |  | 2990 ns | 1926 ns | 1.55x |
| pixel | bitmap clear 320x240 |  | 2062 ns | 1981 ns | 1.04x |
| gfx3 | arc 270deg 200x150 |  |  | 3260 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 3237 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1461 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5298 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 3483 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6627 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3771 ns |  |
| gfx3 | math isqrt x1024 |  |  | 26.7 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 296 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1997 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1207 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2030 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1440 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5886 ns |  |
| aa | line w1 290x190 | aa | 87.1 us |  |  |
| aa | line w1 290x190 | aa+cache | 87.6 us |  |  |
| aa | line w1 290x190 | canvas | 15.1 us |  |  |
| aa | line w5 290x190 | aa | 98.7 us |  |  |
| aa | line w5 290x190 | aa+cache | 98.9 us |  |  |
| aa | line w5 290x190 | canvas | 19.4 us |  |  |
| aa | line w3 short 20x6 | aa | 767 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 742 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1882 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.9 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 119.9 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.01 ms |  |  |
| aa | polygon star w2 miter | aa | 51.7 us |  |  |
| aa | polygon star w2 miter | aa+cache | 51.7 us |  |  |
| aa | polygon star w2 miter | canvas | 66.6 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1602 ns |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 1566 ns |  |  |
| aa | filled rrect 24x24 r6 | canvas | 1507 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.0 us |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 21.9 us |  |  |
| aa | filled rrect 200x150 r24 | canvas | 6856 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 68.8 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 68.7 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.1 us |  |  |
| aa | filled circle r8 | aa | 864 ns |  |  |
| aa | filled circle r8 | aa+cache | 824 ns |  |  |
| aa | filled circle r8 | canvas | 1609 ns |  |  |
| aa | filled circle r100 | aa | 58.9 us |  |  |
| aa | filled circle r100 | aa+cache | 58.9 us |  |  |
| aa | filled circle r100 | canvas | 19.2 us |  |  |
| aa | arc 270deg r60 w4 | aa | 25.2 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 25.7 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 22.6 us |  |  |
