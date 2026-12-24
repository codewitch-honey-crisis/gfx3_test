## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 514 ns | 110 ns | 4.67x | 0 B | 0 B | 0 B | 16 B |
| sram | point x1000 |  | 8029 ns | 2452 ns | 3.27x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 77 ns | 17 ns | 4.44x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1748 ns | 601 ns | 2.91x | 0 B | 0 B | 248 B | 24 B |
| sram | rectangle 200x40 |  | 256 ns | 59 ns | 4.35x | 0 B | 0 B | 296 B | 128 B |
| sram | filled rectangle 200x40 |  | 508 ns | 461 ns | 1.10x | 0 B | 0 B | 88 B | 160 B |
| sram | filled rectangle 200x40 alpha |  | 9121 ns | 1045 ns | 8.73x | 0 B | 0 B | 128 B | 176 B |
| sram | ellipse 120x40 |  | 1905 ns | 748 ns | 2.55x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1900 ns | 650 ns | 2.92x | 0 B | 0 B | 440 B | 224 B |
| sram | filled ellipse 120x40 alpha |  | 5785 ns | 739 ns | 7.83x | 0 B | 0 B | 544 B | 416 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1085 ns | 208 ns | 5.23x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1472 ns | 631 ns | 2.33x | 0 B | 0 B | 712 B | 256 B |
| sram | arc quarter 60x20 |  | 650 ns | 315 ns | 2.06x | 0 B | 0 B | 304 B | 552 B |
| sram | filled arc quarter 60x20 |  | 1047 ns | 359 ns | 2.91x | 0 B | 0 B | 568 B | 560 B |
| sram | polygon star 10pt small |  | 2214 ns | 431 ns | 5.14x | 0 B | 0 B | 328 B | 368 B |
| sram | filled polygon star 10pt small evenodd |  | 3333 ns | 1254 ns | 2.66x | 0 B | 0 B | 280 B | 352 B |
| sram | aa line w1 300x40 | aa | 21.2 us | 2300 ns | 9.21x | 302 B | 0 B | 1216 B | 1536 B |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 2306 ns | 9.16x | 302 B | 0 B | 1016 B | 1536 B |
| sram | aa line w3 short 20x6 | aa | 740 ns | 421 ns | 1.76x | 25 B | 0 B | 1016 B | 1536 B |
| sram | aa line w3 short 20x6 | aa+cache | 723 ns | 422 ns | 1.72x | 25 B | 0 B | 1016 B | 1536 B |
| sram | aa polyline 32pt w3 round | aa | 44.1 us | 33.8 us | 1.30x | 1324 B | 0 B | 1384 B | 1552 B |
| sram | aa polyline 32pt w3 round | aa+cache | 44.0 us | 40.4 us | 1.09x | 1324 B | 8192 B | 1160 B | 1696 B |
| sram | aa polygon star small w2 miter | aa | 11.0 us | 9955 ns | 1.11x | 3588 B | 0 B | 1352 B | 2648 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.0 us | 4135 ns | 2.66x | 3588 B | 1456 B | 1128 B | 1608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.8 us | 6036 ns | 3.29x | 202 B | 0 B | 1248 B | 2976 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.8 us | 3171 ns | 6.23x | 202 B | 2264 B | 968 B | 1880 B |
| sram | aa arc 270deg r20 w4 | aa | 5040 ns | 8206 ns | 0.61x | 42 B | 0 B | 1064 B | 2248 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 5032 ns | 3741 ns | 1.35x | 42 B | 1496 B | 1064 B | 1592 B |
| sram | aa filled circle r8 | aa | 980 ns | 878 ns | 1.12x | 18 B | 0 B | 984 B | 1728 B |
| sram | aa filled circle r8 | aa+cache | 956 ns | 893 ns | 1.07x | 18 B | 512 B | 984 B | 1120 B |
| sram | aa filled rrect 200x40 r12 | aa | 9545 ns | 2686 ns | 3.55x | 202 B | 0 B | 1016 B | 2416 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9498 ns | 1948 ns | 4.88x | 202 B | 1552 B | 1016 B | 1664 B |
| sram | ega 4bpp point x1000 |  | 59.4 us | 35.3 us | 1.69x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 15.0 us | 1668 ns | 8.98x | 0 B | 0 B | 296 B | 384 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4471 ns | 2242 ns | 1.99x | 0 B | 0 B | 472 B | 384 B |
| sram | 1bpp point x1000 |  | 9249 ns | 4887 ns | 1.89x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 191 ns | 146 ns | 1.31x | 0 B | 0 B | 216 B | 96 B |
| sram | copy 888 to 565 64x40 |  | 25.3 us | 2809 ns | 9.02x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4171 ns | 6822 ns | 0.61x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 277 ns | 295 ns | 0.94x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4730 ns | 2292 ns | 2.06x | 78 B | 0 B | 1344 B | 1416 B |
| sram | text fon label | cached | 2860 ns | 1380 ns | 2.07x | 6788 B | 7449 B | 1560 B | 1896 B |
| sram | text vlw label |  | 43.8 us | 6867 ns | 6.38x | 117 B | 0 B | 2216 B | 1352 B |
| sram | text vlw label | cached | 3546 ns | 2877 ns | 1.23x | 6812 B | 8179 B | 1992 B | 1896 B |
| sram | text fon 3 lines |  | 38.4 us | 19.9 us | 1.93x | 78 B | 0 B | 1144 B | 1416 B |
| sram | text fon 3 lines | cached | 24.3 us | 11.6 us | 2.09x | 18.6 KB | 8608 B | 2560 B | 2328 B |
| sram | text vlw 3 lines |  | 432.4 us | 80.5 us | 5.37x | 117 B | 0 B | 1992 B | 1352 B |
| sram | text vlw 3 lines | cached | 28.4 us | 21.4 us | 1.32x | 18.8 KB | 10.5 KB | 2560 B | 1872 B |
| sram | text ttf label |  | 1.14 ms | 43.0 us | 26.62x | 2633 B | 1536 B | 2920 B | 3256 B |
| sram | text ttf label | cached | 3826 ns | 3680 ns | 1.04x | 8707 B | 9814 B | 3016 B | 2968 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 17.2 us |  |  | 0 B |  | 2368 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 10.1 us |  |  | 1024 B |  | 1760 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 15.0 us |  |  | 0 B |  | 3952 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.0 us |  |  | 3044 B |  | 2760 B |
| draw | point x1000 |  | 9112 ns | 4506 ns | 2.02x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 50 ns | 27 ns | 1.83x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 259 ns | 86 ns | 3.00x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6236 ns | 1364 ns | 4.57x | 0 B | 0 B | 248 B | 24 B |
| draw | line short 20x6 |  | 280 ns | 105 ns | 2.66x | 0 B | 0 B | 248 B | 24 B |
| draw | line mostly offscreen |  | 6869 ns | 1138 ns | 6.04x | 0 B | 0 B | 248 B | 24 B |
| draw | rectangle 200x150 |  | 478 ns | 152 ns | 3.15x | 0 B | 0 B | 296 B | 128 B |
| draw | filled rectangle 200x150 |  | 1818 ns | 1776 ns | 1.02x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 44 ns | 1.35x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 320x240 |  | 2978 ns | 1918 ns | 1.55x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 3810 ns | 8.96x | 0 B | 0 B | 128 B | 176 B |
| draw | ellipse 200x150 |  | 3808 ns | 1895 ns | 2.01x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7389 ns | 2572 ns | 2.87x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 16x16 |  | 745 ns | 291 ns | 2.56x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 clipped |  | 5161 ns | 1509 ns | 3.42x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 alpha |  | 32.4 us | 3462 ns | 9.36x | 0 B | 0 B | 544 B | 416 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1543 ns | 570 ns | 2.71x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5548 ns | 2335 ns | 2.38x | 0 B | 0 B | 712 B | 256 B |
| draw | arc quarter 100x75 |  | 1180 ns | 810 ns | 1.46x | 0 B | 0 B | 304 B | 576 B |
| draw | filled arc quarter 100x75 |  | 3782 ns | 1239 ns | 3.05x | 0 B | 0 B | 568 B | 560 B |
| draw | polygon star 10pt |  | 9650 ns | 1926 ns | 5.01x | 0 B | 0 B | 328 B | 368 B |
| draw | filled polygon star 10pt evenodd |  | 17.2 us | 6545 ns | 2.62x | 0 B | 0 B | 280 B | 352 B |
| draw | copy 565 to 565 64x40 |  | 189 ns | 109 ns | 1.73x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1663 ns | 15.12x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4144 ns | 4215 ns | 0.98x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1955 ns | 1619 ns | 1.21x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4701 ns | 1373 ns | 3.42x | 78 B | 0 B | 1144 B | 1416 B |
| text | text fon label | cached | 2840 ns | 762 ns | 3.73x | 6788 B | 7449 B | 1528 B | 1872 B |
| text | text vlw label |  | 43.6 us | 4071 ns | 10.70x | 117 B | 0 B | 1992 B | 1352 B |
| text | text vlw label | cached | 3541 ns | 1632 ns | 2.17x | 6812 B | 8179 B | 1992 B | 1872 B |
| text | text fon paragraph |  | 118.9 us | 35.9 us | 3.32x | 78 B | 0 B | 1144 B | 1416 B |
| text | text fon paragraph | cached | 75.3 us | 20.1 us | 3.75x | 25.9 KB | 10194 B | 2248 B | 2376 B |
| text | text vlw paragraph |  | 1.22 ms | 108.3 us | 11.27x | 165 B | 0 B | 1992 B | 1352 B |
| text | text vlw paragraph | cached | 93.0 us | 40.2 us | 2.31x | 26.3 KB | 13.9 KB | 2240 B | 1872 B |
| text | text fon paragraph alpha |  | 106.9 us | 37.4 us | 2.86x | 78 B | 0 B | 1144 B | 1432 B |
| text | text fon paragraph alpha | cached | 65.6 us | 23.6 us | 2.78x | 25.9 KB | 10194 B | 2496 B | 1888 B |
| text | text vlw paragraph alpha |  | 1.21 ms | 109.2 us | 11.05x | 165 B | 0 B | 2184 B | 1368 B |
| text | text vlw paragraph alpha | cached | 82.0 us | 40.7 us | 2.01x | 26.3 KB | 13.9 KB | 2240 B | 1888 B |
| text | text vlw paragraph clipped 100x60 |  | 1.15 ms | 53.7 us | 21.39x | 165 B | 0 B | 1992 B | 1352 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.2 us | 8936 ns | 2.26x | 26.3 KB | 10.1 KB | 2240 B | 1872 B |
| text | text ttf label |  | 1.16 ms | 23.7 us | 48.65x | 2633 B | 1536 B | 2832 B | 3256 B |
| text | text ttf label | cached | 3875 ns | 1744 ns | 2.22x | 8707 B | 9814 B | 2992 B | 2968 B |
| text | text otf label |  | 61.8 us | 32.8 us | 1.89x | 2636 B | 1536 B | 2696 B | 3272 B |
| text | text otf label | cached | 3844 ns | 1732 ns | 2.22x | 8727 B | 14.0 KB | 2912 B | 2984 B |
| text | text ttf paragraph |  | 32.07 ms | 482.5 us | 66.46x | 2886 B | 1536 B | 3016 B | 3256 B |
| text | text ttf paragraph | cached | 83.6 us | 33.8 us | 2.47x | 28.8 KB | 15.7 KB | 2696 B | 2968 B |
| text | text otf paragraph |  | 1.66 ms | 934.8 us | 1.77x | 3390 B | 1536 B | 2768 B | 3272 B |
| text | text otf paragraph | cached | 90.6 us | 49.9 us | 1.81x | 28.7 KB | 20.2 KB | 2696 B | 2984 B |
| image | photo jpg 320x240 |  | 496.6 us | 400.2 us | 1.24x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg at 1/2 |  | 472.1 us | 213.3 us | 2.21x | 5352 B | 7536 B | 1008 B | 1720 B |
| image | photo jpg at 1/8 |  | 189.2 us | 95.7 us | 1.98x | 5352 B | 7176 B | 1008 B | 1720 B |
| image | photo jpg clipped to 100x60 |  | 420.0 us | 79.8 us | 5.26x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg in 5 strips |  | 2.15 ms | 608.7 us | 3.53x | 5352 B | 8688 B | 1056 B | 1512 B |
| image | photo png 320x240 |  | 6.71 ms | 694.4 us | 9.66x | 43.9 KB | 37.7 KB | 1664 B | 2304 B |
| image | photo png clipped to 100x60 |  | 4.40 ms | 494.6 us | 8.90x | 43.9 KB | 37.7 KB | 1664 B | 2008 B |
| image | sprite png 64x64 alpha |  | 349.7 us | 39.2 us | 8.92x | 43.2 KB | 36.3 KB | 1464 B | 2008 B |
| image | tvg shield 24x24 |  | 4349 ns | 4576 ns | 0.95x | 14.1 KB | 3976 B | 2872 B | 3320 B |
| image | tvg shield at 8x |  | 28.1 us | 24.8 us | 1.13x | 42.1 KB | 6304 B | 3736 B | 3096 B |
| image | tvg everything at 0.3 |  | 372.4 us | 364.2 us | 1.02x | 15.6 KB | 6440 B | 4024 B | 3448 B |
| image | svg dial 24x24 |  | 31.2 us | 29.8 us | 1.05x | 14.6 KB | 7176 B | 4488 B | 3632 B |
| image | svg dial at 8x |  | 90.6 us | 108.0 us | 0.84x | 42.6 KB | 11.3 KB | 4488 B | 3504 B |
| image | svg harbor 320x240 |  | 1.18 ms | 369.2 us | 3.19x | 29.4 KB | 13.1 KB | 5832 B | 4360 B |
| image | photo jpg dimensions |  | 102 ns | 45 ns | 2.27x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 28 ns | 16 ns | 1.74x | 0 B | 0 B | 136 B | 136 B |
| image | photo jpg at 0.4 |  |  | 279.8 us |  |  | 13.4 KB |  | 1592 B |
| image | photo png at 0.4 |  |  | 759.8 us |  |  | 40.0 KB |  | 2008 B |
| image | photo jpg turned 90 |  |  | 321.7 us |  |  | 8688 B |  | 1496 B |
| image | photo png turned 90 |  |  | 791.2 us |  |  | 37.7 KB |  | 2008 B |
| image | photo jpg fit to 200x200 |  |  | 569.2 us |  |  | 27.0 KB |  | 1944 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 564.5 us |  |  | 27.0 KB |  | 1944 B |
| image | photo png fit to 200x200 |  |  | 859.1 us |  |  | 41.2 KB |  | 2376 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 209.8 us |  |  | 7536 B |  | 1848 B |
| image | photo jpg rotated 10deg |  |  | 4.14 ms |  |  | 27.4 KB |  | 3800 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.38 ms |  |  | 25.5 KB |  | 3568 B |
| image | photo jpg in an ellipse |  |  | 737.8 us |  |  | 49.1 KB |  | 3856 B |
| image | photo jpg dithered bayer |  |  | 1.04 ms |  |  | 25.2 KB |  | 3296 B |
| image | photo jpg either kind |  |  | 397.5 us |  |  | 8688 B |  | 1608 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.27 ms | 551.9 us | 2.30x | 3840 B | 5376 B | 1272 B | 2328 B |
| dither | photo 160x120 to ega nearest |  |  | 391.3 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.39 ms |  |  | 11.5 KB |  | 2360 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 179.5 us |  |  | 2816 B |  | 2024 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 145.4 us |  |  | 1024 B |  | 1968 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 117.6 us |  |  | 1024 B |  | 2000 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 58.2 us |  |  | 3280 B |  | 2592 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 148.7 us |  |  | 4304 B |  | 2448 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 187.0 us |  |  | 4304 B |  | 2416 B |
| dither | linear rrect 200x150 ega bayer |  |  | 683.2 us |  |  | 14.2 KB |  | 2688 B |
| dither | color rrect 200x150 ega bayer |  |  | 200.6 us |  |  | 1744 B |  | 1960 B |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns | 402 ns | 1.10x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6220 ns | 2368 ns | 2.63x | 0 B | 0 B | 424 B | 400 B |
| fmt | 1bpp text fon paragraph |  | 220.5 us | 33.6 us | 6.56x | 78 B | 0 B | 1080 B | 1336 B |
| fmt | 1bpp line diagonal 290x190 |  | 5828 ns | 2087 ns | 2.79x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3482 ns | 9.76x | 0 B | 0 B | 88 B | 176 B |
| fmt | rgb888 filled ellipse 200x150 |  | 32.9 us | 3811 ns | 8.62x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 7366 ns | 1019 ns | 7.23x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.8 us | 4161 ns | 2.58x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2992 ns | 1883 ns | 1.59x | 0 B | 0 B | 0 B | 16 B |
| pixel | bitmap clear 320x240 |  | 1959 ns | 2013 ns | 0.97x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 610.7 us |  |  | 2048 B |  | 2728 B |
| gfx3 | text ttf outlines | cached |  | 608.1 us |  |  | 2048 B |  | 2664 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 797.7 us |  |  | 2048 B |  | 2984 B |
| gfx3 | text ttf text_edges | cached |  | 3.07 ms |  |  | 32.0 KB |  | 3088 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.62 ms |  |  | 32.0 KB |  | 1352 B |
| gfx3 | text fon paragraph no wrap |  |  | 28.3 us |  |  | 0 B |  | 1352 B |
| gfx3 | text fon paragraph no wrap | cached |  | 17.7 us |  |  | 10194 B |  | 2344 B |
| gfx3 | text vlw wrapped at words |  |  | 112.6 us |  |  | 0 B |  | 1288 B |
| gfx3 | text vlw wrapped at words | cached |  | 40.1 us |  |  | 13.9 KB |  | 1888 B |
| gfx3 | text vlw wrapped centered |  |  | 143.2 us |  |  | 0 B |  | 1288 B |
| gfx3 | text vlw wrapped centered | cached |  | 43.4 us |  |  | 13.9 KB |  | 1888 B |
| gfx3 | text vlw wrapped r90 |  |  | 273.4 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped r90 | cached |  | 42.2 us |  |  | 14.0 KB |  | 1888 B |
| gfx3 | text fon resized 13 to 18 |  |  | 898.7 us |  |  | 0 B |  | 2008 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 62.8 us |  |  | 18.9 KB |  | 2416 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 321.7 us |  |  | 0 B |  | 1912 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 30.9 us |  |  | 12.2 KB |  | 1888 B |
| gfx3 | text vlw gradient |  |  | 577.4 us |  |  | 512 B |  | 3368 B |
| gfx3 | text vlw gradient | cached |  | 500.1 us |  |  | 14.4 KB |  | 2920 B |
| gfx3 | arc 270deg 200x150 |  |  | 1912 ns |  |  | 0 B |  | 576 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2646 ns |  |  | 0 B |  | 560 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1460 ns |  |  | 0 B |  | 824 B |
| gfx3 | polyline zigzag 32pt |  |  | 5438 ns |  |  | 0 B |  | 224 B |
| gfx3 | polygon star 10pt alpha |  |  | 3404 ns |  |  | 0 B |  | 384 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6563 ns |  |  | 0 B |  | 352 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 2573 ns |  |  | 0 B |  | 280 B |
| gfx3 | math isqrt x1024 |  |  | 27.8 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 295 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 2001 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1212 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2014 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1451 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5686 ns |  |  | 0 B |  | 384 B |
| shadow | button 120x40 r8 b16 | aa |  | 21.5 us |  |  | 1024 B |  | 1872 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 21.3 us |  |  | 1024 B |  | 1760 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 27.0 us |  |  | 5120 B |  | 3152 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 26.5 us |  |  | 12.8 KB |  | 3040 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 11.9 us |  |  | 3364 B |  | 2872 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 11.5 us |  |  | 3364 B |  | 2760 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 9059 ns |  |  | 4096 B |  | 2800 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 6705 ns |  |  | 22.1 KB |  | 2720 B |
| shadow | card 240x160 r12 b8 | aa |  | 24.0 us |  |  | 1120 B |  | 2040 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 24.0 us |  |  | 1120 B |  | 1760 B |
| shadow | card 240x160 r12 b24 | aa |  | 59.8 us |  |  | 1024 B |  | 1872 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 58.9 us |  |  | 1024 B |  | 1760 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 62.5 us |  |  | 1024 B |  | 1904 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 62.9 us |  |  | 1024 B |  | 1792 B |
| shadow | ellipse 120x120 b16 | aa |  | 87.3 us |  |  | 1024 B |  | 2000 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 87.4 us |  |  | 1024 B |  | 1888 B |
| shadow | path heart 2 cubics b16 | aa |  | 150.7 us |  |  | 4096 B |  | 3104 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 89.8 us |  |  | 41.9 KB |  | 2992 B |
| aa | line w1 290x190 | aa | 88.0 us | 5440 ns | 16.18x | 293 B | 0 B | 1016 B | 1648 B |
| aa | line w1 290x190 | aa+cache | 87.8 us | 5454 ns | 16.11x | 293 B | 0 B | 1016 B | 1536 B |
| aa | line w1 290x190 | canvas | 15.9 us |  |  | 25.3 KB |  | 2888 B |  |
| aa | line w5 290x190 | aa | 96.9 us | 12.7 us | 7.61x | 297 B | 1516 B | 1016 B | 1560 B |
| aa | line w5 290x190 | aa+cache | 97.4 us | 12.7 us | 7.68x | 297 B | 1516 B | 1016 B | 1288 B |
| aa | line w5 290x190 | canvas | 20.3 us |  |  | 41.3 KB |  | 2888 B |  |
| aa | line w3 short 20x6 | aa | 735 ns | 430 ns | 1.71x | 25 B | 0 B | 1016 B | 1648 B |
| aa | line w3 short 20x6 | aa+cache | 724 ns | 419 ns | 1.73x | 25 B | 0 B | 1016 B | 1536 B |
| aa | line w3 short 20x6 | canvas | 1923 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 133.2 us | 103.7 us | 1.28x | 1324 B | 0 B | 1160 B | 1664 B |
| aa | polyline 32pt w3 round | aa+cache | 132.1 us | 114.4 us | 1.16x | 1324 B | 8956 B | 1160 B | 1696 B |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  | 267.9 KB |  | 3744 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.4 us | 68.5 us | 1.89x | 4944 B | 4096 B | 1456 B | 2176 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.2 us | 32.4 us | 3.98x | 4944 B | 10.4 KB | 1160 B | 1544 B |
| aa | graph 101pt w4 bevel alpha | canvas | 91.4 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1756 ns | 1225 ns | 1.43x | 3376 B | 512 B | 1384 B | 1656 B |
| aa | graph tail 5pt clipped | aa+cache | 1706 ns | 1149 ns | 1.48x | 3376 B | 512 B | 1160 B | 1544 B |
| aa | graph tail 5pt clipped | canvas | 2661 ns |  |  | 11.4 KB |  | 2352 B |  |
| aa | polygon star w2 miter | aa | 51.8 us | 18.1 us | 2.86x | 4260 B | 2340 B | 1424 B | 1720 B |
| aa | polygon star w2 miter | aa+cache | 51.9 us | 18.1 us | 2.86x | 4260 B | 2340 B | 1128 B | 1608 B |
| aa | polygon star w2 miter | canvas | 70.3 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1630 ns | 1050 ns | 1.55x | 26 B | 512 B | 1016 B | 1776 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1562 ns | 1019 ns | 1.53x | 26 B | 512 B | 1016 B | 1664 B |
| aa | filled rrect 24x24 r6 | canvas | 1521 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 22.7 us | 5314 ns | 4.28x | 202 B | 1744 B | 1016 B | 1784 B |
| aa | filled rrect 200x150 r24 | aa+cache | 22.9 us | 5100 ns | 4.49x | 202 B | 1744 B | 1016 B | 1664 B |
| aa | filled rrect 200x150 r24 | canvas | 7012 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.4 us | 7330 ns | 9.47x | 202 B | 2648 B | 968 B | 1992 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.8 us | 6822 ns | 10.23x | 202 B | 2648 B | 968 B | 1880 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.8 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 986 ns | 919 ns | 1.07x | 18 B | 512 B | 984 B | 1232 B |
| aa | filled circle r8 | aa+cache | 960 ns | 889 ns | 1.08x | 18 B | 512 B | 984 B | 1120 B |
| aa | filled circle r8 | canvas | 1633 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 60.1 us | 11.9 us | 5.04x | 202 B | 2496 B | 984 B | 1512 B |
| aa | filled circle r100 | aa+cache | 60.4 us | 11.8 us | 5.12x | 202 B | 2496 B | 984 B | 1176 B |
| aa | filled circle r100 | canvas | 19.6 us |  |  | 25.5 KB |  | 2888 B |  |
| aa | filled arc 270deg r60 | aa | 39.9 us | 7609 ns | 5.25x | 122 B | 1588 B | 984 B | 1528 B |
| aa | filled arc 270deg r60 | aa+cache | 40.7 us | 7033 ns | 5.79x | 122 B | 1588 B | 984 B | 1192 B |
| aa | filled arc 270deg r60 | canvas | 9992 ns |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 27.8 us | 11.4 us | 2.44x | 122 B | 2544 B | 1064 B | 1704 B |
| aa | arc 270deg r60 w4 | aa+cache | 27.8 us | 10.4 us | 2.66x | 122 B | 2544 B | 1064 B | 1592 B |
| aa | arc 270deg r60 w4 | canvas | 23.5 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 27.2 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.2 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | paint rrect 200x150 linear | canvas | 300.1 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 310.5 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 349.8 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 312.1 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 439.9 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 297.7 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 368.1 us |  |  | 26.7 KB |  | 3072 B |  |
| aa | paint rrect 24x24 linear | canvas | 8972 ns |  |  | 12.7 KB |  | 2376 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 96.9 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 399.8 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.30 ms | 96.5 us | 23.89x | 0 B | 0 B | 632 B | 2016 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.68 ms | 1.13 ms | 6.78x | 0 B | 0 B | 944 B | 1904 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 453.6 us | 62.4 us | 7.27x | 0 B | 0 B | 408 B | 1708 B |
| aa | filled path heart 2 cubics | canvas | 20.7 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.8 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.3 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 13.5 us |  |  | 1240 B |  | 1496 B |
| aa | filled polygon star 10pt | aa+cache |  | 13.4 us |  |  | 1240 B |  | 1160 B |
| aa | filled polygon star 10pt evenodd | aa |  | 16.9 us |  |  | 1240 B |  | 1272 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.9 us |  |  | 1240 B |  | 1160 B |
| aa | paint rrect 200x150 linear | aa |  | 58.8 us |  |  | 3280 B |  | 2720 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 58.7 us |  |  | 3280 B |  | 2608 B |
| aa | paint rrect 200x150 radial | aa |  | 182.3 us |  |  | 3280 B |  | 3104 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 181.9 us |  |  | 3280 B |  | 2992 B |
| aa | paint rrect 200x150 texture | aa |  | 79.0 us |  |  | 1744 B |  | 2368 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 78.2 us |  |  | 1744 B |  | 2256 B |
| aa | paint rrect 200x150 radial focal | aa |  | 498.9 us |  |  | 3280 B |  | 3160 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 501.3 us |  |  | 3280 B |  | 3048 B |
| aa | paint rrect 200x150 conic | aa |  | 118.9 us |  |  | 3280 B |  | 3000 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 118.4 us |  |  | 3280 B |  | 2888 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 305.3 us |  |  | 1744 B |  | 2704 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 306.3 us |  |  | 1744 B |  | 2592 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 125.1 us |  |  | 1744 B |  | 2396 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 124.2 us |  |  | 1744 B |  | 2284 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 65.0 us |  |  | 3280 B |  | 2720 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 64.4 us |  |  | 3280 B |  | 2608 B |
| aa | paint circle r100 linear alpha | aa |  | 125.5 us |  |  | 4544 B |  | 2256 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 124.9 us |  |  | 4544 B |  | 2144 B |
| aa | paint rrect 24x24 linear | aa |  | 13.4 us |  |  | 1536 B |  | 2736 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 13.6 us |  |  | 1536 B |  | 2624 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 31.8 us |  |  | 4460 B |  | 2688 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 31.9 us |  |  | 4460 B |  | 2576 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 62.9 us |  |  | 0 B |  | 1596 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.16 ms |  |  | 0 B |  | 1792 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 96.5 us |  |  | 0 B |  | 1904 B |
| aa | stroke circle r100 w3 | aa |  | 20.0 us |  |  | 4052 B |  | 1528 B |
| aa | stroke circle r100 w3 | aa+cache |  | 19.5 us |  |  | 4052 B |  | 1336 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 188.2 us |  |  | 0 B |  | 1960 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 188.1 us |  |  | 0 B |  | 1848 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 34.7 us |  |  | 4096 B |  | 2640 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 20.9 us |  |  | 8684 B |  | 2480 B |
| aa | filled path heart 2 cubics | aa |  | 10.6 us |  |  | 2996 B |  | 1960 B |
| aa | filled path heart 2 cubics | aa+cache |  | 9966 ns |  |  | 2996 B |  | 1624 B |
| aa | filled path circle r100 2 arcs | aa |  | 13.3 us |  |  | 2784 B |  | 1976 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 12.9 us |  |  | 2784 B |  | 1640 B |
| aa | filled path cloud 7 quads | aa |  | 7882 ns |  |  | 2956 B |  | 1976 B |
| aa | filled path cloud 7 quads | aa+cache |  | 7399 ns |  |  | 2956 B |  | 1640 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 13.0 us |  |  | 1240 B |  | 1160 B |
| aa | filled circle r100 alpha | aa+cache |  | 12.7 us |  |  | 2496 B |  | 1176 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 9959 ns |  |  | 2996 B |  | 1784 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 11.9 us |  |  | 2784 B |  | 1160 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9176 ns |  |  | 20.6 KB |  | 1712 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 14.3 us |  |  | 1536 B |  | 1240 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 13.7 us |  |  | 2124 B |  | 1592 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 13.5 us |  |  | 2124 B |  | 1656 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9540 ns |  |  | 18.5 KB |  | 1584 B |
| strips | text ttf paragraph | whole | 84.8 us | 33.5 us | 2.53x | 28.8 KB | 15.7 KB | 3152 B | 2968 B |
| strips | text ttf paragraph | strips | 118.7 us | 41.5 us | 2.86x | 28.8 KB | 15.2 KB | 3064 B | 3000 B |
| strips | filled rrect 200x150 r24 | whole | 23.1 us | 5123 ns | 4.51x | 202 B | 1744 B | 1016 B | 1736 B |
| strips | filled rrect 200x150 r24 | strips | 22.9 us | 5895 ns | 3.88x | 202 B | 1104 B | 1064 B | 1696 B |
| strips | rrect stroke 200x150 r24 w3 | whole | 69.9 us | 6829 ns | 10.23x | 202 B | 2648 B | 968 B | 1816 B |
| strips | rrect stroke 200x150 r24 w3 | strips | 69.6 us | 8312 ns | 8.37x | 202 B | 2512 B | 1016 B | 1832 B |
| strips | graph 101pt w4 bevel alpha | whole | 135.8 us | 34.3 us | 3.96x | 4960 B | 10.5 KB | 1384 B | 1936 B |
| strips | graph 101pt w4 bevel alpha | strips | 136.5 us | 40.5 us | 3.37x | 4960 B | 7400 B | 1400 B | 1688 B |
| strips | filled rectangle 200x150 | whole | 1848 ns | 1737 ns | 1.06x | 0 B | 0 B | 88 B | 208 B |
| strips | filled rectangle 200x150 | strips | 1963 ns | 1842 ns | 1.07x | 0 B | 0 B | 136 B | 176 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.0 us | 87.8 us | 15.9 us | 5440 ns | 5454 ns | 16.18x | 16.11x | 2.92x |
| line w5 290x190 | 96.9 us | 97.4 us | 20.3 us | 12.7 us | 12.7 us | 7.61x | 7.68x | 1.60x |
| line w3 short 20x6 | 735 ns | 724 ns | 1923 ns | 430 ns | 419 ns | 1.71x | 1.73x | 4.58x |
| polyline 32pt w3 round | 133.2 us | 132.1 us | 1.09 ms | 103.7 us | 114.4 us | 1.28x | 1.16x | 9.51x |
| graph 101pt w4 bevel alpha | 129.4 us | 129.2 us | 91.4 us | 68.5 us | 32.4 us | 1.89x | 3.98x | 2.82x |
| graph tail 5pt clipped | 1756 ns | 1706 ns | 2661 ns | 1225 ns | 1149 ns | 1.43x | 1.48x | 2.32x |
| polygon star w2 miter | 51.8 us | 51.9 us | 70.3 us | 18.1 us | 18.1 us | 2.86x | 2.86x | 3.88x |
| filled rrect 24x24 r6 | 1630 ns | 1562 ns | 1521 ns | 1050 ns | 1019 ns | 1.55x | 1.53x | 1.49x |
| filled rrect 200x150 r24 | 22.7 us | 22.9 us | 7012 ns | 5314 ns | 5100 ns | 4.28x | 4.49x | 1.37x |
| rrect stroke 200x150 r24 w3 | 69.4 us | 69.8 us | 23.8 us | 7330 ns | 6822 ns | 9.47x | 10.23x | 3.49x |
| filled circle r8 | 986 ns | 960 ns | 1633 ns | 919 ns | 889 ns | 1.07x | 1.08x | 1.84x |
| filled circle r100 | 60.1 us | 60.4 us | 19.6 us | 11.9 us | 11.8 us | 5.04x | 5.12x | 1.66x |
| filled arc 270deg r60 | 39.9 us | 40.7 us | 9992 ns | 7609 ns | 7033 ns | 5.25x | 5.79x | 1.42x |
| arc 270deg r60 w4 | 27.8 us | 27.8 us | 23.5 us | 11.4 us | 10.4 us | 2.44x | 2.66x | 2.25x |
| filled polygon star 10pt |  |  | 27.2 us | 13.5 us | 13.4 us |  |  | 2.03x |
| filled polygon star 10pt evenodd |  |  | 27.2 us | 16.9 us | 16.9 us |  |  | 1.61x |
| paint rrect 200x150 linear |  |  | 300.1 us | 58.8 us | 58.7 us |  |  | 5.11x |
| paint rrect 200x150 radial |  |  | 310.5 us | 182.3 us | 181.9 us |  |  | 1.71x |
| paint rrect 200x150 texture |  |  | 349.8 us | 79.0 us | 78.2 us |  |  | 4.47x |
| paint rrect 200x150 radial focal |  |  | 312.1 us | 498.9 us | 501.3 us |  |  | 0.62x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 439.9 us | 125.1 us | 124.2 us |  |  | 3.54x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 297.7 us | 65.0 us | 64.4 us |  |  | 4.62x |
| paint circle r100 linear alpha |  |  | 368.1 us | 125.5 us | 124.9 us |  |  | 2.95x |
| paint rrect 24x24 linear |  |  | 8972 ns | 13.4 us | 13.6 us |  |  | 0.66x |
| paint stroke rrect 200x150 w8 linear |  |  | 96.9 us | 31.8 us | 31.9 us |  |  | 3.04x |
| paint stretch 32x32 to 200x150 nearest | 453.6 us |  | 399.8 us | 62.4 us | 62.9 us | 7.27x |  | 6.36x |
| paint stretch 32x32 to 200x150 bilinear | 2.30 ms |  |  | 96.5 us | 96.5 us | 23.89x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.68 ms |  |  | 1.13 ms | 1.16 ms | 6.78x |  |  |
| filled path heart 2 cubics |  |  | 20.7 us | 10.6 us | 9966 ns |  |  | 2.07x |
| filled path circle r100 2 arcs |  |  | 19.8 us | 13.3 us | 12.9 us |  |  | 1.54x |
| filled path cloud 7 quads |  |  | 11.3 us | 7882 ns | 7399 ns |  |  | 1.53x |
| paint rrect 200x150 conic |  |  |  | 118.9 us | 118.4 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 305.3 us | 306.3 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 20.0 us | 19.5 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 188.2 us | 188.1 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 34.7 us | 20.9 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 13.0 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 12.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 9959 ns |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 11.9 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9176 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 14.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 13.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 13.5 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9540 ns |  |  |  |
