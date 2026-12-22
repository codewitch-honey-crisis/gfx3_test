## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x |
| sram | line vertical 40 |  | 5780 ns | 5428 ns | 1.06x |
| sram | line diagonal 300x40 |  | 83.1 us | 59.9 us | 1.39x |
| sram | rectangle 200x40 |  | 17.3 us | 13.0 us | 1.33x |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x |
| sram | ellipse 120x40 |  | 148.0 us | 84.8 us | 1.75x |
| sram | filled ellipse 120x40 |  | 113.3 us | 70.8 us | 1.60x |
| sram | filled ellipse 120x40 alpha |  | 772.8 us | 488.4 us | 1.58x |
| sram | rounded rectangle 200x40 r20x4 |  | 113.3 us | 27.8 us | 4.07x |
| sram | filled rounded rect 200x40 r20x4 |  | 111.5 us | 68.8 us | 1.62x |
| sram | arc quarter 60x20 |  | 68.2 us | 39.8 us | 1.71x |
| sram | filled arc quarter 60x20 |  | 59.8 us | 36.4 us | 1.64x |
| sram | polygon star 10pt small |  | 109.2 us | 58.6 us | 1.86x |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 189.1 us | 1.91x |
| sram | aa line w1 300x40 | aa | 4.12 ms | 1.94 ms | 2.12x |
| sram | aa line w1 300x40 | aa+cache | 4.11 ms | 623.0 us | 6.59x |
| sram | aa line w3 short 20x6 | aa | 163.9 us | 200.0 us | 0.82x |
| sram | aa line w3 short 20x6 | aa+cache | 152.9 us | 206.3 us | 0.74x |
| sram | aa polyline 32pt w3 round | aa | 6.88 ms | 51.94 ms | 0.13x |
| sram | aa polyline 32pt w3 round | aa+cache | 6.87 ms | 4.38 ms | 1.57x |
| sram | aa polygon star small w2 miter | aa | 1.65 ms | 3.99 ms | 0.41x |
| sram | aa polygon star small w2 miter | aa+cache | 1.63 ms | 691.7 us | 2.36x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.67 ms | 1.49 ms | 5.16x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.66 ms | 703.0 us | 10.90x |
| sram | aa arc 270deg r20 w4 | aa | 1.48 ms | 3.06 ms | 0.48x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.47 ms | 861.4 us | 1.70x |
| sram | aa filled circle r8 | aa | 217.9 us | 269.6 us | 0.81x |
| sram | aa filled circle r8 | aa+cache | 207.0 us | 275.6 us | 0.75x |
| sram | aa filled rrect 200x40 r12 | aa | 2.80 ms | 469.2 us | 5.98x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.79 ms | 550.9 us | 5.07x |
| sram | ega 4bpp point x1000 |  | 3.98 ms | 4.04 ms | 0.98x |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.1 us | 5.68x |
| sram | ega 4bpp filled ellipse 120x40 |  | 413.5 us | 246.2 us | 1.68x |
| sram | 1bpp point x1000 |  | 443.5 us | 213.4 us | 2.08x |
| sram | copy 565 to 565 64x40 |  | 46.9 us | 36.4 us | 1.29x |
| sram | copy 888 to 565 64x40 |  | 1.83 ms | 433.4 us | 4.23x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 652.5 us | 608.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 144.5 us | 134.0 us | 1.08x |
| sram | text fon label |  | 615.0 us | 506.9 us | 1.21x |
| sram | text fon label | cached | 266.9 us | 323.0 us | 0.83x |
| sram | text vlw label |  | 6.12 ms | 1.34 ms | 4.56x |
| sram | text vlw label | cached | 366.4 us | 429.6 us | 0.85x |
| sram | text fon 3 lines |  | 4.81 ms | 3.82 ms | 1.26x |
| sram | text fon 3 lines | cached | 2.16 ms | 2.31 ms | 0.94x |
| sram | text vlw 3 lines |  | 61.11 ms | 11.66 ms | 5.24x |
| sram | text vlw 3 lines | cached | 2.86 ms | 2.83 ms | 1.01x |
| sram | text ttf label |  | 166.88 ms | 8.70 ms | 19.18x |
| sram | text ttf label | cached | 412.1 us | 461.0 us | 0.89x |
| draw | point x1000 |  | 1.14 ms | 1.01 ms | 1.13x |
| draw | line horizontal 300 |  | 3157 ns | 2194 ns | 1.44x |
| draw | line vertical 220 |  | 25.0 us | 27.1 us | 0.92x |
| draw | line diagonal 290x190 |  | 268.5 us | 147.9 us | 1.82x |
| draw | line short 20x6 |  | 12.0 us | 7352 ns | 1.63x |
| draw | line mostly offscreen |  | 303.6 us | 163.8 us | 1.85x |
| draw | rectangle 200x150 |  | 42.5 us | 38.5 us | 1.10x |
| draw | filled rectangle 200x150 |  | 4.73 ms | 4.72 ms | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1485 ns | 1565 ns | 0.95x |
| draw | filled rectangle 320x240 |  | 10.88 ms | 10.83 ms | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 9.96 ms | 8.06 ms | 1.24x |
| draw | ellipse 200x150 |  | 383.0 us | 383.0 us | 1.00x |
| draw | filled ellipse 200x150 |  | 3.56 ms | 3.43 ms | 1.04x |
| draw | filled ellipse 16x16 |  | 35.1 us | 21.1 us | 1.66x |
| draw | filled ellipse 200x150 clipped |  | 285.7 us | 137.9 us | 2.07x |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.03 ms | 1.27x |
| draw | rounded rectangle 200x150 r24x18 |  | 176.6 us | 110.4 us | 1.60x |
| draw | filled rounded rect 200x150 r24x18 |  | 4.83 ms | 4.75 ms | 1.02x |
| draw | arc quarter 100x75 |  | 117.6 us | 126.4 us | 0.93x |
| draw | filled arc quarter 100x75 |  | 201.4 us | 131.6 us | 1.53x |
| draw | polygon star 10pt |  | 675.0 us | 452.4 us | 1.49x |
| draw | filled polygon star 10pt evenodd |  | 2.82 ms | 2.00 ms | 1.41x |
| draw | copy 565 to 565 64x40 |  | 49.6 us | 39.0 us | 1.27x |
| draw | copy 888 to 565 64x40 |  | 1.83 ms | 433.4 us | 4.23x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 661.6 us | 608.2 us | 1.09x |
| draw | copy scroll 300x200 within |  | 9.19 ms | 9.05 ms | 1.02x |
| text | text fon label |  | 616.2 us | 506.9 us | 1.22x |
| text | text fon label | cached | 267.9 us | 323.0 us | 0.83x |
| text | text vlw label |  | 6.12 ms | 1.34 ms | 4.56x |
| text | text vlw label | cached | 368.3 us | 429.5 us | 0.86x |
| text | text fon paragraph |  | 16.62 ms | 13.55 ms | 1.23x |
| text | text fon paragraph | cached | 8.63 ms | 9.00 ms | 0.96x |
| text | text vlw paragraph |  | 174.96 ms | 38.64 ms | 4.53x |
| text | text vlw paragraph | cached | 13.74 ms | 13.19 ms | 1.04x |
| text | text fon paragraph alpha |  | 17.77 ms | 19.25 ms | 0.92x |
| text | text fon paragraph alpha | cached | 9.78 ms | 12.56 ms | 0.78x |
| text | text vlw paragraph alpha |  | 175.91 ms | 34.61 ms | 5.08x |
| text | text vlw paragraph alpha | cached | 14.66 ms | 14.31 ms | 1.02x |
| text | text vlw paragraph clipped 100x60 |  | 163.74 ms | 20.64 ms | 7.93x |
| text | text vlw paragraph clipped 100x60 | cached | 2.35 ms | 2.68 ms | 0.88x |
| text | text ttf label |  | 167.09 ms | 8.72 ms | 19.15x |
| text | text ttf label | cached | 412.1 us | 454.8 us | 0.91x |
| text | text otf label |  | 10.20 ms | 9.63 ms | 1.06x |
| text | text otf label | cached | 407.7 us | 463.2 us | 0.88x |
| text | text ttf paragraph |  | 4623.85 ms | 157.76 ms | 29.31x |
| text | text ttf paragraph | cached | 12.66 ms | 10.89 ms | 1.16x |
| text | text otf paragraph |  | 228.74 ms | 208.18 ms | 1.10x |
| text | text otf paragraph | cached | 14.14 ms | 18.73 ms | 0.76x |
| dither | photo 160x120 to ega floyd-steinberg |  | 99.60 ms | 67.98 ms | 1.47x |
| dither | photo 160x120 to ega nearest |  |  | 46.43 ms |  |
| dither | photo 160x120 to ega bayer |  |  | 122.52 ms |  |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 28.36 ms |  |
| dither | photo 160x120 to 1bpp bayer |  |  | 24.00 ms |  |
| dither | photo 160x120 to rgb565 bayer |  |  | 23.06 ms |  |
| dither | linear rrect 200x150 rgb565 plain |  |  | 22.25 ms |  |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 28.47 ms |  |
| dither | linear rrect 200x150 1bpp bayer |  |  | 29.23 ms |  |
| dither | linear rrect 200x150 ega bayer |  |  | 66.04 ms |  |
| dither | color rrect 200x150 ega bayer |  |  | 26.39 ms |  |
| fmt | 1bpp filled rectangle 200x150 |  | 77.3 us | 77.3 us | 1.00x |
| fmt | 1bpp filled ellipse 200x150 |  | 391.0 us | 274.1 us | 1.43x |
| fmt | 1bpp text fon paragraph |  | 24.61 ms | 13.52 ms | 1.82x |
| fmt | 1bpp line diagonal 290x190 |  | 297.2 us | 192.4 us | 1.54x |
| fmt | rgb888 filled rectangle 200x150 |  | 14.30 ms | 6.74 ms | 2.12x |
| fmt | rgb888 filled ellipse 200x150 |  | 11.64 ms | 5.64 ms | 2.06x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.1 us | 90.0 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 465.5 us | 332.6 us | 1.40x |
| pixel | bitmap fill 320x240 |  | 10.88 ms | 10.83 ms | 1.00x |
| pixel | bitmap clear 320x240 |  | 10.88 ms | 10.83 ms | 1.00x |
| gfx3 | text ttf outlines |  |  | 183.66 ms |  |
| gfx3 | text ttf outlines | cached |  | 144.24 ms |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 195.69 ms |  |
| gfx3 | text ttf text_edges | cached |  | 422.98 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 141.19 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 11.95 ms |  |
| gfx3 | text fon paragraph no wrap | cached |  | 8.32 ms |  |
| gfx3 | text vlw wrapped at words |  |  | 39.53 ms |  |
| gfx3 | text vlw wrapped at words | cached |  | 13.24 ms |  |
| gfx3 | text vlw wrapped centered |  |  | 49.55 ms |  |
| gfx3 | text vlw wrapped centered | cached |  | 14.16 ms |  |
| gfx3 | text vlw wrapped r90 |  |  | 41.61 ms |  |
| gfx3 | text vlw wrapped r90 | cached |  | 12.66 ms |  |
| gfx3 | text fon resized 13 to 18 |  |  | 149.64 ms |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 19.00 ms |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 70.10 ms |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 9.84 ms |  |
| gfx3 | text vlw gradient |  |  | 108.44 ms |  |
| gfx3 | text vlw gradient | cached |  | 77.45 ms |  |
| gfx3 | arc 270deg 200x150 |  |  | 339.2 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.05 ms |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 169.4 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 5.75 ms |  |
| gfx3 | polygon star 10pt alpha |  |  | 686.7 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.48 ms |  |
| gfx3 | math isqrt x1024 |  |  | 825.5 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 154.3 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 694.3 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 718.5 us |  |
| gfx3 | math sin_deg x1024 |  |  | 148.4 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.25 ms |  |
| aa | line w1 290x190 | aa | 17.63 ms | 2.94 ms | 6.00x |
| aa | line w1 290x190 | aa+cache | 17.61 ms | 1.47 ms | 11.96x |
| aa | line w1 290x190 | canvas | 3.39 ms |  |  |
| aa | line w5 290x190 | aa | 18.57 ms | 3.76 ms | 4.94x |
| aa | line w5 290x190 | aa+cache | 18.56 ms | 3.85 ms | 4.82x |
| aa | line w5 290x190 | canvas | 4.65 ms |  |  |
| aa | line w3 short 20x6 | aa | 163.9 us | 194.3 us | 0.84x |
| aa | line w3 short 20x6 | aa+cache | 152.9 us | 212.9 us | 0.72x |
| aa | line w3 short 20x6 | canvas | 400.0 us |  |  |
| aa | polyline 32pt w3 round | aa | 24.26 ms | 148.13 ms | 0.16x |
| aa | polyline 32pt w3 round | aa+cache | 24.24 ms | 17.34 ms | 1.40x |
| aa | polyline 32pt w3 round | canvas | 119.49 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.64 ms | 33.95 ms | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.61 ms | 4.22 ms | 3.94x |
| aa | graph 101pt w4 bevel alpha | canvas | 14.21 ms |  |  |
| aa | graph tail 5pt clipped | aa | 302.8 us | 227.2 us | 1.33x |
| aa | graph tail 5pt clipped | aa+cache | 282.0 us | 233.9 us | 1.21x |
| aa | graph tail 5pt clipped | canvas | 571.0 us |  |  |
| aa | polygon star w2 miter | aa | 7.92 ms | 19.15 ms | 0.41x |
| aa | polygon star w2 miter | aa+cache | 7.81 ms | 3.25 ms | 2.40x |
| aa | polygon star w2 miter | canvas | 14.74 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 554.2 us | 264.8 us | 2.09x |
| aa | filled rrect 24x24 r6 | aa+cache | 543.4 us | 270.9 us | 2.01x |
| aa | filled rrect 24x24 r6 | canvas | 426.4 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 12.57 ms | 6.02 ms | 2.09x |
| aa | filled rrect 200x150 r24 | aa+cache | 12.60 ms | 5.97 ms | 2.11x |
| aa | filled rrect 200x150 r24 | canvas | 13.05 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.53 ms | 5.47 ms | 4.85x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.56 ms | 1.96 ms | 13.59x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.83 ms |  |  |
| aa | filled circle r8 | aa | 217.9 us | 269.6 us | 0.81x |
| aa | filled circle r8 | aa+cache | 207.0 us | 276.2 us | 0.75x |
| aa | filled circle r8 | canvas | 343.1 us |  |  |
| aa | filled circle r100 | aa | 16.72 ms | 8.81 ms | 1.90x |
| aa | filled circle r100 | aa+cache | 16.78 ms | 8.13 ms | 2.06x |
| aa | filled circle r100 | canvas | 16.35 ms |  |  |
| aa | filled arc 270deg r60 | aa | 9.15 ms | 3.17 ms | 2.89x |
| aa | filled arc 270deg r60 | aa+cache | 9.20 ms | 2.00 ms | 4.61x |
| aa | filled arc 270deg r60 | canvas | 4.79 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 6.74 ms | 10.48 ms | 0.64x |
| aa | arc 270deg r60 w4 | aa+cache | 6.74 ms | 1.87 ms | 3.60x |
| aa | arc 270deg r60 w4 | canvas | 4.46 ms |  |  |
| aa | filled polygon star 10pt | canvas | 11.58 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.63 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 22.00 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 35.29 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 25.40 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 35.28 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 36.38 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 23.82 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 30.66 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 927.2 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 10.33 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 36.00 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1200.97 ms | 92.29 ms | 13.01x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1650.03 ms | 285.26 ms | 5.78x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.53 ms | 26.35 ms | 1.50x |
| aa | filled path heart 2 cubics | canvas | 10.09 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 16.59 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 8.53 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 4.02 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 4.61 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 4.07 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 4.67 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 34.74 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 22.25 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 44.90 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 33.60 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 25.77 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.90 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 58.64 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 45.90 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 41.87 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 29.61 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 105.39 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.85 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.96 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.03 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 36.17 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 23.02 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 43.22 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 27.30 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 992.5 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 851.5 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 12.86 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 6.87 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.57 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 286.08 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.44 ms |  |
| aa | stroke circle r100 w3 | aa |  | 10.85 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 3.15 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 438.98 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.50 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 17.01 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.58 ms |  |
| aa | filled path heart 2 cubics | aa |  | 6.67 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 4.60 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 9.16 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 8.45 ms |  |
| aa | filled path cloud 7 quads | aa |  | 3.75 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 3.77 ms |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 4.93 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 10.30 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 4.67 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 8.32 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.77 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 5.55 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 8.77 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 8.82 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.99 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.63 ms | 17.61 ms | 3.39 ms | 2.94 ms | 1.47 ms | 6.00x | 11.96x | 2.31x |
| line w5 290x190 | 18.57 ms | 18.56 ms | 4.65 ms | 3.76 ms | 3.85 ms | 4.94x | 4.82x | 1.21x |
| line w3 short 20x6 | 163.9 us | 152.9 us | 400.0 us | 194.3 us | 212.9 us | 0.84x | 0.72x | 1.88x |
| polyline 32pt w3 round | 24.26 ms | 24.24 ms | 119.49 ms | 148.13 ms | 17.34 ms | 0.16x | 1.40x | 6.89x |
| graph 101pt w4 bevel alpha | 16.64 ms | 16.61 ms | 14.21 ms | 33.95 ms | 4.22 ms | 0.49x | 3.94x | 3.37x |
| graph tail 5pt clipped | 302.8 us | 282.0 us | 571.0 us | 227.2 us | 233.9 us | 1.33x | 1.21x | 2.44x |
| polygon star w2 miter | 7.92 ms | 7.81 ms | 14.74 ms | 19.15 ms | 3.25 ms | 0.41x | 2.40x | 4.53x |
| filled rrect 24x24 r6 | 554.2 us | 543.4 us | 426.4 us | 264.8 us | 270.9 us | 2.09x | 2.01x | 1.57x |
| filled rrect 200x150 r24 | 12.57 ms | 12.60 ms | 13.05 ms | 6.02 ms | 5.97 ms | 2.09x | 2.11x | 2.19x |
| rrect stroke 200x150 r24 w3 | 26.53 ms | 26.56 ms | 4.83 ms | 5.47 ms | 1.96 ms | 4.85x | 13.59x | 2.47x |
| filled circle r8 | 217.9 us | 207.0 us | 343.1 us | 269.6 us | 276.2 us | 0.81x | 0.75x | 1.24x |
| filled circle r100 | 16.72 ms | 16.78 ms | 16.35 ms | 8.81 ms | 8.13 ms | 1.90x | 2.06x | 2.01x |
| filled arc 270deg r60 | 9.15 ms | 9.20 ms | 4.79 ms | 3.17 ms | 2.00 ms | 2.89x | 4.61x | 2.40x |
| arc 270deg r60 w4 | 6.74 ms | 6.74 ms | 4.46 ms | 10.48 ms | 1.87 ms | 0.64x | 3.60x | 2.38x |
| filled polygon star 10pt |  |  | 11.58 ms | 4.02 ms | 4.61 ms |  |  | 2.51x |
| filled polygon star 10pt evenodd |  |  | 11.63 ms | 4.07 ms | 4.67 ms |  |  | 2.49x |
| paint rrect 200x150 linear |  |  | 22.00 ms | 34.74 ms | 22.25 ms |  |  | 0.99x |
| paint rrect 200x150 radial |  |  | 35.29 ms | 44.90 ms | 33.60 ms |  |  | 1.05x |
| paint rrect 200x150 texture |  |  | 25.40 ms | 25.77 ms | 24.90 ms |  |  | 1.02x |
| paint rrect 200x150 radial focal |  |  | 35.28 ms | 58.64 ms | 45.90 ms |  |  | 0.77x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.38 ms | 27.96 ms | 27.03 ms |  |  | 1.35x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.82 ms | 36.17 ms | 23.02 ms |  |  | 1.04x |
| paint circle r100 linear alpha |  |  | 30.66 ms | 43.22 ms | 27.30 ms |  |  | 1.12x |
| paint rrect 24x24 linear |  |  | 927.2 us | 992.5 us | 851.5 us |  |  | 1.09x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.33 ms | 12.86 ms | 6.87 ms |  |  | 1.50x |
| paint stretch 32x32 to 200x150 nearest | 39.53 ms |  | 36.00 ms | 26.35 ms | 26.57 ms | 1.50x |  | 1.35x |
| paint stretch 32x32 to 200x150 bilinear | 1200.97 ms |  |  | 92.29 ms | 92.44 ms | 13.01x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1650.03 ms |  |  | 285.26 ms | 286.08 ms | 5.78x |  |  |
| filled path heart 2 cubics |  |  | 10.09 ms | 6.67 ms | 4.60 ms |  |  | 2.19x |
| filled path circle r100 2 arcs |  |  | 16.59 ms | 9.16 ms | 8.45 ms |  |  | 1.96x |
| filled path cloud 7 quads |  |  | 8.53 ms | 3.75 ms | 3.77 ms |  |  | 2.26x |
| paint rrect 200x150 conic |  |  |  | 41.87 ms | 29.61 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 105.39 ms | 103.85 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 10.85 ms | 3.15 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 438.98 ms | 48.50 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 17.01 ms | 3.58 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 4.93 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.30 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 4.67 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 8.32 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.77 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 5.55 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 8.77 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 8.82 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.99 ms |  |  |  |

