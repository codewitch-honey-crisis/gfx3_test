## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 506 ns | 110 ns | 4.61x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 7965 ns | 2346 ns | 3.40x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 77 ns | 17 ns | 4.50x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1748 ns | 667 ns | 2.62x | 0 B | 0 B | 248 B | 176 B |
| sram | rectangle 200x40 |  | 256 ns | 59 ns | 4.34x | 0 B | 0 B | 296 B | 144 B |
| sram | filled rectangle 200x40 |  | 507 ns | 444 ns | 1.14x | 0 B | 0 B | 88 B | 128 B |
| sram | filled rectangle 200x40 alpha |  | 9188 ns | 2087 ns | 4.40x | 0 B | 0 B | 128 B | 112 B |
| sram | ellipse 120x40 |  | 1930 ns | 803 ns | 2.40x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1889 ns | 669 ns | 2.82x | 0 B | 0 B | 440 B | 288 B |
| sram | filled ellipse 120x40 alpha |  | 5854 ns | 1555 ns | 3.76x | 0 B | 0 B | 544 B | 368 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1085 ns | 220 ns | 4.94x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1486 ns | 671 ns | 2.22x | 0 B | 0 B | 712 B | 320 B |
| sram | arc quarter 60x20 |  | 650 ns | 331 ns | 1.97x | 0 B | 0 B | 304 B | 608 B |
| sram | filled arc quarter 60x20 |  | 1039 ns | 374 ns | 2.78x | 0 B | 0 B | 568 B | 608 B |
| sram | polygon star 10pt small |  | 2198 ns | 428 ns | 5.13x | 0 B | 0 B | 328 B | 304 B |
| sram | filled polygon star 10pt small evenodd |  | 3310 ns | 1260 ns | 2.63x | 0 B | 0 B | 280 B | 400 B |
| sram | aa line w1 300x40 | aa | 21.2 us | 8268 ns | 2.57x | 302 B | 0 B | 1216 B | 2304 B |
| sram | aa line w1 300x40 | aa+cache | 21.2 us | 4162 ns | 5.09x | 302 B | 8192 B | 1016 B | 1224 B |
| sram | aa line w3 short 20x6 | aa | 734 ns | 1045 ns | 0.70x | 25 B | 0 B | 1016 B | 1984 B |
| sram | aa line w3 short 20x6 | aa+cache | 713 ns | 1038 ns | 0.69x | 25 B | 512 B | 1016 B | 1376 B |
| sram | aa polyline 32pt w3 round | aa | 39.9 us | 247.7 us | 0.16x | 1324 B | 0 B | 1384 B | 2560 B |
| sram | aa polyline 32pt w3 round | aa+cache | 39.3 us | 53.2 us | 0.74x | 1324 B | 8192 B | 1160 B | 1632 B |
| sram | aa polygon star small w2 miter | aa | 11.3 us | 12.3 us | 0.92x | 3588 B | 0 B | 1352 B | 2576 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.2 us | 4790 ns | 2.34x | 3588 B | 8192 B | 1128 B | 1560 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 20.9 us | 7213 ns | 2.90x | 202 B | 0 B | 1248 B | 2608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 21.0 us | 4082 ns | 5.15x | 202 B | 8192 B | 968 B | 1512 B |
| sram | aa arc 270deg r20 w4 | aa | 4662 ns | 11.2 us | 0.42x | 42 B | 0 B | 1064 B | 2672 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 4671 ns | 4006 ns | 1.17x | 42 B | 8192 B | 1064 B | 1576 B |
| sram | aa filled circle r8 | aa | 846 ns | 1213 ns | 0.70x | 18 B | 0 B | 984 B | 1744 B |
| sram | aa filled circle r8 | aa+cache | 820 ns | 1222 ns | 0.67x | 18 B | 512 B | 984 B | 1136 B |
| sram | aa filled rrect 200x40 r12 | aa | 8592 ns | 2846 ns | 3.02x | 202 B | 0 B | 1016 B | 2032 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 8473 ns | 2497 ns | 3.39x | 202 B | 6640 B | 1016 B | 1200 B |
| sram | ega 4bpp point x1000 |  | 58.9 us | 31.9 us | 1.85x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 14.8 us | 1394 ns | 10.65x | 0 B | 0 B | 296 B | 368 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4448 ns | 1517 ns | 2.93x | 0 B | 0 B | 472 B | 368 B |
| sram | 1bpp point x1000 |  | 9247 ns | 3007 ns | 3.08x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 196 ns | 99 ns | 1.97x | 0 B | 0 B | 216 B | 112 B |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1652 ns | 15.16x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4159 ns | 4222 ns | 0.99x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 280 ns | 161 ns | 1.74x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4712 ns | 2530 ns | 1.86x | 78 B | 0 B | 1344 B | 1800 B |
| sram | text fon label | cached | 2835 ns | 1848 ns | 1.53x | 6788 B | 7449 B | 1560 B | 1928 B |
| sram | text vlw label |  | 43.9 us | 4997 ns | 8.78x | 117 B | 0 B | 2216 B | 1760 B |
| sram | text vlw label | cached | 3580 ns | 2695 ns | 1.33x | 6812 B | 8179 B | 1992 B | 1928 B |
| sram | text fon 3 lines |  | 39.0 us | 20.8 us | 1.88x | 78 B | 0 B | 1144 B | 1800 B |
| sram | text fon 3 lines | cached | 24.0 us | 16.0 us | 1.50x | 18.6 KB | 8608 B | 2560 B | 2360 B |
| sram | text vlw 3 lines |  | 436.0 us | 42.2 us | 10.33x | 117 B | 0 B | 1992 B | 1760 B |
| sram | text vlw 3 lines | cached | 28.5 us | 21.0 us | 1.35x | 18.8 KB | 10.5 KB | 2560 B | 1952 B |
| sram | text ttf label |  | 1.23 ms | 25.4 us | 48.40x | 2633 B | 1536 B | 2920 B | 3288 B |
| sram | text ttf label | cached | 3839 ns | 2914 ns | 1.32x | 8707 B | 9814 B | 3016 B | 2984 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 17.7 us |  |  | 0 B |  | 2336 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 10.1 us |  |  | 1024 B |  | 1728 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 15.5 us |  |  | 0 B |  | 3904 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.5 us |  |  | 6544 B |  | 2712 B |
| draw | point x1000 |  | 8847 ns | 2532 ns | 3.49x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.67x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 257 ns | 59 ns | 4.38x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6149 ns | 1291 ns | 4.76x | 0 B | 0 B | 248 B | 176 B |
| draw | line short 20x6 |  | 278 ns | 96 ns | 2.92x | 0 B | 0 B | 248 B | 176 B |
| draw | line mostly offscreen |  | 6837 ns | 1346 ns | 5.08x | 0 B | 0 B | 248 B | 176 B |
| draw | rectangle 200x150 |  | 480 ns | 115 ns | 4.18x | 0 B | 0 B | 296 B | 144 B |
| draw | filled rectangle 200x150 |  | 1834 ns | 1647 ns | 1.11x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 44 ns | 1.34x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 320x240 |  | 2988 ns | 1897 ns | 1.57x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 200x150 alpha |  | 34.4 us | 7934 ns | 4.34x | 0 B | 0 B | 128 B | 112 B |
| draw | ellipse 200x150 |  | 3801 ns | 2150 ns | 1.77x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7327 ns | 2627 ns | 2.79x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 16x16 |  | 736 ns | 258 ns | 2.85x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 clipped |  | 5118 ns | 1241 ns | 4.12x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 alpha |  | 32.6 us | 7912 ns | 4.12x | 0 B | 0 B | 544 B | 368 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1549 ns | 630 ns | 2.46x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5448 ns | 2459 ns | 2.22x | 0 B | 0 B | 712 B | 320 B |
| draw | arc quarter 100x75 |  | 1176 ns | 871 ns | 1.35x | 0 B | 0 B | 304 B | 608 B |
| draw | filled arc quarter 100x75 |  | 3777 ns | 1279 ns | 2.95x | 0 B | 0 B | 568 B | 608 B |
| draw | polygon star 10pt |  | 9528 ns | 1982 ns | 4.81x | 0 B | 0 B | 328 B | 240 B |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6574 ns | 2.60x | 0 B | 0 B | 280 B | 400 B |
| draw | copy 565 to 565 64x40 |  | 222 ns | 110 ns | 2.03x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1652 ns | 15.20x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4148 ns | 4217 ns | 0.98x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1882 ns | 1570 ns | 1.20x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4662 ns | 2515 ns | 1.85x | 78 B | 0 B | 1144 B | 1800 B |
| text | text fon label | cached | 2874 ns | 1839 ns | 1.56x | 6788 B | 7449 B | 1528 B | 1928 B |
| text | text vlw label |  | 44.6 us | 5007 ns | 8.90x | 117 B | 0 B | 1992 B | 1760 B |
| text | text vlw label | cached | 3579 ns | 2690 ns | 1.33x | 6812 B | 8179 B | 1992 B | 1928 B |
| text | text fon paragraph |  | 120.1 us | 63.1 us | 1.90x | 78 B | 0 B | 1144 B | 1800 B |
| text | text fon paragraph | cached | 76.1 us | 48.5 us | 1.57x | 25.9 KB | 10194 B | 2560 B | 1928 B |
| text | text vlw paragraph |  | 1.23 ms | 129.8 us | 9.47x | 165 B | 0 B | 1992 B | 1760 B |
| text | text vlw paragraph | cached | 91.2 us | 66.1 us | 1.38x | 26.3 KB | 13.9 KB | 2264 B | 1928 B |
| text | text fon paragraph alpha |  | 106.1 us | 93.2 us | 1.14x | 78 B | 0 B | 1144 B | 1872 B |
| text | text fon paragraph alpha | cached | 64.5 us | 78.7 us | 0.82x | 25.9 KB | 10194 B | 2264 B | 2360 B |
| text | text vlw paragraph alpha |  | 1.22 ms | 145.9 us | 8.33x | 165 B | 0 B | 1992 B | 1776 B |
| text | text vlw paragraph alpha | cached | 81.5 us | 80.6 us | 1.01x | 26.3 KB | 13.9 KB | 2264 B | 1928 B |
| text | text vlw paragraph clipped 100x60 |  | 1.15 ms | 74.4 us | 15.41x | 165 B | 0 B | 1992 B | 1760 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.3 us | 18.4 us | 1.11x | 26.3 KB | 10.1 KB | 2264 B | 1928 B |
| text | text ttf label |  | 1.24 ms | 25.4 us | 48.85x | 2633 B | 1536 B | 2696 B | 3288 B |
| text | text ttf label | cached | 3823 ns | 2938 ns | 1.30x | 8707 B | 9814 B | 3016 B | 2984 B |
| text | text otf label |  | 62.3 us | 34.4 us | 1.81x | 2636 B | 1536 B | 2696 B | 3304 B |
| text | text otf label | cached | 3825 ns | 2962 ns | 1.29x | 8727 B | 14.5 KB | 2912 B | 3000 B |
| text | text ttf paragraph |  | 34.27 ms | 522.7 us | 65.57x | 2886 B | 1536 B | 3016 B | 3288 B |
| text | text ttf paragraph | cached | 82.4 us | 55.8 us | 1.48x | 28.8 KB | 15.7 KB | 2696 B | 2984 B |
| text | text otf paragraph |  | 1.65 ms | 954.7 us | 1.73x | 3390 B | 1536 B | 2696 B | 3304 B |
| text | text otf paragraph | cached | 90.7 us | 98.7 us | 0.92x | 28.7 KB | 20.7 KB | 2888 B | 3000 B |
| image | photo jpg 320x240 |  | 501.4 us | 426.7 us | 1.18x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg at 1/2 |  | 469.0 us | 229.4 us | 2.04x | 5352 B | 7536 B | 1008 B | 1720 B |
| image | photo jpg at 1/8 |  | 190.2 us | 104.7 us | 1.82x | 5352 B | 7176 B | 1008 B | 1720 B |
| image | photo jpg clipped to 100x60 |  | 421.6 us | 83.4 us | 5.06x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg in 5 strips |  | 2.16 ms | 569.1 us | 3.80x | 5352 B | 8688 B | 1056 B | 1512 B |
| image | photo png 320x240 |  | 6.67 ms | 666.2 us | 10.01x | 43.9 KB | 37.7 KB | 1664 B | 2008 B |
| image | photo png clipped to 100x60 |  | 4.45 ms | 425.4 us | 10.45x | 43.9 KB | 37.7 KB | 1664 B | 2008 B |
| image | sprite png 64x64 alpha |  | 358.3 us | 38.3 us | 9.35x | 43.2 KB | 36.3 KB | 1464 B | 2008 B |
| image | tvg shield 24x24 |  | 4345 ns | 4350 ns | 1.00x | 14.1 KB | 6112 B | 2872 B | 3320 B |
| image | tvg shield at 8x |  | 27.4 us | 24.0 us | 1.14x | 42.1 KB | 18.3 KB | 3736 B | 3096 B |
| image | tvg everything at 0.3 |  | 372.1 us | 409.5 us | 0.91x | 15.6 KB | 6716 B | 3832 B | 3448 B |
| image | photo jpg dimensions |  | 102 ns | 44 ns | 2.34x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 28 ns | 24 ns | 1.20x | 0 B | 0 B | 136 B | 168 B |
| image | photo jpg at 0.4 |  |  | 292.2 us |  |  | 13.4 KB |  | 1592 B |
| image | photo png at 0.4 |  |  | 743.1 us |  |  | 40.0 KB |  | 2008 B |
| image | photo jpg turned 90 |  |  | 341.1 us |  |  | 8688 B |  | 1496 B |
| image | photo png turned 90 |  |  | 777.9 us |  |  | 37.7 KB |  | 2008 B |
| image | photo jpg fit to 200x200 |  |  | 562.7 us |  |  | 27.0 KB |  | 1944 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 561.3 us |  |  | 27.0 KB |  | 1944 B |
| image | photo png fit to 200x200 |  |  | 835.8 us |  |  | 41.2 KB |  | 2376 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 215.7 us |  |  | 7536 B |  | 1848 B |
| image | photo jpg rotated 10deg |  |  | 4.10 ms |  |  | 27.4 KB |  | 3656 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.33 ms |  |  | 25.5 KB |  | 3424 B |
| image | photo jpg in an ellipse |  |  | 697.8 us |  |  | 49.1 KB |  | 3680 B |
| image | photo jpg dithered bayer |  |  | 1.02 ms |  |  | 37.3 KB |  | 3280 B |
| image | photo jpg either kind |  |  | 389.9 us |  |  | 8688 B |  | 1608 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.27 ms | 565.2 us | 2.25x | 3840 B | 11.6 KB | 1272 B | 2432 B |
| dither | photo 160x120 to ega nearest |  |  | 383.1 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.42 ms |  |  | 17.9 KB |  | 2488 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 180.3 us |  |  | 9328 B |  | 2008 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 145.6 us |  |  | 7536 B |  | 1952 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 118.9 us |  |  | 7536 B |  | 1984 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 89.2 us |  |  | 11.2 KB |  | 2240 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 149.4 us |  |  | 12.2 KB |  | 2432 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 191.2 us |  |  | 12.2 KB |  | 2400 B |
| dither | linear rrect 200x150 ega bayer |  |  | 721.5 us |  |  | 22.2 KB |  | 2672 B |
| dither | color rrect 200x150 ega bayer |  |  | 212.0 us |  |  | 9912 B |  | 1944 B |
| fmt | 1bpp filled rectangle 200x150 |  | 537 ns | 400 ns | 1.34x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6328 ns | 2274 ns | 2.78x | 0 B | 0 B | 424 B | 384 B |
| fmt | 1bpp text fon paragraph |  | 226.0 us | 102.6 us | 2.20x | 78 B | 0 B | 1080 B | 1752 B |
| fmt | 1bpp line diagonal 290x190 |  | 5899 ns | 2071 ns | 2.85x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 34.7 us | 3490 ns | 9.95x | 0 B | 0 B | 88 B | 160 B |
| fmt | rgb888 filled ellipse 200x150 |  | 33.1 us | 4173 ns | 7.94x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 7208 ns | 1002 ns | 7.19x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4145 ns | 2.56x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2958 ns | 1880 ns | 1.57x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 2016 ns | 2095 ns | 0.96x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 717.9 us |  |  | 1044 B |  | 2768 B |
| gfx3 | text ttf outlines | cached |  | 707.9 us |  |  | 1044 B |  | 2704 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 885.7 us |  |  | 1184 B |  | 2848 B |
| gfx3 | text ttf text_edges | cached |  | 2.94 ms |  |  | 32.0 KB |  | 3024 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.60 ms |  |  | 32.0 KB |  | 1336 B |
| gfx3 | text fon paragraph no wrap |  |  | 53.4 us |  |  | 0 B |  | 1864 B |
| gfx3 | text fon paragraph no wrap | cached |  | 43.9 us |  |  | 10194 B |  | 2592 B |
| gfx3 | text vlw wrapped at words |  |  | 135.8 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped at words | cached |  | 66.7 us |  |  | 13.9 KB |  | 2088 B |
| gfx3 | text vlw wrapped centered |  |  | 169.0 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped centered | cached |  | 70.8 us |  |  | 13.9 KB |  | 2088 B |
| gfx3 | text vlw wrapped r90 |  |  | 134.8 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped r90 | cached |  | 61.7 us |  |  | 14.0 KB |  | 2088 B |
| gfx3 | text fon resized 13 to 18 |  |  | 954.2 us |  |  | 0 B |  | 2184 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 111.3 us |  |  | 18.9 KB |  | 2520 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 345.1 us |  |  | 0 B |  | 2088 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 58.9 us |  |  | 12.2 KB |  | 2520 B |
| gfx3 | text vlw gradient |  |  | 577.4 us |  |  | 512 B |  | 3192 B |
| gfx3 | text vlw gradient | cached |  | 505.7 us |  |  | 14.4 KB |  | 2760 B |
| gfx3 | arc 270deg 200x150 |  |  | 2135 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2719 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1447 ns |  |  | 0 B |  | 808 B |
| gfx3 | polyline zigzag 32pt |  |  | 5234 ns |  |  | 0 B |  | 208 B |
| gfx3 | polygon star 10pt alpha |  |  | 4200 ns |  |  | 0 B |  | 256 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6612 ns |  |  | 0 B |  | 400 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3538 ns |  |  | 0 B |  | 408 B |
| gfx3 | math isqrt x1024 |  |  | 26.8 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 291 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1979 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1208 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2013 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1435 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5679 ns |  |  | 0 B |  | 368 B |
| shadow | button 120x40 r8 b16 | aa |  | 21.5 us |  |  | 1024 B |  | 1840 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 21.5 us |  |  | 1024 B |  | 1728 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 27.6 us |  |  | 5120 B |  | 3072 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 26.5 us |  |  | 12.8 KB |  | 2960 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 12.2 us |  |  | 5472 B |  | 2824 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 12.0 us |  |  | 6864 B |  | 2712 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 9334 ns |  |  | 4096 B |  | 2624 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 6772 ns |  |  | 22.8 KB |  | 2512 B |
| shadow | card 240x160 r12 b8 | aa |  | 24.0 us |  |  | 1120 B |  | 2024 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 23.9 us |  |  | 1120 B |  | 1728 B |
| shadow | card 240x160 r12 b24 | aa |  | 60.4 us |  |  | 1024 B |  | 1840 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 60.6 us |  |  | 1024 B |  | 1728 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 62.7 us |  |  | 1024 B |  | 1872 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 62.5 us |  |  | 1024 B |  | 1760 B |
| shadow | ellipse 120x120 b16 | aa |  | 86.0 us |  |  | 1024 B |  | 1968 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 86.3 us |  |  | 1024 B |  | 1856 B |
| shadow | path heart 2 cubics b16 | aa |  | 151.7 us |  |  | 4096 B |  | 3024 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 90.4 us |  |  | 53.1 KB |  | 2912 B |
| aa | line w1 290x190 | aa | 87.7 us | 9717 ns | 9.02x | 293 B | 4096 B | 1016 B | 1336 B |
| aa | line w1 290x190 | aa+cache | 87.0 us | 9654 ns | 9.01x | 293 B | 13.4 KB | 1016 B | 1400 B |
| aa | line w1 290x190 | canvas | 15.8 us |  |  | 25.3 KB |  | 2888 B |  |
| aa | line w5 290x190 | aa | 95.4 us | 16.1 us | 5.92x | 297 B | 4096 B | 1016 B | 1336 B |
| aa | line w5 290x190 | aa+cache | 95.5 us | 16.1 us | 5.92x | 297 B | 15.1 KB | 1016 B | 1400 B |
| aa | line w5 290x190 | canvas | 20.0 us |  |  | 41.3 KB |  | 2888 B |  |
| aa | line w3 short 20x6 | aa | 727 ns | 1097 ns | 0.66x | 25 B | 512 B | 1016 B | 1488 B |
| aa | line w3 short 20x6 | aa+cache | 699 ns | 1037 ns | 0.67x | 25 B | 512 B | 1016 B | 1376 B |
| aa | line w3 short 20x6 | canvas | 1903 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 118.1 us | 194.2 us | 0.61x | 1324 B | 4096 B | 1160 B | 2064 B |
| aa | polyline 32pt w3 round | aa+cache | 118.4 us | 138.9 us | 0.85x | 1324 B | 117.0 KB | 1160 B | 1632 B |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  | 267.9 KB |  | 2968 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.1 us | 92.6 us | 1.39x | 4944 B | 4096 B | 1384 B | 2080 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.2 us | 42.4 us | 3.05x | 4944 B | 100.4 KB | 1160 B | 1480 B |
| aa | graph 101pt w4 bevel alpha | canvas | 91.6 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1748 ns | 1370 ns | 1.28x | 3376 B | 512 B | 1384 B | 1592 B |
| aa | graph tail 5pt clipped | aa+cache | 1701 ns | 1289 ns | 1.32x | 3376 B | 512 B | 1160 B | 1480 B |
| aa | graph tail 5pt clipped | canvas | 2647 ns |  |  | 11.4 KB |  | 1800 B |  |
| aa | polygon star w2 miter | aa | 52.2 us | 26.4 us | 1.98x | 4260 B | 4096 B | 1352 B | 1672 B |
| aa | polygon star w2 miter | aa+cache | 51.7 us | 25.9 us | 2.00x | 4260 B | 33.9 KB | 1128 B | 1560 B |
| aa | polygon star w2 miter | canvas | 71.1 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1531 ns | 1540 ns | 0.99x | 26 B | 512 B | 1016 B | 1352 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1498 ns | 1487 ns | 1.01x | 26 B | 512 B | 1016 B | 1200 B |
| aa | filled rrect 24x24 r6 | canvas | 1539 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 21.4 us | 7886 ns | 2.72x | 202 B | 4096 B | 1016 B | 1496 B |
| aa | filled rrect 200x150 r24 | aa+cache | 21.3 us | 7920 ns | 2.69x | 202 B | 9912 B | 1016 B | 1384 B |
| aa | filled rrect 200x150 r24 | canvas | 6911 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 71.6 us | 12.3 us | 5.80x | 202 B | 4096 B | 968 B | 1624 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.7 us | 12.2 us | 5.71x | 202 B | 26.8 KB | 968 B | 1632 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 24.0 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 852 ns | 1267 ns | 0.67x | 18 B | 512 B | 984 B | 1248 B |
| aa | filled circle r8 | aa+cache | 830 ns | 1212 ns | 0.69x | 18 B | 512 B | 984 B | 1136 B |
| aa | filled circle r8 | canvas | 1651 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 58.9 us | 14.9 us | 3.95x | 202 B | 4096 B | 984 B | 1272 B |
| aa | filled circle r100 | aa+cache | 59.2 us | 14.8 us | 3.98x | 202 B | 11.7 KB | 984 B | 1384 B |
| aa | filled circle r100 | canvas | 19.5 us |  |  | 25.5 KB |  | 2888 B |  |
| aa | filled arc 270deg r60 | aa | 41.1 us | 8674 ns | 4.74x | 122 B | 4096 B | 984 B | 1272 B |
| aa | filled arc 270deg r60 | aa+cache | 40.9 us | 8546 ns | 4.78x | 122 B | 10.3 KB | 984 B | 1384 B |
| aa | filled arc 270deg r60 | canvas | 10.0 us |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 25.2 us | 11.1 us | 2.28x | 122 B | 4096 B | 1064 B | 1688 B |
| aa | arc 270deg r60 w4 | aa+cache | 25.4 us | 10.9 us | 2.32x | 122 B | 19.7 KB | 1064 B | 1576 B |
| aa | arc 270deg r60 w4 | canvas | 23.4 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 27.1 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.0 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | paint rrect 200x150 linear | canvas | 305.7 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 317.5 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 355.2 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 319.0 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 451.7 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 305.1 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 376.8 us |  |  | 26.7 KB |  | 3000 B |  |
| aa | paint rrect 24x24 linear | canvas | 9136 ns |  |  | 12.7 KB |  | 2352 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 98.3 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 408.8 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 361.4 us | 6.38x | 0 B | 4096 B | 632 B | 2272 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.69 ms | 1.11 ms | 6.93x | 0 B | 4096 B | 944 B | 2304 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 452.7 us | 78.9 us | 5.74x | 0 B | 4096 B | 408 B | 2108 B |
| aa | filled path heart 2 cubics | canvas | 20.8 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.8 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.4 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 17.2 us |  |  | 4096 B |  | 1240 B |
| aa | filled polygon star 10pt | aa+cache |  | 16.9 us |  |  | 12.7 KB |  | 1352 B |
| aa | filled polygon star 10pt evenodd | aa |  | 17.3 us |  |  | 4096 B |  | 1240 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 17.2 us |  |  | 12.7 KB |  | 1352 B |
| aa | paint rrect 200x150 linear | aa |  | 88.8 us |  |  | 5120 B |  | 2448 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 88.4 us |  |  | 11.2 KB |  | 2336 B |
| aa | paint rrect 200x150 radial | aa |  | 215.7 us |  |  | 5120 B |  | 2576 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 214.8 us |  |  | 11.2 KB |  | 2464 B |
| aa | paint rrect 200x150 texture | aa |  | 90.4 us |  |  | 4096 B |  | 1728 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 90.2 us |  |  | 9912 B |  | 1616 B |
| aa | paint rrect 200x150 radial focal | aa |  | 517.6 us |  |  | 5120 B |  | 2616 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 519.7 us |  |  | 11.2 KB |  | 2504 B |
| aa | paint rrect 200x150 conic | aa |  | 160.5 us |  |  | 5120 B |  | 2264 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 160.9 us |  |  | 11.2 KB |  | 2152 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 478.1 us |  |  | 4096 B |  | 1920 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 479.7 us |  |  | 9912 B |  | 1808 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 138.2 us |  |  | 4096 B |  | 1756 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 138.2 us |  |  | 9912 B |  | 1644 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 100.3 us |  |  | 5120 B |  | 2448 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 100.0 us |  |  | 11.2 KB |  | 2336 B |
| aa | paint circle r100 linear alpha | aa |  | 122.2 us |  |  | 5376 B |  | 2160 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 123.4 us |  |  | 13.7 KB |  | 2048 B |
| aa | paint rrect 24x24 linear | aa |  | 14.3 us |  |  | 1536 B |  | 2448 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.4 us |  |  | 1536 B |  | 2336 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 41.9 us |  |  | 5120 B |  | 2432 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 42.3 us |  |  | 35.2 KB |  | 2320 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 80.8 us |  |  | 9336 B |  | 1996 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.10 ms |  |  | 9336 B |  | 2192 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 357.8 us |  |  | 9336 B |  | 2160 B |
| aa | stroke circle r100 w3 | aa |  | 21.0 us |  |  | 4096 B |  | 1432 B |
| aa | stroke circle r100 w3 | aa+cache |  | 20.9 us |  |  | 26.9 KB |  | 1400 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 1.00 ms |  |  | 4096 B |  | 2144 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 346.9 us |  |  | 173.5 KB |  | 1744 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 89.8 us |  |  | 4096 B |  | 2880 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 28.7 us |  |  | 25.5 KB |  | 2448 B |
| aa | filled path heart 2 cubics | aa |  | 12.7 us |  |  | 4096 B |  | 1736 B |
| aa | filled path heart 2 cubics | aa+cache |  | 12.6 us |  |  | 14.0 KB |  | 1920 B |
| aa | filled path circle r100 2 arcs | aa |  | 16.7 us |  |  | 4096 B |  | 1768 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 16.4 us |  |  | 12.2 KB |  | 1880 B |
| aa | filled path cloud 7 quads | aa |  | 9086 ns |  |  | 4096 B |  | 1768 B |
| aa | filled path cloud 7 quads | aa+cache |  | 8867 ns |  |  | 10.9 KB |  | 1880 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 21.7 us |  |  | 12.7 KB |  | 1352 B |
| aa | filled circle r100 alpha | aa+cache |  | 23.1 us |  |  | 11.7 KB |  | 1384 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.6 us |  |  | 14.0 KB |  | 1960 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 15.1 us |  |  | 12.2 KB |  | 1400 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9519 ns |  |  | 20.6 KB |  | 1664 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 18.3 us |  |  | 12.8 KB |  | 1432 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.7 us |  |  | 13.4 KB |  | 1576 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 17.0 us |  |  | 13.5 KB |  | 1640 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 10.0 us |  |  | 18.5 KB |  | 1520 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.7 us | 87.0 us | 15.8 us | 9717 ns | 9654 ns | 9.02x | 9.01x | 1.64x |
| line w5 290x190 | 95.4 us | 95.5 us | 20.0 us | 16.1 us | 16.1 us | 5.92x | 5.92x | 1.24x |
| line w3 short 20x6 | 727 ns | 699 ns | 1903 ns | 1097 ns | 1037 ns | 0.66x | 0.67x | 1.84x |
| polyline 32pt w3 round | 118.1 us | 118.4 us | 1.09 ms | 194.2 us | 138.9 us | 0.61x | 0.85x | 7.84x |
| graph 101pt w4 bevel alpha | 129.1 us | 129.2 us | 91.6 us | 92.6 us | 42.4 us | 1.39x | 3.05x | 2.16x |
| graph tail 5pt clipped | 1748 ns | 1701 ns | 2647 ns | 1370 ns | 1289 ns | 1.28x | 1.32x | 2.05x |
| polygon star w2 miter | 52.2 us | 51.7 us | 71.1 us | 26.4 us | 25.9 us | 1.98x | 2.00x | 2.74x |
| filled rrect 24x24 r6 | 1531 ns | 1498 ns | 1539 ns | 1540 ns | 1487 ns | 0.99x | 1.01x | 1.03x |
| filled rrect 200x150 r24 | 21.4 us | 21.3 us | 6911 ns | 7886 ns | 7920 ns | 2.72x | 2.69x | 0.87x |
| rrect stroke 200x150 r24 w3 | 71.6 us | 69.7 us | 24.0 us | 12.3 us | 12.2 us | 5.80x | 5.71x | 1.97x |
| filled circle r8 | 852 ns | 830 ns | 1651 ns | 1267 ns | 1212 ns | 0.67x | 0.69x | 1.36x |
| filled circle r100 | 58.9 us | 59.2 us | 19.5 us | 14.9 us | 14.8 us | 3.95x | 3.98x | 1.31x |
| filled arc 270deg r60 | 41.1 us | 40.9 us | 10.0 us | 8674 ns | 8546 ns | 4.74x | 4.78x | 1.17x |
| arc 270deg r60 w4 | 25.2 us | 25.4 us | 23.4 us | 11.1 us | 10.9 us | 2.28x | 2.32x | 2.15x |
| filled polygon star 10pt |  |  | 27.1 us | 17.2 us | 16.9 us |  |  | 1.61x |
| filled polygon star 10pt evenodd |  |  | 27.0 us | 17.3 us | 17.2 us |  |  | 1.57x |
| paint rrect 200x150 linear |  |  | 305.7 us | 88.8 us | 88.4 us |  |  | 3.46x |
| paint rrect 200x150 radial |  |  | 317.5 us | 215.7 us | 214.8 us |  |  | 1.48x |
| paint rrect 200x150 texture |  |  | 355.2 us | 90.4 us | 90.2 us |  |  | 3.94x |
| paint rrect 200x150 radial focal |  |  | 319.0 us | 517.6 us | 519.7 us |  |  | 0.61x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 451.7 us | 138.2 us | 138.2 us |  |  | 3.27x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 305.1 us | 100.3 us | 100.0 us |  |  | 3.05x |
| paint circle r100 linear alpha |  |  | 376.8 us | 122.2 us | 123.4 us |  |  | 3.05x |
| paint rrect 24x24 linear |  |  | 9136 ns | 14.3 us | 14.4 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 98.3 us | 41.9 us | 42.3 us |  |  | 2.33x |
| paint stretch 32x32 to 200x150 nearest | 452.7 us |  | 408.8 us | 78.9 us | 80.8 us | 5.74x |  | 5.06x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 361.4 us | 357.8 us | 6.38x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.69 ms |  |  | 1.11 ms | 1.10 ms | 6.93x |  |  |
| filled path heart 2 cubics |  |  | 20.8 us | 12.7 us | 12.6 us |  |  | 1.65x |
| filled path circle r100 2 arcs |  |  | 19.8 us | 16.7 us | 16.4 us |  |  | 1.21x |
| filled path cloud 7 quads |  |  | 11.4 us | 9086 ns | 8867 ns |  |  | 1.28x |
| paint rrect 200x150 conic |  |  |  | 160.5 us | 160.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 478.1 us | 479.7 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 21.0 us | 20.9 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 1.00 ms | 346.9 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 89.8 us | 28.7 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 21.7 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.1 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.6 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 15.1 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9519 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 18.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 17.0 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 10.0 us |  |  |  |
