## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 601 ns | 111 ns | 5.40x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 8113 ns | 2354 ns | 3.45x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.46x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1714 ns | 722 ns | 2.37x | 0 B | 0 B | 248 B | 176 B |
| sram | rectangle 200x40 |  | 257 ns | 59 ns | 4.37x | 0 B | 0 B | 296 B | 144 B |
| sram | filled rectangle 200x40 |  | 507 ns | 442 ns | 1.15x | 0 B | 0 B | 88 B | 128 B |
| sram | filled rectangle 200x40 alpha |  | 9098 ns | 2072 ns | 4.39x | 0 B | 0 B | 128 B | 112 B |
| sram | ellipse 120x40 |  | 1915 ns | 803 ns | 2.38x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1881 ns | 664 ns | 2.84x | 0 B | 0 B | 440 B | 288 B |
| sram | filled ellipse 120x40 alpha |  | 5977 ns | 1515 ns | 3.95x | 0 B | 0 B | 544 B | 368 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1127 ns | 218 ns | 5.16x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1467 ns | 664 ns | 2.21x | 0 B | 0 B | 712 B | 320 B |
| sram | arc quarter 60x20 |  | 658 ns | 330 ns | 2.00x | 0 B | 0 B | 304 B | 608 B |
| sram | filled arc quarter 60x20 |  | 1027 ns | 369 ns | 2.78x | 0 B | 0 B | 568 B | 608 B |
| sram | polygon star 10pt small |  | 2224 ns | 418 ns | 5.31x | 0 B | 0 B | 328 B | 304 B |
| sram | filled polygon star 10pt small evenodd |  | 3384 ns | 1262 ns | 2.68x | 0 B | 0 B | 280 B | 400 B |
| sram | aa line w1 300x40 | aa | 21.3 us | 8252 ns | 2.58x | 302 B | 0 B | 1216 B | 2304 B |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 4089 ns | 5.17x | 302 B | 8192 B | 1016 B | 1992 B |
| sram | aa line w3 short 20x6 | aa | 737 ns | 1030 ns | 0.72x | 25 B | 0 B | 1016 B | 2144 B |
| sram | aa line w3 short 20x6 | aa+cache | 701 ns | 1022 ns | 0.69x | 25 B | 512 B | 1016 B | 2144 B |
| sram | aa polyline 32pt w3 round | aa | 40.1 us | 241.7 us | 0.17x | 1324 B | 0 B | 1384 B | 2560 B |
| sram | aa polyline 32pt w3 round | aa+cache | 39.2 us | 53.2 us | 0.74x | 1324 B | 8192 B | 1160 B | 2400 B |
| sram | aa polygon star small w2 miter | aa | 11.3 us | 12.0 us | 0.94x | 3588 B | 0 B | 1352 B | 2576 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.4 us | 4856 ns | 2.34x | 3588 B | 8192 B | 1128 B | 2328 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 21.4 us | 6695 ns | 3.20x | 202 B | 0 B | 1248 B | 2608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 20.9 us | 4168 ns | 5.01x | 202 B | 8192 B | 968 B | 2280 B |
| sram | aa arc 270deg r20 w4 | aa | 4569 ns | 10.9 us | 0.42x | 42 B | 0 B | 1064 B | 2672 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 4599 ns | 3887 ns | 1.18x | 42 B | 8192 B | 1064 B | 2344 B |
| sram | aa filled circle r8 | aa | 848 ns | 1215 ns | 0.70x | 18 B | 0 B | 984 B | 1792 B |
| sram | aa filled circle r8 | aa+cache | 824 ns | 1211 ns | 0.68x | 18 B | 512 B | 984 B | 1792 B |
| sram | aa filled rrect 200x40 r12 | aa | 8566 ns | 2681 ns | 3.19x | 202 B | 0 B | 1016 B | 2032 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 8601 ns | 2475 ns | 3.47x | 202 B | 6640 B | 1016 B | 1872 B |
| sram | ega 4bpp point x1000 |  | 58.2 us | 32.4 us | 1.80x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1406 ns | 10.45x | 0 B | 0 B | 296 B | 368 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4571 ns | 1513 ns | 3.02x | 0 B | 0 B | 472 B | 368 B |
| sram | 1bpp point x1000 |  | 9389 ns | 3008 ns | 3.12x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 210 ns | 99 ns | 2.13x | 0 B | 0 B | 216 B | 112 B |
| sram | copy 888 to 565 64x40 |  | 25.4 us | 1650 ns | 15.39x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4173 ns | 4254 ns | 0.98x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 326 ns | 168 ns | 1.94x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4761 ns | 2489 ns | 1.91x | 78 B | 0 B | 1344 B | 1656 B |
| sram | text fon label | cached | 2850 ns | 1857 ns | 1.53x | 6788 B | 7449 B | 1560 B | 2584 B |
| sram | text vlw label |  | 46.7 us | 4988 ns | 9.37x | 117 B | 0 B | 2216 B | 1616 B |
| sram | text vlw label | cached | 3600 ns | 2701 ns | 1.33x | 6812 B | 8179 B | 1992 B | 3584 B |
| sram | text fon 3 lines |  | 39.8 us | 20.4 us | 1.95x | 78 B | 0 B | 1144 B | 1656 B |
| sram | text fon 3 lines | cached | 24.0 us | 15.8 us | 1.52x | 18.6 KB | 8608 B | 2560 B | 3288 B |
| sram | text vlw 3 lines |  | 464.6 us | 42.3 us | 10.99x | 117 B | 0 B | 1992 B | 1616 B |
| sram | text vlw 3 lines | cached | 28.6 us | 21.0 us | 1.36x | 18.8 KB | 10.5 KB | 2560 B | 2640 B |
| sram | text ttf label |  | 1.19 ms | 33.4 us | 35.78x | 2633 B | 0 B | 2920 B | 4352 B |
| sram | text ttf label | cached | 3821 ns | 2924 ns | 1.31x | 8707 B | 8278 B | 3016 B | 4992 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 16.8 us |  |  | 0 B |  | 2224 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 10.2 us |  |  | 752 B |  | 2224 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 14.7 us |  |  | 0 B |  | 3552 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.3 us |  |  | 6544 B |  | 3640 B |
| draw | point x1000 |  | 9021 ns | 2508 ns | 3.60x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.69x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 244 ns | 58 ns | 4.17x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6090 ns | 1348 ns | 4.52x | 0 B | 0 B | 248 B | 176 B |
| draw | line short 20x6 |  | 280 ns | 100 ns | 2.82x | 0 B | 0 B | 248 B | 176 B |
| draw | line mostly offscreen |  | 6774 ns | 1404 ns | 4.82x | 0 B | 0 B | 248 B | 176 B |
| draw | rectangle 200x150 |  | 477 ns | 115 ns | 4.15x | 0 B | 0 B | 296 B | 144 B |
| draw | filled rectangle 200x150 |  | 1809 ns | 1619 ns | 1.12x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.33x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 320x240 |  | 2605 ns | 1887 ns | 1.38x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 7864 ns | 4.34x | 0 B | 0 B | 128 B | 112 B |
| draw | ellipse 200x150 |  | 3830 ns | 2138 ns | 1.79x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7235 ns | 2606 ns | 2.78x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 16x16 |  | 738 ns | 257 ns | 2.88x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 clipped |  | 5126 ns | 1239 ns | 4.14x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 7896 ns | 4.09x | 0 B | 0 B | 544 B | 368 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1553 ns | 618 ns | 2.51x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5444 ns | 2448 ns | 2.22x | 0 B | 0 B | 712 B | 320 B |
| draw | arc quarter 100x75 |  | 1172 ns | 870 ns | 1.35x | 0 B | 0 B | 304 B | 608 B |
| draw | filled arc quarter 100x75 |  | 3713 ns | 1271 ns | 2.92x | 0 B | 0 B | 568 B | 608 B |
| draw | polygon star 10pt |  | 9556 ns | 1980 ns | 4.83x | 0 B | 0 B | 328 B | 240 B |
| draw | filled polygon star 10pt evenodd |  | 17.2 us | 6594 ns | 2.61x | 0 B | 0 B | 280 B | 400 B |
| draw | copy 565 to 565 64x40 |  | 210 ns | 104 ns | 2.02x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.7 us | 1648 ns | 15.60x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4162 ns | 4244 ns | 0.98x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1932 ns | 1575 ns | 1.23x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4726 ns | 2490 ns | 1.90x | 78 B | 0 B | 1144 B | 1656 B |
| text | text fon label | cached | 2856 ns | 1868 ns | 1.53x | 6788 B | 7449 B | 1528 B | 2584 B |
| text | text vlw label |  | 47.1 us | 5075 ns | 9.28x | 117 B | 0 B | 1992 B | 1616 B |
| text | text vlw label | cached | 3571 ns | 2766 ns | 1.29x | 6812 B | 8179 B | 1992 B | 2584 B |
| text | text fon paragraph |  | 121.9 us | 62.9 us | 1.94x | 78 B | 0 B | 1144 B | 1656 B |
| text | text fon paragraph | cached | 75.8 us | 49.1 us | 1.54x | 25.9 KB | 10194 B | 2560 B | 2584 B |
| text | text vlw paragraph |  | 1.30 ms | 131.1 us | 9.91x | 165 B | 0 B | 2216 B | 1616 B |
| text | text vlw paragraph | cached | 92.3 us | 67.1 us | 1.38x | 26.3 KB | 13.9 KB | 2312 B | 2640 B |
| text | text fon paragraph alpha |  | 107.9 us | 93.4 us | 1.16x | 78 B | 0 B | 1144 B | 1728 B |
| text | text fon paragraph alpha | cached | 64.5 us | 80.6 us | 0.80x | 25.9 KB | 10194 B | 2264 B | 2584 B |
| text | text vlw paragraph alpha |  | 1.30 ms | 148.3 us | 8.77x | 165 B | 0 B | 2216 B | 1632 B |
| text | text vlw paragraph alpha | cached | 81.4 us | 80.6 us | 1.01x | 26.3 KB | 13.9 KB | 2264 B | 2584 B |
| text | text vlw paragraph clipped 100x60 |  | 1.22 ms | 74.7 us | 16.35x | 165 B | 0 B | 2216 B | 1616 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.2 us | 18.2 us | 1.11x | 26.3 KB | 10.1 KB | 2264 B | 2584 B |
| text | text ttf label |  | 1.20 ms | 33.4 us | 35.88x | 2633 B | 0 B | 2992 B | 4352 B |
| text | text ttf label | cached | 3831 ns | 4740 ns | 0.81x | 8707 B | 8278 B | 3016 B | 4992 B |
| text | text otf label |  | 62.5 us | 83.1 us | 0.75x | 2636 B | 0 B | 2696 B | 4144 B |
| text | text otf label | cached | 3816 ns | 6433 ns | 0.59x | 8727 B | 13.0 KB | 2912 B | 4784 B |
| text | text ttf paragraph |  | 34.06 ms | 1.18 ms | 28.84x | 2886 B | 0 B | 3016 B | 4352 B |
| text | text ttf paragraph | cached | 82.6 us | 121.8 us | 0.68x | 28.8 KB | 14.2 KB | 2696 B | 4992 B |
| text | text otf paragraph |  | 1.65 ms | 2.18 ms | 0.76x | 3390 B | 0 B | 2696 B | 4144 B |
| text | text otf paragraph | cached | 90.9 us | 215.9 us | 0.42x | 28.7 KB | 19.2 KB | 2856 B | 4784 B |
| image | photo jpg 320x240 |  | 496.7 us | 715.0 us | 0.69x | 5352 B | 8432 B | 1008 B | 1704 B |
| image | photo jpg at 1/2 |  | 462.6 us | 406.4 us | 1.14x | 5352 B | 7280 B | 1008 B | 1704 B |
| image | photo jpg at 1/8 |  | 186.8 us | 159.6 us | 1.17x | 5352 B | 6920 B | 1008 B | 1704 B |
| image | photo jpg clipped to 100x60 |  | 416.0 us | 143.7 us | 2.89x | 5352 B | 8432 B | 1008 B | 1704 B |
| image | photo jpg in 5 strips |  | 2.14 ms | 956.1 us | 2.23x | 5352 B | 8432 B | 1056 B | 1648 B |
| image | photo png 320x240 |  | 6.65 ms | 1.10 ms | 6.06x | 43.9 KB | 37.7 KB | 1688 B | 1992 B |
| image | photo png clipped to 100x60 |  | 4.45 ms | 712.7 us | 6.25x | 43.9 KB | 37.7 KB | 1688 B | 1992 B |
| image | sprite png 64x64 alpha |  | 353.8 us | 64.6 us | 5.47x | 43.2 KB | 36.3 KB | 1464 B | 1992 B |
| image | photo jpg dimensions |  | 106 ns | 106 ns | 1.00x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 30 ns | 50 ns | 0.60x | 0 B | 0 B | 136 B | 168 B |
| image | photo jpg at 0.4 |  |  | 494.4 us |  |  | 13.1 KB |  | 1704 B |
| image | photo png at 0.4 |  |  | 1.32 ms |  |  | 40.0 KB |  | 1992 B |
| image | photo jpg turned 90 |  |  | 594.2 us |  |  | 8432 B |  | 1632 B |
| image | photo png turned 90 |  |  | 1.34 ms |  |  | 37.7 KB |  | 1992 B |
| image | photo jpg fit to 200x200 |  |  | 1.04 ms |  |  | 26.8 KB |  | 2016 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 1.02 ms |  |  | 26.8 KB |  | 2016 B |
| image | photo png fit to 200x200 |  |  | 1.40 ms |  |  | 41.2 KB |  | 2464 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 388.6 us |  |  | 7280 B |  | 2120 B |
| image | photo jpg rotated 10deg |  |  | 6.46 ms |  |  | 26.9 KB |  | 4184 B |
| image | photo jpg rotated 10deg nearest |  |  | 2.52 ms |  |  | 25.0 KB |  | 4008 B |
| image | photo jpg in an ellipse |  |  | 1.28 ms |  |  | 48.5 KB |  | 4296 B |
| image | photo jpg dithered bayer |  |  | 1.95 ms |  |  | 36.8 KB |  | 4568 B |
| image | photo jpg either kind |  |  | 728.6 us |  |  | 8432 B |  | 1744 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.26 ms | 1.04 ms | 1.22x | 3840 B | 11.6 KB | 1272 B | 3160 B |
| dither | photo 160x120 to ega nearest |  |  | 666.8 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.39 ms |  |  | 17.9 KB |  | 3256 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 179.3 us |  |  | 9328 B |  | 2888 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 143.7 us |  |  | 7536 B |  | 2840 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 118.5 us |  |  | 7536 B |  | 2872 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 79.3 us |  |  | 11.2 KB |  | 3024 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 152.2 us |  |  | 12.2 KB |  | 3216 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 189.1 us |  |  | 12.2 KB |  | 3184 B |
| dither | linear rrect 200x150 ega bayer |  |  | 697.5 us |  |  | 22.2 KB |  | 3456 B |
| dither | color rrect 200x150 ega bayer |  |  | 201.2 us |  |  | 9912 B |  | 2616 B |
| fmt | 1bpp filled rectangle 200x150 |  | 529 ns | 898 ns | 0.59x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6363 ns | 5773 ns | 1.10x | 0 B | 0 B | 424 B | 384 B |
| fmt | 1bpp text fon paragraph |  | 224.1 us | 209.0 us | 1.07x | 78 B | 0 B | 1080 B | 1688 B |
| fmt | 1bpp line diagonal 290x190 |  | 5880 ns | 5567 ns | 1.06x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 33.9 us | 5098 ns | 6.66x | 0 B | 0 B | 88 B | 160 B |
| fmt | rgb888 filled ellipse 200x150 |  | 33.0 us | 7597 ns | 4.34x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 7002 ns | 1001 ns | 6.99x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4146 ns | 2.59x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2579 ns | 1877 ns | 1.37x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 2039 ns | 2026 ns | 1.01x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 1.63 ms |  |  | 0 B |  | 4096 B |
| gfx3 | text ttf outlines | cached |  | 1.12 ms |  |  | 1044 B |  | 3800 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 1.36 ms |  |  | 1184 B |  | 4080 B |
| gfx3 | text ttf text_edges | cached |  | 4.29 ms |  |  | 32.0 KB |  | 4064 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.96 ms |  |  | 32.0 KB |  | 1944 B |
| gfx3 | text fon paragraph no wrap |  |  | 118.6 us |  |  | 0 B |  | 1784 B |
| gfx3 | text fon paragraph no wrap | cached |  | 94.5 us |  |  | 10194 B |  | 3432 B |
| gfx3 | text vlw wrapped at words |  |  | 353.0 us |  |  | 0 B |  | 1744 B |
| gfx3 | text vlw wrapped at words | cached |  | 161.3 us |  |  | 13.9 KB |  | 2728 B |
| gfx3 | text vlw wrapped centered |  |  | 366.6 us |  |  | 0 B |  | 1744 B |
| gfx3 | text vlw wrapped centered | cached |  | 145.1 us |  |  | 13.9 KB |  | 2728 B |
| gfx3 | text vlw wrapped r90 |  |  | 255.0 us |  |  | 0 B |  | 1744 B |
| gfx3 | text vlw wrapped r90 | cached |  | 121.2 us |  |  | 13.9 KB |  | 2728 B |
| gfx3 | text fon resized 13 to 18 |  |  | 1.99 ms |  |  | 0 B |  | 1944 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 162.8 us |  |  | 18.9 KB |  | 3504 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 774.3 us |  |  | 0 B |  | 1848 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 121.3 us |  |  | 12.2 KB |  | 2728 B |
| gfx3 | text vlw gradient |  |  | 844.3 us |  |  | 0 B |  | 2736 B |
| gfx3 | text vlw gradient | cached |  | 847.3 us |  |  | 14.4 KB |  | 3080 B |
| gfx3 | arc 270deg 200x150 |  |  | 4379 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 5784 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 3254 ns |  |  | 0 B |  | 808 B |
| gfx3 | polyline zigzag 32pt |  |  | 8183 ns |  |  | 0 B |  | 208 B |
| gfx3 | polygon star 10pt alpha |  |  | 7716 ns |  |  | 0 B |  | 256 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 13.0 us |  |  | 0 B |  | 400 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 7502 ns |  |  | 0 B |  | 408 B |
| gfx3 | math isqrt x1024 |  |  | 36.6 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 567 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 2821 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 2828 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 4102 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 2744 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 8545 ns |  |  | 0 B |  | 368 B |
| shadow | button 120x40 r8 b16 | aa |  | 50.1 us |  |  | 0 B |  | 2224 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 37.2 us |  |  | 704 B |  | 2472 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 59.3 us |  |  | 0 B |  | 3712 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 48.3 us |  |  | 12.5 KB |  | 3072 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 28.7 us |  |  | 0 B |  | 3552 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 21.2 us |  |  | 6864 B |  | 3640 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 78.5 us |  |  | 0 B |  | 4128 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 12.9 us |  |  | 22.8 KB |  | 3864 B |
| shadow | card 240x160 r12 b8 | aa |  | 71.0 us |  |  | 0 B |  | 2224 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 44.4 us |  |  | 1120 B |  | 2472 B |
| shadow | card 240x160 r12 b24 | aa |  | 128.6 us |  |  | 0 B |  | 2224 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 109.2 us |  |  | 1008 B |  | 2472 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 137.5 us |  |  | 0 B |  | 2256 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 113.8 us |  |  | 1008 B |  | 2504 B |
| shadow | ellipse 120x120 b16 | aa |  | 153.8 us |  |  | 0 B |  | 2352 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 173.7 us |  |  | 528 B |  | 2472 B |
| shadow | path heart 2 cubics b16 | aa |  | 2.21 ms |  |  | 0 B |  | 4079 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 159.3 us |  |  | 53.1 KB |  | 3808 B |
| aa | line w1 290x190 | aa | 87.2 us | 23.6 us | 3.70x | 293 B | 0 B | 1016 B | 2304 B |
| aa | line w1 290x190 | aa+cache | 88.0 us | 19.9 us | 4.41x | 293 B | 13.4 KB | 1016 B | 2008 B |
| aa | line w1 290x190 | canvas | 15.9 us |  |  | 25.3 KB |  | 2888 B |  |
| aa | line w5 290x190 | aa | 95.6 us | 30.9 us | 3.09x | 297 B | 0 B | 1016 B | 2304 B |
| aa | line w5 290x190 | aa+cache | 96.5 us | 34.1 us | 2.83x | 297 B | 15.1 KB | 1016 B | 2008 B |
| aa | line w5 290x190 | canvas | 19.9 us |  |  | 41.3 KB |  | 2888 B |  |
| aa | line w3 short 20x6 | aa | 731 ns | 1485 ns | 0.49x | 25 B | 0 B | 1016 B | 2144 B |
| aa | line w3 short 20x6 | aa+cache | 702 ns | 1968 ns | 0.36x | 25 B | 512 B | 1016 B | 2144 B |
| aa | line w3 short 20x6 | canvas | 1887 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 121.3 us | 587.0 us | 0.21x | 1324 B | 0 B | 1160 B | 2560 B |
| aa | polyline 32pt w3 round | aa+cache | 119.7 us | 142.8 us | 0.84x | 1324 B | 117.0 KB | 1160 B | 2400 B |
| aa | polyline 32pt w3 round | canvas | 1.04 ms |  |  | 267.9 KB |  | 3744 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.8 us | 297.6 us | 0.44x | 4944 B | 0 B | 1384 B | 2576 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.8 us | 42.0 us | 3.09x | 4944 B | 100.4 KB | 1160 B | 2248 B |
| aa | graph 101pt w4 bevel alpha | canvas | 91.7 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1744 ns | 1252 ns | 1.39x | 3376 B | 0 B | 1384 B | 2248 B |
| aa | graph tail 5pt clipped | aa+cache | 1715 ns | 1261 ns | 1.36x | 3376 B | 512 B | 1160 B | 2248 B |
| aa | graph tail 5pt clipped | canvas | 2657 ns |  |  | 11.4 KB |  | 2512 B |  |
| aa | polygon star w2 miter | aa | 51.8 us | 55.1 us | 0.94x | 4260 B | 0 B | 1352 B | 2576 B |
| aa | polygon star w2 miter | aa+cache | 51.9 us | 21.7 us | 2.39x | 4260 B | 33.9 KB | 1128 B | 2328 B |
| aa | polygon star w2 miter | canvas | 67.0 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1540 ns | 2679 ns | 0.57x | 26 B | 0 B | 1016 B | 1872 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1499 ns | 2693 ns | 0.56x | 26 B | 512 B | 1016 B | 1872 B |
| aa | filled rrect 24x24 r6 | canvas | 1513 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 21.3 us | 23.6 us | 0.90x | 202 B | 0 B | 1016 B | 2032 B |
| aa | filled rrect 200x150 r24 | aa+cache | 21.3 us | 19.3 us | 1.10x | 202 B | 9912 B | 1016 B | 1992 B |
| aa | filled rrect 200x150 r24 | canvas | 6900 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 74.0 us | 28.0 us | 2.65x | 202 B | 0 B | 968 B | 2608 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 73.1 us | 12.5 us | 5.87x | 202 B | 26.8 KB | 968 B | 2280 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.4 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 845 ns | 2324 ns | 0.36x | 18 B | 0 B | 984 B | 1792 B |
| aa | filled circle r8 | aa+cache | 818 ns | 2387 ns | 0.34x | 18 B | 512 B | 984 B | 1792 B |
| aa | filled circle r8 | canvas | 1652 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 59.4 us | 59.4 us | 1.00x | 202 B | 0 B | 984 B | 1920 B |
| aa | filled circle r100 | aa+cache | 59.4 us | 30.5 us | 1.95x | 202 B | 11.7 KB | 984 B | 1992 B |
| aa | filled circle r100 | canvas | 19.5 us |  |  | 25.5 KB |  | 2888 B |  |
| aa | filled arc 270deg r60 | aa | 44.7 us | 37.2 us | 1.20x | 122 B | 0 B | 984 B | 1856 B |
| aa | filled arc 270deg r60 | aa+cache | 44.8 us | 17.2 us | 2.60x | 122 B | 10.3 KB | 984 B | 1992 B |
| aa | filled arc 270deg r60 | canvas | 9847 ns |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 25.0 us | 45.0 us | 0.56x | 122 B | 0 B | 1064 B | 2672 B |
| aa | arc 270deg r60 w4 | aa+cache | 25.4 us | 10.9 us | 2.33x | 122 B | 19.7 KB | 1064 B | 2344 B |
| aa | arc 270deg r60 w4 | canvas | 22.9 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 26.1 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.1 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | paint rrect 200x150 linear | canvas | 302.1 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 316.1 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 355.9 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 315.3 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 443.6 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 302.4 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 372.7 us |  |  | 26.7 KB |  | 3000 B |  |
| aa | paint rrect 24x24 linear | canvas | 9106 ns |  |  | 12.7 KB |  | 2352 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 99.1 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 408.7 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 365.6 us | 6.31x | 0 B | 0 B | 632 B | 2832 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.58 ms | 1.12 ms | 6.78x | 0 B | 0 B | 944 B | 2864 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 453.1 us | 163.2 us | 2.78x | 0 B | 0 B | 408 B | 2728 B |
| aa | filled path heart 2 cubics | canvas | 20.5 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.6 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.1 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 31.7 us |  |  | 0 B |  | 1744 B |
| aa | filled polygon star 10pt | aa+cache |  | 31.7 us |  |  | 12.7 KB |  | 1960 B |
| aa | filled polygon star 10pt evenodd | aa |  | 36.8 us |  |  | 0 B |  | 1744 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 40.3 us |  |  | 12.7 KB |  | 1960 B |
| aa | paint rrect 200x150 linear | aa |  | 157.9 us |  |  | 0 B |  | 2976 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 80.0 us |  |  | 11.2 KB |  | 3120 B |
| aa | paint rrect 200x150 radial | aa |  | 308.4 us |  |  | 0 B |  | 3104 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 213.0 us |  |  | 11.2 KB |  | 3248 B |
| aa | paint rrect 200x150 texture | aa |  | 90.0 us |  |  | 0 B |  | 2360 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 88.3 us |  |  | 9912 B |  | 2504 B |
| aa | paint rrect 200x150 radial focal | aa |  | 619.8 us |  |  | 0 B |  | 3144 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 517.7 us |  |  | 11.2 KB |  | 3288 B |
| aa | paint rrect 200x150 conic | aa |  | 243.6 us |  |  | 0 B |  | 2792 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 158.4 us |  |  | 11.2 KB |  | 2936 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 479.4 us |  |  | 0 B |  | 2480 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 477.1 us |  |  | 9912 B |  | 2624 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 142.3 us |  |  | 0 B |  | 2376 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 139.9 us |  |  | 9912 B |  | 2520 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 187.5 us |  |  | 0 B |  | 2976 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 96.9 us |  |  | 11.2 KB |  | 3120 B |
| aa | paint circle r100 linear alpha | aa |  | 203.6 us |  |  | 0 B |  | 2768 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 114.3 us |  |  | 13.7 KB |  | 2832 B |
| aa | paint rrect 24x24 linear | aa |  | 14.7 us |  |  | 0 B |  | 3120 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.4 us |  |  | 1536 B |  | 3120 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 65.3 us |  |  | 0 B |  | 3072 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 41.0 us |  |  | 35.2 KB |  | 3104 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 170.2 us |  |  | 9336 B |  | 2872 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.13 ms |  |  | 9336 B |  | 3008 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 361.8 us |  |  | 9336 B |  | 2976 B |
| aa | stroke circle r100 w3 | aa |  | 125.1 us |  |  | 0 B |  | 2416 B |
| aa | stroke circle r100 w3 | aa+cache |  | 45.3 us |  |  | 26.9 KB |  | 2088 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 6.43 ms |  |  | 0 B |  | 2640 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 563.7 us |  |  | 173.5 KB |  | 2480 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 209.3 us |  |  | 0 B |  | 3376 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 55.0 us |  |  | 25.5 KB |  | 3216 B |
| aa | filled path heart 2 cubics | aa |  | 43.4 us |  |  | 0 B |  | 2672 B |
| aa | filled path heart 2 cubics | aa+cache |  | 24.8 us |  |  | 14.0 KB |  | 2528 B |
| aa | filled path circle r100 2 arcs | aa |  | 58.7 us |  |  | 0 B |  | 2704 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 34.0 us |  |  | 12.2 KB |  | 2488 B |
| aa | filled path cloud 7 quads | aa |  | 30.4 us |  |  | 0 B |  | 2704 B |
| aa | filled path cloud 7 quads | aa+cache |  | 17.9 us |  |  | 10.9 KB |  | 2488 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 46.3 us |  |  | 12.7 KB |  | 1960 B |
| aa | filled circle r100 alpha | aa+cache |  | 41.5 us |  |  | 11.7 KB |  | 1992 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 26.1 us |  |  | 14.0 KB |  | 2568 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 31.4 us |  |  | 12.2 KB |  | 2008 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 19.8 us |  |  | 20.6 KB |  | 1664 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 41.3 us |  |  | 12.8 KB |  | 2040 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 39.4 us |  |  | 13.4 KB |  | 2184 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 40.1 us |  |  | 13.5 KB |  | 2248 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 19.8 us |  |  | 18.5 KB |  | 1520 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.2 us | 88.0 us | 15.9 us | 23.6 us | 19.9 us | 3.70x | 4.41x | 0.80x |
| line w5 290x190 | 95.6 us | 96.5 us | 19.9 us | 30.9 us | 34.1 us | 3.09x | 2.83x | 0.58x |
| line w3 short 20x6 | 731 ns | 702 ns | 1887 ns | 1485 ns | 1968 ns | 0.49x | 0.36x | 0.96x |
| polyline 32pt w3 round | 121.3 us | 119.7 us | 1.04 ms | 587.0 us | 142.8 us | 0.21x | 0.84x | 7.26x |
| graph 101pt w4 bevel alpha | 129.8 us | 129.8 us | 91.7 us | 297.6 us | 42.0 us | 0.44x | 3.09x | 2.18x |
| graph tail 5pt clipped | 1744 ns | 1715 ns | 2657 ns | 1252 ns | 1261 ns | 1.39x | 1.36x | 2.11x |
| polygon star w2 miter | 51.8 us | 51.9 us | 67.0 us | 55.1 us | 21.7 us | 0.94x | 2.39x | 3.09x |
| filled rrect 24x24 r6 | 1540 ns | 1499 ns | 1513 ns | 2679 ns | 2693 ns | 0.57x | 0.56x | 0.56x |
| filled rrect 200x150 r24 | 21.3 us | 21.3 us | 6900 ns | 23.6 us | 19.3 us | 0.90x | 1.10x | 0.36x |
| rrect stroke 200x150 r24 w3 | 74.0 us | 73.1 us | 23.4 us | 28.0 us | 12.5 us | 2.65x | 5.87x | 1.87x |
| filled circle r8 | 845 ns | 818 ns | 1652 ns | 2324 ns | 2387 ns | 0.36x | 0.34x | 0.69x |
| filled circle r100 | 59.4 us | 59.4 us | 19.5 us | 59.4 us | 30.5 us | 1.00x | 1.95x | 0.64x |
| filled arc 270deg r60 | 44.7 us | 44.8 us | 9847 ns | 37.2 us | 17.2 us | 1.20x | 2.60x | 0.57x |
| arc 270deg r60 w4 | 25.0 us | 25.4 us | 22.9 us | 45.0 us | 10.9 us | 0.56x | 2.33x | 2.10x |
| filled polygon star 10pt |  |  | 26.1 us | 31.7 us | 31.7 us |  |  | 0.82x |
| filled polygon star 10pt evenodd |  |  | 26.1 us | 36.8 us | 40.3 us |  |  | 0.65x |
| paint rrect 200x150 linear |  |  | 302.1 us | 157.9 us | 80.0 us |  |  | 3.78x |
| paint rrect 200x150 radial |  |  | 316.1 us | 308.4 us | 213.0 us |  |  | 1.48x |
| paint rrect 200x150 texture |  |  | 355.9 us | 90.0 us | 88.3 us |  |  | 4.03x |
| paint rrect 200x150 radial focal |  |  | 315.3 us | 619.8 us | 517.7 us |  |  | 0.61x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 443.6 us | 142.3 us | 139.9 us |  |  | 3.17x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 302.4 us | 187.5 us | 96.9 us |  |  | 3.12x |
| paint circle r100 linear alpha |  |  | 372.7 us | 203.6 us | 114.3 us |  |  | 3.26x |
| paint rrect 24x24 linear |  |  | 9106 ns | 14.7 us | 14.4 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 99.1 us | 65.3 us | 41.0 us |  |  | 2.42x |
| paint stretch 32x32 to 200x150 nearest | 453.1 us |  | 408.7 us | 163.2 us | 170.2 us | 2.78x |  | 2.40x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 365.6 us | 361.8 us | 6.31x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.58 ms |  |  | 1.12 ms | 1.13 ms | 6.78x |  |  |
| filled path heart 2 cubics |  |  | 20.5 us | 43.4 us | 24.8 us |  |  | 0.83x |
| filled path circle r100 2 arcs |  |  | 19.6 us | 58.7 us | 34.0 us |  |  | 0.58x |
| filled path cloud 7 quads |  |  | 11.1 us | 30.4 us | 17.9 us |  |  | 0.62x |
| paint rrect 200x150 conic |  |  |  | 243.6 us | 158.4 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 479.4 us | 477.1 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 125.1 us | 45.3 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 6.43 ms | 563.7 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 209.3 us | 55.0 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 46.3 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 41.5 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 26.1 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 31.4 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 19.8 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 41.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 39.4 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 40.1 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 19.8 us |  |  |  |
