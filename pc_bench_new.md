## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 604 ns | 112 ns | 5.41x |
| sram | point x1000 |  | 7962 ns | 2376 ns | 3.35x |
| sram | line vertical 40 |  | 76 ns | 18 ns | 4.35x |
| sram | line diagonal 300x40 |  | 1716 ns | 673 ns | 2.55x |
| sram | rectangle 200x40 |  | 255 ns | 60 ns | 4.25x |
| sram | filled rectangle 200x40 |  | 506 ns | 450 ns | 1.12x |
| sram | filled rectangle 200x40 alpha |  | 9087 ns | 2222 ns | 4.09x |
| sram | ellipse 120x40 |  | 1899 ns | 813 ns | 2.34x |
| sram | filled ellipse 120x40 |  | 1872 ns | 667 ns | 2.81x |
| sram | filled ellipse 120x40 alpha |  | 5820 ns | 1586 ns | 3.67x |
| sram | rounded rectangle 200x40 r20x4 |  | 1078 ns | 219 ns | 4.91x |
| sram | filled rounded rect 200x40 r20x4 |  | 1461 ns | 676 ns | 2.16x |
| sram | arc quarter 60x20 |  | 649 ns | 332 ns | 1.95x |
| sram | filled arc quarter 60x20 |  | 1032 ns | 382 ns | 2.70x |
| sram | polygon star 10pt small |  | 2201 ns | 432 ns | 5.10x |
| sram | filled polygon star 10pt small evenodd |  | 3339 ns | 1281 ns | 2.61x |
| sram | aa line w1 300x40 | aa | 21.0 us | 8314 ns | 2.53x |
| sram | aa line w1 300x40 | aa+cache | 21.0 us | 3974 ns | 5.28x |
| sram | aa line w3 short 20x6 | aa | 734 ns | 1011 ns | 0.73x |
| sram | aa line w3 short 20x6 | aa+cache | 714 ns | 998 ns | 0.71x |
| sram | aa polyline 32pt w3 round | aa | 43.7 us | 247.2 us | 0.18x |
| sram | aa polyline 32pt w3 round | aa+cache | 43.7 us | 55.4 us | 0.79x |
| sram | aa polygon star small w2 miter | aa | 11.0 us | 12.2 us | 0.90x |
| sram | aa polygon star small w2 miter | aa+cache | 11.0 us | 4752 ns | 2.31x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.9 us | 6901 ns | 2.88x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.8 us | 4045 ns | 4.89x |
| sram | aa arc 270deg r20 w4 | aa | 5027 ns | 11.1 us | 0.45x |
| sram | aa arc 270deg r20 w4 | aa+cache | 5017 ns | 3858 ns | 1.30x |
| sram | aa filled circle r8 | aa | 931 ns | 1216 ns | 0.77x |
| sram | aa filled circle r8 | aa+cache | 911 ns | 1206 ns | 0.76x |
| sram | aa filled rrect 200x40 r12 | aa | 9608 ns | 2780 ns | 3.46x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9563 ns | 2496 ns | 3.83x |
| sram | ega 4bpp point x1000 |  | 57.6 us | 32.0 us | 1.80x |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1410 ns | 10.40x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4651 ns | 1520 ns | 3.06x |
| sram | 1bpp point x1000 |  | 9251 ns | 3032 ns | 3.05x |
| sram | copy 565 to 565 64x40 |  | 206 ns | 100 ns | 2.06x |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 1673 ns | 14.97x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4150 ns | 4325 ns | 0.96x |
| sram | copy scroll 300x40 within |  | 305 ns | 170 ns | 1.80x |
| sram | text fon label |  | 4666 ns | 2542 ns | 1.84x |
| sram | text fon label | cached | 2847 ns | 1920 ns | 1.48x |
| sram | text vlw label |  | 46.4 us | 5110 ns | 9.09x |
| sram | text vlw label | cached | 3562 ns | 2796 ns | 1.27x |
| sram | text fon 3 lines |  | 38.8 us | 20.9 us | 1.86x |
| sram | text fon 3 lines | cached | 23.9 us | 15.8 us | 1.51x |
| sram | text vlw 3 lines |  | 460.4 us | 43.1 us | 10.68x |
| sram | text vlw 3 lines | cached | 28.4 us | 21.4 us | 1.33x |
| sram | text ttf label |  | 1.10 ms | 32.6 us | 33.85x |
| sram | text ttf label | cached | 3839 ns | 2990 ns | 1.28x |
| draw | point x1000 |  | 8798 ns | 2659 ns | 3.31x |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.64x |
| draw | line vertical 220 |  | 292 ns | 60 ns | 4.91x |
| draw | line diagonal 290x190 |  | 6056 ns | 1338 ns | 4.53x |
| draw | line short 20x6 |  | 276 ns | 95 ns | 2.90x |
| draw | line mostly offscreen |  | 6733 ns | 1372 ns | 4.91x |
| draw | rectangle 200x150 |  | 478 ns | 116 ns | 4.12x |
| draw | filled rectangle 200x150 |  | 1850 ns | 1654 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.34x |
| draw | filled rectangle 320x240 |  | 3015 ns | 1909 ns | 1.58x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 8603 ns | 3.97x |
| draw | ellipse 200x150 |  | 3775 ns | 2160 ns | 1.75x |
| draw | filled ellipse 200x150 |  | 7366 ns | 2644 ns | 2.79x |
| draw | filled ellipse 16x16 |  | 732 ns | 256 ns | 2.86x |
| draw | filled ellipse 200x150 clipped |  | 5097 ns | 1239 ns | 4.11x |
| draw | filled ellipse 200x150 alpha |  | 32.5 us | 7672 ns | 4.24x |
| draw | rounded rectangle 200x150 r24x18 |  | 1554 ns | 632 ns | 2.46x |
| draw | filled rounded rect 200x150 r24x18 |  | 5473 ns | 2465 ns | 2.22x |
| draw | arc quarter 100x75 |  | 1180 ns | 874 ns | 1.35x |
| draw | filled arc quarter 100x75 |  | 3775 ns | 1288 ns | 2.93x |
| draw | polygon star 10pt |  | 9736 ns | 1956 ns | 4.98x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6585 ns | 2.62x |
| draw | copy 565 to 565 64x40 |  | 216 ns | 113 ns | 1.91x |
| draw | copy 888 to 565 64x40 |  | 25.5 us | 1672 ns | 15.26x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4193 ns | 4404 ns | 0.95x |
| draw | copy scroll 300x200 within |  | 1944 ns | 1599 ns | 1.22x |
| text | text fon label |  | 4726 ns | 2521 ns | 1.87x |
| text | text fon label | cached | 2842 ns | 1876 ns | 1.51x |
| text | text vlw label |  | 46.6 us | 4932 ns | 9.44x |
| text | text vlw label | cached | 3588 ns | 2731 ns | 1.31x |
| text | text fon paragraph |  | 121.3 us | 62.9 us | 1.93x |
| text | text fon paragraph | cached | 75.8 us | 50.3 us | 1.51x |
| text | text vlw paragraph |  | 1.31 ms | 134.1 us | 9.80x |
| text | text vlw paragraph | cached | 92.6 us | 67.0 us | 1.38x |
| text | text fon paragraph alpha |  | 108.6 us | 93.8 us | 1.16x |
| text | text fon paragraph alpha | cached | 64.6 us | 79.7 us | 0.81x |
| text | text vlw paragraph alpha |  | 1.32 ms | 151.5 us | 8.69x |
| text | text vlw paragraph alpha | cached | 81.7 us | 79.4 us | 1.03x |
| text | text vlw paragraph clipped 100x60 |  | 1.21 ms | 77.2 us | 15.72x |
| text | text vlw paragraph clipped 100x60 | cached | 20.4 us | 18.9 us | 1.08x |
| text | text ttf label |  | 1.11 ms | 33.3 us | 33.49x |
| text | text ttf label | cached | 3905 ns | 3015 ns | 1.30x |
| text | text otf label |  | 63.6 us | 41.0 us | 1.55x |
| text | text otf label | cached | 3854 ns | 3038 ns | 1.27x |
| text | text ttf paragraph |  | 31.23 ms | 693.2 us | 45.04x |
| text | text ttf paragraph | cached | 84.2 us | 58.6 us | 1.44x |
| text | text otf paragraph |  | 1.66 ms | 1.13 ms | 1.47x |
| text | text otf paragraph | cached | 91.3 us | 96.5 us | 0.95x |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.28 ms | 565.6 us | 2.26x |
| dither | photo 160x120 to ega nearest |  |  | 386.9 us |  |
| dither | photo 160x120 to ega bayer |  |  | 1.40 ms |  |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 182.8 us |  |
| dither | photo 160x120 to 1bpp bayer |  |  | 147.2 us |  |
| dither | photo 160x120 to rgb565 bayer |  |  | 123.7 us |  |
| dither | linear rrect 200x150 rgb565 plain |  |  | 78.9 us |  |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 152.2 us |  |
| dither | linear rrect 200x150 1bpp bayer |  |  | 190.1 us |  |
| dither | linear rrect 200x150 ega bayer |  |  | 697.0 us |  |
| dither | color rrect 200x150 ega bayer |  |  | 208.1 us |  |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns | 436 ns | 1.02x |
| fmt | 1bpp filled ellipse 200x150 |  | 6353 ns | 2361 ns | 2.69x |
| fmt | 1bpp text fon paragraph |  | 226.4 us | 105.3 us | 2.15x |
| fmt | 1bpp line diagonal 290x190 |  | 5852 ns | 2120 ns | 2.76x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.3 us | 3655 ns | 9.38x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.3 us | 4248 ns | 7.85x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7247 ns | 1020 ns | 7.10x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4248 ns | 2.52x |
| pixel | bitmap fill 320x240 |  | 3010 ns | 1910 ns | 1.58x |
| pixel | bitmap clear 320x240 |  | 1990 ns | 2033 ns | 0.98x |
| gfx3 | text ttf outlines |  |  | 960.4 us |  |
| gfx3 | text ttf outlines | cached |  | 699.9 us |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 863.2 us |  |
| gfx3 | text ttf text_edges | cached |  | 2.98 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 1.61 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 53.7 us |  |
| gfx3 | text fon paragraph no wrap | cached |  | 45.2 us |  |
| gfx3 | text vlw wrapped at words |  |  | 139.4 us |  |
| gfx3 | text vlw wrapped at words | cached |  | 67.7 us |  |
| gfx3 | text vlw wrapped centered |  |  | 171.3 us |  |
| gfx3 | text vlw wrapped centered | cached |  | 72.4 us |  |
| gfx3 | text vlw wrapped r90 |  |  | 140.7 us |  |
| gfx3 | text vlw wrapped r90 | cached |  | 63.3 us |  |
| gfx3 | text fon resized 13 to 18 |  |  | 941.0 us |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 112.9 us |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 364.5 us |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 59.2 us |  |
| gfx3 | text vlw gradient |  |  | 475.8 us |  |
| gfx3 | text vlw gradient | cached |  | 492.9 us |  |
| gfx3 | arc 270deg 200x150 |  |  | 2127 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2721 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1467 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5275 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4220 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6731 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3589 ns |  |
| gfx3 | math isqrt x1024 |  |  | 34.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 294 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1992 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1229 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2039 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1483 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5683 ns |  |
| aa | line w1 290x190 | aa | 88.0 us | 12.5 us | 7.02x |
| aa | line w1 290x190 | aa+cache | 89.9 us | 9093 ns | 9.89x |
| aa | line w1 290x190 | canvas | 15.6 us |  |  |
| aa | line w5 290x190 | aa | 98.0 us | 16.1 us | 6.08x |
| aa | line w5 290x190 | aa+cache | 96.5 us | 15.5 us | 6.21x |
| aa | line w5 290x190 | canvas | 20.3 us |  |  |
| aa | line w3 short 20x6 | aa | 758 ns | 1014 ns | 0.75x |
| aa | line w3 short 20x6 | aa+cache | 724 ns | 1006 ns | 0.72x |
| aa | line w3 short 20x6 | canvas | 1915 ns |  |  |
| aa | polyline 32pt w3 round | aa | 132.7 us | 596.5 us | 0.22x |
| aa | polyline 32pt w3 round | aa+cache | 135.3 us | 139.3 us | 0.97x |
| aa | polyline 32pt w3 round | canvas | 1.08 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 135.5 us | 307.7 us | 0.44x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 131.4 us | 42.2 us | 3.11x |
| aa | graph 101pt w4 bevel alpha | canvas | 86.7 us |  |  |
| aa | graph tail 5pt clipped | aa | 1746 ns | 1247 ns | 1.40x |
| aa | graph tail 5pt clipped | aa+cache | 1731 ns | 1237 ns | 1.40x |
| aa | graph tail 5pt clipped | canvas | 2675 ns |  |  |
| aa | polygon star w2 miter | aa | 52.8 us | 55.9 us | 0.94x |
| aa | polygon star w2 miter | aa+cache | 52.4 us | 21.3 us | 2.46x |
| aa | polygon star w2 miter | canvas | 67.0 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1625 ns | 1476 ns | 1.10x |
| aa | filled rrect 24x24 r6 | aa+cache | 1574 ns | 1469 ns | 1.07x |
| aa | filled rrect 24x24 r6 | canvas | 1535 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 23.1 us | 11.0 us | 2.10x |
| aa | filled rrect 200x150 r24 | aa+cache | 23.2 us | 7692 ns | 3.02x |
| aa | filled rrect 200x150 r24 | canvas | 7040 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 70.2 us | 29.1 us | 2.42x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 70.4 us | 12.1 us | 5.80x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  |
| aa | filled circle r8 | aa | 942 ns | 1223 ns | 0.77x |
| aa | filled circle r8 | aa+cache | 935 ns | 1210 ns | 0.77x |
| aa | filled circle r8 | canvas | 1676 ns |  |  |
| aa | filled circle r100 | aa | 60.4 us | 29.1 us | 2.08x |
| aa | filled circle r100 | aa+cache | 60.3 us | 14.7 us | 4.11x |
| aa | filled circle r100 | canvas | 19.4 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.9 us | 17.2 us | 2.38x |
| aa | filled arc 270deg r60 | aa+cache | 40.7 us | 8444 ns | 4.82x |
| aa | filled arc 270deg r60 | canvas | 10.2 us |  |  |
| aa | arc 270deg r60 w4 | aa | 27.7 us | 46.0 us | 0.60x |
| aa | arc 270deg r60 w4 | aa+cache | 27.4 us | 10.9 us | 2.50x |
| aa | arc 270deg r60 w4 | canvas | 23.4 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.4 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.8 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 310.2 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 323.7 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 361.3 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 318.7 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 448.4 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 310.5 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 384.3 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 9149 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 99.7 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 423.4 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.36 ms | 367.7 us | 6.42x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.27 ms | 1.17 ms | 6.23x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 453.5 us | 100.2 us | 4.53x |
| aa | filled path heart 2 cubics | canvas | 20.6 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.2 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.4 us |  |  |
| aa | filled polygon star 10pt | aa |  | 18.0 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.4 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 18.2 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 17.4 us |  |
| aa | paint rrect 200x150 linear | aa |  | 160.1 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 77.2 us |  |
| aa | paint rrect 200x150 radial | aa |  | 306.3 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 213.4 us |  |
| aa | paint rrect 200x150 texture | aa |  | 91.7 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 87.5 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 625.0 us |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 524.0 us |  |
| aa | paint rrect 200x150 conic | aa |  | 245.1 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 152.2 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 488.5 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 477.0 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 142.3 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 139.4 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 188.4 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 94.4 us |  |
| aa | paint circle r100 linear alpha | aa |  | 209.1 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 112.2 us |  |
| aa | paint rrect 24x24 linear | aa |  | 15.1 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.5 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 67.7 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 40.9 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 102.8 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.15 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 370.1 us |  |
| aa | stroke circle r100 w3 | aa |  | 78.0 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.9 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.23 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 346.2 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 114.8 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.3 us |  |
| aa | filled path heart 2 cubics | aa |  | 33.9 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 29.2 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 16.0 us |  |
| aa | filled path cloud 7 quads | aa |  | 15.2 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8800 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.1 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 24.6 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.3 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.8 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9326 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.4 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.2 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.3 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9698 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.0 us | 89.9 us | 15.6 us | 12.5 us | 9093 ns | 7.02x | 9.89x | 1.72x |
| line w5 290x190 | 98.0 us | 96.5 us | 20.3 us | 16.1 us | 15.5 us | 6.08x | 6.21x | 1.31x |
| line w3 short 20x6 | 758 ns | 724 ns | 1915 ns | 1014 ns | 1006 ns | 0.75x | 0.72x | 1.90x |
| polyline 32pt w3 round | 132.7 us | 135.3 us | 1.08 ms | 596.5 us | 139.3 us | 0.22x | 0.97x | 7.78x |
| graph 101pt w4 bevel alpha | 135.5 us | 131.4 us | 86.7 us | 307.7 us | 42.2 us | 0.44x | 3.11x | 2.05x |
| graph tail 5pt clipped | 1746 ns | 1731 ns | 2675 ns | 1247 ns | 1237 ns | 1.40x | 1.40x | 2.16x |
| polygon star w2 miter | 52.8 us | 52.4 us | 67.0 us | 55.9 us | 21.3 us | 0.94x | 2.46x | 3.14x |
| filled rrect 24x24 r6 | 1625 ns | 1574 ns | 1535 ns | 1476 ns | 1469 ns | 1.10x | 1.07x | 1.04x |
| filled rrect 200x150 r24 | 23.1 us | 23.2 us | 7040 ns | 11.0 us | 7692 ns | 2.10x | 3.02x | 0.92x |
| rrect stroke 200x150 r24 w3 | 70.2 us | 70.4 us | 23.6 us | 29.1 us | 12.1 us | 2.42x | 5.80x | 1.95x |
| filled circle r8 | 942 ns | 935 ns | 1676 ns | 1223 ns | 1210 ns | 0.77x | 0.77x | 1.39x |
| filled circle r100 | 60.4 us | 60.3 us | 19.4 us | 29.1 us | 14.7 us | 2.08x | 4.11x | 1.32x |
| filled arc 270deg r60 | 40.9 us | 40.7 us | 10.2 us | 17.2 us | 8444 ns | 2.38x | 4.82x | 1.21x |
| arc 270deg r60 w4 | 27.7 us | 27.4 us | 23.4 us | 46.0 us | 10.9 us | 0.60x | 2.50x | 2.14x |
| filled polygon star 10pt |  |  | 26.4 us | 18.0 us | 16.4 us |  |  | 1.61x |
| filled polygon star 10pt evenodd |  |  | 26.8 us | 18.2 us | 17.4 us |  |  | 1.54x |
| paint rrect 200x150 linear |  |  | 310.2 us | 160.1 us | 77.2 us |  |  | 4.02x |
| paint rrect 200x150 radial |  |  | 323.7 us | 306.3 us | 213.4 us |  |  | 1.52x |
| paint rrect 200x150 texture |  |  | 361.3 us | 91.7 us | 87.5 us |  |  | 4.13x |
| paint rrect 200x150 radial focal |  |  | 318.7 us | 625.0 us | 524.0 us |  |  | 0.61x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 448.4 us | 142.3 us | 139.4 us |  |  | 3.22x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 310.5 us | 188.4 us | 94.4 us |  |  | 3.29x |
| paint circle r100 linear alpha |  |  | 384.3 us | 209.1 us | 112.2 us |  |  | 3.43x |
| paint rrect 24x24 linear |  |  | 9149 ns | 15.1 us | 14.5 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 99.7 us | 67.7 us | 40.9 us |  |  | 2.44x |
| paint stretch 32x32 to 200x150 nearest | 453.5 us |  | 423.4 us | 100.2 us | 102.8 us | 4.53x |  | 4.12x |
| paint stretch 32x32 to 200x150 bilinear | 2.36 ms |  |  | 367.7 us | 370.1 us | 6.42x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.27 ms |  |  | 1.17 ms | 1.15 ms | 6.23x |  |  |
| filled path heart 2 cubics |  |  | 20.6 us | 33.9 us | 12.1 us |  |  | 1.70x |
| filled path circle r100 2 arcs |  |  | 20.2 us | 29.2 us | 16.0 us |  |  | 1.27x |
| filled path cloud 7 quads |  |  | 11.4 us | 15.2 us | 8800 ns |  |  | 1.29x |
| paint rrect 200x150 conic |  |  |  | 245.1 us | 152.2 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 488.5 us | 477.0 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 78.0 us | 20.9 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.23 ms | 346.2 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 114.8 us | 24.3 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.1 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 24.6 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.3 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.8 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9326 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.4 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.3 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9698 ns |  |  |  |
