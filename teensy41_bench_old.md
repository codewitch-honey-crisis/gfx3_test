## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 27.2 us | 25.8 us | 1.05x |
| sram | point x1000 |  | 76.7 us | 33.4 us | 2.30x |
| sram | line vertical 40 |  | 1147 ns | 588 ns | 1.95x |
| sram | line diagonal 300x40 |  | 17.3 us | 12.5 us | 1.38x |
| sram | rectangle 200x40 |  | 4117 ns | 1873 ns | 2.20x |
| sram | filled rectangle 200x40 |  | 14.8 us | 14.4 us | 1.03x |
| sram | filled rectangle 200x40 alpha |  | 246.0 us | 111.8 us | 2.20x |
| sram | ellipse 120x40 |  | 33.4 us | 21.4 us | 1.56x |
| sram | filled ellipse 120x40 |  | 29.3 us | 18.3 us | 1.61x |
| sram | filled ellipse 120x40 alpha |  | 141.8 us | 65.4 us | 2.17x |
| sram | rounded rectangle 200x40 r20x4 |  | 23.3 us | 6556 ns | 3.56x |
| sram | filled rounded rect 200x40 r20x4 |  | 31.7 us | 19.7 us | 1.61x |
| sram | arc quarter 60x20 |  | 15.0 us | 9880 ns | 1.52x |
| sram | filled arc quarter 60x20 |  | 16.5 us | 10.1 us | 1.64x |
| sram | polygon star 10pt small |  | 27.6 us | 15.3 us | 1.80x |
| sram | filled polygon star 10pt small evenodd |  | 76.1 us | 32.2 us | 2.37x |
| sram | aa line w1 300x40 | aa | 517.1 us | 296.0 us | 1.75x |
| sram | aa line w1 300x40 | aa+cache | 516.6 us | 129.0 us | 4.00x |
| sram | aa line w3 short 20x6 | aa | 21.3 us | 31.9 us | 0.67x |
| sram | aa line w3 short 20x6 | aa+cache | 20.8 us | 32.0 us | 0.65x |
| sram | aa polyline 32pt w3 round | aa | 1.20 ms | 7.77 ms | 0.16x |
| sram | aa polyline 32pt w3 round | aa+cache | 1.20 ms | 953.0 us | 1.26x |
| sram | aa polygon star small w2 miter | aa | 343.8 us | 402.9 us | 0.85x |
| sram | aa polygon star small w2 miter | aa+cache | 343.3 us | 149.3 us | 2.30x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 807.5 us | 243.0 us | 3.32x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 807.1 us | 118.3 us | 6.82x |
| sram | aa arc 270deg r20 w4 | aa | 176.9 us | 372.5 us | 0.47x |
| sram | aa arc 270deg r20 w4 | aa+cache | 176.5 us | 123.6 us | 1.43x |
| sram | aa filled circle r8 | aa | 27.2 us | 41.7 us | 0.65x |
| sram | aa filled circle r8 | aa+cache | 26.8 us | 41.7 us | 0.64x |
| sram | aa filled rrect 200x40 r12 | aa | 275.5 us | 104.5 us | 2.64x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 275.2 us | 95.9 us | 2.87x |
| sram | ega 4bpp point x1000 |  | 865.1 us | 833.4 us | 1.04x |
| sram | ega 4bpp ellipse 120x40 |  | 273.1 us | 35.7 us | 7.66x |
| sram | ega 4bpp filled ellipse 120x40 |  | 73.4 us | 23.6 us | 3.10x |
| sram | 1bpp point x1000 |  | 83.4 us | 36.7 us | 2.27x |
| sram | copy 565 to 565 64x40 |  | 6456 ns | 4573 ns | 1.41x |
| sram | copy 888 to 565 64x40 |  | 378.0 us | 61.7 us | 6.13x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 130.3 us | 104.9 us | 1.24x |
| sram | copy scroll 300x40 within |  | 15.3 us | 13.5 us | 1.13x |
| sram | text fon label |  | 114.2 us | 93.1 us | 1.23x |
| sram | text fon label | cached | 55.3 us | 59.3 us | 0.93x |
| sram | text vlw label |  | 987.3 us | 239.5 us | 4.12x |
| sram | text vlw label | cached | 77.5 us | 89.6 us | 0.86x |
| sram | text fon 3 lines |  | 919.5 us | 737.0 us | 1.25x |
| sram | text fon 3 lines | cached | 449.4 us | 466.2 us | 0.96x |
| sram | text vlw 3 lines |  | 9.80 ms | 2.08 ms | 4.71x |
| sram | text vlw 3 lines | cached | 604.0 us | 666.0 us | 0.91x |
| sram | text ttf label |  | 65.37 ms | 1.07 ms | 61.36x |
| sram | text ttf label | cached | 87.9 us | 95.3 us | 0.92x |
| draw | point x1000 |  | 76.7 us | 33.4 us | 2.30x |
| draw | line horizontal 300 |  | 1093 ns | 638 ns | 1.71x |
| draw | line vertical 220 |  | 4145 ns | 2088 ns | 1.98x |
| draw | line diagonal 290x190 |  | 63.1 us | 36.3 us | 1.74x |
| draw | line short 20x6 |  | 3008 ns | 1728 ns | 1.74x |
| draw | line mostly offscreen |  | 70.6 us | 40.6 us | 1.74x |
| draw | rectangle 200x150 |  | 8925 ns | 5865 ns | 1.52x |
| draw | filled rectangle 200x150 |  | 65.5 us | 64.8 us | 1.01x |
| draw | filled rectangle 4x4 (per-call cost) |  | 408 ns | 340 ns | 1.20x |
| draw | filled rectangle 320x240 |  | 211.1 us | 210.1 us | 1.00x |
| draw | filled rectangle 200x150 alpha |  | 966.8 us | 467.2 us | 2.07x |
| draw | ellipse 200x150 |  | 57.1 us | 72.5 us | 0.79x |
| draw | filled ellipse 200x150 |  | 125.7 us | 81.2 us | 1.55x |
| draw | filled ellipse 16x16 |  | 9301 ns | 5630 ns | 1.65x |
| draw | filled ellipse 200x150 clipped |  | 71.4 us | 33.6 us | 2.13x |
| draw | filled ellipse 200x150 alpha |  | 840.0 us | 399.8 us | 2.10x |
| draw | rounded rectangle 200x150 r24x18 |  | 33.0 us | 20.3 us | 1.62x |
| draw | filled rounded rect 200x150 r24x18 |  | 113.8 us | 84.0 us | 1.35x |
| draw | arc quarter 100x75 |  | 26.9 us | 29.8 us | 0.90x |
| draw | filled arc quarter 100x75 |  | 57.5 us | 35.6 us | 1.62x |
| draw | polygon star 10pt |  | 109.9 us | 63.6 us | 1.73x |
| draw | filled polygon star 10pt evenodd |  | 396.0 us | 175.1 us | 2.26x |
| draw | copy 565 to 565 64x40 |  | 6452 ns | 4629 ns | 1.39x |
| draw | copy 888 to 565 64x40 |  | 373.8 us | 61.8 us | 6.05x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 131.2 us | 104.9 us | 1.25x |
| draw | copy scroll 300x200 within |  | 222.5 us | 213.8 us | 1.04x |
| text | text fon label |  | 114.2 us | 93.1 us | 1.23x |
| text | text fon label | cached | 55.3 us | 59.3 us | 0.93x |
| text | text vlw label |  | 987.3 us | 239.5 us | 4.12x |
| text | text vlw label | cached | 77.5 us | 89.6 us | 0.86x |
| text | text fon paragraph |  | 2.81 ms | 2.25 ms | 1.25x |
| text | text fon paragraph | cached | 1.40 ms | 1.43 ms | 0.98x |
| text | text vlw paragraph |  | 27.48 ms | 6.40 ms | 4.30x |
| text | text vlw paragraph | cached | 2.02 ms | 2.12 ms | 0.96x |
| text | text fon paragraph alpha |  | 3.13 ms | 3.10 ms | 1.01x |
| text | text fon paragraph alpha | cached | 1.72 ms | 2.29 ms | 0.75x |
| text | text vlw paragraph alpha |  | 27.74 ms | 6.79 ms | 4.09x |
| text | text vlw paragraph alpha | cached | 2.30 ms | 2.50 ms | 0.92x |
| text | text vlw paragraph clipped 100x60 |  | 26.05 ms | 4.08 ms | 6.39x |
| text | text vlw paragraph clipped 100x60 | cached | 513.0 us | 545.1 us | 0.94x |
| text | text ttf label |  | 65.37 ms | 1.07 ms | 61.36x |
| text | text ttf label | cached | 87.9 us | 95.3 us | 0.92x |
| text | text otf label |  | 2.02 ms | 1.32 ms | 1.54x |
| text | text otf label | cached | 87.3 us | 97.8 us | 0.89x |
| text | text ttf paragraph |  | 1820.02 ms | 18.20 ms | 100.02x |
| text | text ttf paragraph | cached | 1.95 ms | 1.79 ms | 1.09x |
| text | text otf paragraph |  | 44.53 ms | 28.66 ms | 1.55x |
| text | text otf paragraph | cached | 2.12 ms | 3.20 ms | 0.66x |
| fmt | 1bpp filled rectangle 200x150 |  | 18.7 us | 17.7 us | 1.06x |
| fmt | 1bpp filled ellipse 200x150 |  | 99.9 us | 68.5 us | 1.46x |
| fmt | 1bpp text fon paragraph |  | 4.54 ms | 2.90 ms | 1.57x |
| fmt | 1bpp line diagonal 290x190 |  | 65.4 us | 43.7 us | 1.50x |
| fmt | rgb888 filled rectangle 200x150 |  | 229.0 us | 140.3 us | 1.63x |
| fmt | rgb888 filled ellipse 200x150 |  | 254.2 us | 128.7 us | 1.97x |
| pixel | convert rgb888 to rgb565 x1024 |  | 51.2 us | 27.3 us | 1.87x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 163.1 us | 62.9 us | 2.59x |
| pixel | bitmap fill 320x240 |  | 215.1 us | 218.0 us | 0.99x |
| pixel | bitmap clear 320x240 |  | 203.3 us | 209.6 us | 0.97x |
| gfx3 | text ttf outlines |  |  | 24.04 ms |  |
| gfx3 | text ttf outlines | cached |  | 16.41 ms |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 18.58 ms |  |
| gfx3 | text ttf text_edges | cached |  | 69.16 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 22.85 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 1.78 ms |  |
| gfx3 | text fon paragraph no wrap | cached |  | 1.30 ms |  |
| gfx3 | text vlw wrapped at words |  |  | 6.60 ms |  |
| gfx3 | text vlw wrapped at words | cached |  | 2.13 ms |  |
| gfx3 | text vlw wrapped centered |  |  | 8.61 ms |  |
| gfx3 | text vlw wrapped centered | cached |  | 2.27 ms |  |
| gfx3 | text vlw wrapped r90 |  |  | 6.87 ms |  |
| gfx3 | text vlw wrapped r90 | cached |  | 1.89 ms |  |
| gfx3 | text fon resized 13 to 18 |  |  | 28.03 ms |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 3.32 ms |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 13.05 ms |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 1.78 ms |  |
| gfx3 | text vlw gradient |  |  | 13.25 ms |  |
| gfx3 | text vlw gradient | cached |  | 11.27 ms |  |
| gfx3 | arc 270deg 200x150 |  |  | 71.0 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 79.3 us |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 56.4 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 171.7 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 103.4 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 178.1 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 129.2 us |  |
| gfx3 | math isqrt x1024 |  |  | 204.9 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 15.4 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 159.0 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 28.8 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 211.5 us |  |
| gfx3 | math sin_deg x1024 |  |  | 30.6 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 90.0 us |  |
| aa | line w1 290x190 | aa | 2.16 ms | 443.1 us | 4.88x |
| aa | line w1 290x190 | aa+cache | 2.16 ms | 315.1 us | 6.86x |
| aa | line w1 290x190 | canvas | 499.2 us |  |  |
| aa | line w5 290x190 | aa | 2.29 ms | 579.5 us | 3.95x |
| aa | line w5 290x190 | aa+cache | 2.29 ms | 489.8 us | 4.67x |
| aa | line w5 290x190 | canvas | 584.9 us |  |  |
| aa | line w3 short 20x6 | aa | 21.3 us | 31.9 us | 0.67x |
| aa | line w3 short 20x6 | aa+cache | 20.8 us | 32.0 us | 0.65x |
| aa | line w3 short 20x6 | canvas | 54.8 us |  |  |
| aa | polyline 32pt w3 round | aa | 3.65 ms | 18.36 ms | 0.20x |
| aa | polyline 32pt w3 round | aa+cache | 3.65 ms | 2.60 ms | 1.40x |
| aa | polyline 32pt w3 round | canvas | 16.86 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.93 ms | 5.98 ms | 0.49x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.93 ms | 875.1 us | 3.34x |
| aa | graph 101pt w4 bevel alpha | canvas | 2.16 ms |  |  |
| aa | graph tail 5pt clipped | aa | 59.3 us | 45.4 us | 1.31x |
| aa | graph tail 5pt clipped | aa+cache | 58.9 us | 45.4 us | 1.30x |
| aa | graph tail 5pt clipped | canvas | 71.0 us |  |  |
| aa | polygon star w2 miter | aa | 1.37 ms | 1.81 ms | 0.76x |
| aa | polygon star w2 miter | aa+cache | 1.37 ms | 637.0 us | 2.15x |
| aa | polygon star w2 miter | canvas | 1.79 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 51.6 us | 49.5 us | 1.04x |
| aa | filled rrect 24x24 r6 | aa+cache | 51.3 us | 49.5 us | 1.04x |
| aa | filled rrect 24x24 r6 | canvas | 47.0 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 761.8 us | 417.4 us | 1.82x |
| aa | filled rrect 200x150 r24 | aa+cache | 761.5 us | 311.0 us | 2.45x |
| aa | filled rrect 200x150 r24 | canvas | 273.7 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.84 ms | 1.01 ms | 2.83x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.84 ms | 343.0 us | 8.28x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 567.6 us |  |  |
| aa | filled circle r8 | aa | 27.3 us | 41.7 us | 0.65x |
| aa | filled circle r8 | aa+cache | 26.8 us | 41.7 us | 0.64x |
| aa | filled circle r8 | canvas | 53.2 us |  |  |
| aa | filled circle r100 | aa | 1.56 ms | 1.07 ms | 1.45x |
| aa | filled circle r100 | aa+cache | 1.56 ms | 540.0 us | 2.88x |
| aa | filled circle r100 | canvas | 653.6 us |  |  |
| aa | filled arc 270deg r60 | aa | 1.09 ms | 588.4 us | 1.85x |
| aa | filled arc 270deg r60 | aa+cache | 1.09 ms | 276.0 us | 3.94x |
| aa | filled arc 270deg r60 | canvas | 278.7 us |  |  |
| aa | arc 270deg r60 w4 | aa | 876.1 us | 1.52 ms | 0.57x |
| aa | arc 270deg r60 w4 | aa+cache | 875.8 us | 320.8 us | 2.73x |
| aa | arc 270deg r60 w4 | canvas | 711.5 us |  |  |
| aa | filled polygon star 10pt | canvas | 754.5 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 762.7 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 3.14 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 4.88 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 4.07 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 4.88 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 7.51 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 3.34 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 4.68 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 161.1 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.62 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 7.17 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 63.35 ms | 18.01 ms | 3.52x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 161.95 ms | 62.29 ms | 2.60x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 7.26 ms | 2.95 ms | 2.46x |
| aa | filled path heart 2 cubics | canvas | 541.9 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 664.9 us |  |  |
| aa | filled path cloud 7 quads | canvas | 403.6 us |  |  |
| aa | filled polygon star 10pt | aa |  | 711.9 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 536.1 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 730.2 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 556.5 us |  |
| aa | paint rrect 200x150 linear | aa |  | 4.67 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 2.23 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 6.32 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 4.08 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 3.23 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 3.10 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 9.16 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 6.77 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 6.76 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 4.59 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 21.70 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 21.59 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 3.88 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 3.76 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 4.98 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 2.36 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 6.43 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 3.47 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 191.4 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 155.3 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 2.23 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 1.17 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 3.01 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 62.34 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 18.05 ms |  |
| aa | stroke circle r100 w3 | aa |  | 2.60 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 596.0 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 89.57 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 5.75 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 2.81 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 683.9 us |  |
| aa | filled path heart 2 cubics | aa |  | 1.22 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 422.8 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 1.04 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 564.2 us |  |
| aa | filled path cloud 7 quads | aa |  | 557.3 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 308.5 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 759.2 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 997.1 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 425.5 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 551.9 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 432.9 us |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 564.2 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 592.6 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 596.4 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 412.2 us |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.16 ms | 2.16 ms | 499.2 us | 443.1 us | 315.1 us | 4.88x | 6.86x | 1.58x |
| line w5 290x190 | 2.29 ms | 2.29 ms | 584.9 us | 579.5 us | 489.8 us | 3.95x | 4.67x | 1.19x |
| line w3 short 20x6 | 21.3 us | 20.8 us | 54.8 us | 31.9 us | 32.0 us | 0.67x | 0.65x | 1.71x |
| polyline 32pt w3 round | 3.65 ms | 3.65 ms | 16.86 ms | 18.36 ms | 2.60 ms | 0.20x | 1.40x | 6.47x |
| graph 101pt w4 bevel alpha | 2.93 ms | 2.93 ms | 2.16 ms | 5.98 ms | 875.1 us | 0.49x | 3.34x | 2.46x |
| graph tail 5pt clipped | 59.3 us | 58.9 us | 71.0 us | 45.4 us | 45.4 us | 1.31x | 1.30x | 1.56x |
| polygon star w2 miter | 1.37 ms | 1.37 ms | 1.79 ms | 1.81 ms | 637.0 us | 0.76x | 2.15x | 2.82x |
| filled rrect 24x24 r6 | 51.6 us | 51.3 us | 47.0 us | 49.5 us | 49.5 us | 1.04x | 1.04x | 0.95x |
| filled rrect 200x150 r24 | 761.8 us | 761.5 us | 273.7 us | 417.4 us | 311.0 us | 1.82x | 2.45x | 0.88x |
| rrect stroke 200x150 r24 w3 | 2.84 ms | 2.84 ms | 567.6 us | 1.01 ms | 343.0 us | 2.83x | 8.28x | 1.65x |
| filled circle r8 | 27.3 us | 26.8 us | 53.2 us | 41.7 us | 41.7 us | 0.65x | 0.64x | 1.28x |
| filled circle r100 | 1.56 ms | 1.56 ms | 653.6 us | 1.07 ms | 540.0 us | 1.45x | 2.88x | 1.21x |
| filled arc 270deg r60 | 1.09 ms | 1.09 ms | 278.7 us | 588.4 us | 276.0 us | 1.85x | 3.94x | 1.01x |
| arc 270deg r60 w4 | 876.1 us | 875.8 us | 711.5 us | 1.52 ms | 320.8 us | 0.57x | 2.73x | 2.22x |
| filled polygon star 10pt |  |  | 754.5 us | 711.9 us | 536.1 us |  |  | 1.41x |
| filled polygon star 10pt evenodd |  |  | 762.7 us | 730.2 us | 556.5 us |  |  | 1.37x |
| paint rrect 200x150 linear |  |  | 3.14 ms | 4.67 ms | 2.23 ms |  |  | 1.41x |
| paint rrect 200x150 radial |  |  | 4.88 ms | 6.32 ms | 4.08 ms |  |  | 1.20x |
| paint rrect 200x150 texture |  |  | 4.07 ms | 3.23 ms | 3.10 ms |  |  | 1.31x |
| paint rrect 200x150 radial focal |  |  | 4.88 ms | 9.16 ms | 6.77 ms |  |  | 0.72x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 7.51 ms | 3.88 ms | 3.76 ms |  |  | 2.00x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 3.34 ms | 4.98 ms | 2.36 ms |  |  | 1.42x |
| paint circle r100 linear alpha |  |  | 4.68 ms | 6.43 ms | 3.47 ms |  |  | 1.35x |
| paint rrect 24x24 linear |  |  | 161.1 us | 191.4 us | 155.3 us |  |  | 1.04x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.62 ms | 2.23 ms | 1.17 ms |  |  | 1.39x |
| paint stretch 32x32 to 200x150 nearest | 7.26 ms |  | 7.17 ms | 2.95 ms | 3.01 ms | 2.46x |  | 2.38x |
| paint stretch 32x32 to 200x150 bilinear | 63.35 ms |  |  | 18.01 ms | 18.05 ms | 3.52x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 161.95 ms |  |  | 62.29 ms | 62.34 ms | 2.60x |  |  |
| filled path heart 2 cubics |  |  | 541.9 us | 1.22 ms | 422.8 us |  |  | 1.28x |
| filled path circle r100 2 arcs |  |  | 664.9 us | 1.04 ms | 564.2 us |  |  | 1.18x |
| filled path cloud 7 quads |  |  | 403.6 us | 557.3 us | 308.5 us |  |  | 1.31x |
| paint rrect 200x150 conic |  |  |  | 6.76 ms | 4.59 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 21.70 ms | 21.59 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.60 ms | 596.0 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 89.57 ms | 5.75 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 2.81 ms | 683.9 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 759.2 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 997.1 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 425.5 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 551.9 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 432.9 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 564.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 592.6 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 596.4 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 412.2 us |  |  |  |

