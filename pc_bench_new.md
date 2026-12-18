## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 598 ns | 112 ns | 5.36x |
| sram | point x1000 |  | 7934 ns | 2363 ns | 3.36x |
| sram | line vertical 40 |  | 77 ns | 19 ns | 4.03x |
| sram | line diagonal 300x40 |  | 1735 ns | 673 ns | 2.58x |
| sram | rectangle 200x40 |  | 254 ns | 60 ns | 4.26x |
| sram | filled rectangle 200x40 |  | 501 ns | 440 ns | 1.14x |
| sram | filled rectangle 200x40 alpha |  | 9124 ns | 7471 ns | 1.22x |
| sram | ellipse 120x40 |  | 1903 ns | 758 ns | 2.51x |
| sram | filled ellipse 120x40 |  | 1880 ns | 664 ns | 2.83x |
| sram | filled ellipse 120x40 alpha |  | 5812 ns | 4033 ns | 1.44x |
| sram | rounded rectangle 200x40 r20x4 |  | 1077 ns | 212 ns | 5.09x |
| sram | filled rounded rect 200x40 r20x4 |  | 1451 ns | 662 ns | 2.19x |
| sram | arc quarter 60x20 |  | 650 ns | 435 ns | 1.49x |
| sram | filled arc quarter 60x20 |  | 1032 ns | 466 ns | 2.21x |
| sram | polygon star 10pt small |  | 2191 ns | 428 ns | 5.12x |
| sram | filled polygon star 10pt small evenodd |  | 3313 ns | 1262 ns | 2.63x |
| sram | ega 4bpp point x1000 |  | 59.9 us | 31.3 us | 1.91x |
| sram | ega 4bpp ellipse 120x40 |  | 15.0 us | 1389 ns | 10.79x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4649 ns | 1553 ns | 2.99x |
| sram | 1bpp point x1000 |  | 9459 ns | 2431 ns | 3.89x |
| sram | copy 565 to 565 64x40 |  | 187 ns | 92 ns | 2.03x |
| sram | copy 888 to 565 64x40 |  | 24.9 us | 1647 ns | 15.14x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4217 ns | 4123 ns | 1.02x |
| sram | copy scroll 300x40 within |  | 324 ns | 151 ns | 2.15x |
| draw | point x1000 |  | 8781 ns | 2506 ns | 3.50x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.35x |
| draw | line vertical 220 |  | 242 ns | 61 ns | 3.99x |
| draw | line diagonal 290x190 |  | 6115 ns | 1315 ns | 4.65x |
| draw | line short 20x6 |  | 277 ns | 96 ns | 2.88x |
| draw | line mostly offscreen |  | 6792 ns | 1352 ns | 5.02x |
| draw | rectangle 200x150 |  | 479 ns | 114 ns | 4.19x |
| draw | filled rectangle 200x150 |  | 1816 ns | 1623 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.35x |
| draw | filled rectangle 320x240 |  | 2974 ns | 1887 ns | 1.58x |
| draw | filled rectangle 200x150 alpha |  | 34.0 us | 27.9 us | 1.22x |
| draw | ellipse 200x150 |  | 3772 ns | 1943 ns | 1.94x |
| draw | filled ellipse 200x150 |  | 7414 ns | 2595 ns | 2.86x |
| draw | filled ellipse 16x16 |  | 738 ns | 255 ns | 2.90x |
| draw | filled ellipse 200x150 clipped |  | 5120 ns | 1241 ns | 4.13x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 23.6 us | 1.37x |
| draw | rounded rectangle 200x150 r24x18 |  | 1543 ns | 578 ns | 2.67x |
| draw | filled rounded rect 200x150 r24x18 |  | 5413 ns | 2447 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1161 ns | 1245 ns | 0.93x |
| draw | filled arc quarter 100x75 |  | 3744 ns | 1567 ns | 2.39x |
| draw | polygon star 10pt |  | 9542 ns | 1982 ns | 4.81x |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6629 ns | 2.57x |
| draw | copy 565 to 565 64x40 |  | 225 ns | 91 ns | 2.47x |
| draw | copy 888 to 565 64x40 |  | 25.3 us | 1648 ns | 15.35x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4218 ns | 4156 ns | 1.01x |
| draw | copy scroll 300x200 within |  | 1887 ns | 1552 ns | 1.22x |
| fmt | 1bpp filled rectangle 200x150 |  | 443 ns | 404 ns | 1.09x |
| fmt | 1bpp filled ellipse 200x150 |  | 6248 ns | 2403 ns | 2.60x |
| fmt | 1bpp line diagonal 290x190 |  | 5840 ns | 2078 ns | 2.81x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3536 ns | 9.61x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.8 us | 4245 ns | 7.72x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7845 ns | 1008 ns | 7.79x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4217 ns | 2.52x |
| pixel | bitmap fill 320x240 |  | 2969 ns | 1894 ns | 1.57x |
| pixel | bitmap clear 320x240 |  | 1996 ns | 2052 ns | 0.97x |
| gfx3 | arc 270deg 200x150 |  |  | 3240 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 3207 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1450 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5342 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 3546 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6600 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3711 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.7 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 291 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1973 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1206 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2012 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1433 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5844 ns |  |
| aa | line w1 290x190 | aa | 87.2 us |  |  |
| aa | line w1 290x190 | aa+cache | 87.2 us |  |  |
| aa | line w1 290x190 | canvas | 15.3 us |  |  |
| aa | line w5 290x190 | aa | 98.8 us |  |  |
| aa | line w5 290x190 | aa+cache | 98.5 us |  |  |
| aa | line w5 290x190 | canvas | 19.4 us |  |  |
| aa | line w3 short 20x6 | aa | 763 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 742 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1882 ns |  |  |
| aa | polyline 32pt w3 round | aa | 121.3 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 118.6 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.01 ms |  |  |
| aa | polygon star w2 miter | aa | 51.8 us |  |  |
| aa | polygon star w2 miter | aa+cache | 51.4 us |  |  |
| aa | polygon star w2 miter | canvas | 66.6 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1574 ns |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 1544 ns |  |  |
| aa | filled rrect 24x24 r6 | canvas | 1501 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 21.6 us |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 21.5 us |  |  |
| aa | filled rrect 200x150 r24 | canvas | 6827 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 68.4 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 68.4 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.1 us |  |  |
| aa | filled circle r8 | aa | 844 ns | 810 ns | 1.04x |
| aa | filled circle r8 | aa+cache | 822 ns | 732 ns | 1.12x |
| aa | filled circle r8 | canvas | 1601 ns |  |  |
| aa | filled circle r100 | aa | 58.7 us | 20.7 us | 2.84x |
| aa | filled circle r100 | aa+cache | 58.8 us | 10.3 us | 5.70x |
| aa | filled circle r100 | canvas | 19.1 us |  |  |
| aa | arc 270deg r60 w4 | aa | 26.3 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 26.1 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 22.8 us |  |  |
| aa | filled polygon star 10pt | canvas | 25.9 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.1 us |  |  |
| aa | filled polygon star 10pt | aa |  | 21.2 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 14.5 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 21.1 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 14.4 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 26.9 us |  |
