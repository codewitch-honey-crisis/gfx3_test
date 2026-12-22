## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x |
| sram | line vertical 40 |  | 3998 ns | 3042 ns | 1.31x |
| sram | line diagonal 300x40 |  | 65.0 us | 49.4 us | 1.32x |
| sram | rectangle 200x40 |  | 12.9 us | 8261 ns | 1.56x |
| sram | filled rectangle 200x40 |  | 38.5 us | 38.6 us | 1.00x |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x |
| sram | ellipse 120x40 |  | 110.3 us | 67.4 us | 1.64x |
| sram | filled ellipse 120x40 |  | 88.3 us | 61.1 us | 1.45x |
| sram | filled ellipse 120x40 alpha |  | 560.2 us | 369.8 us | 1.52x |
| sram | rounded rectangle 200x40 r20x4 |  | 93.7 us | 20.6 us | 4.55x |
| sram | filled rounded rect 200x40 r20x4 |  | 98.5 us | 62.0 us | 1.59x |
| sram | arc quarter 60x20 |  | 55.9 us | 31.9 us | 1.75x |
| sram | filled arc quarter 60x20 |  | 48.3 us | 30.1 us | 1.60x |
| sram | polygon star 10pt small |  | 83.9 us | 45.4 us | 1.85x |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 121.1 us | 1.90x |
| sram | aa line w1 300x40 | aa | 2.91 ms | 832.2 us | 3.50x |
| sram | aa line w1 300x40 | aa+cache | 2.90 ms | 466.5 us | 6.22x |
| sram | aa line w3 short 20x6 | aa | 127.5 us | 108.8 us | 1.17x |
| sram | aa line w3 short 20x6 | aa+cache | 115.5 us | 108.7 us | 1.06x |
| sram | aa polyline 32pt w3 round | aa | 5.17 ms | 21.86 ms | 0.24x |
| sram | aa polyline 32pt w3 round | aa+cache | 5.16 ms | 3.35 ms | 1.54x |
| sram | aa polygon star small w2 miter | aa | 1.28 ms | 1.21 ms | 1.05x |
| sram | aa polygon star small w2 miter | aa+cache | 1.27 ms | 530.1 us | 2.39x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.13 ms | 757.7 us | 8.09x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.12 ms | 419.6 us | 14.59x |
| sram | aa arc 270deg r20 w4 | aa | 1.20 ms | 1.19 ms | 1.00x |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.18 ms | 438.7 us | 2.70x |
| sram | aa filled circle r8 | aa | 180.6 us | 119.9 us | 1.51x |
| sram | aa filled circle r8 | aa+cache | 168.7 us | 121.9 us | 1.38x |
| sram | aa filled rrect 200x40 r12 | aa | 2.38 ms | 298.3 us | 7.99x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.37 ms | 282.5 us | 8.40x |
| sram | ega 4bpp point x1000 |  | 3.58 ms | 3.58 ms | 1.00x |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 148.9 us | 6.55x |
| sram | ega 4bpp filled ellipse 120x40 |  | 328.2 us | 179.3 us | 1.83x |
| sram | 1bpp point x1000 |  | 335.1 us | 213.5 us | 1.57x |
| sram | copy 565 to 565 64x40 |  | 30.0 us | 22.4 us | 1.34x |
| sram | copy 888 to 565 64x40 |  | 1.57 ms | 279.7 us | 5.63x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 503.0 us | 468.2 us | 1.07x |
| sram | copy scroll 300x40 within |  | 79.2 us | 71.7 us | 1.11x |
| sram | text fon label |  | 494.9 us | 306.7 us | 1.61x |
| sram | text fon label | cached | 207.8 us | 227.7 us | 0.91x |
| sram | text vlw label |  | 4.41 ms | 640.6 us | 6.88x |
| sram | text vlw label | cached | 288.0 us | 287.1 us | 1.00x |
| sram | text fon 3 lines |  | 3.94 ms | 2.43 ms | 1.62x |
| sram | text fon 3 lines | cached | 1.70 ms | 1.81 ms | 0.94x |
| sram | text vlw 3 lines |  | 43.91 ms | 5.45 ms | 8.06x |
| sram | text vlw 3 lines | cached | 2.26 ms | 2.15 ms | 1.05x |
| sram | text ttf label |  | 117.39 ms | 6.17 ms | 19.01x |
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
| draw | filled rectangle 200x150 alpha |  | 3.84 ms | 2.58 ms | 1.48x |
| draw | ellipse 200x150 |  | 219.5 us | 230.4 us | 0.95x |
| draw | filled ellipse 200x150 |  | 341.6 us | 257.3 us | 1.33x |
| draw | filled ellipse 16x16 |  | 26.5 us | 17.4 us | 1.52x |
| draw | filled ellipse 200x150 clipped |  | 215.0 us | 114.1 us | 1.88x |
| draw | filled ellipse 200x150 alpha |  | 3.25 ms | 2.16 ms | 1.50x |
| draw | rounded rectangle 200x150 r24x18 |  | 128.7 us | 69.7 us | 1.85x |
| draw | filled rounded rect 200x150 r24x18 |  | 291.5 us | 231.2 us | 1.26x |
| draw | arc quarter 100x75 |  | 95.5 us | 101.2 us | 0.94x |
| draw | filled arc quarter 100x75 |  | 160.2 us | 111.0 us | 1.44x |
| draw | polygon star 10pt |  | 368.2 us | 213.3 us | 1.73x |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 644.6 us | 1.85x |
| draw | copy 565 to 565 64x40 |  | 30.0 us | 22.4 us | 1.34x |
| draw | copy 888 to 565 64x40 |  | 1.57 ms | 279.7 us | 5.63x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 503.0 us | 468.2 us | 1.07x |
| draw | copy scroll 300x200 within |  | 392.0 us | 351.7 us | 1.11x |
| text | text fon label |  | 494.9 us | 306.6 us | 1.61x |
| text | text fon label | cached | 207.8 us | 227.8 us | 0.91x |
| text | text vlw label |  | 4.41 ms | 640.6 us | 6.88x |
| text | text vlw label | cached | 288.0 us | 287.0 us | 1.00x |
| text | text fon paragraph |  | 11.99 ms | 7.43 ms | 1.61x |
| text | text fon paragraph | cached | 5.24 ms | 5.53 ms | 0.95x |
| text | text vlw paragraph |  | 122.64 ms | 16.49 ms | 7.44x |
| text | text vlw paragraph | cached | 7.22 ms | 6.56 ms | 1.10x |
| text | text fon paragraph alpha |  | 12.96 ms | 10.23 ms | 1.27x |
| text | text fon paragraph alpha | cached | 6.21 ms | 8.32 ms | 0.75x |
| text | text vlw paragraph alpha |  | 123.48 ms | 17.66 ms | 6.99x |
| text | text vlw paragraph alpha | cached | 8.06 ms | 7.69 ms | 1.05x |
| text | text vlw paragraph clipped 100x60 |  | 117.36 ms | 10.01 ms | 11.73x |
| text | text vlw paragraph clipped 100x60 | cached | 1.90 ms | 1.98 ms | 0.96x |
| text | text ttf label |  | 117.41 ms | 6.19 ms | 18.98x |
| text | text ttf label | cached | 330.3 us | 315.0 us | 1.05x |
| text | text otf label |  | 8.71 ms | 7.33 ms | 1.19x |
| text | text otf label | cached | 327.3 us | 322.5 us | 1.01x |
| text | text ttf paragraph |  | 3250.35 ms | 105.97 ms | 30.67x |
| text | text ttf paragraph | cached | 6.98 ms | 5.70 ms | 1.23x |
| text | text otf paragraph |  | 188.90 ms | 155.24 ms | 1.22x |
| text | text otf paragraph | cached | 7.55 ms | 10.28 ms | 0.73x |
| dither | photo 160x120 to ega floyd-steinberg |  | 87.81 ms | 52.58 ms | 1.67x |
| dither | photo 160x120 to ega nearest |  |  | 40.98 ms |  |
| dither | photo 160x120 to ega bayer |  |  | 99.95 ms |  |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 21.23 ms |  |
| dither | photo 160x120 to 1bpp bayer |  |  | 19.13 ms |  |
| dither | photo 160x120 to rgb565 bayer |  |  | 14.75 ms |  |
| dither | linear rrect 200x150 rgb565 plain |  |  | 12.39 ms |  |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 18.47 ms |  |
| dither | linear rrect 200x150 1bpp bayer |  |  | 25.23 ms |  |
| dither | linear rrect 200x150 ega bayer |  |  | 54.21 ms |  |
| dither | color rrect 200x150 ega bayer |  |  | 22.90 ms |  |
| fmt | 1bpp filled rectangle 200x150 |  | 66.6 us | 64.6 us | 1.03x |
| fmt | 1bpp filled ellipse 200x150 |  | 295.5 us | 228.1 us | 1.30x |
| fmt | 1bpp text fon paragraph |  | 20.09 ms | 9.59 ms | 2.09x |
| fmt | 1bpp line diagonal 290x190 |  | 229.7 us | 163.1 us | 1.41x |
| fmt | rgb888 filled rectangle 200x150 |  | 5.98 ms | 338.6 us | 17.65x |
| fmt | rgb888 filled ellipse 200x150 |  | 4.82 ms | 459.6 us | 10.48x |
| pixel | convert rgb888 to rgb565 x1024 |  | 197.2 us | 90.1 us | 2.19x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 453.0 us | 315.9 us | 1.43x |
| pixel | bitmap fill 320x240 |  | 349.6 us | 322.1 us | 1.09x |
| pixel | bitmap clear 320x240 |  | 251.2 us | 252.2 us | 1.00x |
| gfx3 | text ttf outlines |  |  | 116.67 ms |  |
| gfx3 | text ttf outlines | cached |  | 94.03 ms |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 126.49 ms |  |
| gfx3 | text ttf text_edges | cached |  | 230.81 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 79.14 ms |  |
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
| gfx3 | text vlw resized 16 to 12 |  |  | 41.76 ms |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 5.81 ms |  |
| gfx3 | text vlw gradient |  |  | 41.04 ms |  |
| gfx3 | text vlw gradient | cached |  | 46.59 ms |  |
| gfx3 | arc 270deg 200x150 |  |  | 234.5 us |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 249.2 us |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 121.4 us |  |
| gfx3 | polyline zigzag 32pt |  |  | 664.6 us |  |
| gfx3 | polygon star 10pt alpha |  |  | 424.0 us |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 640.5 us |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 293.0 us |  |
| gfx3 | math isqrt x1024 |  |  | 725.4 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.2 us |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 588.8 us |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 72.9 us |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 719.0 us |  |
| gfx3 | math sin_deg x1024 |  |  | 129.2 us |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.1 us |  |
| aa | line w1 290x190 | aa | 12.37 ms | 1.31 ms | 9.47x |
| aa | line w1 290x190 | aa+cache | 12.36 ms | 1.09 ms | 11.32x |
| aa | line w1 290x190 | canvas | 2.19 ms |  |  |
| aa | line w5 290x190 | aa | 13.01 ms | 1.64 ms | 7.95x |
| aa | line w5 290x190 | aa+cache | 13.00 ms | 1.48 ms | 8.77x |
| aa | line w5 290x190 | canvas | 2.73 ms |  |  |
| aa | line w3 short 20x6 | aa | 127.5 us | 124.3 us | 1.03x |
| aa | line w3 short 20x6 | aa+cache | 115.6 us | 139.8 us | 0.83x |
| aa | line w3 short 20x6 | canvas | 516.9 us |  |  |
| aa | polyline 32pt w3 round | aa | 14.20 ms | 53.22 ms | 0.27x |
| aa | polyline 32pt w3 round | aa+cache | 14.19 ms | 9.09 ms | 1.56x |
| aa | polyline 32pt w3 round | canvas | 79.57 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.72 ms | 15.51 ms | 0.82x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.71 ms | 2.94 ms | 4.32x |
| aa | graph 101pt w4 bevel alpha | canvas | 8.77 ms |  |  |
| aa | graph tail 5pt clipped | aa | 237.7 us | 142.0 us | 1.67x |
| aa | graph tail 5pt clipped | aa+cache | 223.3 us | 143.1 us | 1.56x |
| aa | graph tail 5pt clipped | canvas | 571.3 us |  |  |
| aa | polygon star w2 miter | aa | 5.47 ms | 5.18 ms | 1.06x |
| aa | polygon star w2 miter | aa+cache | 5.46 ms | 2.19 ms | 2.50x |
| aa | polygon star w2 miter | canvas | 8.69 ms |  |  |
| aa | filled rrect 24x24 r6 | aa | 480.1 us | 135.7 us | 3.54x |
| aa | filled rrect 24x24 r6 | aa+cache | 468.3 us | 135.7 us | 3.45x |
| aa | filled rrect 24x24 r6 | canvas | 313.0 us |  |  |
| aa | filled rrect 200x150 r24 | aa | 6.94 ms | 1.15 ms | 6.05x |
| aa | filled rrect 200x150 r24 | aa+cache | 6.92 ms | 848.6 us | 8.16x |
| aa | filled rrect 200x150 r24 | canvas | 6.50 ms |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 20.98 ms | 3.00 ms | 6.99x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 20.97 ms | 1.20 ms | 17.49x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.96 ms |  |  |
| aa | filled circle r8 | aa | 180.6 us | 119.8 us | 1.51x |
| aa | filled circle r8 | aa+cache | 168.7 us | 119.8 us | 1.41x |
| aa | filled circle r8 | canvas | 260.5 us |  |  |
| aa | filled circle r100 | aa | 8.17 ms | 2.97 ms | 2.75x |
| aa | filled circle r100 | aa+cache | 8.15 ms | 1.53 ms | 5.32x |
| aa | filled circle r100 | canvas | 8.10 ms |  |  |
| aa | filled arc 270deg r60 | aa | 6.44 ms | 1.65 ms | 3.89x |
| aa | filled arc 270deg r60 | aa+cache | 6.43 ms | 796.6 us | 8.07x |
| aa | filled arc 270deg r60 | canvas | 2.66 ms |  |  |
| aa | arc 270deg r60 w4 | aa | 5.51 ms | 4.57 ms | 1.20x |
| aa | arc 270deg r60 w4 | aa+cache | 5.50 ms | 1.08 ms | 5.10x |
| aa | arc 270deg r60 w4 | canvas | 3.24 ms |  |  |
| aa | filled polygon star 10pt | canvas | 5.49 ms |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.51 ms |  |  |
| aa | paint rrect 200x150 linear | canvas | 15.09 ms |  |  |
| aa | paint rrect 200x150 radial | canvas | 26.48 ms |  |  |
| aa | paint rrect 200x150 texture | canvas | 18.12 ms |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 26.46 ms |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 28.80 ms |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 16.33 ms |  |  |
| aa | paint circle r100 linear alpha | canvas | 21.59 ms |  |  |
| aa | paint rrect 24x24 linear | canvas | 853.3 us |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 7.03 ms |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 28.38 ms |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1143.82 ms | 67.56 ms | 16.93x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1541.53 ms | 221.79 ms | 6.95x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.73 ms | 15.27 ms | 2.01x |
| aa | filled path heart 2 cubics | canvas | 5.05 ms |  |  |
| aa | filled path circle r100 2 arcs | canvas | 8.28 ms |  |  |
| aa | filled path cloud 7 quads | canvas | 4.51 ms |  |  |
| aa | filled polygon star 10pt | aa |  | 1.98 ms |  |
| aa | filled polygon star 10pt | aa+cache |  | 1.56 ms |  |
| aa | filled polygon star 10pt evenodd | aa |  | 2.01 ms |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.61 ms |  |
| aa | paint rrect 200x150 linear | aa |  | 22.01 ms |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.40 ms |  |
| aa | paint rrect 200x150 radial | aa |  | 30.08 ms |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.35 ms |  |
| aa | paint rrect 200x150 texture | aa |  | 15.60 ms |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.29 ms |  |
| aa | paint rrect 200x150 radial focal | aa |  | 40.45 ms |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 31.30 ms |  |
| aa | paint rrect 200x150 conic | aa |  | 28.22 ms |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 19.04 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.53 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.29 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.28 ms |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 16.96 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 23.22 ms |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 13.15 ms |  |
| aa | paint circle r100 linear alpha | aa |  | 28.74 ms |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 16.81 ms |  |
| aa | paint rrect 24x24 linear | aa |  | 790.3 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 636.5 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 7.90 ms |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 4.43 ms |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.42 ms |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 221.95 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.71 ms |  |
| aa | stroke circle r100 w3 | aa |  | 7.45 ms |  |
| aa | stroke circle r100 w3 | aa+cache |  | 2.00 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 284.80 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.85 ms |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 8.62 ms |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.36 ms |  |
| aa | filled path heart 2 cubics | aa |  | 4.01 ms |  |
| aa | filled path heart 2 cubics | aa+cache |  | 1.28 ms |  |
| aa | filled path circle r100 2 arcs | aa |  | 3.46 ms |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.84 ms |  |
| aa | filled path cloud 7 quads | aa |  | 1.74 ms |  |
| aa | filled path cloud 7 quads | aa+cache |  | 947.5 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.78 ms |  |
| aa | filled circle r100 alpha | aa+cache |  | 4.09 ms |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.30 ms |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.59 ms |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.15 ms |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.66 ms |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.71 ms |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.70 ms |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.22 ms |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.19 ms | 1.31 ms | 1.09 ms | 9.47x | 11.32x | 2.01x |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.73 ms | 1.64 ms | 1.48 ms | 7.95x | 8.77x | 1.84x |
| line w3 short 20x6 | 127.5 us | 115.6 us | 516.9 us | 124.3 us | 139.8 us | 1.03x | 0.83x | 3.70x |
| polyline 32pt w3 round | 14.20 ms | 14.19 ms | 79.57 ms | 53.22 ms | 9.09 ms | 0.27x | 1.56x | 8.76x |
| graph 101pt w4 bevel alpha | 12.72 ms | 12.71 ms | 8.77 ms | 15.51 ms | 2.94 ms | 0.82x | 4.32x | 2.98x |
| graph tail 5pt clipped | 237.7 us | 223.3 us | 571.3 us | 142.0 us | 143.1 us | 1.67x | 1.56x | 3.99x |
| polygon star w2 miter | 5.47 ms | 5.46 ms | 8.69 ms | 5.18 ms | 2.19 ms | 1.06x | 2.50x | 3.98x |
| filled rrect 24x24 r6 | 480.1 us | 468.3 us | 313.0 us | 135.7 us | 135.7 us | 3.54x | 3.45x | 2.31x |
| filled rrect 200x150 r24 | 6.94 ms | 6.92 ms | 6.50 ms | 1.15 ms | 848.6 us | 6.05x | 8.16x | 7.66x |
| rrect stroke 200x150 r24 w3 | 20.98 ms | 20.97 ms | 2.96 ms | 3.00 ms | 1.20 ms | 6.99x | 17.49x | 2.47x |
| filled circle r8 | 180.6 us | 168.7 us | 260.5 us | 119.8 us | 119.8 us | 1.51x | 1.41x | 2.17x |
| filled circle r100 | 8.17 ms | 8.15 ms | 8.10 ms | 2.97 ms | 1.53 ms | 2.75x | 5.32x | 5.28x |
| filled arc 270deg r60 | 6.44 ms | 6.43 ms | 2.66 ms | 1.65 ms | 796.6 us | 3.89x | 8.07x | 3.34x |
| arc 270deg r60 w4 | 5.51 ms | 5.50 ms | 3.24 ms | 4.57 ms | 1.08 ms | 1.20x | 5.10x | 3.01x |
| filled polygon star 10pt |  |  | 5.49 ms | 1.98 ms | 1.56 ms |  |  | 3.51x |
| filled polygon star 10pt evenodd |  |  | 5.51 ms | 2.01 ms | 1.61 ms |  |  | 3.43x |
| paint rrect 200x150 linear |  |  | 15.09 ms | 22.01 ms | 12.40 ms |  |  | 1.22x |
| paint rrect 200x150 radial |  |  | 26.48 ms | 30.08 ms | 21.35 ms |  |  | 1.24x |
| paint rrect 200x150 texture |  |  | 18.12 ms | 15.60 ms | 15.29 ms |  |  | 1.18x |
| paint rrect 200x150 radial focal |  |  | 26.46 ms | 40.45 ms | 31.30 ms |  |  | 0.85x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.80 ms | 17.28 ms | 16.96 ms |  |  | 1.70x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.33 ms | 23.22 ms | 13.15 ms |  |  | 1.24x |
| paint circle r100 linear alpha |  |  | 21.59 ms | 28.74 ms | 16.81 ms |  |  | 1.28x |
| paint rrect 24x24 linear |  |  | 853.3 us | 790.3 us | 636.5 us |  |  | 1.34x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.03 ms | 7.90 ms | 4.43 ms |  |  | 1.59x |
| paint stretch 32x32 to 200x150 nearest | 30.73 ms |  | 28.38 ms | 15.27 ms | 15.42 ms | 2.01x |  | 1.84x |
| paint stretch 32x32 to 200x150 bilinear | 1143.82 ms |  |  | 67.56 ms | 67.71 ms | 16.93x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1541.53 ms |  |  | 221.79 ms | 221.95 ms | 6.95x |  |  |
| filled path heart 2 cubics |  |  | 5.05 ms | 4.01 ms | 1.28 ms |  |  | 3.96x |
| filled path circle r100 2 arcs |  |  | 8.28 ms | 3.46 ms | 1.84 ms |  |  | 4.50x |
| filled path cloud 7 quads |  |  | 4.51 ms | 1.74 ms | 947.5 us |  |  | 4.77x |
| paint rrect 200x150 conic |  |  |  | 28.22 ms | 19.04 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.53 ms | 76.29 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 7.45 ms | 2.00 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 284.80 ms | 22.85 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 8.62 ms | 2.36 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.78 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.09 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.30 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.59 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.15 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.66 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.71 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.70 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.22 ms |  |  |  |

