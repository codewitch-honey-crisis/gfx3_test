## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 505 ns | 111 ns | 4.54x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 7954 ns | 2393 ns | 3.32x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.45x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1711 ns | 721 ns | 2.37x | 0 B | 0 B | 248 B | 176 B |
| sram | rectangle 200x40 |  | 255 ns | 59 ns | 4.32x | 0 B | 0 B | 296 B | 144 B |
| sram | filled rectangle 200x40 |  | 502 ns | 440 ns | 1.14x | 0 B | 0 B | 88 B | 128 B |
| sram | filled rectangle 200x40 alpha |  | 9088 ns | 2084 ns | 4.36x | 0 B | 0 B | 128 B | 112 B |
| sram | ellipse 120x40 |  | 1904 ns | 804 ns | 2.37x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 2058 ns | 664 ns | 3.10x | 0 B | 0 B | 440 B | 288 B |
| sram | filled ellipse 120x40 alpha |  | 9996 ns | 1504 ns | 6.65x | 0 B | 0 B | 544 B | 368 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1677 ns | 220 ns | 7.63x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1776 ns | 665 ns | 2.67x | 0 B | 0 B | 712 B | 320 B |
| sram | arc quarter 60x20 |  | 868 ns | 331 ns | 2.62x | 0 B | 0 B | 304 B | 608 B |
| sram | filled arc quarter 60x20 |  | 1300 ns | 374 ns | 3.48x | 0 B | 0 B | 568 B | 608 B |
| sram | polygon star 10pt small |  | 2261 ns | 418 ns | 5.41x | 0 B | 0 B | 328 B | 304 B |
| sram | filled polygon star 10pt small evenodd |  | 4054 ns | 1262 ns | 3.21x | 0 B | 0 B | 280 B | 400 B |
| sram | aa line w1 300x40 | aa | 41.0 us | 8274 ns | 4.95x | 302 B | 0 B | 1216 B | 2304 B |
| sram | aa line w1 300x40 | aa+cache | 39.6 us | 4052 ns | 9.77x | 302 B | 8192 B | 1016 B | 1992 B |
| sram | aa line w3 short 20x6 | aa | 1380 ns | 1022 ns | 1.35x | 25 B | 0 B | 1016 B | 2144 B |
| sram | aa line w3 short 20x6 | aa+cache | 1322 ns | 1017 ns | 1.30x | 25 B | 512 B | 1016 B | 2144 B |
| sram | aa polyline 32pt w3 round | aa | 73.0 us | 244.4 us | 0.30x | 1324 B | 0 B | 1384 B | 2560 B |
| sram | aa polyline 32pt w3 round | aa+cache | 68.2 us | 52.6 us | 1.30x | 1324 B | 8192 B | 1160 B | 2400 B |
| sram | aa polygon star small w2 miter | aa | 20.2 us | 12.1 us | 1.67x | 3588 B | 0 B | 1352 B | 2576 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.4 us | 4864 ns | 2.35x | 3588 B | 8192 B | 1128 B | 2328 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 21.1 us | 6756 ns | 3.12x | 202 B | 0 B | 1248 B | 2608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 21.2 us | 4152 ns | 5.10x | 202 B | 8192 B | 968 B | 2280 B |
| sram | aa arc 270deg r20 w4 | aa | 4589 ns | 14.2 us | 0.32x | 42 B | 0 B | 1064 B | 2672 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 4537 ns | 7126 ns | 0.64x | 42 B | 8192 B | 1064 B | 2344 B |
| sram | aa filled circle r8 | aa | 839 ns | 2313 ns | 0.36x | 18 B | 0 B | 984 B | 1792 B |
| sram | aa filled circle r8 | aa+cache | 817 ns | 2305 ns | 0.35x | 18 B | 512 B | 984 B | 1792 B |
| sram | aa filled rrect 200x40 r12 | aa | 8530 ns | 5101 ns | 1.67x | 202 B | 0 B | 1016 B | 2032 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 8427 ns | 4263 ns | 1.98x | 202 B | 6640 B | 1016 B | 1872 B |
| sram | ega 4bpp point x1000 |  | 57.6 us | 34.5 us | 1.67x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1743 ns | 8.42x | 0 B | 0 B | 296 B | 368 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4567 ns | 1533 ns | 2.98x | 0 B | 0 B | 472 B | 368 B |
| sram | 1bpp point x1000 |  | 9252 ns | 3256 ns | 2.84x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 209 ns | 106 ns | 1.96x | 0 B | 0 B | 216 B | 112 B |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1650 ns | 15.21x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4109 ns | 4243 ns | 0.97x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 276 ns | 226 ns | 1.22x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4693 ns | 4100 ns | 1.14x | 78 B | 0 B | 1344 B | 1656 B |
| sram | text fon label | cached | 2838 ns | 2551 ns | 1.11x | 6788 B | 7449 B | 1560 B | 2880 B |
| sram | text vlw label |  | 46.6 us | 5413 ns | 8.60x | 117 B | 0 B | 2216 B | 1616 B |
| sram | text vlw label | cached | 3562 ns | 4030 ns | 0.88x | 6812 B | 8179 B | 1992 B | 2584 B |
| sram | text fon 3 lines |  | 39.3 us | 31.5 us | 1.25x | 78 B | 0 B | 1144 B | 1656 B |
| sram | text fon 3 lines | cached | 23.7 us | 16.6 us | 1.43x | 18.6 KB | 8608 B | 2560 B | 3584 B |
| sram | text vlw 3 lines |  | 463.7 us | 50.9 us | 9.11x | 117 B | 0 B | 1992 B | 1616 B |
| sram | text vlw 3 lines | cached | 28.3 us | 22.4 us | 1.27x | 18.8 KB | 10.5 KB | 2560 B | 2640 B |
| sram | text ttf label |  | 1.22 ms | 33.8 us | 35.92x | 2633 B | 0 B | 2920 B | 4352 B |
| sram | text ttf label | cached | 3829 ns | 2964 ns | 1.29x | 8707 B | 8278 B | 3016 B | 4992 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 28.3 us |  |  | 0 B |  | 2224 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 16.2 us |  |  | 752 B |  | 2224 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 16.8 us |  |  | 0 B |  | 3552 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.9 us |  |  | 6544 B |  | 3640 B |
| draw | point x1000 |  | 8827 ns | 2525 ns | 3.50x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 19 ns | 2.63x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 242 ns | 59 ns | 4.11x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6076 ns | 1364 ns | 4.45x | 0 B | 0 B | 248 B | 176 B |
| draw | line short 20x6 |  | 277 ns | 100 ns | 2.77x | 0 B | 0 B | 248 B | 176 B |
| draw | line mostly offscreen |  | 6729 ns | 1387 ns | 4.85x | 0 B | 0 B | 248 B | 176 B |
| draw | rectangle 200x150 |  | 478 ns | 138 ns | 3.45x | 0 B | 0 B | 296 B | 144 B |
| draw | filled rectangle 200x150 |  | 1883 ns | 1760 ns | 1.07x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.33x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 320x240 |  | 2970 ns | 1888 ns | 1.57x | 0 B | 0 B | 88 B | 128 B |
| draw | filled rectangle 200x150 alpha |  | 34.3 us | 7857 ns | 4.37x | 0 B | 0 B | 128 B | 112 B |
| draw | ellipse 200x150 |  | 3820 ns | 2638 ns | 1.45x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7256 ns | 2669 ns | 2.72x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 16x16 |  | 730 ns | 259 ns | 2.82x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 clipped |  | 5124 ns | 1577 ns | 3.25x | 0 B | 0 B | 440 B | 288 B |
| draw | filled ellipse 200x150 alpha |  | 32.2 us | 8206 ns | 3.92x | 0 B | 0 B | 544 B | 368 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1569 ns | 801 ns | 1.96x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5422 ns | 2796 ns | 1.94x | 0 B | 0 B | 712 B | 320 B |
| draw | arc quarter 100x75 |  | 1163 ns | 873 ns | 1.33x | 0 B | 0 B | 304 B | 608 B |
| draw | filled arc quarter 100x75 |  | 3707 ns | 1283 ns | 2.89x | 0 B | 0 B | 568 B | 608 B |
| draw | polygon star 10pt |  | 9639 ns | 3020 ns | 3.19x | 0 B | 0 B | 328 B | 240 B |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6735 ns | 2.56x | 0 B | 0 B | 280 B | 400 B |
| draw | copy 565 to 565 64x40 |  | 234 ns | 100 ns | 2.34x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.8 us | 1678 ns | 15.39x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4207 ns | 4252 ns | 0.99x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1980 ns | 1574 ns | 1.26x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4729 ns | 2512 ns | 1.88x | 78 B | 0 B | 1144 B | 1656 B |
| text | text fon label | cached | 2840 ns | 2168 ns | 1.31x | 6788 B | 7449 B | 1528 B | 2560 B |
| text | text vlw label |  | 46.9 us | 5075 ns | 9.24x | 117 B | 0 B | 1992 B | 1616 B |
| text | text vlw label | cached | 3633 ns | 2782 ns | 1.31x | 6812 B | 8179 B | 1992 B | 2584 B |
| text | text fon paragraph |  | 123.7 us | 93.8 us | 1.32x | 78 B | 0 B | 1144 B | 1656 B |
| text | text fon paragraph | cached | 75.2 us | 49.1 us | 1.53x | 25.9 KB | 10194 B | 2560 B | 3288 B |
| text | text vlw paragraph |  | 1.31 ms | 151.7 us | 8.62x | 165 B | 0 B | 1992 B | 1616 B |
| text | text vlw paragraph | cached | 93.1 us | 113.3 us | 0.82x | 26.3 KB | 13.9 KB | 2312 B | 2640 B |
| text | text fon paragraph alpha |  | 109.5 us | 145.9 us | 0.75x | 78 B | 0 B | 1144 B | 1728 B |
| text | text fon paragraph alpha | cached | 65.6 us | 95.4 us | 0.69x | 25.9 KB | 10194 B | 2264 B | 2560 B |
| text | text vlw paragraph alpha |  | 1.30 ms | 183.7 us | 7.07x | 165 B | 0 B | 2184 B | 1632 B |
| text | text vlw paragraph alpha | cached | 82.3 us | 103.1 us | 0.80x | 26.3 KB | 13.9 KB | 2264 B | 2584 B |
| text | text vlw paragraph clipped 100x60 |  | 1.24 ms | 99.1 us | 12.51x | 165 B | 0 B | 1992 B | 1616 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.2 us | 23.5 us | 0.86x | 26.3 KB | 10.1 KB | 2264 B | 2584 B |
| text | text ttf label |  | 1.20 ms | 36.5 us | 32.77x | 2633 B | 0 B | 2696 B | 4352 B |
| text | text ttf label | cached | 3825 ns | 3102 ns | 1.23x | 8707 B | 8278 B | 3016 B | 4992 B |
| text | text otf label |  | 61.9 us | 60.7 us | 1.02x | 2636 B | 0 B | 2696 B | 4144 B |
| text | text otf label | cached | 3800 ns | 3084 ns | 1.23x | 8727 B | 13.0 KB | 2912 B | 4784 B |
| text | text ttf paragraph |  | 33.80 ms | 675.9 us | 50.00x | 2886 B | 0 B | 3016 B | 4352 B |
| text | text ttf paragraph | cached | 82.9 us | 60.3 us | 1.37x | 28.8 KB | 14.2 KB | 2696 B | 4992 B |
| text | text otf paragraph |  | 1.67 ms | 1.16 ms | 1.44x | 3390 B | 0 B | 2696 B | 4144 B |
| text | text otf paragraph | cached | 92.2 us | 99.7 us | 0.92x | 28.7 KB | 19.2 KB | 2832 B | 4784 B |
| image | photo jpg 320x240 |  | 496.7 us | 374.6 us | 1.33x | 5352 B | 8432 B | 1112 B | 1704 B |
| image | photo jpg at 1/2 |  | 466.2 us | 221.1 us | 2.11x | 5352 B | 7280 B | 1112 B | 1704 B |
| image | photo jpg at 1/8 |  | 187.1 us | 103.1 us | 1.82x | 5352 B | 6920 B | 1112 B | 1704 B |
| image | photo jpg clipped to 100x60 |  | 417.2 us | 76.9 us | 5.43x | 5352 B | 8432 B | 1008 B | 1704 B |
| image | photo jpg in 5 strips |  | 2.14 ms | 556.0 us | 3.84x | 5352 B | 8432 B | 1056 B | 1648 B |
| image | photo png 320x240 |  | 6.67 ms | 671.7 us | 9.94x | 43.9 KB | 37.7 KB | 1688 B | 1992 B |
| image | photo png clipped to 100x60 |  | 4.55 ms | 483.6 us | 9.41x | 43.9 KB | 37.7 KB | 1688 B | 1992 B |
| image | sprite png 64x64 alpha |  | 355.9 us | 38.5 us | 9.25x | 43.2 KB | 36.3 KB | 1464 B | 1992 B |
| image | photo jpg dimensions |  | 106 ns | 43 ns | 2.45x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 29 ns | 24 ns | 1.21x | 0 B | 0 B | 136 B | 168 B |
| image | photo jpg at 0.4 |  |  | 282.1 us |  |  | 13.1 KB |  | 1632 B |
| image | photo png at 0.4 |  |  | 758.4 us |  |  | 40.0 KB |  | 1992 B |
| image | photo jpg turned 90 |  |  | 297.1 us |  |  | 8432 B |  | 1632 B |
| image | photo png turned 90 |  |  | 790.2 us |  |  | 37.7 KB |  | 1992 B |
| image | photo jpg fit to 200x200 |  |  | 532.8 us |  |  | 26.8 KB |  | 2016 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 532.8 us |  |  | 26.8 KB |  | 2016 B |
| image | photo png fit to 200x200 |  |  | 846.8 us |  |  | 41.2 KB |  | 2392 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 217.1 us |  |  | 7280 B |  | 2016 B |
| image | photo jpg rotated 10deg |  |  | 3.88 ms |  |  | 26.9 KB |  | 4184 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.33 ms |  |  | 25.0 KB |  | 4008 B |
| image | photo jpg in an ellipse |  |  | 678.8 us |  |  | 48.5 KB |  | 4296 B |
| image | photo jpg dithered bayer |  |  | 988.0 us |  |  | 36.8 KB |  | 4568 B |
| image | photo jpg either kind |  |  | 371.3 us |  |  | 8432 B |  | 1744 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.26 ms | 555.0 us | 2.27x | 3840 B | 11.6 KB | 1272 B | 3160 B |
| dither | photo 160x120 to ega nearest |  |  | 389.4 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.39 ms |  |  | 17.9 KB |  | 3256 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 178.4 us |  |  | 9328 B |  | 2888 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 143.2 us |  |  | 7536 B |  | 2840 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 118.2 us |  |  | 7536 B |  | 2872 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 80.4 us |  |  | 11.2 KB |  | 3024 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 150.7 us |  |  | 12.2 KB |  | 3216 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 189.2 us |  |  | 12.2 KB |  | 3184 B |
| dither | linear rrect 200x150 ega bayer |  |  | 695.5 us |  |  | 22.2 KB |  | 3456 B |
| dither | color rrect 200x150 ega bayer |  |  | 204.9 us |  |  | 9912 B |  | 2616 B |
| fmt | 1bpp filled rectangle 200x150 |  | 445 ns | 400 ns | 1.11x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6260 ns | 2945 ns | 2.13x | 0 B | 0 B | 424 B | 384 B |
| fmt | 1bpp text fon paragraph |  | 223.9 us | 101.6 us | 2.20x | 78 B | 0 B | 1080 B | 1688 B |
| fmt | 1bpp line diagonal 290x190 |  | 5839 ns | 2101 ns | 2.78x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3560 ns | 9.56x | 0 B | 0 B | 88 B | 160 B |
| fmt | rgb888 filled ellipse 200x150 |  | 32.9 us | 4141 ns | 7.94x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 6777 ns | 1003 ns | 6.75x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4682 ns | 2.28x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 3050 ns | 1883 ns | 1.62x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 1883 ns | 2034 ns | 0.93x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 953.4 us |  |  | 0 B |  | 4096 B |
| gfx3 | text ttf outlines | cached |  | 702.4 us |  |  | 1044 B |  | 3800 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 882.4 us |  |  | 1184 B |  | 4080 B |
| gfx3 | text ttf text_edges | cached |  | 2.90 ms |  |  | 32.0 KB |  | 4064 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.57 ms |  |  | 32.0 KB |  | 2016 B |
| gfx3 | text fon paragraph no wrap |  |  | 53.0 us |  |  | 0 B |  | 1784 B |
| gfx3 | text fon paragraph no wrap | cached |  | 44.4 us |  |  | 10194 B |  | 3432 B |
| gfx3 | text vlw wrapped at words |  |  | 137.1 us |  |  | 0 B |  | 1744 B |
| gfx3 | text vlw wrapped at words | cached |  | 70.3 us |  |  | 13.9 KB |  | 2728 B |
| gfx3 | text vlw wrapped centered |  |  | 172.2 us |  |  | 0 B |  | 1744 B |
| gfx3 | text vlw wrapped centered | cached |  | 72.1 us |  |  | 13.9 KB |  | 2728 B |
| gfx3 | text vlw wrapped r90 |  |  | 137.1 us |  |  | 0 B |  | 1744 B |
| gfx3 | text vlw wrapped r90 | cached |  | 61.9 us |  |  | 13.9 KB |  | 2728 B |
| gfx3 | text fon resized 13 to 18 |  |  | 936.0 us |  |  | 0 B |  | 1944 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 112.3 us |  |  | 18.9 KB |  | 3432 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 352.3 us |  |  | 0 B |  | 1848 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 59.0 us |  |  | 12.2 KB |  | 2704 B |
| gfx3 | text vlw gradient |  |  | 486.6 us |  |  | 0 B |  | 2736 B |
| gfx3 | text vlw gradient | cached |  | 504.2 us |  |  | 14.4 KB |  | 3080 B |
| gfx3 | arc 270deg 200x150 |  |  | 2126 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2684 ns |  |  | 0 B |  | 608 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1442 ns |  |  | 0 B |  | 808 B |
| gfx3 | polyline zigzag 32pt |  |  | 4782 ns |  |  | 0 B |  | 208 B |
| gfx3 | polygon star 10pt alpha |  |  | 4040 ns |  |  | 0 B |  | 256 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6589 ns |  |  | 0 B |  | 400 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3537 ns |  |  | 0 B |  | 408 B |
| gfx3 | math isqrt x1024 |  |  | 28.1 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 300 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1981 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1227 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2019 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1455 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5693 ns |  |  | 0 B |  | 368 B |
| shadow | button 120x40 r8 b16 | aa |  | 25.9 us |  |  | 0 B |  | 2224 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 21.0 us |  |  | 704 B |  | 2472 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 37.6 us |  |  | 0 B |  | 3712 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 27.3 us |  |  | 12.5 KB |  | 3072 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 17.7 us |  |  | 0 B |  | 3552 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 11.7 us |  |  | 6864 B |  | 3640 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 52.5 us |  |  | 0 B |  | 4128 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 7409 ns |  |  | 22.8 KB |  | 3864 B |
| shadow | card 240x160 r12 b8 | aa |  | 46.4 us |  |  | 0 B |  | 2224 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 24.5 us |  |  | 1120 B |  | 2472 B |
| shadow | card 240x160 r12 b24 | aa |  | 72.8 us |  |  | 0 B |  | 2224 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 59.7 us |  |  | 1008 B |  | 2448 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 74.1 us |  |  | 0 B |  | 2256 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 62.8 us |  |  | 1008 B |  | 2480 B |
| shadow | ellipse 120x120 b16 | aa |  | 78.8 us |  |  | 0 B |  | 2352 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 85.1 us |  |  | 528 B |  | 2472 B |
| shadow | path heart 2 cubics b16 | aa |  | 1.12 ms |  |  | 0 B |  | 4079 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 92.4 us |  |  | 53.1 KB |  | 3808 B |
| aa | line w1 290x190 | aa | 88.3 us | 12.1 us | 7.32x | 293 B | 0 B | 1016 B | 2304 B |
| aa | line w1 290x190 | aa+cache | 89.4 us | 9672 ns | 9.24x | 293 B | 13.4 KB | 1016 B | 2008 B |
| aa | line w1 290x190 | canvas | 15.8 us |  |  | 25.3 KB |  | 2232 B |  |
| aa | line w5 290x190 | aa | 96.1 us | 16.0 us | 6.02x | 297 B | 0 B | 1016 B | 2304 B |
| aa | line w5 290x190 | aa+cache | 95.7 us | 16.0 us | 5.99x | 297 B | 15.1 KB | 1016 B | 2008 B |
| aa | line w5 290x190 | canvas | 20.3 us |  |  | 41.3 KB |  | 2408 B |  |
| aa | line w3 short 20x6 | aa | 735 ns | 1019 ns | 0.72x | 25 B | 0 B | 1016 B | 2144 B |
| aa | line w3 short 20x6 | aa+cache | 705 ns | 1015 ns | 0.69x | 25 B | 512 B | 1016 B | 2144 B |
| aa | line w3 short 20x6 | canvas | 1888 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 119.1 us | 591.0 us | 0.20x | 1324 B | 0 B | 1160 B | 2560 B |
| aa | polyline 32pt w3 round | aa+cache | 120.3 us | 148.0 us | 0.81x | 1324 B | 117.0 KB | 1160 B | 2400 B |
| aa | polyline 32pt w3 round | canvas | 1.04 ms |  |  | 267.9 KB |  | 3672 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 131.1 us | 298.5 us | 0.44x | 4944 B | 0 B | 1384 B | 2576 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 130.5 us | 45.6 us | 2.86x | 4944 B | 100.4 KB | 1160 B | 2248 B |
| aa | graph 101pt w4 bevel alpha | canvas | 90.1 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1751 ns | 1262 ns | 1.39x | 3376 B | 0 B | 1384 B | 2248 B |
| aa | graph tail 5pt clipped | aa+cache | 1723 ns | 1371 ns | 1.26x | 3376 B | 512 B | 1160 B | 2248 B |
| aa | graph tail 5pt clipped | canvas | 2631 ns |  |  | 11.4 KB |  | 1800 B |  |
| aa | polygon star w2 miter | aa | 52.5 us | 54.9 us | 0.96x | 4260 B | 0 B | 1352 B | 2576 B |
| aa | polygon star w2 miter | aa+cache | 51.4 us | 22.0 us | 2.34x | 4260 B | 33.9 KB | 1128 B | 2328 B |
| aa | polygon star w2 miter | canvas | 67.4 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1570 ns | 1462 ns | 1.07x | 26 B | 0 B | 1016 B | 1872 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1500 ns | 1465 ns | 1.02x | 26 B | 512 B | 1016 B | 1872 B |
| aa | filled rrect 24x24 r6 | canvas | 1495 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 21.2 us | 10.7 us | 1.97x | 202 B | 0 B | 1016 B | 2032 B |
| aa | filled rrect 200x150 r24 | aa+cache | 21.1 us | 7523 ns | 2.81x | 202 B | 9912 B | 1016 B | 1992 B |
| aa | filled rrect 200x150 r24 | canvas | 6791 ns |  |  | 17.6 KB |  | 2056 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 73.1 us | 27.8 us | 2.63x | 202 B | 0 B | 968 B | 2608 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 73.1 us | 12.4 us | 5.91x | 202 B | 26.8 KB | 968 B | 2280 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.1 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 842 ns | 1196 ns | 0.70x | 18 B | 0 B | 984 B | 1792 B |
| aa | filled circle r8 | aa+cache | 833 ns | 1196 ns | 0.70x | 18 B | 512 B | 984 B | 1792 B |
| aa | filled circle r8 | canvas | 1630 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 60.3 us | 27.9 us | 2.16x | 202 B | 0 B | 984 B | 1920 B |
| aa | filled circle r100 | aa+cache | 59.5 us | 15.0 us | 3.97x | 202 B | 11.7 KB | 984 B | 2064 B |
| aa | filled circle r100 | canvas | 19.3 us |  |  | 25.5 KB |  | 2888 B |  |
| aa | filled arc 270deg r60 | aa | 44.8 us | 16.7 us | 2.68x | 122 B | 0 B | 984 B | 1856 B |
| aa | filled arc 270deg r60 | aa+cache | 44.2 us | 8374 ns | 5.28x | 122 B | 10.3 KB | 984 B | 1992 B |
| aa | filled arc 270deg r60 | canvas | 9832 ns |  |  | 17.5 KB |  | 2056 B |  |
| aa | arc 270deg r60 w4 | aa | 25.0 us | 44.8 us | 0.56x | 122 B | 0 B | 1064 B | 2672 B |
| aa | arc 270deg r60 w4 | aa+cache | 25.2 us | 10.9 us | 2.32x | 122 B | 19.7 KB | 1064 B | 2344 B |
| aa | arc 270deg r60 w4 | canvas | 22.8 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 26.0 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 25.8 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | paint rrect 200x150 linear | canvas | 303.7 us |  |  | 18.7 KB |  | 2152 B |  |
| aa | paint rrect 200x150 radial | canvas | 317.5 us |  |  | 18.7 KB |  | 2152 B |  |
| aa | paint rrect 200x150 texture | canvas | 360.5 us |  |  | 17.7 KB |  | 2056 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 314.7 us |  |  | 18.7 KB |  | 2152 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 459.4 us |  |  | 17.7 KB |  | 2248 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 301.0 us |  |  | 18.7 KB |  | 2152 B |  |
| aa | paint circle r100 linear alpha | canvas | 371.0 us |  |  | 26.7 KB |  | 3000 B |  |
| aa | paint rrect 24x24 linear | canvas | 9180 ns |  |  | 12.7 KB |  | 2352 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 99.1 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 416.5 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.33 ms | 368.2 us | 6.33x | 0 B | 0 B | 632 B | 2832 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.60 ms | 1.11 ms | 6.84x | 0 B | 0 B | 944 B | 2864 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 454.2 us | 100.9 us | 4.50x | 0 B | 0 B | 408 B | 2728 B |
| aa | filled path heart 2 cubics | canvas | 20.6 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.6 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.2 us |  |  | 25.6 KB |  | 2456 B |  |
| aa | filled polygon star 10pt | aa |  | 17.8 us |  |  | 0 B |  | 1744 B |
| aa | filled polygon star 10pt | aa+cache |  | 17.1 us |  |  | 12.7 KB |  | 1960 B |
| aa | filled polygon star 10pt evenodd | aa |  | 18.0 us |  |  | 0 B |  | 1744 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 17.1 us |  |  | 12.7 KB |  | 1960 B |
| aa | paint rrect 200x150 linear | aa |  | 163.6 us |  |  | 0 B |  | 2976 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 80.4 us |  |  | 11.2 KB |  | 3120 B |
| aa | paint rrect 200x150 radial | aa |  | 300.3 us |  |  | 0 B |  | 3104 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 209.8 us |  |  | 11.2 KB |  | 3248 B |
| aa | paint rrect 200x150 texture | aa |  | 161.7 us |  |  | 0 B |  | 2360 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 157.7 us |  |  | 9912 B |  | 2504 B |
| aa | paint rrect 200x150 radial focal | aa |  | 1.01 ms |  |  | 0 B |  | 3144 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 853.2 us |  |  | 11.2 KB |  | 3288 B |
| aa | paint rrect 200x150 conic | aa |  | 363.0 us |  |  | 0 B |  | 2792 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 228.4 us |  |  | 11.2 KB |  | 2936 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 656.3 us |  |  | 0 B |  | 2480 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 478.2 us |  |  | 9912 B |  | 2624 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 143.2 us |  |  | 0 B |  | 2376 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 139.6 us |  |  | 9912 B |  | 2520 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 246.2 us |  |  | 0 B |  | 2976 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 105.3 us |  |  | 11.2 KB |  | 3120 B |
| aa | paint circle r100 linear alpha | aa |  | 258.9 us |  |  | 0 B |  | 2768 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 123.8 us |  |  | 13.7 KB |  | 2832 B |
| aa | paint rrect 24x24 linear | aa |  | 14.9 us |  |  | 0 B |  | 3120 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.7 us |  |  | 1536 B |  | 3120 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 66.2 us |  |  | 0 B |  | 3072 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 40.6 us |  |  | 35.2 KB |  | 3104 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 101.7 us |  |  | 9336 B |  | 2872 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.12 ms |  |  | 9336 B |  | 3008 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 366.4 us |  |  | 9336 B |  | 2976 B |
| aa | stroke circle r100 w3 | aa |  | 77.8 us |  |  | 0 B |  | 2416 B |
| aa | stroke circle r100 w3 | aa+cache |  | 29.3 us |  |  | 26.9 KB |  | 2088 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.18 ms |  |  | 0 B |  | 2640 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 361.5 us |  |  | 173.5 KB |  | 2480 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 114.9 us |  |  | 0 B |  | 3376 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.0 us |  |  | 25.5 KB |  | 3216 B |
| aa | filled path heart 2 cubics | aa |  | 35.0 us |  |  | 0 B |  | 2672 B |
| aa | filled path heart 2 cubics | aa+cache |  | 12.3 us |  |  | 14.0 KB |  | 2528 B |
| aa | filled path circle r100 2 arcs | aa |  | 29.0 us |  |  | 0 B |  | 2704 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 15.9 us |  |  | 12.2 KB |  | 2488 B |
| aa | filled path cloud 7 quads | aa |  | 14.4 us |  |  | 0 B |  | 2704 B |
| aa | filled path cloud 7 quads | aa+cache |  | 8880 ns |  |  | 10.9 KB |  | 2488 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 22.3 us |  |  | 12.7 KB |  | 1960 B |
| aa | filled circle r100 alpha | aa+cache |  | 23.8 us |  |  | 11.7 KB |  | 1992 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 14.7 us |  |  | 14.0 KB |  | 2568 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.8 us |  |  | 12.2 KB |  | 2008 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9364 ns |  |  | 20.6 KB |  | 1664 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 20.8 us |  |  | 12.8 KB |  | 2112 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.1 us |  |  | 13.4 KB |  | 2184 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 15.9 us |  |  | 13.5 KB |  | 2248 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9798 ns |  |  | 18.5 KB |  | 1520 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.3 us | 89.4 us | 15.8 us | 12.1 us | 9672 ns | 7.32x | 9.24x | 1.63x |
| line w5 290x190 | 96.1 us | 95.7 us | 20.3 us | 16.0 us | 16.0 us | 6.02x | 5.99x | 1.27x |
| line w3 short 20x6 | 735 ns | 705 ns | 1888 ns | 1019 ns | 1015 ns | 0.72x | 0.69x | 1.86x |
| polyline 32pt w3 round | 119.1 us | 120.3 us | 1.04 ms | 591.0 us | 148.0 us | 0.20x | 0.81x | 7.01x |
| graph 101pt w4 bevel alpha | 131.1 us | 130.5 us | 90.1 us | 298.5 us | 45.6 us | 0.44x | 2.86x | 1.97x |
| graph tail 5pt clipped | 1751 ns | 1723 ns | 2631 ns | 1262 ns | 1371 ns | 1.39x | 1.26x | 1.92x |
| polygon star w2 miter | 52.5 us | 51.4 us | 67.4 us | 54.9 us | 22.0 us | 0.96x | 2.34x | 3.06x |
| filled rrect 24x24 r6 | 1570 ns | 1500 ns | 1495 ns | 1462 ns | 1465 ns | 1.07x | 1.02x | 1.02x |
| filled rrect 200x150 r24 | 21.2 us | 21.1 us | 6791 ns | 10.7 us | 7523 ns | 1.97x | 2.81x | 0.90x |
| rrect stroke 200x150 r24 w3 | 73.1 us | 73.1 us | 23.1 us | 27.8 us | 12.4 us | 2.63x | 5.91x | 1.87x |
| filled circle r8 | 842 ns | 833 ns | 1630 ns | 1196 ns | 1196 ns | 0.70x | 0.70x | 1.36x |
| filled circle r100 | 60.3 us | 59.5 us | 19.3 us | 27.9 us | 15.0 us | 2.16x | 3.97x | 1.29x |
| filled arc 270deg r60 | 44.8 us | 44.2 us | 9832 ns | 16.7 us | 8374 ns | 2.68x | 5.28x | 1.17x |
| arc 270deg r60 w4 | 25.0 us | 25.2 us | 22.8 us | 44.8 us | 10.9 us | 0.56x | 2.32x | 2.09x |
| filled polygon star 10pt |  |  | 26.0 us | 17.8 us | 17.1 us |  |  | 1.52x |
| filled polygon star 10pt evenodd |  |  | 25.8 us | 18.0 us | 17.1 us |  |  | 1.51x |
| paint rrect 200x150 linear |  |  | 303.7 us | 163.6 us | 80.4 us |  |  | 3.78x |
| paint rrect 200x150 radial |  |  | 317.5 us | 300.3 us | 209.8 us |  |  | 1.51x |
| paint rrect 200x150 texture |  |  | 360.5 us | 161.7 us | 157.7 us |  |  | 2.29x |
| paint rrect 200x150 radial focal |  |  | 314.7 us | 1.01 ms | 853.2 us |  |  | 0.37x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 459.4 us | 143.2 us | 139.6 us |  |  | 3.29x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 301.0 us | 246.2 us | 105.3 us |  |  | 2.86x |
| paint circle r100 linear alpha |  |  | 371.0 us | 258.9 us | 123.8 us |  |  | 3.00x |
| paint rrect 24x24 linear |  |  | 9180 ns | 14.9 us | 14.7 us |  |  | 0.63x |
| paint stroke rrect 200x150 w8 linear |  |  | 99.1 us | 66.2 us | 40.6 us |  |  | 2.44x |
| paint stretch 32x32 to 200x150 nearest | 454.2 us |  | 416.5 us | 100.9 us | 101.7 us | 4.50x |  | 4.10x |
| paint stretch 32x32 to 200x150 bilinear | 2.33 ms |  |  | 368.2 us | 366.4 us | 6.33x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.60 ms |  |  | 1.11 ms | 1.12 ms | 6.84x |  |  |
| filled path heart 2 cubics |  |  | 20.6 us | 35.0 us | 12.3 us |  |  | 1.68x |
| filled path circle r100 2 arcs |  |  | 19.6 us | 29.0 us | 15.9 us |  |  | 1.23x |
| filled path cloud 7 quads |  |  | 11.2 us | 14.4 us | 8880 ns |  |  | 1.26x |
| paint rrect 200x150 conic |  |  |  | 363.0 us | 228.4 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 656.3 us | 478.2 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 77.8 us | 29.3 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.18 ms | 361.5 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 114.9 us | 24.0 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 22.3 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.8 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 14.7 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.8 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9364 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 20.8 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 15.9 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9798 ns |  |  |  |
