## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5780 ns | 5436 ns | 1.06x |
| sram | line diagonal 300x40 |  | 83.2 us | 59.9 us | 1.39x |
| sram | rectangle 200x40 |  | 17.3 us | 13.0 us | 1.33x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.97x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 148.0 us | 84.8 us | 1.75x |
| sram | filled ellipse 120x40 |  | 113.3 us | 70.8 us | 1.60x |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.4 us | 1.59x |
| sram | rounded rectangle 200x40 r20x4 |  | 114.2 us | 27.8 us | 4.10x |
| sram | filled rounded rect 200x40 r20x4 |  | 112.0 us | 68.8 us | 1.63x |
| sram | arc quarter 60x20 |  | 68.4 us | 39.8 us | 1.72x |
| sram | filled arc quarter 60x20 |  | 60.0 us | 36.4 us | 1.65x |
| sram | polygon star 10pt small |  | 109.2 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 189.1 us | 1.91x |
| sram | aa line w1 300x40 | aa | 4.12 ms | 1.20 ms | 3.43x |
| sram | aa line w1 300x40 | aa+cache | 4.11 ms | 620.1 us | 6.62x |
| sram | aa line w3 short 20x6 | aa | 163.9 us | 139.1 us | 1.18x |
| sram | aa line w3 short 20x6 | aa+cache | 153.0 us | 136.1 us | 1.12x |
| sram | aa polyline 32pt w3 round | aa | 6.88 ms | 28.08 ms | 0.25x |
| sram | aa polyline 32pt w3 round | aa+cache | 6.87 ms | 4.37 ms | 1.57x |
| sram | aa polygon star small w2 miter | aa | 1.64 ms | 1.58 ms | 1.04x |
| sram | aa polygon star small w2 miter | aa+cache | 1.62 ms | 679.7 us | 2.39x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.67 ms | 1.01 ms | 7.63x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.66 ms | 517.8 us | 14.79x |
| sram | aa arc 270deg r20 w4 | aa | 1.48 ms | 1.75 ms | 0.84x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.47 ms | 511.4 us | 2.87x |
| sram | aa filled circle r8 | aa | 217.9 us | 165.6 us | 1.32x |
| sram | aa filled circle r8 | aa+cache | 207.0 us | 162.6 us | 1.27x |
| sram | aa filled rrect 200x40 r12 | aa | 2.80 ms | 384.0 us | 7.30x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.79 ms | 352.4 us | 7.92x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.2 us | 5.67x |
| sram | ega 4bpp filled ellipse 120x40 |  | 413.7 us | 246.2 us | 1.68x |
| sram | 1bpp point x1000 |  | 447.6 us | 213.4 us | 2.10x |
| sram | copy 565 to 565 64x40 |  | 46.9 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.83 ms | 433.4 us | 4.23x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 652.5 us | 608.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 144.4 us | 133.9 us | 1.08x |
| sram | text fon label |  | 602.8 us | 441.8 us | 1.36x |
| sram | text fon label | cached | 266.9 us | 292.6 us | 0.91x |
| sram | text vlw label |  | 6.12 ms | 935.5 us | 6.54x |
| sram | text vlw label | cached | 366.4 us | 368.8 us | 0.99x |
| sram | text fon 3 lines |  | 4.81 ms | 3.41 ms | 1.41x |
| sram | text fon 3 lines | cached | 2.16 ms | 2.29 ms | 0.95x |
| sram | text vlw 3 lines |  | 61.06 ms | 7.34 ms | 8.32x |
| sram | text vlw 3 lines | cached | 2.86 ms | 2.76 ms | 1.04x |
| sram | text ttf label |  | 168.57 ms | 8.02 ms | 21.01x |
| sram | text ttf label | cached | 412.1 us | 400.1 us | 1.03x |
| draw | point x1000 |  | 1.15 ms | 1.03 ms | 1.12x |
| draw | line horizontal 300 |  | 3157 ns | 2219 ns | 1.42x |
| draw | line vertical 220 |  | 24.9 us | 26.6 us | 0.94x |
| draw | line diagonal 290x190 |  | 269.8 us | 145.3 us | 1.86x |
| draw | line short 20x6 |  | 12.0 us | 7377 ns | 1.62x |
| draw | line mostly offscreen |  | 303.2 us | 163.8 us | 1.85x |
| draw | rectangle 200x150 |  | 42.0 us | 38.5 us | 1.09x |
| draw | filled rectangle 200x150 |  | 4.73 ms | 4.75 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1485 ns | 1590 ns | 0.93x |
| draw | filled rectangle 320x240 |  | 10.85 ms | 10.86 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.95 ms | 8.08 ms | 1.23x |
| draw | ellipse 200x150 |  | 394.7 us | 387.5 us | 1.02x |
| draw | filled ellipse 200x150 |  | 3.54 ms | 3.44 ms | 1.03x |
| draw | filled ellipse 16x16 |  | 35.1 us | 21.2 us | 1.66x |
| draw | filled ellipse 200x150 clipped |  | 280.4 us | 133.4 us | 2.10x |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.04 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 172.3 us | 111.6 us | 1.54x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.83 ms | 4.77 ms | 1.01x |
| draw | arc quarter 100x75 |  | 115.7 us | 127.0 us | 0.91x |
| draw | filled arc quarter 100x75 |  | 199.3 us | 133.1 us | 1.50x |
| draw | polygon star 10pt |  | 683.5 us | 457.1 us | 1.50x |
| draw | filled polygon star 10pt evenodd |  | 2.85 ms | 2.00 ms | 1.42x |
| draw | copy 565 to 565 64x40 |  | 49.6 us | 39.1 us | 1.27x |
| draw | copy 888 to 565 64x40 |  | 1.83 ms | 436.0 us | 4.20x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 661.6 us | 611.8 us | 1.08x |
| draw | copy scroll 300x200 within |  | 9.15 ms | 9.06 ms | 1.01x |
| text | text fon label |  | 602.8 us | 441.8 us | 1.36x |
| text | text fon label | cached | 266.9 us | 292.5 us | 0.91x |
| text | text vlw label |  | 6.12 ms | 935.6 us | 6.54x |
| text | text vlw label | cached | 366.4 us | 368.5 us | 0.99x |
| text | text fon paragraph |  | 16.63 ms | 12.30 ms | 1.35x |
| text | text fon paragraph | cached | 8.61 ms | 9.06 ms | 0.95x |
| text | text vlw paragraph |  | 174.99 ms | 26.98 ms | 6.49x |
| text | text vlw paragraph | cached | 13.71 ms | 13.13 ms | 1.04x |
| text | text fon paragraph alpha |  | 17.77 ms | 17.61 ms | 1.01x |
| text | text fon paragraph alpha | cached | 9.75 ms | 12.64 ms | 0.77x |
| text | text vlw paragraph alpha |  | 175.96 ms | 27.59 ms | 6.38x |
| text | text vlw paragraph alpha | cached | 14.65 ms | 14.32 ms | 1.02x |
| text | text vlw paragraph clipped 100x60 |  | 163.88 ms | 13.92 ms | 11.77x |
| text | text vlw paragraph clipped 100x60 | cached | 2.34 ms | 2.61 ms | 0.90x |
| text | text ttf label |  | 168.59 ms | 8.00 ms | 21.07x |
| text | text ttf label | cached | 412.1 us | 400.0 us | 1.03x |
| text | text otf label |  | 9.93 ms | 9.12 ms | 1.09x |
| text | text otf label | cached | 407.6 us | 408.4 us | 1.00x |
| text | text ttf paragraph |  | 4669.41 ms | 143.50 ms | 32.54x |
| text | text ttf paragraph | cached | 12.65 ms | 10.84 ms | 1.17x |
| text | text otf paragraph |  | 226.91 ms | 201.16 ms | 1.13x |
| text | text otf paragraph | cached | 14.11 ms | 18.85 ms | 0.75x |
| fmt | 1bpp filled rectangle 200x150 |  | 76.8 us | 77.3 us | 0.99x |
| fmt | 1bpp filled ellipse 200x150 |  | 389.0 us | 274.1 us | 1.42x |
| fmt | 1bpp text fon paragraph |  | 24.59 ms | 23.90 ms | 1.03x |
| fmt | 1bpp line diagonal 290x190 |  | 295.9 us | 192.4 us | 1.54x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.29 ms | 6.74 ms | 2.12x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.63 ms | 5.65 ms | 2.06x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.85 ms | 10.86 ms | 1.00x |
| pixel | bitmap clear 320x240 |  | 10.85 ms | 10.86 ms | 1.00x |
| gfx3 | text ttf outlines |  |  | 147.58 ms |  |
| gfx3 | text ttf outlines | cached |  | 126.28 ms |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 141.79 ms |  |
| gfx3 | text ttf text_edges | cached |  | 456.08 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 144.03 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 10.63 ms |  |
| gfx3 | text fon paragraph no wrap | cached |  | 8.33 ms |  |
| gfx3 | text vlw wrapped at words |  |  | 27.73 ms |  |
| gfx3 | text vlw wrapped at words | cached |  | 13.19 ms |  |
| gfx3 | text vlw wrapped centered |  |  | 34.40 ms |  |
| gfx3 | text vlw wrapped centered | cached |  | 14.13 ms |  |
| gfx3 | text vlw wrapped r90 |  |  | 29.26 ms |  |
| gfx3 | text vlw wrapped r90 | cached |  | 12.62 ms |  |
| gfx3 | text fon resized 13 to 18 |  |  | 150.05 ms |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 18.96 ms |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 58.43 ms |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 9.79 ms |  |
| gfx3 | text vlw gradient |  |  | 72.91 ms |  |
| gfx3 | text vlw gradient | cached |  | 64.64 ms |  |
| gfx3 | arc 270deg 200x150 |  |  | 343.0 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.07 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 151.1 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.77 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 693.3 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.49 ms |  |
| gfx3 | math isqrt x1024 |  |  | 825.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 145.7 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 629.8 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 68.6 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 714.2 us |  |
| gfx3 | math sin_deg x1024 |  |  | 148.4 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.27 ms |  |
| aa | line w1 290x190 | aa | 17.63 ms | 1.81 ms | 9.76x |
| aa | line w1 290x190 | aa+cache | 17.62 ms | 1.42 ms | 12.37x |
| aa | line w1 290x190 | canvas | 3.35 ms |  |  |
| aa | line w5 290x190 | aa | 18.57 ms | 2.24 ms | 8.29x |
| aa | line w5 290x190 | aa+cache | 18.56 ms | 1.99 ms | 9.32x |
| aa | line w5 290x190 | canvas | 4.65 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us | 133.1 us | 1.23x |
| aa | line w3 short 20x6 | aa+cache | 153.0 us | 133.5 us | 1.15x |
| aa | line w3 short 20x6 | canvas | 439.3 us |  |  |
| aa | polyline 32pt w3 round | aa | 24.23 ms | 73.47 ms | 0.33x |
| aa | polyline 32pt w3 round | aa+cache | 24.23 ms | 17.44 ms | 1.39x |
| aa | polyline 32pt w3 round | canvas | 119.88 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.62 ms | 20.44 ms | 0.81x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.60 ms | 4.15 ms | 4.00x |
| aa | graph 101pt w4 bevel alpha | canvas | 14.12 ms |  |  |
| aa | graph tail 5pt clipped | aa | 302.8 us | 184.4 us | 1.64x |
| aa | graph tail 5pt clipped | aa+cache | 282.0 us | 185.0 us | 1.52x |
| aa | graph tail 5pt clipped | canvas | 549.9 us |  |  |
| aa | polygon star w2 miter | aa | 7.86 ms | 7.14 ms | 1.10x |
| aa | polygon star w2 miter | aa+cache | 7.83 ms | 3.23 ms | 2.42x |
| aa | polygon star w2 miter | canvas | 14.65 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 554.2 us | 173.2 us | 3.20x |
| aa | filled rrect 24x24 r6 | aa+cache | 543.4 us | 173.2 us | 3.14x |
| aa | filled rrect 24x24 r6 | canvas | 445.8 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.57 ms | 5.95 ms | 2.11x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.60 ms | 5.68 ms | 2.22x |
| aa | filled rrect 200x150 r24 | canvas | 13.04 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.55 ms | 4.23 ms | 6.27x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.58 ms | 1.82 ms | 14.64x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.77 ms |  |  |
| aa | filled circle r8 | aa | 217.9 us | 153.5 us | 1.42x |
| aa | filled circle r8 | aa+cache | 207.0 us | 154.1 us | 1.34x |
| aa | filled circle r8 | canvas | 383.3 us |  |  |
| aa | filled circle r100 | aa | 16.72 ms | 8.57 ms | 1.95x |
| aa | filled circle r100 | aa+cache | 16.78 ms | 6.87 ms | 2.44x |
| aa | filled circle r100 | canvas | 16.33 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.13 ms | 2.55 ms | 3.58x |
| aa | filled arc 270deg r60 | aa+cache | 9.15 ms | 1.17 ms | 7.80x |
| aa | filled arc 270deg r60 | canvas | 4.79 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 6.74 ms | 6.50 ms | 1.04x |
| aa | arc 270deg r60 w4 | aa+cache | 6.74 ms | 1.35 ms | 4.98x |
| aa | arc 270deg r60 w4 | canvas | 4.42 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.54 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.59 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 22.01 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 35.20 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 25.33 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 35.22 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 36.28 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 23.78 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 30.58 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 907.9 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 10.39 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 35.98 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1200.95 ms | 92.18 ms | 13.03x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1650.02 ms | 284.90 ms | 5.79x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.53 ms | 26.33 ms | 1.50x |
| aa | filled path heart 2 cubics | canvas | 10.08 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.54 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.54 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 3.80 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 3.30 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 3.84 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 3.36 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 35.33 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 23.05 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 44.72 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 34.40 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 25.24 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.93 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 58.24 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 46.69 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 41.93 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 29.84 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 104.08 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.85 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.37 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.06 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 36.76 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 23.81 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 44.08 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 28.54 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 1.43 ms |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 990.1 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 11.65 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 7.76 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.61 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 285.14 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.43 ms |  |
| aa | stroke circle r100 w3 | aa |  | 10.45 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 3.07 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 387.10 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.55 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.23 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.66 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.50 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 3.56 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 9.00 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.15 ms |  |
| aa | filled path cloud 7 quads | aa |  | 3.57 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 2.82 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 4.94 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 10.35 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 3.43 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 6.97 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.73 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 3.69 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 6.66 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 6.63 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.00 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.63 ms | 17.62 ms | 3.35 ms | 1.81 ms | 1.42 ms | 9.76x | 12.37x | 2.36x |
| line w5 290x190 | 18.57 ms | 18.56 ms | 4.65 ms | 2.24 ms | 1.99 ms | 8.29x | 9.32x | 2.34x |
| line w3 short 20x6 | 163.9 us | 153.0 us | 439.3 us | 133.1 us | 133.5 us | 1.23x | 1.15x | 3.29x |
| polyline 32pt w3 round | 24.23 ms | 24.23 ms | 119.88 ms | 73.47 ms | 17.44 ms | 0.33x | 1.39x | 6.87x |
| graph 101pt w4 bevel alpha | 16.62 ms | 16.60 ms | 14.12 ms | 20.44 ms | 4.15 ms | 0.81x | 4.00x | 3.40x |
| graph tail 5pt clipped | 302.8 us | 282.0 us | 549.9 us | 184.4 us | 185.0 us | 1.64x | 1.52x | 2.97x |
| polygon star w2 miter | 7.86 ms | 7.83 ms | 14.65 ms | 7.14 ms | 3.23 ms | 1.10x | 2.42x | 4.53x |
| filled rrect 24x24 r6 | 554.2 us | 543.4 us | 445.8 us | 173.2 us | 173.2 us | 3.20x | 3.14x | 2.57x |
| filled rrect 200x150 r24 | 12.57 ms | 12.60 ms | 13.04 ms | 5.95 ms | 5.68 ms | 2.11x | 2.22x | 2.30x |
| rrect stroke 200x150 r24 w3 | 26.55 ms | 26.58 ms | 4.77 ms | 4.23 ms | 1.82 ms | 6.27x | 14.64x | 2.63x |
| filled circle r8 | 217.9 us | 207.0 us | 383.3 us | 153.5 us | 154.1 us | 1.42x | 1.34x | 2.49x |
| filled circle r100 | 16.72 ms | 16.78 ms | 16.33 ms | 8.57 ms | 6.87 ms | 1.95x | 2.44x | 2.38x |
| filled arc 270deg r60 | 9.13 ms | 9.15 ms | 4.79 ms | 2.55 ms | 1.17 ms | 3.58x | 7.80x | 4.09x |
| arc 270deg r60 w4 | 6.74 ms | 6.74 ms | 4.42 ms | 6.50 ms | 1.35 ms | 1.04x | 4.98x | 3.27x |
| filled polygon star 10pt |  |  | 11.54 ms | 3.80 ms | 3.30 ms |  |  | 3.49x |
| filled polygon star 10pt evenodd |  |  | 11.59 ms | 3.84 ms | 3.36 ms |  |  | 3.44x |
| paint rrect 200x150 linear |  |  | 22.01 ms | 35.33 ms | 23.05 ms |  |  | 0.95x |
| paint rrect 200x150 radial |  |  | 35.20 ms | 44.72 ms | 34.40 ms |  |  | 1.02x |
| paint rrect 200x150 texture |  |  | 25.33 ms | 25.24 ms | 24.93 ms |  |  | 1.02x |
| paint rrect 200x150 radial focal |  |  | 35.22 ms | 58.24 ms | 46.69 ms |  |  | 0.75x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.28 ms | 27.37 ms | 27.06 ms |  |  | 1.34x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.78 ms | 36.76 ms | 23.81 ms |  |  | 1.00x |
| paint circle r100 linear alpha |  |  | 30.58 ms | 44.08 ms | 28.54 ms |  |  | 1.07x |
| paint rrect 24x24 linear |  |  | 907.9 us | 1.43 ms | 990.1 us |  |  | 0.92x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.39 ms | 11.65 ms | 7.76 ms |  |  | 1.34x |
| paint stretch 32x32 to 200x150 nearest | 39.53 ms |  | 35.98 ms | 26.33 ms | 26.61 ms | 1.50x |  | 1.35x |
| paint stretch 32x32 to 200x150 bilinear | 1200.95 ms |  |  | 92.18 ms | 92.43 ms | 13.03x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1650.02 ms |  |  | 284.90 ms | 285.14 ms | 5.79x |  |  |
| filled path heart 2 cubics |  |  | 10.08 ms | 6.50 ms | 3.56 ms |  |  | 2.83x |
| filled path circle r100 2 arcs |  |  | 16.54 ms | 9.00 ms | 7.15 ms |  |  | 2.31x |
| filled path cloud 7 quads |  |  | 8.54 ms | 3.57 ms | 2.82 ms |  |  | 3.03x |
| paint rrect 200x150 conic |  |  |  | 41.93 ms | 29.84 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 104.08 ms | 103.85 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 10.45 ms | 3.07 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 387.10 ms | 48.55 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.23 ms | 3.66 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 4.94 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.35 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 3.43 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 6.97 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.73 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 3.69 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 6.66 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 6.63 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.00 ms |  |  |  |

