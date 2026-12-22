## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 511 ns | 111 ns | 4.60x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 8051 ns | 2365 ns | 3.40x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.43x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1754 ns | 667 ns | 2.63x | 0 B | 0 B | 248 B | 176 B |
| sram | rectangle 200x40 |  | 253 ns | 59 ns | 4.26x | 0 B | 0 B | 296 B | 144 B |
| sram | filled rectangle 200x40 |  | 503 ns | 441 ns | 1.14x | 0 B | 0 B | 88 B | 128 B |
| sram | filled rectangle 200x40 alpha |  | 9066 ns | 2107 ns | 4.30x | 0 B | 0 B | 128 B | 112 B |
| sram | ellipse 120x40 |  | 1908 ns | 801 ns | 2.38x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1873 ns | 665 ns | 2.82x | 0 B | 0 B | 440 B | 288 B |
| sram | filled ellipse 120x40 alpha |  | 5823 ns | 1537 ns | 3.79x | 0 B | 0 B | 544 B | 368 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1077 ns | 219 ns | 4.91x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1453 ns | 668 ns | 2.17x | 0 B | 0 B | 712 B | 320 B |
| sram | arc quarter 60x20 |  | 650 ns | 334 ns | 1.95x | 0 B | 0 B | 304 B | 608 B |
| sram | filled arc quarter 60x20 |  | 1026 ns | 372 ns | 2.76x | 0 B | 0 B | 568 B | 608 B |
| sram | polygon star 10pt small |  | 2206 ns | 418 ns | 5.28x | 0 B | 0 B | 328 B | 304 B |
| sram | filled polygon star 10pt small evenodd |  | 3320 ns | 1268 ns | 2.62x | 0 B | 0 B | 280 B | 400 B |
| sram | aa line w1 300x40 | aa | 21.2 us | 8216 ns | 2.58x | 302 B | 0 B | 1216 B | 2304 B |
| sram | aa line w1 300x40 | aa+cache | 21.0 us | 4098 ns | 5.13x | 302 B | 8192 B | 1016 B | 1224 B |
| sram | aa line w3 short 20x6 | aa | 745 ns | 1062 ns | 0.70x | 25 B | 0 B | 1016 B | 1984 B |
| sram | aa line w3 short 20x6 | aa+cache | 715 ns | 1029 ns | 0.69x | 25 B | 512 B | 1016 B | 1376 B |
| sram | aa polyline 32pt w3 round | aa | 39.2 us | 256.2 us | 0.15x | 1324 B | 0 B | 1384 B | 2560 B |
| sram | aa polyline 32pt w3 round | aa+cache | 39.5 us | 52.4 us | 0.75x | 1324 B | 8192 B | 1160 B | 1632 B |
| sram | aa polygon star small w2 miter | aa | 11.3 us | 12.5 us | 0.91x | 3588 B | 0 B | 1352 B | 2576 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.3 us | 4846 ns | 2.33x | 3588 B | 8192 B | 1128 B | 1560 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.6 us | 6887 ns | 2.84x | 202 B | 0 B | 1168 B | 2608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.7 us | 4129 ns | 4.77x | 202 B | 8192 B | 968 B | 1512 B |
| sram | aa arc 270deg r20 w4 | aa | 4500 ns | 11.1 us | 0.41x | 42 B | 0 B | 1064 B | 2672 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 4465 ns | 4037 ns | 1.11x | 42 B | 8192 B | 1064 B | 1576 B |
| sram | aa filled circle r8 | aa | 974 ns | 1210 ns | 0.81x | 18 B | 0 B | 984 B | 1744 B |
| sram | aa filled circle r8 | aa+cache | 953 ns | 1212 ns | 0.79x | 18 B | 512 B | 984 B | 1136 B |
| sram | aa filled rrect 200x40 r12 | aa | 9334 ns | 2710 ns | 3.44x | 202 B | 0 B | 1016 B | 2032 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9253 ns | 2533 ns | 3.65x | 202 B | 6640 B | 1016 B | 1200 B |
| sram | ega 4bpp point x1000 |  | 58.2 us | 32.9 us | 1.77x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1390 ns | 10.55x | 0 B | 0 B | 296 B | 368 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4588 ns | 1523 ns | 3.01x | 0 B | 0 B | 472 B | 368 B |
| sram | 1bpp point x1000 |  | 9236 ns | 3170 ns | 2.91x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 205 ns | 100 ns | 2.05x | 0 B | 0 B | 216 B | 96 B |
| sram | copy 888 to 565 64x40 |  | 24.9 us | 1654 ns | 15.08x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4248 ns | 4139 ns | 1.03x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 276 ns | 165 ns | 1.67x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4669 ns | 2481 ns | 1.88x | 78 B | 0 B | 1344 B | 1800 B |
| sram | text fon label | cached | 2856 ns | 1832 ns | 1.56x | 6788 B | 7449 B | 1560 B | 1928 B |
| sram | text vlw label |  | 42.0 us | 5065 ns | 8.30x | 117 B | 0 B | 2216 B | 1760 B |
| sram | text vlw label | cached | 3555 ns | 2680 ns | 1.33x | 6812 B | 8179 B | 1992 B | 1928 B |
| sram | text fon 3 lines |  | 38.7 us | 20.4 us | 1.90x | 78 B | 0 B | 1144 B | 1800 B |
| sram | text fon 3 lines | cached | 24.1 us | 15.8 us | 1.53x | 18.6 KB | 8608 B | 2560 B | 2360 B |
| sram | text vlw 3 lines |  | 417.1 us | 42.8 us | 9.74x | 117 B | 0 B | 1992 B | 1760 B |
| sram | text vlw 3 lines | cached | 28.6 us | 20.8 us | 1.37x | 18.8 KB | 10.5 KB | 2560 B | 1904 B |
| sram | text ttf label |  | 1.20 ms | 24.9 us | 48.14x | 2633 B | 1536 B | 2920 B | 3288 B |
| sram | text ttf label | cached | 3837 ns | 2879 ns | 1.33x | 8707 B | 9814 B | 3016 B | 2984 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 17.8 us |  |  | 0 B |  | 2336 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 10.3 us |  |  | 1024 B |  | 1728 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 15.4 us |  |  | 0 B |  | 3904 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.7 us |  |  | 6544 B |  | 2712 B |
| draw | point x1000 |  | 8815 ns | 2516 ns | 3.50x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.66x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 243 ns | 59 ns | 4.14x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6063 ns | 1308 ns | 4.63x | 0 B | 0 B | 248 B | 176 B |
| draw | line short 20x6 |  | 277 ns | 95 ns | 2.90x | 0 B | 0 B | 248 B | 176 B |
| draw | line mostly offscreen |  | 6729 ns | 1362 ns | 4.94x | 0 B | 0 B | 248 B | 176 B |
| draw | rectangle 200x150 |  | 476 ns | 115 ns | 4.14x | 0 B | 0 B | 296 B | 144 B |
| draw | filled rectangle 200x150 |  | 1827 ns | 1623 ns | 1.13x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 44 ns | 1.36x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 320x240 |  | 2979 ns | 1899 ns | 1.57x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 7900 ns | 4.31x | 0 B | 0 B | 128 B | 112 B |
| draw | ellipse 200x150 |  | 3776 ns | 2141 ns | 1.76x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7256 ns | 2643 ns | 2.75x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 16x16 |  | 732 ns | 256 ns | 2.85x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 clipped |  | 5108 ns | 1233 ns | 4.14x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 7958 ns | 4.05x | 0 B | 0 B | 544 B | 368 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1574 ns | 620 ns | 2.54x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5435 ns | 2471 ns | 2.20x | 0 B | 0 B | 712 B | 320 B |
| draw | arc quarter 100x75 |  | 1163 ns | 879 ns | 1.32x | 0 B | 0 B | 304 B | 608 B |
| draw | filled arc quarter 100x75 |  | 3719 ns | 1278 ns | 2.91x | 0 B | 0 B | 568 B | 608 B |
| draw | polygon star 10pt |  | 9597 ns | 1959 ns | 4.90x | 0 B | 0 B | 328 B | 240 B |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6614 ns | 2.59x | 0 B | 0 B | 280 B | 400 B |
| draw | copy 565 to 565 64x40 |  | 205 ns | 103 ns | 1.99x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.0 us | 1657 ns | 15.10x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4211 ns | 4232 ns | 1.00x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1938 ns | 1568 ns | 1.24x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4616 ns | 2511 ns | 1.84x | 78 B | 0 B | 1144 B | 1800 B |
| text | text fon label | cached | 2856 ns | 1854 ns | 1.54x | 6788 B | 7449 B | 1528 B | 1904 B |
| text | text vlw label |  | 41.9 us | 5022 ns | 8.35x | 117 B | 0 B | 1992 B | 1760 B |
| text | text vlw label | cached | 3562 ns | 2656 ns | 1.34x | 6812 B | 8179 B | 1992 B | 1904 B |
| text | text fon paragraph |  | 120.1 us | 62.9 us | 1.91x | 78 B | 0 B | 1144 B | 1800 B |
| text | text fon paragraph | cached | 75.6 us | 48.9 us | 1.55x | 25.9 KB | 10194 B | 2560 B | 2656 B |
| text | text vlw paragraph |  | 1.17 ms | 133.0 us | 8.80x | 165 B | 0 B | 1992 B | 1760 B |
| text | text vlw paragraph | cached | 93.0 us | 65.6 us | 1.42x | 26.3 KB | 13.9 KB | 2312 B | 1904 B |
| text | text fon paragraph alpha |  | 106.1 us | 92.6 us | 1.15x | 78 B | 0 B | 1144 B | 1872 B |
| text | text fon paragraph alpha | cached | 64.3 us | 78.4 us | 0.82x | 25.9 KB | 10194 B | 2264 B | 1904 B |
| text | text vlw paragraph alpha |  | 1.19 ms | 146.5 us | 8.12x | 165 B | 0 B | 2184 B | 1776 B |
| text | text vlw paragraph alpha | cached | 82.1 us | 78.5 us | 1.05x | 26.3 KB | 13.9 KB | 2264 B | 1904 B |
| text | text vlw paragraph clipped 100x60 |  | 1.10 ms | 74.4 us | 14.81x | 165 B | 0 B | 1992 B | 1760 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.4 us | 17.5 us | 1.16x | 26.3 KB | 10.1 KB | 2264 B | 1904 B |
| text | text ttf label |  | 1.19 ms | 25.0 us | 47.75x | 2633 B | 1536 B | 2696 B | 3288 B |
| text | text ttf label | cached | 3839 ns | 2872 ns | 1.34x | 8707 B | 9814 B | 3016 B | 2984 B |
| text | text otf label |  | 62.2 us | 34.1 us | 1.82x | 2636 B | 1536 B | 2696 B | 3304 B |
| text | text otf label | cached | 3826 ns | 2918 ns | 1.31x | 8727 B | 14.5 KB | 2912 B | 3000 B |
| text | text ttf paragraph |  | 33.26 ms | 512.1 us | 64.94x | 2886 B | 1536 B | 3016 B | 3288 B |
| text | text ttf paragraph | cached | 85.5 us | 55.2 us | 1.55x | 28.8 KB | 15.7 KB | 2696 B | 2984 B |
| text | text otf paragraph |  | 1.65 ms | 953.4 us | 1.73x | 3390 B | 1536 B | 2696 B | 3304 B |
| text | text otf paragraph | cached | 93.2 us | 97.5 us | 0.96x | 28.7 KB | 20.7 KB | 2856 B | 3000 B |
| image | photo jpg 320x240 |  | 502.6 us | 400.0 us | 1.26x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg at 1/2 |  | 476.2 us | 218.0 us | 2.18x | 5352 B | 7536 B | 1008 B | 1720 B |
| image | photo jpg at 1/8 |  | 186.2 us | 101.9 us | 1.83x | 5352 B | 7176 B | 1008 B | 1720 B |
| image | photo jpg clipped to 100x60 |  | 415.9 us | 77.2 us | 5.39x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg in 5 strips |  | 2.11 ms | 608.7 us | 3.47x | 5352 B | 8688 B | 1056 B | 1512 B |
| image | photo png 320x240 |  | 6.67 ms | 672.0 us | 9.93x | 43.9 KB | 37.7 KB | 1688 B | 2008 B |
| image | photo png clipped to 100x60 |  | 4.44 ms | 431.3 us | 10.31x | 43.9 KB | 37.7 KB | 1688 B | 2008 B |
| image | sprite png 64x64 alpha |  | 354.4 us | 38.4 us | 9.22x | 43.2 KB | 36.3 KB | 1464 B | 2008 B |
| image | tvg shield 24x24 |  | 4337 ns | 4377 ns | 0.99x | 14.1 KB | 6312 B | 2872 B | 3304 B |
| image | tvg shield at 8x |  | 27.3 us | 23.5 us | 1.16x | 42.1 KB | 18.5 KB | 3736 B | 3080 B |
| image | tvg everything at 0.3 |  | 377.8 us | 372.3 us | 1.01x | 15.6 KB | 6916 B | 3832 B | 3432 B |
| image | svg dial 24x24 |  | 30.0 us | 29.9 us | 1.00x | 14.6 KB | 8512 B | 4488 B | 3616 B |
| image | svg dial at 8x |  | 89.9 us | 109.1 us | 0.82x | 42.6 KB | 19.7 KB | 4488 B | 3488 B |
| image | svg harbor 320x240 |  | 1.16 ms | 362.2 us | 3.19x | 29.4 KB | 23.2 KB | 5640 B | 4344 B |
| image | photo jpg dimensions |  | 102 ns | 43 ns | 2.35x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 28 ns | 23 ns | 1.21x | 0 B | 0 B | 136 B | 168 B |
| image | photo jpg at 0.4 |  |  | 278.7 us |  |  | 13.4 KB |  | 1592 B |
| image | photo png at 0.4 |  |  | 757.0 us |  |  | 40.0 KB |  | 2008 B |
| image | photo jpg turned 90 |  |  | 314.6 us |  |  | 8688 B |  | 1496 B |
| image | photo png turned 90 |  |  | 781.5 us |  |  | 37.7 KB |  | 2008 B |
| image | photo jpg fit to 200x200 |  |  | 559.7 us |  |  | 27.0 KB |  | 1944 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 559.0 us |  |  | 27.0 KB |  | 1944 B |
| image | photo png fit to 200x200 |  |  | 841.4 us |  |  | 41.2 KB |  | 2376 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 215.0 us |  |  | 7536 B |  | 1848 B |
| image | photo jpg rotated 10deg |  |  | 4.09 ms |  |  | 27.4 KB |  | 3656 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.40 ms |  |  | 25.5 KB |  | 3424 B |
| image | photo jpg in an ellipse |  |  | 737.4 us |  |  | 49.1 KB |  | 3680 B |
| image | photo jpg dithered bayer |  |  | 1.08 ms |  |  | 37.3 KB |  | 3280 B |
| image | photo jpg either kind |  |  | 390.1 us |  |  | 8688 B |  | 1608 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.27 ms | 555.2 us | 2.28x | 3840 B | 11.6 KB | 1272 B | 2312 B |
| dither | photo 160x120 to ega nearest |  |  | 391.9 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.42 ms |  |  | 17.9 KB |  | 2488 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 181.1 us |  |  | 9328 B |  | 2008 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 145.7 us |  |  | 7536 B |  | 1952 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 118.1 us |  |  | 7536 B |  | 1984 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 86.6 us |  |  | 11.2 KB |  | 2240 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 148.6 us |  |  | 12.2 KB |  | 2432 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 187.8 us |  |  | 12.2 KB |  | 2600 B |
| dither | linear rrect 200x150 ega bayer |  |  | 697.8 us |  |  | 22.2 KB |  | 2672 B |
| dither | color rrect 200x150 ega bayer |  |  | 202.2 us |  |  | 9912 B |  | 1944 B |
| fmt | 1bpp filled rectangle 200x150 |  | 449 ns | 403 ns | 1.11x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6311 ns | 2276 ns | 2.77x | 0 B | 0 B | 424 B | 384 B |
| fmt | 1bpp text fon paragraph |  | 220.9 us | 101.8 us | 2.17x | 78 B | 0 B | 1080 B | 1752 B |
| fmt | 1bpp line diagonal 290x190 |  | 5926 ns | 2076 ns | 2.85x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 34.6 us | 3520 ns | 9.83x | 0 B | 0 B | 88 B | 160 B |
| fmt | rgb888 filled ellipse 200x150 |  | 32.9 us | 4166 ns | 7.90x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 6770 ns | 997 ns | 6.79x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4146 ns | 2.56x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2962 ns | 1885 ns | 1.57x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 2038 ns | 2051 ns | 0.99x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 718.1 us |  |  | 1044 B |  | 2768 B |
| gfx3 | text ttf outlines | cached |  | 712.9 us |  |  | 1044 B |  | 2704 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 901.8 us |  |  | 1184 B |  | 2848 B |
| gfx3 | text ttf text_edges | cached |  | 2.95 ms |  |  | 32.0 KB |  | 3024 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.58 ms |  |  | 32.0 KB |  | 1336 B |
| gfx3 | text fon paragraph no wrap |  |  | 53.1 us |  |  | 0 B |  | 1864 B |
| gfx3 | text fon paragraph no wrap | cached |  | 44.0 us |  |  | 10194 B |  | 2592 B |
| gfx3 | text vlw wrapped at words |  |  | 135.7 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped at words | cached |  | 65.2 us |  |  | 13.9 KB |  | 2064 B |
| gfx3 | text vlw wrapped centered |  |  | 172.0 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped centered | cached |  | 71.0 us |  |  | 13.9 KB |  | 2064 B |
| gfx3 | text vlw wrapped r90 |  |  | 142.0 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped r90 | cached |  | 60.1 us |  |  | 14.0 KB |  | 2064 B |
| gfx3 | text fon resized 13 to 18 |  |  | 947.8 us |  |  | 0 B |  | 2184 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 110.7 us |  |  | 18.9 KB |  | 2520 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 346.7 us |  |  | 0 B |  | 2088 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 58.7 us |  |  | 12.2 KB |  | 2064 B |
| gfx3 | text vlw gradient |  |  | 561.5 us |  |  | 512 B |  | 3192 B |
| gfx3 | text vlw gradient | cached |  | 488.9 us |  |  | 14.4 KB |  | 2736 B |
| gfx3 | arc 270deg 200x150 |  |  | 2139 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2723 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1448 ns |  |  | 0 B |  | 808 B |
| gfx3 | polyline zigzag 32pt |  |  | 4663 ns |  |  | 0 B |  | 208 B |
| gfx3 | polygon star 10pt alpha |  |  | 4126 ns |  |  | 0 B |  | 256 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6807 ns |  |  | 0 B |  | 400 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3571 ns |  |  | 0 B |  | 408 B |
| gfx3 | math isqrt x1024 |  |  | 27.5 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 301 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1980 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1209 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2025 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1436 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5760 ns |  |  | 0 B |  | 368 B |
| shadow | button 120x40 r8 b16 | aa |  | 21.4 us |  |  | 1024 B |  | 1840 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 21.2 us |  |  | 1024 B |  | 1728 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 27.4 us |  |  | 5120 B |  | 3072 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 26.4 us |  |  | 12.8 KB |  | 2960 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 12.4 us |  |  | 5472 B |  | 2824 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 12.2 us |  |  | 6864 B |  | 2712 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 8934 ns |  |  | 4096 B |  | 2624 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 6615 ns |  |  | 22.8 KB |  | 2512 B |
| shadow | card 240x160 r12 b8 | aa |  | 24.4 us |  |  | 1120 B |  | 2024 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 24.2 us |  |  | 1120 B |  | 1728 B |
| shadow | card 240x160 r12 b24 | aa |  | 61.3 us |  |  | 1024 B |  | 1840 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 62.1 us |  |  | 1024 B |  | 1728 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 63.4 us |  |  | 1024 B |  | 1872 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 63.3 us |  |  | 1024 B |  | 1760 B |
| shadow | ellipse 120x120 b16 | aa |  | 86.1 us |  |  | 1024 B |  | 1968 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 86.6 us |  |  | 1024 B |  | 1856 B |
| shadow | path heart 2 cubics b16 | aa |  | 148.6 us |  |  | 4096 B |  | 3024 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 90.5 us |  |  | 53.1 KB |  | 2912 B |
| aa | line w1 290x190 | aa | 87.0 us | 9634 ns | 9.03x | 293 B | 4096 B | 1016 B | 1336 B |
| aa | line w1 290x190 | aa+cache | 86.8 us | 9371 ns | 9.27x | 293 B | 13.4 KB | 1016 B | 1400 B |
| aa | line w1 290x190 | canvas | 15.2 us |  |  | 25.3 KB |  | 2888 B |  |
| aa | line w5 290x190 | aa | 97.7 us | 15.9 us | 6.15x | 297 B | 4096 B | 1016 B | 1336 B |
| aa | line w5 290x190 | aa+cache | 96.4 us | 15.8 us | 6.11x | 297 B | 15.1 KB | 1016 B | 1400 B |
| aa | line w5 290x190 | canvas | 19.4 us |  |  | 41.3 KB |  | 2864 B |  |
| aa | line w3 short 20x6 | aa | 738 ns | 1080 ns | 0.68x | 25 B | 512 B | 1016 B | 1488 B |
| aa | line w3 short 20x6 | aa+cache | 710 ns | 1026 ns | 0.69x | 25 B | 512 B | 1016 B | 1376 B |
| aa | line w3 short 20x6 | canvas | 1910 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 121.9 us | 200.5 us | 0.61x | 1324 B | 4096 B | 1896 B | 2064 B |
| aa | polyline 32pt w3 round | aa+cache | 123.9 us | 139.8 us | 0.89x | 1324 B | 117.0 KB | 1160 B | 1632 B |
| aa | polyline 32pt w3 round | canvas | 1.03 ms |  |  | 267.9 KB |  | 3744 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.0 us | 96.3 us | 1.34x | 4944 B | 4096 B | 1384 B | 2080 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 130.6 us | 43.6 us | 2.99x | 4944 B | 100.4 KB | 1160 B | 1480 B |
| aa | graph 101pt w4 bevel alpha | canvas | 89.1 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1749 ns | 1350 ns | 1.30x | 3376 B | 512 B | 1384 B | 1592 B |
| aa | graph tail 5pt clipped | aa+cache | 1711 ns | 1286 ns | 1.33x | 3376 B | 512 B | 1160 B | 1480 B |
| aa | graph tail 5pt clipped | canvas | 2630 ns |  |  | 11.4 KB |  | 2536 B |  |
| aa | polygon star w2 miter | aa | 55.3 us | 21.7 us | 2.54x | 4260 B | 4096 B | 1352 B | 1672 B |
| aa | polygon star w2 miter | aa+cache | 54.5 us | 21.0 us | 2.59x | 4260 B | 33.9 KB | 1128 B | 1560 B |
| aa | polygon star w2 miter | canvas | 65.9 us |  |  | 73.6 KB |  | 2960 B |  |
| aa | filled rrect 24x24 r6 | aa | 1666 ns | 1537 ns | 1.08x | 26 B | 512 B | 1016 B | 1352 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1628 ns | 1472 ns | 1.11x | 26 B | 512 B | 1016 B | 1200 B |
| aa | filled rrect 24x24 r6 | canvas | 1520 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 22.3 us | 7945 ns | 2.81x | 202 B | 4096 B | 1016 B | 1496 B |
| aa | filled rrect 200x150 r24 | aa+cache | 22.3 us | 7801 ns | 2.86x | 202 B | 9912 B | 1016 B | 1384 B |
| aa | filled rrect 200x150 r24 | canvas | 6847 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.0 us | 12.6 us | 5.49x | 202 B | 4096 B | 968 B | 1624 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.0 us | 12.4 us | 5.58x | 202 B | 26.8 KB | 968 B | 1632 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.4 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 974 ns | 1255 ns | 0.78x | 18 B | 512 B | 984 B | 1248 B |
| aa | filled circle r8 | aa+cache | 950 ns | 1228 ns | 0.77x | 18 B | 512 B | 984 B | 1136 B |
| aa | filled circle r8 | canvas | 1614 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 62.7 us | 14.9 us | 4.21x | 202 B | 4096 B | 984 B | 1272 B |
| aa | filled circle r100 | aa+cache | 59.0 us | 14.9 us | 3.97x | 202 B | 11.7 KB | 984 B | 1384 B |
| aa | filled circle r100 | canvas | 19.1 us |  |  | 25.5 KB |  | 2864 B |  |
| aa | filled arc 270deg r60 | aa | 40.2 us | 8680 ns | 4.63x | 122 B | 4096 B | 984 B | 1272 B |
| aa | filled arc 270deg r60 | aa+cache | 40.1 us | 8372 ns | 4.79x | 122 B | 10.3 KB | 984 B | 1384 B |
| aa | filled arc 270deg r60 | canvas | 9725 ns |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 24.7 us | 11.0 us | 2.25x | 122 B | 4096 B | 1064 B | 1688 B |
| aa | arc 270deg r60 w4 | aa+cache | 25.0 us | 10.9 us | 2.28x | 122 B | 19.7 KB | 1064 B | 1576 B |
| aa | arc 270deg r60 w4 | canvas | 22.7 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 25.8 us |  |  | 41.5 KB |  | 2864 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 25.9 us |  |  | 41.5 KB |  | 2864 B |  |
| aa | paint rrect 200x150 linear | canvas | 310.0 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 321.4 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 352.0 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 322.9 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 443.7 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 305.5 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 371.3 us |  |  | 26.7 KB |  | 3000 B |  |
| aa | paint rrect 24x24 linear | canvas | 8991 ns |  |  | 12.7 KB |  | 2352 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.5 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 402.2 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.30 ms | 363.0 us | 6.33x | 0 B | 4096 B | 632 B | 2272 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.42 ms | 1.11 ms | 6.70x | 0 B | 4096 B | 944 B | 2304 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 452.8 us | 74.7 us | 6.06x | 0 B | 4096 B | 408 B | 2108 B |
| aa | filled path heart 2 cubics | canvas | 20.7 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.5 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.2 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 16.9 us |  |  | 4096 B |  | 1240 B |
| aa | filled polygon star 10pt | aa+cache |  | 16.7 us |  |  | 12.7 KB |  | 1352 B |
| aa | filled polygon star 10pt evenodd | aa |  | 17.2 us |  |  | 4096 B |  | 1240 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.8 us |  |  | 12.7 KB |  | 1352 B |
| aa | paint rrect 200x150 linear | aa |  | 86.6 us |  |  | 5120 B |  | 2448 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 86.5 us |  |  | 11.2 KB |  | 2336 B |
| aa | paint rrect 200x150 radial | aa |  | 211.8 us |  |  | 5120 B |  | 2576 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 212.1 us |  |  | 11.2 KB |  | 2464 B |
| aa | paint rrect 200x150 texture | aa |  | 91.4 us |  |  | 4096 B |  | 1728 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 91.5 us |  |  | 9912 B |  | 1616 B |
| aa | paint rrect 200x150 radial focal | aa |  | 520.4 us |  |  | 5120 B |  | 2616 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 523.6 us |  |  | 11.2 KB |  | 2504 B |
| aa | paint rrect 200x150 conic | aa |  | 163.1 us |  |  | 5120 B |  | 2264 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 161.7 us |  |  | 11.2 KB |  | 2152 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 477.4 us |  |  | 4096 B |  | 1920 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 477.2 us |  |  | 9912 B |  | 1808 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 137.0 us |  |  | 4096 B |  | 1756 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 138.0 us |  |  | 9912 B |  | 1644 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 99.0 us |  |  | 5120 B |  | 2448 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 99.8 us |  |  | 11.2 KB |  | 2336 B |
| aa | paint circle r100 linear alpha | aa |  | 110.8 us |  |  | 5376 B |  | 2160 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 111.7 us |  |  | 13.7 KB |  | 2048 B |
| aa | paint rrect 24x24 linear | aa |  | 14.1 us |  |  | 1536 B |  | 2448 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.0 us |  |  | 1536 B |  | 2336 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 40.7 us |  |  | 5120 B |  | 2432 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 40.5 us |  |  | 35.2 KB |  | 2320 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 74.2 us |  |  | 9336 B |  | 1996 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.11 ms |  |  | 9336 B |  | 2192 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 362.0 us |  |  | 9336 B |  | 2160 B |
| aa | stroke circle r100 w3 | aa |  | 21.0 us |  |  | 4096 B |  | 1432 B |
| aa | stroke circle r100 w3 | aa+cache |  | 20.7 us |  |  | 26.9 KB |  | 1400 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 1.01 ms |  |  | 4096 B |  | 2144 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 344.9 us |  |  | 173.5 KB |  | 1744 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 92.5 us |  |  | 4096 B |  | 2880 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.1 us |  |  | 25.5 KB |  | 2448 B |
| aa | filled path heart 2 cubics | aa |  | 12.4 us |  |  | 4096 B |  | 1736 B |
| aa | filled path heart 2 cubics | aa+cache |  | 12.2 us |  |  | 14.0 KB |  | 1920 B |
| aa | filled path circle r100 2 arcs | aa |  | 16.0 us |  |  | 4096 B |  | 1768 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.8 us |  |  | 12.2 KB |  | 1880 B |
| aa | filled path cloud 7 quads | aa |  | 8916 ns |  |  | 4096 B |  | 1768 B |
| aa | filled path cloud 7 quads | aa+cache |  | 8735 ns |  |  | 10.9 KB |  | 1880 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 21.6 us |  |  | 12.7 KB |  | 1352 B |
| aa | filled circle r100 alpha | aa+cache |  | 23.6 us |  |  | 11.7 KB |  | 1384 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.2 us |  |  | 14.0 KB |  | 1960 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 15.2 us |  |  | 12.2 KB |  | 1400 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9245 ns |  |  | 20.6 KB |  | 1664 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.7 us |  |  | 12.8 KB |  | 1432 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.3 us |  |  | 13.4 KB |  | 1576 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.3 us |  |  | 13.5 KB |  | 1640 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9764 ns |  |  | 18.5 KB |  | 1520 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.0 us | 86.8 us | 15.2 us | 9634 ns | 9371 ns | 9.03x | 9.27x | 1.62x |
| line w5 290x190 | 97.7 us | 96.4 us | 19.4 us | 15.9 us | 15.8 us | 6.15x | 6.11x | 1.23x |
| line w3 short 20x6 | 738 ns | 710 ns | 1910 ns | 1080 ns | 1026 ns | 0.68x | 0.69x | 1.86x |
| polyline 32pt w3 round | 121.9 us | 123.9 us | 1.03 ms | 200.5 us | 139.8 us | 0.61x | 0.89x | 7.35x |
| graph 101pt w4 bevel alpha | 129.0 us | 130.6 us | 89.1 us | 96.3 us | 43.6 us | 1.34x | 2.99x | 2.04x |
| graph tail 5pt clipped | 1749 ns | 1711 ns | 2630 ns | 1350 ns | 1286 ns | 1.30x | 1.33x | 2.04x |
| polygon star w2 miter | 55.3 us | 54.5 us | 65.9 us | 21.7 us | 21.0 us | 2.54x | 2.59x | 3.13x |
| filled rrect 24x24 r6 | 1666 ns | 1628 ns | 1520 ns | 1537 ns | 1472 ns | 1.08x | 1.11x | 1.03x |
| filled rrect 200x150 r24 | 22.3 us | 22.3 us | 6847 ns | 7945 ns | 7801 ns | 2.81x | 2.86x | 0.88x |
| rrect stroke 200x150 r24 w3 | 69.0 us | 69.0 us | 23.4 us | 12.6 us | 12.4 us | 5.49x | 5.58x | 1.89x |
| filled circle r8 | 974 ns | 950 ns | 1614 ns | 1255 ns | 1228 ns | 0.78x | 0.77x | 1.31x |
| filled circle r100 | 62.7 us | 59.0 us | 19.1 us | 14.9 us | 14.9 us | 4.21x | 3.97x | 1.28x |
| filled arc 270deg r60 | 40.2 us | 40.1 us | 9725 ns | 8680 ns | 8372 ns | 4.63x | 4.79x | 1.16x |
| arc 270deg r60 w4 | 24.7 us | 25.0 us | 22.7 us | 11.0 us | 10.9 us | 2.25x | 2.28x | 2.08x |
| filled polygon star 10pt |  |  | 25.8 us | 16.9 us | 16.7 us |  |  | 1.54x |
| filled polygon star 10pt evenodd |  |  | 25.9 us | 17.2 us | 16.8 us |  |  | 1.54x |
| paint rrect 200x150 linear |  |  | 310.0 us | 86.6 us | 86.5 us |  |  | 3.59x |
| paint rrect 200x150 radial |  |  | 321.4 us | 211.8 us | 212.1 us |  |  | 1.52x |
| paint rrect 200x150 texture |  |  | 352.0 us | 91.4 us | 91.5 us |  |  | 3.85x |
| paint rrect 200x150 radial focal |  |  | 322.9 us | 520.4 us | 523.6 us |  |  | 0.62x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 443.7 us | 137.0 us | 138.0 us |  |  | 3.22x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 305.5 us | 99.0 us | 99.8 us |  |  | 3.06x |
| paint circle r100 linear alpha |  |  | 371.3 us | 110.8 us | 111.7 us |  |  | 3.32x |
| paint rrect 24x24 linear |  |  | 8991 ns | 14.1 us | 14.0 us |  |  | 0.64x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.5 us | 40.7 us | 40.5 us |  |  | 2.41x |
| paint stretch 32x32 to 200x150 nearest | 452.8 us |  | 402.2 us | 74.7 us | 74.2 us | 6.06x |  | 5.42x |
| paint stretch 32x32 to 200x150 bilinear | 2.30 ms |  |  | 363.0 us | 362.0 us | 6.33x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.42 ms |  |  | 1.11 ms | 1.11 ms | 6.70x |  |  |
| filled path heart 2 cubics |  |  | 20.7 us | 12.4 us | 12.2 us |  |  | 1.69x |
| filled path circle r100 2 arcs |  |  | 19.5 us | 16.0 us | 15.8 us |  |  | 1.24x |
| filled path cloud 7 quads |  |  | 11.2 us | 8916 ns | 8735 ns |  |  | 1.28x |
| paint rrect 200x150 conic |  |  |  | 163.1 us | 161.7 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 477.4 us | 477.2 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 21.0 us | 20.7 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 1.01 ms | 344.9 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 92.5 us | 24.1 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 21.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.6 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.2 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 15.2 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9245 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.3 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9764 ns |  |  |  |
