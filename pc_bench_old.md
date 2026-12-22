## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 606 ns | 112 ns | 5.43x |
| sram | point x1000 |  | 7986 ns | 2405 ns | 3.32x |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.39x |
| sram | line diagonal 300x40 |  | 1712 ns | 668 ns | 2.56x |
| sram | rectangle 200x40 |  | 256 ns | 59 ns | 4.34x |
| sram | filled rectangle 200x40 |  | 507 ns | 440 ns | 1.15x |
| sram | filled rectangle 200x40 alpha |  | 9088 ns | 2199 ns | 4.13x |
| sram | ellipse 120x40 |  | 1910 ns | 800 ns | 2.39x |
| sram | filled ellipse 120x40 |  | 1868 ns | 663 ns | 2.82x |
| sram | filled ellipse 120x40 alpha |  | 5871 ns | 1579 ns | 3.72x |
| sram | rounded rectangle 200x40 r20x4 |  | 1081 ns | 219 ns | 4.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 1457 ns | 664 ns | 2.19x |
| sram | arc quarter 60x20 |  | 652 ns | 332 ns | 1.96x |
| sram | filled arc quarter 60x20 |  | 1031 ns | 374 ns | 2.75x |
| sram | polygon star 10pt small |  | 2194 ns | 445 ns | 4.93x |
| sram | filled polygon star 10pt small evenodd |  | 3352 ns | 1260 ns | 2.66x |
| sram | aa line w1 300x40 | aa | 21.0 us | 8272 ns | 2.53x |
| sram | aa line w1 300x40 | aa+cache | 20.9 us | 3919 ns | 5.34x |
| sram | aa line w3 short 20x6 | aa | 738 ns | 999 ns | 0.74x |
| sram | aa line w3 short 20x6 | aa+cache | 709 ns | 1000 ns | 0.71x |
| sram | aa polyline 32pt w3 round | aa | 43.4 us | 245.3 us | 0.18x |
| sram | aa polyline 32pt w3 round | aa+cache | 43.5 us | 53.9 us | 0.81x |
| sram | aa polygon star small w2 miter | aa | 11.1 us | 12.4 us | 0.90x |
| sram | aa polygon star small w2 miter | aa+cache | 11.0 us | 4808 ns | 2.29x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.8 us | 6928 ns | 2.86x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.7 us | 4013 ns | 4.91x |
| sram | aa arc 270deg r20 w4 | aa | 5066 ns | 11.0 us | 0.46x |
| sram | aa arc 270deg r20 w4 | aa+cache | 5043 ns | 3812 ns | 1.32x |
| sram | aa filled circle r8 | aa | 937 ns | 1196 ns | 0.78x |
| sram | aa filled circle r8 | aa+cache | 917 ns | 1204 ns | 0.76x |
| sram | aa filled rrect 200x40 r12 | aa | 9601 ns | 2729 ns | 3.52x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9539 ns | 2480 ns | 3.85x |
| sram | ega 4bpp point x1000 |  | 57.2 us | 31.9 us | 1.79x |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1408 ns | 10.45x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4649 ns | 1517 ns | 3.06x |
| sram | 1bpp point x1000 |  | 9297 ns | 3018 ns | 3.08x |
| sram | copy 565 to 565 64x40 |  | 206 ns | 99 ns | 2.08x |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 1647 ns | 15.20x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4112 ns | 4296 ns | 0.96x |
| sram | copy scroll 300x40 within |  | 286 ns | 167 ns | 1.72x |
| sram | text fon label |  | 4693 ns | 2502 ns | 1.88x |
| sram | text fon label | cached | 2873 ns | 1903 ns | 1.51x |
| sram | text vlw label |  | 46.6 us | 4978 ns | 9.36x |
| sram | text vlw label | cached | 3556 ns | 2739 ns | 1.30x |
| sram | text fon 3 lines |  | 38.9 us | 20.6 us | 1.89x |
| sram | text fon 3 lines | cached | 24.0 us | 15.7 us | 1.53x |
| sram | text vlw 3 lines |  | 460.1 us | 42.4 us | 10.84x |
| sram | text vlw 3 lines | cached | 28.4 us | 21.1 us | 1.34x |
| sram | text ttf label |  | 1.10 ms | 32.3 us | 34.10x |
| sram | text ttf label | cached | 3824 ns | 2952 ns | 1.30x |
| draw | point x1000 |  | 8806 ns | 2514 ns | 3.50x |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.67x |
| draw | line vertical 220 |  | 252 ns | 59 ns | 4.29x |
| draw | line diagonal 290x190 |  | 6063 ns | 1307 ns | 4.64x |
| draw | line short 20x6 |  | 278 ns | 97 ns | 2.87x |
| draw | line mostly offscreen |  | 6750 ns | 1344 ns | 5.02x |
| draw | rectangle 200x150 |  | 474 ns | 117 ns | 4.06x |
| draw | filled rectangle 200x150 |  | 1856 ns | 1641 ns | 1.13x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.33x |
| draw | filled rectangle 320x240 |  | 2592 ns | 1892 ns | 1.37x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 8431 ns | 4.05x |
| draw | ellipse 200x150 |  | 3790 ns | 2129 ns | 1.78x |
| draw | filled ellipse 200x150 |  | 7321 ns | 2645 ns | 2.77x |
| draw | filled ellipse 16x16 |  | 730 ns | 253 ns | 2.89x |
| draw | filled ellipse 200x150 clipped |  | 5093 ns | 1238 ns | 4.11x |
| draw | filled ellipse 200x150 alpha |  | 32.2 us | 7446 ns | 4.32x |
| draw | rounded rectangle 200x150 r24x18 |  | 1536 ns | 613 ns | 2.51x |
| draw | filled rounded rect 200x150 r24x18 |  | 5456 ns | 2513 ns | 2.17x |
| draw | arc quarter 100x75 |  | 1162 ns | 868 ns | 1.34x |
| draw | filled arc quarter 100x75 |  | 3741 ns | 1302 ns | 2.87x |
| draw | polygon star 10pt |  | 9587 ns | 1995 ns | 4.81x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6614 ns | 2.61x |
| draw | copy 565 to 565 64x40 |  | 205 ns | 102 ns | 2.00x |
| draw | copy 888 to 565 64x40 |  | 25.0 us | 1669 ns | 14.98x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4097 ns | 4293 ns | 0.95x |
| draw | copy scroll 300x200 within |  | 1910 ns | 1562 ns | 1.22x |
| text | text fon label |  | 4643 ns | 2519 ns | 1.84x |
| text | text fon label | cached | 2837 ns | 1882 ns | 1.51x |
| text | text vlw label |  | 46.4 us | 5034 ns | 9.21x |
| text | text vlw label | cached | 3556 ns | 2762 ns | 1.29x |
| text | text fon paragraph |  | 119.4 us | 63.8 us | 1.87x |
| text | text fon paragraph | cached | 75.1 us | 49.4 us | 1.52x |
| text | text vlw paragraph |  | 1.30 ms | 132.3 us | 9.85x |
| text | text vlw paragraph | cached | 91.9 us | 67.4 us | 1.36x |
| text | text fon paragraph alpha |  | 107.3 us | 91.8 us | 1.17x |
| text | text fon paragraph alpha | cached | 63.6 us | 79.2 us | 0.80x |
| text | text vlw paragraph alpha |  | 1.31 ms | 146.8 us | 8.91x |
| text | text vlw paragraph alpha | cached | 81.3 us | 81.0 us | 1.00x |
| text | text vlw paragraph clipped 100x60 |  | 1.21 ms | 75.8 us | 15.93x |
| text | text vlw paragraph clipped 100x60 | cached | 19.9 us | 19.3 us | 1.04x |
| text | text ttf label |  | 1.11 ms | 32.7 us | 33.83x |
| text | text ttf label | cached | 3843 ns | 2990 ns | 1.29x |
| text | text otf label |  | 62.5 us | 41.1 us | 1.52x |
| text | text otf label | cached | 3793 ns | 2980 ns | 1.27x |
| text | text ttf paragraph |  | 30.92 ms | 674.7 us | 45.83x |
| text | text ttf paragraph | cached | 82.5 us | 57.4 us | 1.44x |
| text | text otf paragraph |  | 1.65 ms | 1.15 ms | 1.43x |
| text | text otf paragraph | cached | 92.2 us | 99.0 us | 0.93x |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.28 ms | 557.3 us | 2.29x |
| dither | photo 160x120 to ega nearest |  |  | 383.5 us |  |
| dither | photo 160x120 to ega bayer |  |  | 1.38 ms |  |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 178.8 us |  |
| dither | photo 160x120 to 1bpp bayer |  |  | 144.5 us |  |
| dither | photo 160x120 to rgb565 bayer |  |  | 117.2 us |  |
| dither | linear rrect 200x150 rgb565 plain |  |  | 77.4 us |  |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 151.4 us |  |
| dither | linear rrect 200x150 1bpp bayer |  |  | 191.1 us |  |
| dither | linear rrect 200x150 ega bayer |  |  | 693.5 us |  |
| dither | color rrect 200x150 ega bayer |  |  | 203.7 us |  |
| fmt | 1bpp filled rectangle 200x150 |  | 443 ns | 402 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6252 ns | 2280 ns | 2.74x |
| fmt | 1bpp text fon paragraph |  | 223.5 us | 102.0 us | 2.19x |
| fmt | 1bpp line diagonal 290x190 |  | 5921 ns | 2067 ns | 2.86x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3586 ns | 9.48x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.0 us | 4201 ns | 7.85x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7149 ns | 1011 ns | 7.07x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4191 ns | 2.53x |
| pixel | bitmap fill 320x240 |  | 2567 ns | 1888 ns | 1.36x |
| pixel | bitmap clear 320x240 |  | 1957 ns | 2042 ns | 0.96x |
| gfx3 | text ttf outlines |  |  | 968.2 us |  |
| gfx3 | text ttf outlines | cached |  | 704.6 us |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 862.2 us |  |
| gfx3 | text ttf text_edges | cached |  | 2.97 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 1.57 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 53.3 us |  |
| gfx3 | text fon paragraph no wrap | cached |  | 44.3 us |  |
| gfx3 | text vlw wrapped at words |  |  | 135.4 us |  |
| gfx3 | text vlw wrapped at words | cached |  | 67.2 us |  |
| gfx3 | text vlw wrapped centered |  |  | 173.8 us |  |
| gfx3 | text vlw wrapped centered | cached |  | 72.9 us |  |
| gfx3 | text vlw wrapped r90 |  |  | 140.6 us |  |
| gfx3 | text vlw wrapped r90 | cached |  | 61.5 us |  |
| gfx3 | text fon resized 13 to 18 |  |  | 927.6 us |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 110.5 us |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 351.6 us |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 58.8 us |  |
| gfx3 | text vlw gradient |  |  | 474.9 us |  |
| gfx3 | text vlw gradient | cached |  | 497.5 us |  |
| gfx3 | arc 270deg 200x150 |  |  | 2121 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2697 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1451 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5256 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4173 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6640 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3532 ns |  |
| gfx3 | math isqrt x1024 |  |  | 33.3 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 293 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1986 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1209 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2012 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1430 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5716 ns |  |
| aa | line w1 290x190 | aa | 87.6 us | 12.3 us | 7.13x |
| aa | line w1 290x190 | aa+cache | 87.8 us | 9284 ns | 9.45x |
| aa | line w1 290x190 | canvas | 15.6 us |  |  |
| aa | line w5 290x190 | aa | 95.7 us | 16.4 us | 5.83x |
| aa | line w5 290x190 | aa+cache | 96.4 us | 15.6 us | 6.18x |
| aa | line w5 290x190 | canvas | 20.2 us |  |  |
| aa | line w3 short 20x6 | aa | 766 ns | 1006 ns | 0.76x |
| aa | line w3 short 20x6 | aa+cache | 714 ns | 1017 ns | 0.70x |
| aa | line w3 short 20x6 | canvas | 1923 ns |  |  |
| aa | polyline 32pt w3 round | aa | 133.0 us | 601.2 us | 0.22x |
| aa | polyline 32pt w3 round | aa+cache | 132.3 us | 137.3 us | 0.96x |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 130.1 us | 304.9 us | 0.43x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 130.7 us | 40.4 us | 3.23x |
| aa | graph 101pt w4 bevel alpha | canvas | 84.8 us |  |  |
| aa | graph tail 5pt clipped | aa | 1736 ns | 1233 ns | 1.41x |
| aa | graph tail 5pt clipped | aa+cache | 1707 ns | 1225 ns | 1.39x |
| aa | graph tail 5pt clipped | canvas | 2654 ns |  |  |
| aa | polygon star w2 miter | aa | 52.3 us | 54.9 us | 0.95x |
| aa | polygon star w2 miter | aa+cache | 52.0 us | 20.3 us | 2.57x |
| aa | polygon star w2 miter | canvas | 67.8 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1633 ns | 1473 ns | 1.11x |
| aa | filled rrect 24x24 r6 | aa+cache | 1596 ns | 1463 ns | 1.09x |
| aa | filled rrect 24x24 r6 | canvas | 1528 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.9 us | 10.9 us | 2.09x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.8 us | 7682 ns | 2.97x |
| aa | filled rrect 200x150 r24 | canvas | 6887 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.5 us | 28.9 us | 2.40x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.3 us | 11.9 us | 5.81x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.9 us |  |  |
| aa | filled circle r8 | aa | 947 ns | 1213 ns | 0.78x |
| aa | filled circle r8 | aa+cache | 924 ns | 1227 ns | 0.75x |
| aa | filled circle r8 | canvas | 1643 ns |  |  |
| aa | filled circle r100 | aa | 59.9 us | 29.0 us | 2.06x |
| aa | filled circle r100 | aa+cache | 60.1 us | 14.7 us | 4.10x |
| aa | filled circle r100 | canvas | 19.1 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.0 us | 16.9 us | 2.36x |
| aa | filled arc 270deg r60 | aa+cache | 39.9 us | 8372 ns | 4.77x |
| aa | filled arc 270deg r60 | canvas | 9917 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 27.2 us | 45.5 us | 0.60x |
| aa | arc 270deg r60 w4 | aa+cache | 27.7 us | 10.5 us | 2.63x |
| aa | arc 270deg r60 w4 | canvas | 22.9 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.4 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.5 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 307.5 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 324.0 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 362.1 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 317.4 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 446.2 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 305.7 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 372.1 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 9016 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 99.0 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 422.6 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.33 ms | 365.4 us | 6.38x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.24 ms | 1.14 ms | 6.35x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 453.3 us | 99.6 us | 4.55x |
| aa | filled path heart 2 cubics | canvas | 20.7 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.9 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.1 us |  |  |
| aa | filled polygon star 10pt | aa |  | 18.0 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.2 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 17.8 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.7 us |  |
| aa | paint rrect 200x150 linear | aa |  | 158.4 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 77.2 us |  |
| aa | paint rrect 200x150 radial | aa |  | 301.6 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 213.8 us |  |
| aa | paint rrect 200x150 texture | aa |  | 90.7 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 85.5 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 621.5 us |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 521.6 us |  |
| aa | paint rrect 200x150 conic | aa |  | 242.1 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 152.7 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 484.5 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 479.8 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 141.4 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 139.0 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 186.8 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 93.7 us |  |
| aa | paint circle r100 linear alpha | aa |  | 204.3 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 111.4 us |  |
| aa | paint rrect 24x24 linear | aa |  | 14.7 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.3 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 67.0 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 39.6 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 102.1 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.15 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 362.4 us |  |
| aa | stroke circle r100 w3 | aa |  | 77.9 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.1 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.16 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 343.9 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 116.3 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 23.5 us |  |
| aa | filled path heart 2 cubics | aa |  | 33.6 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 28.2 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.7 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.7 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8689 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.1 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 24.5 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.1 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.7 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9130 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.1 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.0 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.0 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9397 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.6 us | 87.8 us | 15.6 us | 12.3 us | 9284 ns | 7.13x | 9.45x | 1.68x |
| line w5 290x190 | 95.7 us | 96.4 us | 20.2 us | 16.4 us | 15.6 us | 5.83x | 6.18x | 1.29x |
| line w3 short 20x6 | 766 ns | 714 ns | 1923 ns | 1006 ns | 1017 ns | 0.76x | 0.70x | 1.89x |
| polyline 32pt w3 round | 133.0 us | 132.3 us | 1.09 ms | 601.2 us | 137.3 us | 0.22x | 0.96x | 7.94x |
| graph 101pt w4 bevel alpha | 130.1 us | 130.7 us | 84.8 us | 304.9 us | 40.4 us | 0.43x | 3.23x | 2.10x |
| graph tail 5pt clipped | 1736 ns | 1707 ns | 2654 ns | 1233 ns | 1225 ns | 1.41x | 1.39x | 2.17x |
| polygon star w2 miter | 52.3 us | 52.0 us | 67.8 us | 54.9 us | 20.3 us | 0.95x | 2.57x | 3.35x |
| filled rrect 24x24 r6 | 1633 ns | 1596 ns | 1528 ns | 1473 ns | 1463 ns | 1.11x | 1.09x | 1.04x |
| filled rrect 200x150 r24 | 22.9 us | 22.8 us | 6887 ns | 10.9 us | 7682 ns | 2.09x | 2.97x | 0.90x |
| rrect stroke 200x150 r24 w3 | 69.5 us | 69.3 us | 23.9 us | 28.9 us | 11.9 us | 2.40x | 5.81x | 2.00x |
| filled circle r8 | 947 ns | 924 ns | 1643 ns | 1213 ns | 1227 ns | 0.78x | 0.75x | 1.34x |
| filled circle r100 | 59.9 us | 60.1 us | 19.1 us | 29.0 us | 14.7 us | 2.06x | 4.10x | 1.30x |
| filled arc 270deg r60 | 40.0 us | 39.9 us | 9917 ns | 16.9 us | 8372 ns | 2.36x | 4.77x | 1.18x |
| arc 270deg r60 w4 | 27.2 us | 27.7 us | 22.9 us | 45.5 us | 10.5 us | 0.60x | 2.63x | 2.18x |
| filled polygon star 10pt |  |  | 26.4 us | 18.0 us | 16.2 us |  |  | 1.63x |
| filled polygon star 10pt evenodd |  |  | 26.5 us | 17.8 us | 16.7 us |  |  | 1.59x |
| paint rrect 200x150 linear |  |  | 307.5 us | 158.4 us | 77.2 us |  |  | 3.99x |
| paint rrect 200x150 radial |  |  | 324.0 us | 301.6 us | 213.8 us |  |  | 1.52x |
| paint rrect 200x150 texture |  |  | 362.1 us | 90.7 us | 85.5 us |  |  | 4.23x |
| paint rrect 200x150 radial focal |  |  | 317.4 us | 621.5 us | 521.6 us |  |  | 0.61x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 446.2 us | 141.4 us | 139.0 us |  |  | 3.21x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 305.7 us | 186.8 us | 93.7 us |  |  | 3.26x |
| paint circle r100 linear alpha |  |  | 372.1 us | 204.3 us | 111.4 us |  |  | 3.34x |
| paint rrect 24x24 linear |  |  | 9016 ns | 14.7 us | 14.3 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 99.0 us | 67.0 us | 39.6 us |  |  | 2.50x |
| paint stretch 32x32 to 200x150 nearest | 453.3 us |  | 422.6 us | 99.6 us | 102.1 us | 4.55x |  | 4.14x |
| paint stretch 32x32 to 200x150 bilinear | 2.33 ms |  |  | 365.4 us | 362.4 us | 6.38x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.24 ms |  |  | 1.14 ms | 1.15 ms | 6.35x |  |  |
| filled path heart 2 cubics |  |  | 20.7 us | 33.6 us | 12.1 us |  |  | 1.71x |
| filled path circle r100 2 arcs |  |  | 19.9 us | 28.2 us | 15.7 us |  |  | 1.26x |
| filled path cloud 7 quads |  |  | 11.1 us | 14.7 us | 8689 ns |  |  | 1.28x |
| paint rrect 200x150 conic |  |  |  | 242.1 us | 152.7 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 484.5 us | 479.8 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 77.9 us | 20.1 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.16 ms | 343.9 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 116.3 us | 23.5 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.1 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 24.5 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.1 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.7 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9130 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.0 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9397 ns |  |  |  |
