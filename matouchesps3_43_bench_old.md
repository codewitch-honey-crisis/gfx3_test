## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x |
| sram | line vertical 40 |  | 3993 ns | 3054 ns | 1.31x |
| sram | line diagonal 300x40 |  | 65.0 us | 49.4 us | 1.31x |
| sram | rectangle 200x40 |  | 12.9 us | 8274 ns | 1.55x |
| sram | filled rectangle 200x40 |  | 38.5 us | 38.6 us | 1.00x |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x |
| sram | ellipse 120x40 |  | 110.3 us | 67.4 us | 1.64x |
| sram | filled ellipse 120x40 |  | 88.3 us | 61.1 us | 1.45x |
| sram | filled ellipse 120x40 alpha |  | 563.7 us | 369.8 us | 1.52x |
| sram | rounded rectangle 200x40 r20x4 |  | 94.3 us | 20.6 us | 4.57x |
| sram | filled rounded rect 200x40 r20x4 |  | 98.7 us | 62.0 us | 1.59x |
| sram | arc quarter 60x20 |  | 56.0 us | 31.9 us | 1.75x |
| sram | filled arc quarter 60x20 |  | 48.4 us | 30.1 us | 1.61x |
| sram | polygon star 10pt small |  | 83.9 us | 45.4 us | 1.85x |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 121.1 us | 1.90x |
| sram | aa line w1 300x40 | aa | 2.91 ms | 841.8 us | 3.46x |
| sram | aa line w1 300x40 | aa+cache | 2.90 ms | 466.5 us | 6.22x |
| sram | aa line w3 short 20x6 | aa | 127.5 us | 101.4 us | 1.26x |
| sram | aa line w3 short 20x6 | aa+cache | 115.5 us | 99.5 us | 1.16x |
| sram | aa polyline 32pt w3 round | aa | 5.17 ms | 22.00 ms | 0.24x |
| sram | aa polyline 32pt w3 round | aa+cache | 5.16 ms | 3.37 ms | 1.53x |
| sram | aa polygon star small w2 miter | aa | 1.28 ms | 1.18 ms | 1.08x |
| sram | aa polygon star small w2 miter | aa+cache | 1.27 ms | 487.4 us | 2.60x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.13 ms | 736.4 us | 8.33x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.12 ms | 394.9 us | 15.50x |
| sram | aa arc 270deg r20 w4 | aa | 1.20 ms | 1.27 ms | 0.94x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.18 ms | 437.9 us | 2.70x |
| sram | aa filled circle r8 | aa | 180.6 us | 121.6 us | 1.49x |
| sram | aa filled circle r8 | aa+cache | 168.7 us | 121.6 us | 1.39x |
| sram | aa filled rrect 200x40 r12 | aa | 2.38 ms | 310.4 us | 7.68x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.37 ms | 287.7 us | 8.25x |
| sram | ega 4bpp point x1000 |  | 3.58 ms | 3.58 ms | 1.00x |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 149.0 us | 6.55x |
| sram | ega 4bpp filled ellipse 120x40 |  | 328.4 us | 179.3 us | 1.83x |
| sram | 1bpp point x1000 |  | 343.5 us | 213.5 us | 1.61x |
| sram | copy 565 to 565 64x40 |  | 30.0 us | 22.9 us | 1.31x |
| sram | copy 888 to 565 64x40 |  | 1.57 ms | 279.7 us | 5.63x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 503.0 us | 468.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 79.2 us | 72.1 us | 1.10x |
| sram | text fon label |  | 494.9 us | 306.6 us | 1.61x |
| sram | text fon label | cached | 207.8 us | 227.8 us | 0.91x |
| sram | text vlw label |  | 4.41 ms | 640.6 us | 6.88x |
| sram | text vlw label | cached | 288.0 us | 287.1 us | 1.00x |
| sram | text fon 3 lines |  | 3.94 ms | 2.43 ms | 1.62x |
| sram | text fon 3 lines | cached | 1.70 ms | 1.81 ms | 0.94x |
| sram | text vlw 3 lines |  | 43.91 ms | 5.45 ms | 8.06x |
| sram | text vlw 3 lines | cached | 2.26 ms | 2.15 ms | 1.05x |
| sram | text ttf label |  | 117.12 ms | 6.79 ms | 17.26x |
| sram | text ttf label | cached | 330.3 us | 315.1 us | 1.05x |
| draw | point x1000 |  | 318.5 us | 234.7 us | 1.36x |
| draw | line horizontal 300 |  | 2681 ns | 2023 ns | 1.33x |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x |
| draw | line diagonal 290x190 |  | 206.3 us | 120.0 us | 1.72x |
| draw | line short 20x6 |  | 9315 ns | 6092 ns | 1.53x |
| draw | line mostly offscreen |  | 230.5 us | 133.6 us | 1.73x |
| draw | rectangle 200x150 |  | 29.5 us | 21.2 us | 1.39x |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x |
| draw | filled rectangle 4x4 (per-call cost) |  | 1198 ns | 1240 ns | 0.97x |
| draw | filled rectangle 320x240 |  | 348.3 us | 322.4 us | 1.08x |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x |
| draw | ellipse 200x150 |  | 219.5 us | 230.4 us | 0.95x |
| draw | filled ellipse 200x150 |  | 341.6 us | 257.4 us | 1.33x |
| draw | filled ellipse 16x16 |  | 26.5 us | 17.4 us | 1.52x |
| draw | filled ellipse 200x150 clipped |  | 215.0 us | 114.1 us | 1.88x |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x |
| draw | rounded rectangle 200x150 r24x18 |  | 127.8 us | 69.7 us | 1.83x |
| draw | filled rounded rect 200x150 r24x18 |  | 291.3 us | 231.2 us | 1.26x |
| draw | arc quarter 100x75 |  | 94.6 us | 101.2 us | 0.93x |
| draw | filled arc quarter 100x75 |  | 159.6 us | 111.0 us | 1.44x |
| draw | polygon star 10pt |  | 368.2 us | 213.3 us | 1.73x |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 644.6 us | 1.85x |
| draw | copy 565 to 565 64x40 |  | 30.0 us | 22.9 us | 1.31x |
| draw | copy 888 to 565 64x40 |  | 1.57 ms | 279.7 us | 5.63x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 503.0 us | 468.2 us | 1.07x |
| draw | copy scroll 300x200 within |  | 392.0 us | 353.5 us | 1.11x |
| text | text fon label |  | 494.9 us | 306.6 us | 1.61x |
| text | text fon label | cached | 207.8 us | 227.8 us | 0.91x |
| text | text vlw label |  | 4.41 ms | 640.6 us | 6.88x |
| text | text vlw label | cached | 288.0 us | 287.0 us | 1.00x |
| text | text fon paragraph |  | 11.99 ms | 7.43 ms | 1.61x |
| text | text fon paragraph | cached | 5.24 ms | 5.53 ms | 0.95x |
| text | text vlw paragraph |  | 122.64 ms | 16.49 ms | 7.44x |
| text | text vlw paragraph | cached | 7.22 ms | 6.56 ms | 1.10x |
| text | text fon paragraph alpha |  | 12.96 ms | 10.24 ms | 1.27x |
| text | text fon paragraph alpha | cached | 6.21 ms | 8.32 ms | 0.75x |
| text | text vlw paragraph alpha |  | 123.48 ms | 17.67 ms | 6.99x |
| text | text vlw paragraph alpha | cached | 8.06 ms | 7.69 ms | 1.05x |
| text | text vlw paragraph clipped 100x60 |  | 117.36 ms | 10.01 ms | 11.73x |
| text | text vlw paragraph clipped 100x60 | cached | 1.90 ms | 1.98 ms | 0.96x |
| text | text ttf label |  | 117.10 ms | 6.78 ms | 17.28x |
| text | text ttf label | cached | 330.3 us | 315.0 us | 1.05x |
| text | text otf label |  | 8.20 ms | 8.36 ms | 0.98x |
| text | text otf label | cached | 327.3 us | 322.4 us | 1.01x |
| text | text ttf paragraph |  | 3242.72 ms | 117.48 ms | 27.60x |
| text | text ttf paragraph | cached | 6.98 ms | 5.70 ms | 1.23x |
| text | text otf paragraph |  | 178.60 ms | 182.98 ms | 0.98x |
| text | text otf paragraph | cached | 7.55 ms | 10.30 ms | 0.73x |
| fmt | 1bpp filled rectangle 200x150 |  | 66.6 us | 64.6 us | 1.03x |
| fmt | 1bpp filled ellipse 200x150 |  | 295.5 us | 228.1 us | 1.30x |
| fmt | 1bpp text fon paragraph |  | 20.09 ms | 9.54 ms | 2.10x |
| fmt | 1bpp line diagonal 290x190 |  | 229.7 us | 163.1 us | 1.41x |
| fmt | rgb888 filled rectangle 200x150 |  | 5.98 ms | 338.6 us | 17.65x |
| fmt | rgb888 filled ellipse 200x150 |  | 4.82 ms | 459.6 us | 10.48x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.2 us | 90.1 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 453.0 us | 315.9 us | 1.43x |
| pixel | bitmap fill 320x240 |  | 347.6 us | 322.1 us | 1.08x |
| pixel | bitmap clear 320x240 |  | 251.2 us | 252.2 us | 1.00x |
| gfx3 | text ttf outlines |  |  | 132.39 ms |  |
| gfx3 | text ttf outlines | cached |  | 102.92 ms |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 120.99 ms |  |
| gfx3 | text ttf text_edges | cached |  | 249.33 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 78.11 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 6.20 ms |  |
| gfx3 | text fon paragraph no wrap | cached |  | 5.00 ms |  |
| gfx3 | text vlw wrapped at words |  |  | 16.97 ms |  |
| gfx3 | text vlw wrapped at words | cached |  | 6.61 ms |  |
| gfx3 | text vlw wrapped centered |  |  | 21.81 ms |  |
| gfx3 | text vlw wrapped centered | cached |  | 7.16 ms |  |
| gfx3 | text vlw wrapped r90 |  |  | 17.78 ms |  |
| gfx3 | text vlw wrapped r90 | cached |  | 5.86 ms |  |
| gfx3 | text fon resized 13 to 18 |  |  | 108.45 ms |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 10.74 ms |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 41.75 ms |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 5.81 ms |  |
| gfx3 | text vlw gradient |  |  | 41.44 ms |  |
| gfx3 | text vlw gradient | cached |  | 46.05 ms |  |
| gfx3 | arc 270deg 200x150 |  |  | 234.5 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 249.2 us |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 121.3 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 664.6 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 424.0 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 640.5 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 293.0 us |  |
| gfx3 | math isqrt x1024 |  |  | 725.4 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 111.6 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 562.2 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 64.3 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 671.9 us |  |
| gfx3 | math sin_deg x1024 |  |  | 129.2 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.2 us |  |
| aa | line w1 290x190 | aa | 12.37 ms | 1.32 ms | 9.39x |
| aa | line w1 290x190 | aa+cache | 12.36 ms | 1.09 ms | 11.32x |
| aa | line w1 290x190 | canvas | 2.16 ms |  |  |
| aa | line w5 290x190 | aa | 13.01 ms | 1.68 ms | 7.76x |
| aa | line w5 290x190 | aa+cache | 13.00 ms | 1.49 ms | 8.72x |
| aa | line w5 290x190 | canvas | 2.75 ms |  |  |
| aa | line w3 short 20x6 | aa | 127.5 us | 103.7 us | 1.23x |
| aa | line w3 short 20x6 | aa+cache | 115.6 us | 99.5 us | 1.16x |
| aa | line w3 short 20x6 | canvas | 499.7 us |  |  |
| aa | polyline 32pt w3 round | aa | 14.20 ms | 53.38 ms | 0.27x |
| aa | polyline 32pt w3 round | aa+cache | 14.19 ms | 9.10 ms | 1.56x |
| aa | polyline 32pt w3 round | canvas | 79.62 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.72 ms | 15.95 ms | 0.80x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.71 ms | 2.97 ms | 4.28x |
| aa | graph 101pt w4 bevel alpha | canvas | 8.77 ms |  |  |
| aa | graph tail 5pt clipped | aa | 237.7 us | 157.3 us | 1.51x |
| aa | graph tail 5pt clipped | aa+cache | 223.3 us | 154.6 us | 1.44x |
| aa | graph tail 5pt clipped | canvas | 565.3 us |  |  |
| aa | polygon star w2 miter | aa | 5.47 ms | 5.18 ms | 1.05x |
| aa | polygon star w2 miter | aa+cache | 5.46 ms | 2.15 ms | 2.54x |
| aa | polygon star w2 miter | canvas | 8.66 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 480.1 us | 140.5 us | 3.42x |
| aa | filled rrect 24x24 r6 | aa+cache | 468.3 us | 140.5 us | 3.33x |
| aa | filled rrect 24x24 r6 | canvas | 300.1 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 6.94 ms | 1.20 ms | 5.80x |
| aa | filled rrect 200x150 r24 | aa+cache | 6.92 ms | 875.7 us | 7.91x |
| aa | filled rrect 200x150 r24 | canvas | 6.46 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 20.98 ms | 3.00 ms | 7.00x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 20.97 ms | 1.17 ms | 17.86x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.90 ms |  |  |
| aa | filled circle r8 | aa | 180.6 us | 121.6 us | 1.48x |
| aa | filled circle r8 | aa+cache | 168.7 us | 121.6 us | 1.39x |
| aa | filled circle r8 | canvas | 253.6 us |  |  |
| aa | filled circle r100 | aa | 8.17 ms | 3.00 ms | 2.72x |
| aa | filled circle r100 | aa+cache | 8.15 ms | 1.54 ms | 5.28x |
| aa | filled circle r100 | canvas | 8.07 ms |  |  |
| aa | filled arc 270deg r60 | aa | 6.44 ms | 1.73 ms | 3.73x |
| aa | filled arc 270deg r60 | aa+cache | 6.43 ms | 804.2 us | 8.00x |
| aa | filled arc 270deg r60 | canvas | 2.64 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.51 ms | 4.62 ms | 1.19x |
| aa | arc 270deg r60 w4 | aa+cache | 5.50 ms | 1.07 ms | 5.13x |
| aa | arc 270deg r60 w4 | canvas | 3.28 ms |  |  |
| aa | filled polygon star 10pt | canvas | 5.49 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.51 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 15.02 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 26.38 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 18.08 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 26.37 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 28.78 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 16.28 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 21.55 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 804.1 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 7.07 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 28.37 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1143.82 ms | 67.59 ms | 16.92x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1541.53 ms | 221.82 ms | 6.95x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.73 ms | 15.30 ms | 2.01x |
| aa | filled path heart 2 cubics | canvas | 5.04 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 8.28 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 4.52 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 2.00 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 1.56 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 2.04 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.60 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 22.21 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.72 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 30.26 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.54 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 15.65 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.35 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 40.62 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 31.54 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 28.44 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 19.29 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.58 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.36 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.33 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 17.01 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 23.41 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 13.48 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 29.03 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 17.29 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 804.8 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 735.8 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 8.10 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 4.58 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.46 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 221.98 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.75 ms |  |
| aa | stroke circle r100 w3 | aa |  | 7.55 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 2.00 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 301.67 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.83 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 8.84 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.38 ms |  |
| aa | filled path heart 2 cubics | aa |  | 4.02 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 1.28 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 3.49 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.76 ms |  |
| aa | filled path cloud 7 quads | aa |  | 1.72 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 931.2 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.80 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 4.10 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.27 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.58 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.24 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.67 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.70 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.69 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.28 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.16 ms | 1.32 ms | 1.09 ms | 9.39x | 11.32x | 1.98x |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.75 ms | 1.68 ms | 1.49 ms | 7.76x | 8.72x | 1.84x |
| line w3 short 20x6 | 127.5 us | 115.6 us | 499.7 us | 103.7 us | 99.5 us | 1.23x | 1.16x | 5.02x |
| polyline 32pt w3 round | 14.20 ms | 14.19 ms | 79.62 ms | 53.38 ms | 9.10 ms | 0.27x | 1.56x | 8.75x |
| graph 101pt w4 bevel alpha | 12.72 ms | 12.71 ms | 8.77 ms | 15.95 ms | 2.97 ms | 0.80x | 4.28x | 2.95x |
| graph tail 5pt clipped | 237.7 us | 223.3 us | 565.3 us | 157.3 us | 154.6 us | 1.51x | 1.44x | 3.66x |
| polygon star w2 miter | 5.47 ms | 5.46 ms | 8.66 ms | 5.18 ms | 2.15 ms | 1.05x | 2.54x | 4.03x |
| filled rrect 24x24 r6 | 480.1 us | 468.3 us | 300.1 us | 140.5 us | 140.5 us | 3.42x | 3.33x | 2.14x |
| filled rrect 200x150 r24 | 6.94 ms | 6.92 ms | 6.46 ms | 1.20 ms | 875.7 us | 5.80x | 7.91x | 7.37x |
| rrect stroke 200x150 r24 w3 | 20.98 ms | 20.97 ms | 2.90 ms | 3.00 ms | 1.17 ms | 7.00x | 17.86x | 2.47x |
| filled circle r8 | 180.6 us | 168.7 us | 253.6 us | 121.6 us | 121.6 us | 1.48x | 1.39x | 2.09x |
| filled circle r100 | 8.17 ms | 8.15 ms | 8.07 ms | 3.00 ms | 1.54 ms | 2.72x | 5.28x | 5.23x |
| filled arc 270deg r60 | 6.44 ms | 6.43 ms | 2.64 ms | 1.73 ms | 804.2 us | 3.73x | 8.00x | 3.28x |
| arc 270deg r60 w4 | 5.51 ms | 5.50 ms | 3.28 ms | 4.62 ms | 1.07 ms | 1.19x | 5.13x | 3.06x |
| filled polygon star 10pt |  |  | 5.49 ms | 2.00 ms | 1.56 ms |  |  | 3.51x |
| filled polygon star 10pt evenodd |  |  | 5.51 ms | 2.04 ms | 1.60 ms |  |  | 3.44x |
| paint rrect 200x150 linear |  |  | 15.02 ms | 22.21 ms | 12.72 ms |  |  | 1.18x |
| paint rrect 200x150 radial |  |  | 26.38 ms | 30.26 ms | 21.54 ms |  |  | 1.22x |
| paint rrect 200x150 texture |  |  | 18.08 ms | 15.65 ms | 15.35 ms |  |  | 1.18x |
| paint rrect 200x150 radial focal |  |  | 26.37 ms | 40.62 ms | 31.54 ms |  |  | 0.84x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.78 ms | 17.33 ms | 17.01 ms |  |  | 1.69x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.28 ms | 23.41 ms | 13.48 ms |  |  | 1.21x |
| paint circle r100 linear alpha |  |  | 21.55 ms | 29.03 ms | 17.29 ms |  |  | 1.25x |
| paint rrect 24x24 linear |  |  | 804.1 us | 804.8 us | 735.8 us |  |  | 1.09x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.07 ms | 8.10 ms | 4.58 ms |  |  | 1.54x |
| paint stretch 32x32 to 200x150 nearest | 30.73 ms |  | 28.37 ms | 15.30 ms | 15.46 ms | 2.01x |  | 1.83x |
| paint stretch 32x32 to 200x150 bilinear | 1143.82 ms |  |  | 67.59 ms | 67.75 ms | 16.92x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1541.53 ms |  |  | 221.82 ms | 221.98 ms | 6.95x |  |  |
| filled path heart 2 cubics |  |  | 5.04 ms | 4.02 ms | 1.28 ms |  |  | 3.93x |
| filled path circle r100 2 arcs |  |  | 8.28 ms | 3.49 ms | 1.76 ms |  |  | 4.70x |
| filled path cloud 7 quads |  |  | 4.52 ms | 1.72 ms | 931.2 us |  |  | 4.85x |
| paint rrect 200x150 conic |  |  |  | 28.44 ms | 19.29 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.58 ms | 76.36 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 7.55 ms | 2.00 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 301.67 ms | 22.83 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 8.84 ms | 2.38 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.80 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.10 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.27 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.58 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.24 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.67 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.70 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.69 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.28 ms |  |  |  |

