## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 27.4 us | 25.8 us | 1.06x |
| sram | point x1000 |  | 76.7 us | 33.4 us | 2.30x |
| sram | line vertical 40 |  | 1114 ns | 588 ns | 1.89x |
| sram | line diagonal 300x40 |  | 17.4 us | 12.5 us | 1.39x |
| sram | rectangle 200x40 |  | 4186 ns | 1870 ns | 2.24x |
| sram | filled rectangle 200x40 |  | 15.0 us | 14.4 us | 1.04x |
| sram | filled rectangle 200x40 alpha |  | 246.0 us | 111.5 us | 2.21x |
| sram | ellipse 120x40 |  | 29.5 us | 21.4 us | 1.38x |
| sram | filled ellipse 120x40 |  | 29.1 us | 18.7 us | 1.56x |
| sram | filled ellipse 120x40 alpha |  | 144.9 us | 67.5 us | 2.15x |
| sram | rounded rectangle 200x40 r20x4 |  | 23.3 us | 6672 ns | 3.49x |
| sram | filled rounded rect 200x40 r20x4 |  | 32.0 us | 19.9 us | 1.61x |
| sram | arc quarter 60x20 |  | 14.8 us | 9918 ns | 1.49x |
| sram | filled arc quarter 60x20 |  | 16.4 us | 10.1 us | 1.62x |
| sram | polygon star 10pt small |  | 27.7 us | 15.4 us | 1.80x |
| sram | filled polygon star 10pt small evenodd |  | 77.0 us | 32.1 us | 2.40x |
| sram | aa line w1 300x40 | aa | 517.1 us | 252.2 us | 2.05x |
| sram | aa line w1 300x40 | aa+cache | 516.6 us | 129.0 us | 4.01x |
| sram | aa line w3 short 20x6 | aa | 21.3 us | 31.9 us | 0.67x |
| sram | aa line w3 short 20x6 | aa+cache | 20.8 us | 31.9 us | 0.65x |
| sram | aa polyline 32pt w3 round | aa | 1.20 ms | 7.82 ms | 0.15x |
| sram | aa polyline 32pt w3 round | aa+cache | 1.20 ms | 951.9 us | 1.26x |
| sram | aa polygon star small w2 miter | aa | 343.8 us | 401.5 us | 0.86x |
| sram | aa polygon star small w2 miter | aa+cache | 343.4 us | 149.1 us | 2.30x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 807.5 us | 246.1 us | 3.28x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 807.1 us | 118.2 us | 6.83x |
| sram | aa arc 270deg r20 w4 | aa | 176.9 us | 370.9 us | 0.48x |
| sram | aa arc 270deg r20 w4 | aa+cache | 176.5 us | 123.7 us | 1.43x |
| sram | aa filled circle r8 | aa | 28.9 us | 41.5 us | 0.70x |
| sram | aa filled circle r8 | aa+cache | 28.5 us | 41.5 us | 0.69x |
| sram | aa filled rrect 200x40 r12 | aa | 279.3 us | 105.5 us | 2.65x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 279.0 us | 95.5 us | 2.92x |
| sram | ega 4bpp point x1000 |  | 848.4 us | 833.4 us | 1.02x |
| sram | ega 4bpp ellipse 120x40 |  | 272.5 us | 34.4 us | 7.93x |
| sram | ega 4bpp filled ellipse 120x40 |  | 77.3 us | 23.8 us | 3.25x |
| sram | 1bpp point x1000 |  | 83.4 us | 36.7 us | 2.27x |
| sram | copy 565 to 565 64x40 |  | 6530 ns | 4639 ns | 1.41x |
| sram | copy 888 to 565 64x40 |  | 378.0 us | 61.7 us | 6.13x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 130.3 us | 104.9 us | 1.24x |
| sram | copy scroll 300x40 within |  | 15.3 us | 13.6 us | 1.13x |
| sram | text fon label |  | 114.3 us | 93.0 us | 1.23x |
| sram | text fon label | cached | 54.7 us | 59.4 us | 0.92x |
| sram | text vlw label |  | 989.4 us | 238.6 us | 4.15x |
| sram | text vlw label | cached | 77.0 us | 89.3 us | 0.86x |
| sram | text fon 3 lines |  | 920.7 us | 735.4 us | 1.25x |
| sram | text fon 3 lines | cached | 446.6 us | 466.7 us | 0.96x |
| sram | text vlw 3 lines |  | 9.82 ms | 2.07 ms | 4.74x |
| sram | text vlw 3 lines | cached | 600.5 us | 663.0 us | 0.91x |
| sram | text ttf label |  | 64.98 ms | 1.07 ms | 60.82x |
| sram | text ttf label | cached | 87.4 us | 95.0 us | 0.92x |
| draw | point x1000 |  | 76.8 us | 33.4 us | 2.30x |
| draw | line horizontal 300 |  | 1103 ns | 643 ns | 1.71x |
| draw | line vertical 220 |  | 4113 ns | 2092 ns | 1.97x |
| draw | line diagonal 290x190 |  | 63.2 us | 36.2 us | 1.74x |
| draw | line short 20x6 |  | 3004 ns | 1740 ns | 1.73x |
| draw | line mostly offscreen |  | 70.8 us | 41.0 us | 1.73x |
| draw | rectangle 200x150 |  | 9042 ns | 5838 ns | 1.55x |
| draw | filled rectangle 200x150 |  | 65.5 us | 64.7 us | 1.01x |
| draw | filled rectangle 4x4 (per-call cost) |  | 417 ns | 335 ns | 1.24x |
| draw | filled rectangle 320x240 |  | 210.9 us | 210.9 us | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 966.8 us | 467.1 us | 2.07x |
| draw | ellipse 200x150 |  | 58.1 us | 72.5 us | 0.80x |
| draw | filled ellipse 200x150 |  | 125.3 us | 83.3 us | 1.51x |
| draw | filled ellipse 16x16 |  | 9204 ns | 5723 ns | 1.61x |
| draw | filled ellipse 200x150 clipped |  | 70.7 us | 34.5 us | 2.05x |
| draw | filled ellipse 200x150 alpha |  | 851.0 us | 405.2 us | 2.10x |
| draw | rounded rectangle 200x150 r24x18 |  | 32.5 us | 20.4 us | 1.60x |
| draw | filled rounded rect 200x150 r24x18 |  | 112.4 us | 85.1 us | 1.32x |
| draw | arc quarter 100x75 |  | 24.5 us | 29.9 us | 0.82x |
| draw | filled arc quarter 100x75 |  | 56.5 us | 35.6 us | 1.59x |
| draw | polygon star 10pt |  | 110.4 us | 63.7 us | 1.73x |
| draw | filled polygon star 10pt evenodd |  | 401.0 us | 173.9 us | 2.31x |
| draw | copy 565 to 565 64x40 |  | 6534 ns | 4690 ns | 1.39x |
| draw | copy 888 to 565 64x40 |  | 373.8 us | 61.8 us | 6.05x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 131.2 us | 104.8 us | 1.25x |
| draw | copy scroll 300x200 within |  | 222.5 us | 214.4 us | 1.04x |
| text | text fon label |  | 114.4 us | 93.0 us | 1.23x |
| text | text fon label | cached | 54.7 us | 59.4 us | 0.92x |
| text | text vlw label |  | 989.3 us | 238.6 us | 4.15x |
| text | text vlw label | cached | 77.0 us | 89.3 us | 0.86x |
| text | text fon paragraph |  | 2.81 ms | 2.24 ms | 1.25x |
| text | text fon paragraph | cached | 1.39 ms | 1.43 ms | 0.98x |
| text | text vlw paragraph |  | 27.54 ms | 6.37 ms | 4.32x |
| text | text vlw paragraph | cached | 2.01 ms | 2.11 ms | 0.95x |
| text | text fon paragraph alpha |  | 3.12 ms | 3.09 ms | 1.01x |
| text | text fon paragraph alpha | cached | 1.72 ms | 2.28 ms | 0.75x |
| text | text vlw paragraph alpha |  | 27.80 ms | 6.76 ms | 4.11x |
| text | text vlw paragraph alpha | cached | 2.30 ms | 2.50 ms | 0.92x |
| text | text vlw paragraph clipped 100x60 |  | 26.11 ms | 4.07 ms | 6.41x |
| text | text vlw paragraph clipped 100x60 | cached | 519.9 us | 539.6 us | 0.96x |
| text | text ttf label |  | 64.98 ms | 1.07 ms | 60.82x |
| text | text ttf label | cached | 87.4 us | 95.0 us | 0.92x |
| text | text otf label |  | 2.03 ms | 1.32 ms | 1.54x |
| text | text otf label | cached | 86.9 us | 98.3 us | 0.88x |
| text | text ttf paragraph |  | 1809.15 ms | 18.25 ms | 99.11x |
| text | text ttf paragraph | cached | 1.94 ms | 1.78 ms | 1.09x |
| text | text otf paragraph |  | 44.67 ms | 28.70 ms | 1.56x |
| text | text otf paragraph | cached | 2.11 ms | 3.20 ms | 0.66x |
| dither | photo 160x120 to ega floyd-steinberg |  | 22.13 ms | 14.73 ms | 1.50x |
| dither | photo 160x120 to ega nearest |  |  | 9.87 ms |  |
| dither | photo 160x120 to ega bayer |  |  | 27.44 ms |  |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 4.40 ms |  |
| dither | photo 160x120 to 1bpp bayer |  |  | 4.28 ms |  |
| dither | photo 160x120 to rgb565 bayer |  |  | 2.94 ms |  |
| dither | linear rrect 200x150 rgb565 plain |  |  | 2.28 ms |  |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 3.72 ms |  |
| dither | linear rrect 200x150 1bpp bayer |  |  | 5.78 ms |  |
| dither | linear rrect 200x150 ega bayer |  |  | 13.65 ms |  |
| dither | color rrect 200x150 ega bayer |  |  | 5.38 ms |  |
| fmt | 1bpp filled rectangle 200x150 |  | 18.7 us | 17.7 us | 1.06x |
| fmt | 1bpp filled ellipse 200x150 |  | 100.7 us | 68.6 us | 1.47x |
| fmt | 1bpp text fon paragraph |  | 4.54 ms | 2.91 ms | 1.56x |
| fmt | 1bpp line diagonal 290x190 |  | 65.6 us | 43.7 us | 1.50x |
| fmt | rgb888 filled rectangle 200x150 |  | 229.0 us | 140.3 us | 1.63x |
| fmt | rgb888 filled ellipse 200x150 |  | 255.3 us | 128.3 us | 1.99x |
| pixel | convert rgb888 to rgb565 x1024 |  | 51.2 us | 27.3 us | 1.87x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 163.1 us | 62.9 us | 2.59x |
| pixel | bitmap fill 320x240 |  | 214.3 us | 222.8 us | 0.96x |
| pixel | bitmap clear 320x240 |  | 207.2 us | 207.3 us | 1.00x |
| gfx3 | text ttf outlines |  |  | 24.10 ms |  |
| gfx3 | text ttf outlines | cached |  | 16.43 ms |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 18.61 ms |  |
| gfx3 | text ttf text_edges | cached |  | 69.26 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 22.95 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 1.77 ms |  |
| gfx3 | text fon paragraph no wrap | cached |  | 1.30 ms |  |
| gfx3 | text vlw wrapped at words |  |  | 6.57 ms |  |
| gfx3 | text vlw wrapped at words | cached |  | 2.12 ms |  |
| gfx3 | text vlw wrapped centered |  |  | 8.58 ms |  |
| gfx3 | text vlw wrapped centered | cached |  | 2.26 ms |  |
| gfx3 | text vlw wrapped r90 |  |  | 6.84 ms |  |
| gfx3 | text vlw wrapped r90 | cached |  | 1.89 ms |  |
| gfx3 | text fon resized 13 to 18 |  |  | 27.91 ms |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 3.31 ms |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 13.06 ms |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 1.77 ms |  |
| gfx3 | text vlw gradient |  |  | 13.10 ms |  |
| gfx3 | text vlw gradient | cached |  | 11.57 ms |  |
| gfx3 | arc 270deg 200x150 |  |  | 71.1 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 79.3 us |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 65.3 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 171.7 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 103.1 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 176.2 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 110.5 us |  |
| gfx3 | math isqrt x1024 |  |  | 209.7 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 22.2 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 176.1 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 28.8 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 214.9 us |  |
| gfx3 | math sin_deg x1024 |  |  | 30.6 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 90.7 us |  |
| aa | line w1 290x190 | aa | 2.16 ms | 406.6 us | 5.32x |
| aa | line w1 290x190 | aa+cache | 2.16 ms | 315.1 us | 6.86x |
| aa | line w1 290x190 | canvas | 499.8 us |  |  |
| aa | line w5 290x190 | aa | 2.29 ms | 543.1 us | 4.21x |
| aa | line w5 290x190 | aa+cache | 2.29 ms | 489.3 us | 4.68x |
| aa | line w5 290x190 | canvas | 586.0 us |  |  |
| aa | line w3 short 20x6 | aa | 21.3 us | 31.9 us | 0.67x |
| aa | line w3 short 20x6 | aa+cache | 20.8 us | 31.9 us | 0.65x |
| aa | line w3 short 20x6 | canvas | 54.8 us |  |  |
| aa | polyline 32pt w3 round | aa | 3.65 ms | 18.75 ms | 0.19x |
| aa | polyline 32pt w3 round | aa+cache | 3.65 ms | 2.60 ms | 1.40x |
| aa | polyline 32pt w3 round | canvas | 16.86 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.93 ms | 5.88 ms | 0.50x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.93 ms | 869.7 us | 3.37x |
| aa | graph 101pt w4 bevel alpha | canvas | 2.16 ms |  |  |
| aa | graph tail 5pt clipped | aa | 59.3 us | 45.2 us | 1.31x |
| aa | graph tail 5pt clipped | aa+cache | 58.9 us | 45.3 us | 1.30x |
| aa | graph tail 5pt clipped | canvas | 71.2 us |  |  |
| aa | polygon star w2 miter | aa | 1.37 ms | 1.76 ms | 0.78x |
| aa | polygon star w2 miter | aa+cache | 1.37 ms | 636.8 us | 2.15x |
| aa | polygon star w2 miter | canvas | 1.80 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 51.9 us | 49.3 us | 1.05x |
| aa | filled rrect 24x24 r6 | aa+cache | 51.6 us | 49.3 us | 1.05x |
| aa | filled rrect 24x24 r6 | canvas | 47.0 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 768.2 us | 418.8 us | 1.83x |
| aa | filled rrect 200x150 r24 | aa+cache | 767.9 us | 310.3 us | 2.47x |
| aa | filled rrect 200x150 r24 | canvas | 274.1 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.84 ms | 1.02 ms | 2.79x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.84 ms | 342.9 us | 8.28x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 568.3 us |  |  |
| aa | filled circle r8 | aa | 28.8 us | 41.5 us | 0.70x |
| aa | filled circle r8 | aa+cache | 28.5 us | 41.5 us | 0.69x |
| aa | filled circle r8 | canvas | 53.3 us |  |  |
| aa | filled circle r100 | aa | 1.58 ms | 1.08 ms | 1.46x |
| aa | filled circle r100 | aa+cache | 1.58 ms | 536.4 us | 2.94x |
| aa | filled circle r100 | canvas | 654.3 us |  |  |
| aa | filled arc 270deg r60 | aa | 1.10 ms | 582.4 us | 1.89x |
| aa | filled arc 270deg r60 | aa+cache | 1.10 ms | 274.4 us | 4.00x |
| aa | filled arc 270deg r60 | canvas | 279.1 us |  |  |
| aa | arc 270deg r60 w4 | aa | 876.1 us | 1.51 ms | 0.58x |
| aa | arc 270deg r60 w4 | aa+cache | 875.7 us | 320.6 us | 2.73x |
| aa | arc 270deg r60 w4 | canvas | 712.3 us |  |  |
| aa | filled polygon star 10pt | canvas | 755.5 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 763.7 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 3.14 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 4.90 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 4.08 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 4.90 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 7.56 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 3.34 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 4.68 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 161.0 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.62 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 7.12 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 61.80 ms | 18.16 ms | 3.40x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 160.97 ms | 62.83 ms | 2.56x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 7.26 ms | 2.98 ms | 2.43x |
| aa | filled path heart 2 cubics | canvas | 542.3 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 665.5 us |  |  |
| aa | filled path cloud 7 quads | canvas | 404.1 us |  |  |
| aa | filled polygon star 10pt | aa |  | 680.2 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 533.1 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 698.4 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 554.0 us |  |
| aa | paint rrect 200x150 linear | aa |  | 4.67 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 2.27 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 6.29 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 4.05 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 3.27 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 3.15 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 9.19 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 6.79 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 6.81 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 4.58 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 21.84 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 21.75 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 3.91 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 3.79 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 4.98 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 2.41 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 6.45 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 3.46 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 190.5 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 156.5 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 2.26 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 1.18 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 3.04 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 62.89 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 18.21 ms |  |
| aa | stroke circle r100 w3 | aa |  | 2.62 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 595.9 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 89.70 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 5.74 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 2.80 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 680.4 us |  |
| aa | filled path heart 2 cubics | aa |  | 1.18 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 419.9 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 1.02 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 561.7 us |  |
| aa | filled path cloud 7 quads | aa |  | 546.2 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 309.2 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 758.5 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 994.7 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 423.4 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 548.7 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 428.3 us |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 561.5 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 588.6 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 592.7 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 402.2 us |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.16 ms | 2.16 ms | 499.8 us | 406.6 us | 315.1 us | 5.32x | 6.86x | 1.59x |
| line w5 290x190 | 2.29 ms | 2.29 ms | 586.0 us | 543.1 us | 489.3 us | 4.21x | 4.68x | 1.20x |
| line w3 short 20x6 | 21.3 us | 20.8 us | 54.8 us | 31.9 us | 31.9 us | 0.67x | 0.65x | 1.72x |
| polyline 32pt w3 round | 3.65 ms | 3.65 ms | 16.86 ms | 18.75 ms | 2.60 ms | 0.19x | 1.40x | 6.48x |
| graph 101pt w4 bevel alpha | 2.93 ms | 2.93 ms | 2.16 ms | 5.88 ms | 869.7 us | 0.50x | 3.37x | 2.48x |
| graph tail 5pt clipped | 59.3 us | 58.9 us | 71.2 us | 45.2 us | 45.3 us | 1.31x | 1.30x | 1.57x |
| polygon star w2 miter | 1.37 ms | 1.37 ms | 1.80 ms | 1.76 ms | 636.8 us | 0.78x | 2.15x | 2.82x |
| filled rrect 24x24 r6 | 51.9 us | 51.6 us | 47.0 us | 49.3 us | 49.3 us | 1.05x | 1.05x | 0.95x |
| filled rrect 200x150 r24 | 768.2 us | 767.9 us | 274.1 us | 418.8 us | 310.3 us | 1.83x | 2.47x | 0.88x |
| rrect stroke 200x150 r24 w3 | 2.84 ms | 2.84 ms | 568.3 us | 1.02 ms | 342.9 us | 2.79x | 8.28x | 1.66x |
| filled circle r8 | 28.8 us | 28.5 us | 53.3 us | 41.5 us | 41.5 us | 0.70x | 0.69x | 1.28x |
| filled circle r100 | 1.58 ms | 1.58 ms | 654.3 us | 1.08 ms | 536.4 us | 1.46x | 2.94x | 1.22x |
| filled arc 270deg r60 | 1.10 ms | 1.10 ms | 279.1 us | 582.4 us | 274.4 us | 1.89x | 4.00x | 1.02x |
| arc 270deg r60 w4 | 876.1 us | 875.7 us | 712.3 us | 1.51 ms | 320.6 us | 0.58x | 2.73x | 2.22x |
| filled polygon star 10pt |  |  | 755.5 us | 680.2 us | 533.1 us |  |  | 1.42x |
| filled polygon star 10pt evenodd |  |  | 763.7 us | 698.4 us | 554.0 us |  |  | 1.38x |
| paint rrect 200x150 linear |  |  | 3.14 ms | 4.67 ms | 2.27 ms |  |  | 1.38x |
| paint rrect 200x150 radial |  |  | 4.90 ms | 6.29 ms | 4.05 ms |  |  | 1.21x |
| paint rrect 200x150 texture |  |  | 4.08 ms | 3.27 ms | 3.15 ms |  |  | 1.29x |
| paint rrect 200x150 radial focal |  |  | 4.90 ms | 9.19 ms | 6.79 ms |  |  | 0.72x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 7.56 ms | 3.91 ms | 3.79 ms |  |  | 1.99x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 3.34 ms | 4.98 ms | 2.41 ms |  |  | 1.39x |
| paint circle r100 linear alpha |  |  | 4.68 ms | 6.45 ms | 3.46 ms |  |  | 1.35x |
| paint rrect 24x24 linear |  |  | 161.0 us | 190.5 us | 156.5 us |  |  | 1.03x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.62 ms | 2.26 ms | 1.18 ms |  |  | 1.37x |
| paint stretch 32x32 to 200x150 nearest | 7.26 ms |  | 7.12 ms | 2.98 ms | 3.04 ms | 2.43x |  | 2.34x |
| paint stretch 32x32 to 200x150 bilinear | 61.80 ms |  |  | 18.16 ms | 18.21 ms | 3.40x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 160.97 ms |  |  | 62.83 ms | 62.89 ms | 2.56x |  |  |
| filled path heart 2 cubics |  |  | 542.3 us | 1.18 ms | 419.9 us |  |  | 1.29x |
| filled path circle r100 2 arcs |  |  | 665.5 us | 1.02 ms | 561.7 us |  |  | 1.18x |
| filled path cloud 7 quads |  |  | 404.1 us | 546.2 us | 309.2 us |  |  | 1.31x |
| paint rrect 200x150 conic |  |  |  | 6.81 ms | 4.58 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 21.84 ms | 21.75 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.62 ms | 595.9 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 89.70 ms | 5.74 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 2.80 ms | 680.4 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 758.5 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 994.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 423.4 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 548.7 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 428.3 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 561.5 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 588.6 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 592.7 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 402.2 us |  |  |  |

