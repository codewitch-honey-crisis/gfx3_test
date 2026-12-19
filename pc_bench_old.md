## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 602 ns | 111 ns | 5.41x |
| sram | point x1000 |  | 7934 ns | 2376 ns | 3.34x |
| sram | line vertical 40 |  | 77 ns | 19 ns | 4.03x |
| sram | line diagonal 300x40 |  | 1734 ns | 681 ns | 2.55x |
| sram | rectangle 200x40 |  | 255 ns | 60 ns | 4.29x |
| sram | filled rectangle 200x40 |  | 502 ns | 440 ns | 1.14x |
| sram | filled rectangle 200x40 alpha |  | 9072 ns | 2064 ns | 4.39x |
| sram | ellipse 120x40 |  | 1904 ns | 760 ns | 2.51x |
| sram | filled ellipse 120x40 |  | 1889 ns | 667 ns | 2.83x |
| sram | filled ellipse 120x40 alpha |  | 5820 ns | 1465 ns | 3.97x |
| sram | rounded rectangle 200x40 r20x4 |  | 1077 ns | 210 ns | 5.12x |
| sram | filled rounded rect 200x40 r20x4 |  | 1453 ns | 667 ns | 2.18x |
| sram | arc quarter 60x20 |  | 649 ns | 435 ns | 1.49x |
| sram | filled arc quarter 60x20 |  | 1037 ns | 467 ns | 2.22x |
| sram | polygon star 10pt small |  | 2197 ns | 426 ns | 5.15x |
| sram | filled polygon star 10pt small evenodd |  | 3327 ns | 1263 ns | 2.63x |
| sram | ega 4bpp point x1000 |  | 59.8 us | 31.6 us | 1.90x |
| sram | ega 4bpp ellipse 120x40 |  | 15.1 us | 1390 ns | 10.88x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4687 ns | 1550 ns | 3.02x |
| sram | 1bpp point x1000 |  | 9350 ns | 2400 ns | 3.90x |
| sram | copy 565 to 565 64x40 |  | 189 ns | 91 ns | 2.08x |
| sram | copy 888 to 565 64x40 |  | 25.2 us | 1648 ns | 15.28x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4274 ns | 4139 ns | 1.03x |
| sram | copy scroll 300x40 within |  | 304 ns | 148 ns | 2.05x |
| draw | point x1000 |  | 8783 ns | 2555 ns | 3.44x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.36x |
| draw | line vertical 220 |  | 242 ns | 60 ns | 4.02x |
| draw | line diagonal 290x190 |  | 6152 ns | 1323 ns | 4.65x |
| draw | line short 20x6 |  | 278 ns | 98 ns | 2.85x |
| draw | line mostly offscreen |  | 6797 ns | 1356 ns | 5.01x |
| draw | rectangle 200x150 |  | 477 ns | 116 ns | 4.11x |
| draw | filled rectangle 200x150 |  | 1812 ns | 1618 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.36x |
| draw | filled rectangle 320x240 |  | 2973 ns | 1890 ns | 1.57x |
| draw | filled rectangle 200x150 alpha |  | 34.8 us | 7796 ns | 4.46x |
| draw | ellipse 200x150 |  | 3823 ns | 1950 ns | 1.96x |
| draw | filled ellipse 200x150 |  | 7404 ns | 2606 ns | 2.84x |
| draw | filled ellipse 16x16 |  | 741 ns | 255 ns | 2.91x |
| draw | filled ellipse 200x150 clipped |  | 5122 ns | 1242 ns | 4.12x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 7755 ns | 4.17x |
| draw | rounded rectangle 200x150 r24x18 |  | 1547 ns | 582 ns | 2.66x |
| draw | filled rounded rect 200x150 r24x18 |  | 5413 ns | 2456 ns | 2.20x |
| draw | arc quarter 100x75 |  | 1160 ns | 1250 ns | 0.93x |
| draw | filled arc quarter 100x75 |  | 3761 ns | 1562 ns | 2.41x |
| draw | polygon star 10pt |  | 9582 ns | 2007 ns | 4.78x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6635 ns | 2.61x |
| draw | copy 565 to 565 64x40 |  | 199 ns | 96 ns | 2.08x |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1649 ns | 15.25x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4250 ns | 4136 ns | 1.03x |
| draw | copy scroll 300x200 within |  | 1930 ns | 1558 ns | 1.24x |
| fmt | 1bpp filled rectangle 200x150 |  | 446 ns | 403 ns | 1.11x |
| fmt | 1bpp filled ellipse 200x150 |  | 6291 ns | 2407 ns | 2.61x |
| fmt | 1bpp line diagonal 290x190 |  | 5866 ns | 2077 ns | 2.82x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.6 us | 3497 ns | 9.90x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.0 us | 4288 ns | 7.68x |
| pixel | convert rgb888 to rgb565 x1024 |  | 8166 ns | 1004 ns | 8.13x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4173 ns | 2.56x |
| pixel | bitmap fill 320x240 |  | 3012 ns | 1884 ns | 1.60x |
| pixel | bitmap clear 320x240 |  | 2010 ns | 1923 ns | 1.05x |
| gfx3 | arc 270deg 200x150 |  |  | 3235 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 3186 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1448 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5265 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4107 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6647 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3756 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 292 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1977 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1209 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2020 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1429 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5846 ns |  |
| aa | line w1 290x190 | aa | 88.4 us |  |  |
| aa | line w1 290x190 | aa+cache | 87.4 us |  |  |
| aa | line w1 290x190 | canvas | 15.3 us |  |  |
| aa | line w5 290x190 | aa | 99.3 us |  |  |
| aa | line w5 290x190 | aa+cache | 98.4 us |  |  |
| aa | line w5 290x190 | canvas | 19.4 us |  |  |
| aa | line w3 short 20x6 | aa | 765 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 745 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1925 ns |  |  |
| aa | polyline 32pt w3 round | aa | 120.5 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 119.2 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.01 ms |  |  |
| aa | polygon star w2 miter | aa | 52.6 us |  |  |
| aa | polygon star w2 miter | aa+cache | 52.0 us |  |  |
| aa | polygon star w2 miter | canvas | 65.7 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1580 ns |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 1544 ns |  |  |
| aa | filled rrect 24x24 r6 | canvas | 1501 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 21.5 us |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 21.8 us |  |  |
| aa | filled rrect 200x150 r24 | canvas | 6933 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.0 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 68.5 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.4 us |  |  |
| aa | filled circle r8 | aa | 855 ns | 834 ns | 1.03x |
| aa | filled circle r8 | aa+cache | 823 ns | 746 ns | 1.10x |
| aa | filled circle r8 | canvas | 1622 ns |  |  |
| aa | filled circle r100 | aa | 59.3 us | 20.9 us | 2.83x |
| aa | filled circle r100 | aa+cache | 58.7 us | 10.5 us | 5.61x |
| aa | filled circle r100 | canvas | 19.3 us |  |  |
| aa | arc 270deg r60 w4 | aa | 26.4 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 26.5 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 23.0 us |  |  |
| aa | filled polygon star 10pt | canvas | 25.8 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.3 us |  |  |
| aa | filled polygon star 10pt | aa |  | 21.3 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 14.5 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 21.5 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 14.6 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 16.9 us |  |
