## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 512 ns | 633 ns | 0.81x | 0 B | 0 B | 0 B | 16 B |
| sram | point x1000 |  | 7919 ns | 4390 ns | 1.80x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 77 ns | 29 ns | 2.66x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1738 ns | 960 ns | 1.81x | 0 B | 0 B | 248 B | 24 B |
| sram | rectangle 200x40 |  | 256 ns | 128 ns | 2.00x | 0 B | 0 B | 296 B | 128 B |
| sram | filled rectangle 200x40 |  | 501 ns | 1209 ns | 0.41x | 0 B | 0 B | 88 B | 160 B |
| sram | filled rectangle 200x40 alpha |  | 9108 ns | 7050 ns | 1.29x | 0 B | 0 B | 128 B | 128 B |
| sram | ellipse 120x40 |  | 1911 ns | 1347 ns | 1.42x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1884 ns | 1599 ns | 1.18x | 0 B | 0 B | 440 B | 224 B |
| sram | filled ellipse 120x40 alpha |  | 5803 ns | 4227 ns | 1.37x | 0 B | 0 B | 544 B | 368 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1082 ns | 394 ns | 2.74x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1458 ns | 1538 ns | 0.95x | 0 B | 0 B | 712 B | 256 B |
| sram | arc quarter 60x20 |  | 650 ns | 610 ns | 1.07x | 0 B | 0 B | 304 B | 552 B |
| sram | filled arc quarter 60x20 |  | 1040 ns | 856 ns | 1.22x | 0 B | 0 B | 568 B | 560 B |
| sram | polygon star 10pt small |  | 2217 ns | 850 ns | 2.61x | 0 B | 0 B | 328 B | 368 B |
| sram | filled polygon star 10pt small evenodd |  | 3300 ns | 2528 ns | 1.31x | 0 B | 0 B | 280 B | 352 B |
| sram | aa line w1 300x40 | aa | 21.3 us | 15.1 us | 1.41x | 302 B | 0 B | 1216 B | 2320 B |
| sram | aa line w1 300x40 | aa+cache | 21.2 us | 7058 ns | 3.00x | 302 B | 1492 B | 1016 B | 1256 B |
| sram | aa line w3 short 20x6 | aa | 749 ns | 1680 ns | 0.45x | 25 B | 0 B | 1016 B | 2016 B |
| sram | aa line w3 short 20x6 | aa+cache | 721 ns | 1689 ns | 0.43x | 25 B | 512 B | 1016 B | 1408 B |
| sram | aa polyline 32pt w3 round | aa | 44.1 us | 498.9 us | 0.09x | 1324 B | 0 B | 1384 B | 2576 B |
| sram | aa polyline 32pt w3 round | aa+cache | 48.1 us | 80.8 us | 0.59x | 1324 B | 8192 B | 1160 B | 1648 B |
| sram | aa polygon star small w2 miter | aa | 11.5 us | 20.2 us | 0.57x | 3588 B | 0 B | 1352 B | 2640 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.1 us | 7957 ns | 1.39x | 3588 B | 1456 B | 1128 B | 1592 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 20.0 us | 13.7 us | 1.46x | 202 B | 0 B | 1248 B | 2608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.9 us | 6973 ns | 2.85x | 202 B | 2264 B | 968 B | 1512 B |
| sram | aa arc 270deg r20 w4 | aa | 4982 ns | 16.5 us | 0.30x | 42 B | 0 B | 1064 B | 2248 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 4939 ns | 7341 ns | 0.67x | 42 B | 1496 B | 1064 B | 1592 B |
| sram | aa filled circle r8 | aa | 984 ns | 1637 ns | 0.60x | 18 B | 0 B | 984 B | 1712 B |
| sram | aa filled circle r8 | aa+cache | 956 ns | 1747 ns | 0.55x | 18 B | 512 B | 984 B | 1104 B |
| sram | aa filled rrect 200x40 r12 | aa | 9411 ns | 6105 ns | 1.54x | 202 B | 0 B | 1016 B | 2048 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9407 ns | 4728 ns | 1.99x | 202 B | 1552 B | 1016 B | 1120 B |
| sram | ega 4bpp point x1000 |  | 58.7 us | 70.5 us | 0.83x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 15.1 us | 3095 ns | 4.87x | 0 B | 0 B | 296 B | 384 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4506 ns | 2122 ns | 2.12x | 0 B | 0 B | 472 B | 384 B |
| sram | 1bpp point x1000 |  | 9314 ns | 5807 ns | 1.60x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 191 ns | 243 ns | 0.79x | 0 B | 0 B | 216 B | 96 B |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 3316 ns | 7.53x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4117 ns | 7331 ns | 0.56x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 276 ns | 463 ns | 0.60x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4631 ns | 3768 ns | 1.23x | 78 B | 0 B | 1344 B | 1632 B |
| sram | text fon label | cached | 2845 ns | 2382 ns | 1.19x | 6788 B | 7449 B | 1560 B | 1912 B |
| sram | text vlw label |  | 43.6 us | 7352 ns | 5.92x | 117 B | 0 B | 2216 B | 1616 B |
| sram | text vlw label | cached | 3537 ns | 3397 ns | 1.04x | 6812 B | 8179 B | 1992 B | 1912 B |
| sram | text fon 3 lines |  | 38.3 us | 33.1 us | 1.16x | 78 B | 0 B | 1144 B | 1632 B |
| sram | text fon 3 lines | cached | 24.2 us | 18.6 us | 1.30x | 18.6 KB | 8608 B | 2560 B | 2344 B |
| sram | text vlw 3 lines |  | 430.8 us | 84.6 us | 5.10x | 117 B | 0 B | 1992 B | 1616 B |
| sram | text vlw 3 lines | cached | 28.4 us | 29.2 us | 0.97x | 18.8 KB | 10.5 KB | 2560 B | 1888 B |
| sram | text ttf label |  | 1.15 ms | 36.8 us | 31.24x | 2633 B | 1536 B | 2920 B | 3288 B |
| sram | text ttf label | cached | 3825 ns | 3692 ns | 1.04x | 8707 B | 9814 B | 3016 B | 2984 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 32.1 us |  |  | 0 B |  | 2336 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 20.4 us |  |  | 1024 B |  | 1728 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 29.4 us |  |  | 0 B |  | 3920 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 19.4 us |  |  | 3044 B |  | 2728 B |
| draw | point x1000 |  | 8920 ns | 4538 ns | 1.97x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 46 ns | 1.06x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 302 ns | 114 ns | 2.64x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6137 ns | 1700 ns | 3.61x | 0 B | 0 B | 248 B | 24 B |
| draw | line short 20x6 |  | 283 ns | 136 ns | 2.08x | 0 B | 0 B | 248 B | 24 B |
| draw | line mostly offscreen |  | 6808 ns | 1811 ns | 3.76x | 0 B | 0 B | 248 B | 24 B |
| draw | rectangle 200x150 |  | 479 ns | 359 ns | 1.33x | 0 B | 0 B | 296 B | 128 B |
| draw | filled rectangle 200x150 |  | 1828 ns | 4525 ns | 0.40x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 69 ns | 0.86x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 320x240 |  | 2974 ns | 4433 ns | 0.67x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 26.6 us | 1.28x | 0 B | 0 B | 128 B | 128 B |
| draw | ellipse 200x150 |  | 3771 ns | 4046 ns | 0.93x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7287 ns | 6186 ns | 1.18x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 16x16 |  | 738 ns | 423 ns | 1.75x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 clipped |  | 5112 ns | 3107 ns | 1.65x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 alpha |  | 32.2 us | 23.9 us | 1.35x | 0 B | 0 B | 544 B | 368 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1544 ns | 1376 ns | 1.12x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5466 ns | 5735 ns | 0.95x | 0 B | 0 B | 712 B | 256 B |
| draw | arc quarter 100x75 |  | 1161 ns | 1683 ns | 0.69x | 0 B | 0 B | 304 B | 576 B |
| draw | filled arc quarter 100x75 |  | 3760 ns | 3184 ns | 1.18x | 0 B | 0 B | 568 B | 560 B |
| draw | polygon star 10pt |  | 9758 ns | 3810 ns | 2.56x | 0 B | 0 B | 328 B | 368 B |
| draw | filled polygon star 10pt evenodd |  | 17.0 us | 14.6 us | 1.17x | 0 B | 0 B | 280 B | 352 B |
| draw | copy 565 to 565 64x40 |  | 191 ns | 173 ns | 1.10x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.1 us | 1671 ns | 15.05x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4168 ns | 4102 ns | 1.02x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1945 ns | 1585 ns | 1.23x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4586 ns | 1619 ns | 2.83x | 78 B | 0 B | 1144 B | 1632 B |
| text | text fon label | cached | 2854 ns | 1074 ns | 2.66x | 6788 B | 7449 B | 1528 B | 1888 B |
| text | text vlw label |  | 44.0 us | 4234 ns | 10.39x | 117 B | 0 B | 1992 B | 1616 B |
| text | text vlw label | cached | 3548 ns | 1711 ns | 2.07x | 6812 B | 8179 B | 1992 B | 1912 B |
| text | text fon paragraph |  | 120.6 us | 42.5 us | 2.84x | 78 B | 0 B | 1144 B | 1632 B |
| text | text fon paragraph | cached | 75.0 us | 28.4 us | 2.64x | 25.9 KB | 10194 B | 2248 B | 2320 B |
| text | text vlw paragraph |  | 1.21 ms | 110.0 us | 10.99x | 165 B | 0 B | 1992 B | 1616 B |
| text | text vlw paragraph | cached | 91.3 us | 43.9 us | 2.08x | 26.3 KB | 13.9 KB | 2240 B | 1888 B |
| text | text fon paragraph alpha |  | 105.5 us | 45.8 us | 2.30x | 78 B | 0 B | 1144 B | 1680 B |
| text | text fon paragraph alpha | cached | 64.6 us | 31.9 us | 2.02x | 25.9 KB | 10194 B | 2560 B | 1888 B |
| text | text vlw paragraph alpha |  | 1.20 ms | 112.7 us | 10.64x | 165 B | 0 B | 2184 B | 1664 B |
| text | text vlw paragraph alpha | cached | 82.2 us | 45.9 us | 1.79x | 26.3 KB | 13.9 KB | 2264 B | 1888 B |
| text | text vlw paragraph clipped 100x60 |  | 1.14 ms | 54.7 us | 20.81x | 165 B | 0 B | 1992 B | 1616 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.1 us | 9484 ns | 2.12x | 26.3 KB | 10.1 KB | 2264 B | 1888 B |
| text | text ttf label |  | 1.15 ms | 24.0 us | 47.87x | 2633 B | 1536 B | 2696 B | 3288 B |
| text | text ttf label | cached | 3823 ns | 1846 ns | 2.07x | 8707 B | 9814 B | 2992 B | 2984 B |
| text | text otf label |  | 61.5 us | 33.3 us | 1.85x | 2636 B | 1536 B | 2696 B | 3304 B |
| text | text otf label | cached | 3824 ns | 1881 ns | 2.03x | 8727 B | 14.0 KB | 2912 B | 3000 B |
| text | text ttf paragraph |  | 32.29 ms | 487.6 us | 66.21x | 2886 B | 1536 B | 3016 B | 3288 B |
| text | text ttf paragraph | cached | 82.5 us | 37.1 us | 2.22x | 28.8 KB | 15.7 KB | 2696 B | 2984 B |
| text | text otf paragraph |  | 1.64 ms | 941.8 us | 1.74x | 3390 B | 1536 B | 2904 B | 3304 B |
| text | text otf paragraph | cached | 90.9 us | 54.2 us | 1.68x | 28.7 KB | 20.2 KB | 2888 B | 3000 B |
| image | photo jpg 320x240 |  | 500.3 us | 408.2 us | 1.23x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg at 1/2 |  | 473.0 us | 219.5 us | 2.16x | 5352 B | 7536 B | 1008 B | 1720 B |
| image | photo jpg at 1/8 |  | 194.9 us | 104.0 us | 1.87x | 5352 B | 7176 B | 1008 B | 1720 B |
| image | photo jpg clipped to 100x60 |  | 720.0 us | 80.7 us | 8.93x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg in 5 strips |  | 3.72 ms | 587.3 us | 6.34x | 5352 B | 8688 B | 1056 B | 1512 B |
| image | photo png 320x240 |  | 9.36 ms | 670.0 us | 13.97x | 43.9 KB | 37.7 KB | 1664 B | 2304 B |
| image | photo png clipped to 100x60 |  | 6.07 ms | 432.7 us | 14.03x | 43.9 KB | 37.7 KB | 1664 B | 2008 B |
| image | sprite png 64x64 alpha |  | 492.1 us | 39.3 us | 12.52x | 43.2 KB | 36.3 KB | 1464 B | 2008 B |
| image | tvg shield 24x24 |  | 7852 ns | 4567 ns | 1.72x | 14.1 KB | 3976 B | 2872 B | 3320 B |
| image | tvg shield at 8x |  | 60.4 us | 26.5 us | 2.28x | 42.1 KB | 6304 B | 3736 B | 3096 B |
| image | tvg everything at 0.3 |  | 640.3 us | 372.1 us | 1.72x | 15.6 KB | 6440 B | 3832 B | 3448 B |
| image | svg dial 24x24 |  | 63.1 us | 29.3 us | 2.15x | 14.6 KB | 7176 B | 4488 B | 3600 B |
| image | svg dial at 8x |  | 159.2 us | 110.8 us | 1.44x | 42.6 KB | 11.3 KB | 4488 B | 3472 B |
| image | svg harbor 320x240 |  | 2.04 ms | 382.0 us | 5.35x | 29.4 KB | 13.1 KB | 5832 B | 4360 B |
| image | photo jpg dimensions |  | 237 ns | 45 ns | 5.24x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 56 ns | 26 ns | 2.09x | 0 B | 0 B | 136 B | 168 B |
| image | photo jpg at 0.4 |  |  | 281.6 us |  |  | 13.4 KB |  | 1592 B |
| image | photo png at 0.4 |  |  | 761.8 us |  |  | 40.0 KB |  | 2304 B |
| image | photo jpg turned 90 |  |  | 324.2 us |  |  | 8688 B |  | 1496 B |
| image | photo png turned 90 |  |  | 796.4 us |  |  | 37.7 KB |  | 2008 B |
| image | photo jpg fit to 200x200 |  |  | 569.8 us |  |  | 27.0 KB |  | 1944 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 579.9 us |  |  | 27.0 KB |  | 1944 B |
| image | photo png fit to 200x200 |  |  | 843.3 us |  |  | 41.2 KB |  | 2376 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 217.8 us |  |  | 7536 B |  | 1848 B |
| image | photo jpg rotated 10deg |  |  | 4.11 ms |  |  | 27.4 KB |  | 3656 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.37 ms |  |  | 25.5 KB |  | 3424 B |
| image | photo jpg in an ellipse |  |  | 708.7 us |  |  | 49.1 KB |  | 3696 B |
| image | photo jpg dithered bayer |  |  | 1.02 ms |  |  | 25.2 KB |  | 3280 B |
| image | photo jpg either kind |  |  | 511.2 us |  |  | 8688 B |  | 1608 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 2.33 ms | 562.7 us | 4.13x | 3840 B | 5376 B | 1272 B | 2312 B |
| dither | photo 160x120 to ega nearest |  |  | 400.4 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.41 ms |  |  | 11.5 KB |  | 2488 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 182.4 us |  |  | 2816 B |  | 2008 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 147.0 us |  |  | 1024 B |  | 1952 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 118.4 us |  |  | 1024 B |  | 1984 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 53.7 us |  |  | 3280 B |  | 2128 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 135.3 us |  |  | 4304 B |  | 2432 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 175.3 us |  |  | 4304 B |  | 2400 B |
| dither | linear rrect 200x150 ega bayer |  |  | 700.1 us |  |  | 14.2 KB |  | 2672 B |
| dither | color rrect 200x150 ega bayer |  |  | 206.6 us |  |  | 1744 B |  | 1944 B |
| fmt | 1bpp filled rectangle 200x150 |  | 954 ns | 402 ns | 2.38x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 11.4 us | 2298 ns | 4.97x | 0 B | 0 B | 424 B | 400 B |
| fmt | 1bpp text fon paragraph |  | 528.7 us | 40.7 us | 12.99x | 78 B | 0 B | 1080 B | 1520 B |
| fmt | 1bpp line diagonal 290x190 |  | 10.6 us | 2082 ns | 5.08x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 53.6 us | 3498 ns | 15.33x | 0 B | 0 B | 88 B | 176 B |
| fmt | rgb888 filled ellipse 200x150 |  | 48.4 us | 3653 ns | 13.25x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 7067 ns | 1005 ns | 7.03x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4170 ns | 2.55x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2970 ns | 1894 ns | 1.57x | 0 B | 0 B | 0 B | 16 B |
| pixel | bitmap clear 320x240 |  | 1977 ns | 1902 ns | 1.04x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 620.2 us |  |  | 2048 B |  | 2728 B |
| gfx3 | text ttf outlines | cached |  | 620.6 us |  |  | 2048 B |  | 2664 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 785.0 us |  |  | 2048 B |  | 2968 B |
| gfx3 | text ttf text_edges | cached |  | 3.09 ms |  |  | 32.0 KB |  | 3088 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.62 ms |  |  | 32.0 KB |  | 1352 B |
| gfx3 | text fon paragraph no wrap |  |  | 34.6 us |  |  | 0 B |  | 1568 B |
| gfx3 | text fon paragraph no wrap | cached |  | 25.8 us |  |  | 10194 B |  | 2432 B |
| gfx3 | text vlw wrapped at words |  |  | 111.8 us |  |  | 0 B |  | 1552 B |
| gfx3 | text vlw wrapped at words | cached |  | 43.8 us |  |  | 13.9 KB |  | 1904 B |
| gfx3 | text vlw wrapped centered |  |  | 143.7 us |  |  | 0 B |  | 1552 B |
| gfx3 | text vlw wrapped centered | cached |  | 46.1 us |  |  | 13.9 KB |  | 1904 B |
| gfx3 | text vlw wrapped r90 |  |  | 133.7 us |  |  | 0 B |  | 1760 B |
| gfx3 | text vlw wrapped r90 | cached |  | 45.4 us |  |  | 14.0 KB |  | 1904 B |
| gfx3 | text fon resized 13 to 18 |  |  | 883.6 us |  |  | 0 B |  | 2040 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 66.4 us |  |  | 18.9 KB |  | 2360 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 329.2 us |  |  | 0 B |  | 1944 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 35.0 us |  |  | 12.2 KB |  | 1904 B |
| gfx3 | text vlw gradient |  |  | 554.8 us |  |  | 512 B |  | 3352 B |
| gfx3 | text vlw gradient | cached |  | 479.3 us |  |  | 14.4 KB |  | 2904 B |
| gfx3 | arc 270deg 200x150 |  |  | 1885 ns |  |  | 0 B |  | 576 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 3478 ns |  |  | 0 B |  | 560 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1714 ns |  |  | 0 B |  | 824 B |
| gfx3 | polyline zigzag 32pt |  |  | 5763 ns |  |  | 0 B |  | 224 B |
| gfx3 | polygon star 10pt alpha |  |  | 4191 ns |  |  | 0 B |  | 336 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 7433 ns |  |  | 0 B |  | 352 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3324 ns |  |  | 0 B |  | 280 B |
| gfx3 | math isqrt x1024 |  |  | 31.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 296 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1986 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1207 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2011 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1451 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5774 ns |  |  | 0 B |  | 384 B |
| shadow | button 120x40 r8 b16 | aa |  | 21.1 us |  |  | 1024 B |  | 1840 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 21.0 us |  |  | 1024 B |  | 1728 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 27.3 us |  |  | 5120 B |  | 3088 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 26.6 us |  |  | 12.8 KB |  | 2976 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 12.0 us |  |  | 3364 B |  | 2840 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 11.9 us |  |  | 3364 B |  | 2728 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 9142 ns |  |  | 4096 B |  | 2688 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 6706 ns |  |  | 22.1 KB |  | 2576 B |
| shadow | card 240x160 r12 b8 | aa |  | 24.1 us |  |  | 1120 B |  | 2024 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 23.4 us |  |  | 1120 B |  | 1728 B |
| shadow | card 240x160 r12 b24 | aa |  | 59.5 us |  |  | 1024 B |  | 1840 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 59.0 us |  |  | 1024 B |  | 1728 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 62.3 us |  |  | 1024 B |  | 1872 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 62.6 us |  |  | 1024 B |  | 1760 B |
| shadow | ellipse 120x120 b16 | aa |  | 85.1 us |  |  | 1024 B |  | 1968 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 84.0 us |  |  | 1024 B |  | 1856 B |
| shadow | path heart 2 cubics b16 | aa |  | 152.7 us |  |  | 4096 B |  | 3024 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 92.0 us |  |  | 41.9 KB |  | 2912 B |
| aa | line w1 290x190 | aa | 88.5 us | 8459 ns | 10.47x | 293 B | 1456 B | 1016 B | 1528 B |
| aa | line w1 290x190 | aa+cache | 88.0 us | 8239 ns | 10.68x | 293 B | 1456 B | 1016 B | 1256 B |
| aa | line w1 290x190 | canvas | 15.8 us |  |  | 25.3 KB |  | 2960 B |  |
| aa | line w5 290x190 | aa | 96.7 us | 12.7 us | 7.60x | 297 B | 1516 B | 1016 B | 1528 B |
| aa | line w5 290x190 | aa+cache | 97.4 us | 12.6 us | 7.75x | 297 B | 1516 B | 1016 B | 1256 B |
| aa | line w5 290x190 | canvas | 20.1 us |  |  | 41.3 KB |  | 2888 B |  |
| aa | line w3 short 20x6 | aa | 736 ns | 960 ns | 0.77x | 25 B | 512 B | 1016 B | 1520 B |
| aa | line w3 short 20x6 | aa+cache | 730 ns | 904 ns | 0.81x | 25 B | 512 B | 1016 B | 1408 B |
| aa | line w3 short 20x6 | canvas | 1910 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 132.4 us | 179.9 us | 0.74x | 1324 B | 4096 B | 1160 B | 2168 B |
| aa | polyline 32pt w3 round | aa+cache | 133.5 us | 123.6 us | 1.08x | 1324 B | 8956 B | 1160 B | 1648 B |
| aa | polyline 32pt w3 round | canvas | 1.08 ms |  |  | 267.9 KB |  | 3744 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.5 us | 71.6 us | 1.81x | 4944 B | 4096 B | 1384 B | 2144 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.4 us | 39.6 us | 3.27x | 4944 B | 10.4 KB | 1160 B | 1496 B |
| aa | graph 101pt w4 bevel alpha | canvas | 90.4 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1733 ns | 1171 ns | 1.48x | 3376 B | 512 B | 1384 B | 1608 B |
| aa | graph tail 5pt clipped | aa+cache | 1710 ns | 1114 ns | 1.54x | 3376 B | 512 B | 1160 B | 1496 B |
| aa | graph tail 5pt clipped | canvas | 2657 ns |  |  | 11.4 KB |  | 2376 B |  |
| aa | polygon star w2 miter | aa | 52.1 us | 19.6 us | 2.66x | 4260 B | 2340 B | 1352 B | 1704 B |
| aa | polygon star w2 miter | aa+cache | 52.5 us | 18.5 us | 2.83x | 4260 B | 2340 B | 1128 B | 1592 B |
| aa | polygon star w2 miter | canvas | 69.7 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1602 ns | 1226 ns | 1.31x | 26 B | 512 B | 1016 B | 1368 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1543 ns | 1194 ns | 1.29x | 26 B | 512 B | 1016 B | 1120 B |
| aa | filled rrect 24x24 r6 | canvas | 1517 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 22.6 us | 6894 ns | 3.29x | 202 B | 1744 B | 1016 B | 1512 B |
| aa | filled rrect 200x150 r24 | aa+cache | 22.6 us | 6666 ns | 3.39x | 202 B | 1744 B | 1016 B | 1176 B |
| aa | filled rrect 200x150 r24 | canvas | 6899 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.6 us | 11.3 us | 6.14x | 202 B | 2648 B | 968 B | 1672 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 70.3 us | 10.9 us | 6.44x | 202 B | 2648 B | 968 B | 1512 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.7 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 985 ns | 930 ns | 1.06x | 18 B | 512 B | 984 B | 1216 B |
| aa | filled circle r8 | aa+cache | 957 ns | 888 ns | 1.08x | 18 B | 512 B | 984 B | 1104 B |
| aa | filled circle r8 | canvas | 1652 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 60.1 us | 12.9 us | 4.66x | 202 B | 2496 B | 984 B | 1496 B |
| aa | filled circle r100 | aa+cache | 59.3 us | 12.8 us | 4.61x | 202 B | 2496 B | 984 B | 1160 B |
| aa | filled circle r100 | canvas | 19.3 us |  |  | 25.5 KB |  | 2888 B |  |
| aa | filled arc 270deg r60 | aa | 40.1 us | 8323 ns | 4.82x | 122 B | 1588 B | 984 B | 1528 B |
| aa | filled arc 270deg r60 | aa+cache | 40.4 us | 7830 ns | 5.16x | 122 B | 1588 B | 984 B | 1192 B |
| aa | filled arc 270deg r60 | canvas | 9844 ns |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 27.4 us | 11.3 us | 2.43x | 122 B | 2544 B | 1064 B | 1704 B |
| aa | arc 270deg r60 w4 | aa+cache | 27.5 us | 10.3 us | 2.68x | 122 B | 2544 B | 1064 B | 1592 B |
| aa | arc 270deg r60 w4 | canvas | 23.5 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 26.9 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.0 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | paint rrect 200x150 linear | canvas | 297.9 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 310.2 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 348.4 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 314.0 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 442.3 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 298.5 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 366.4 us |  |  | 26.7 KB |  | 3000 B |  |
| aa | paint rrect 24x24 linear | canvas | 8887 ns |  |  | 12.7 KB |  | 2352 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.4 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 406.2 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.32 ms | 362.8 us | 6.39x | 0 B | 1024 B | 632 B | 2304 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.69 ms | 1.12 ms | 6.85x | 0 B | 1024 B | 944 B | 2336 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 455.3 us | 87.2 us | 5.22x | 0 B | 1024 B | 408 B | 2140 B |
| aa | filled path heart 2 cubics | canvas | 21.0 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.9 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.4 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 14.4 us |  |  | 1240 B |  | 1480 B |
| aa | filled polygon star 10pt | aa+cache |  | 14.3 us |  |  | 1240 B |  | 1144 B |
| aa | filled polygon star 10pt evenodd | aa |  | 18.0 us |  |  | 1240 B |  | 1256 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 17.9 us |  |  | 1240 B |  | 1144 B |
| aa | paint rrect 200x150 linear | aa |  | 53.9 us |  |  | 3280 B |  | 2256 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 53.9 us |  |  | 3280 B |  | 2144 B |
| aa | paint rrect 200x150 radial | aa |  | 198.2 us |  |  | 3280 B |  | 2608 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 197.9 us |  |  | 3280 B |  | 2496 B |
| aa | paint rrect 200x150 texture | aa |  | 93.1 us |  |  | 1744 B |  | 1888 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 93.4 us |  |  | 1744 B |  | 1776 B |
| aa | paint rrect 200x150 radial focal | aa |  | 487.7 us |  |  | 3280 B |  | 2664 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 485.9 us |  |  | 3280 B |  | 2552 B |
| aa | paint rrect 200x150 conic | aa |  | 122.4 us |  |  | 3280 B |  | 2488 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 119.8 us |  |  | 3280 B |  | 2376 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 480.8 us |  |  | 1744 B |  | 2080 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 487.0 us |  |  | 1744 B |  | 1968 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 142.0 us |  |  | 1744 B |  | 1916 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 142.3 us |  |  | 1744 B |  | 1804 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 69.1 us |  |  | 3280 B |  | 2256 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 68.7 us |  |  | 3280 B |  | 2144 B |
| aa | paint circle r100 linear alpha | aa |  | 129.7 us |  |  | 4544 B |  | 2144 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 126.7 us |  |  | 4544 B |  | 2032 B |
| aa | paint rrect 24x24 linear | aa |  | 14.1 us |  |  | 1536 B |  | 2256 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 13.7 us |  |  | 1536 B |  | 2144 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 38.9 us |  |  | 4460 B |  | 2224 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 38.0 us |  |  | 4460 B |  | 2112 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 87.0 us |  |  | 1024 B |  | 2028 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.13 ms |  |  | 1024 B |  | 2224 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 359.4 us |  |  | 1024 B |  | 2192 B |
| aa | stroke circle r100 w3 | aa |  | 19.3 us |  |  | 4052 B |  | 1528 B |
| aa | stroke circle r100 w3 | aa+cache |  | 18.5 us |  |  | 4052 B |  | 1336 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 1.08 ms |  |  | 4096 B |  | 2160 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 318.3 us |  |  | 122.9 KB |  | 1744 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 40.8 us |  |  | 4096 B |  | 2640 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 25.5 us |  |  | 8684 B |  | 2480 B |
| aa | filled path heart 2 cubics | aa |  | 11.5 us |  |  | 2996 B |  | 2032 B |
| aa | filled path heart 2 cubics | aa+cache |  | 11.1 us |  |  | 2996 B |  | 1624 B |
| aa | filled path circle r100 2 arcs | aa |  | 14.7 us |  |  | 2784 B |  | 1976 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 14.0 us |  |  | 2784 B |  | 1640 B |
| aa | filled path cloud 7 quads | aa |  | 8412 ns |  |  | 2956 B |  | 1976 B |
| aa | filled path cloud 7 quads | aa+cache |  | 7950 ns |  |  | 2956 B |  | 1640 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 17.6 us |  |  | 1240 B |  | 1144 B |
| aa | filled circle r100 alpha | aa+cache |  | 18.7 us |  |  | 2496 B |  | 1160 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 10.9 us |  |  | 2996 B |  | 1784 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 13.0 us |  |  | 2784 B |  | 1160 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 10.5 us |  |  | 20.6 KB |  | 1664 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 15.5 us |  |  | 1536 B |  | 1224 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 14.8 us |  |  | 2124 B |  | 1576 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 14.4 us |  |  | 2124 B |  | 1640 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 10.4 us |  |  | 18.5 KB |  | 1552 B |
| strips | text ttf paragraph | whole | 83.7 us | 36.4 us | 2.30x | 28.8 KB | 15.7 KB | 2768 B | 2984 B |
| strips | text ttf paragraph | strips | 119.9 us | 45.2 us | 2.65x | 28.8 KB | 15.2 KB | 2904 B | 3016 B |
| strips | filled rrect 200x150 r24 | whole | 23.0 us | 6690 ns | 3.44x | 202 B | 1744 B | 1016 B | 1464 B |
| strips | filled rrect 200x150 r24 | strips | 22.6 us | 7272 ns | 3.10x | 202 B | 1104 B | 1064 B | 1432 B |
| strips | rrect stroke 200x150 r24 w3 | whole | 69.9 us | 11.0 us | 6.35x | 202 B | 2648 B | 968 B | 1496 B |
| strips | rrect stroke 200x150 r24 w3 | strips | 69.3 us | 12.2 us | 5.66x | 202 B | 2512 B | 1016 B | 1512 B |
| strips | graph 101pt w4 bevel alpha | whole | 134.3 us | 40.5 us | 3.31x | 4960 B | 10.5 KB | 1384 B | 1888 B |
| strips | graph 101pt w4 bevel alpha | strips | 136.7 us | 45.9 us | 2.97x | 4960 B | 7400 B | 1400 B | 1640 B |
| strips | filled rectangle 200x150 | whole | 1846 ns | 2237 ns | 0.83x | 0 B | 0 B | 88 B | 208 B |
| strips | filled rectangle 200x150 | strips | 2006 ns | 2316 ns | 0.87x | 0 B | 0 B | 136 B | 176 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.5 us | 88.0 us | 15.8 us | 8459 ns | 8239 ns | 10.47x | 10.68x | 1.91x |
| line w5 290x190 | 96.7 us | 97.4 us | 20.1 us | 12.7 us | 12.6 us | 7.60x | 7.75x | 1.60x |
| line w3 short 20x6 | 736 ns | 730 ns | 1910 ns | 960 ns | 904 ns | 0.77x | 0.81x | 2.11x |
| polyline 32pt w3 round | 132.4 us | 133.5 us | 1.08 ms | 179.9 us | 123.6 us | 0.74x | 1.08x | 8.72x |
| graph 101pt w4 bevel alpha | 129.5 us | 129.4 us | 90.4 us | 71.6 us | 39.6 us | 1.81x | 3.27x | 2.28x |
| graph tail 5pt clipped | 1733 ns | 1710 ns | 2657 ns | 1171 ns | 1114 ns | 1.48x | 1.54x | 2.39x |
| polygon star w2 miter | 52.1 us | 52.5 us | 69.7 us | 19.6 us | 18.5 us | 2.66x | 2.83x | 3.76x |
| filled rrect 24x24 r6 | 1602 ns | 1543 ns | 1517 ns | 1226 ns | 1194 ns | 1.31x | 1.29x | 1.27x |
| filled rrect 200x150 r24 | 22.6 us | 22.6 us | 6899 ns | 6894 ns | 6666 ns | 3.29x | 3.39x | 1.03x |
| rrect stroke 200x150 r24 w3 | 69.6 us | 70.3 us | 23.7 us | 11.3 us | 10.9 us | 6.14x | 6.44x | 2.17x |
| filled circle r8 | 985 ns | 957 ns | 1652 ns | 930 ns | 888 ns | 1.06x | 1.08x | 1.86x |
| filled circle r100 | 60.1 us | 59.3 us | 19.3 us | 12.9 us | 12.8 us | 4.66x | 4.61x | 1.51x |
| filled arc 270deg r60 | 40.1 us | 40.4 us | 9844 ns | 8323 ns | 7830 ns | 4.82x | 5.16x | 1.26x |
| arc 270deg r60 w4 | 27.4 us | 27.5 us | 23.5 us | 11.3 us | 10.3 us | 2.43x | 2.68x | 2.28x |
| filled polygon star 10pt |  |  | 26.9 us | 14.4 us | 14.3 us |  |  | 1.88x |
| filled polygon star 10pt evenodd |  |  | 27.0 us | 18.0 us | 17.9 us |  |  | 1.51x |
| paint rrect 200x150 linear |  |  | 297.9 us | 53.9 us | 53.9 us |  |  | 5.52x |
| paint rrect 200x150 radial |  |  | 310.2 us | 198.2 us | 197.9 us |  |  | 1.57x |
| paint rrect 200x150 texture |  |  | 348.4 us | 93.1 us | 93.4 us |  |  | 3.73x |
| paint rrect 200x150 radial focal |  |  | 314.0 us | 487.7 us | 485.9 us |  |  | 0.65x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 442.3 us | 142.0 us | 142.3 us |  |  | 3.11x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 298.5 us | 69.1 us | 68.7 us |  |  | 4.34x |
| paint circle r100 linear alpha |  |  | 366.4 us | 129.7 us | 126.7 us |  |  | 2.89x |
| paint rrect 24x24 linear |  |  | 8887 ns | 14.1 us | 13.7 us |  |  | 0.65x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.4 us | 38.9 us | 38.0 us |  |  | 2.56x |
| paint stretch 32x32 to 200x150 nearest | 455.3 us |  | 406.2 us | 87.2 us | 87.0 us | 5.22x |  | 4.67x |
| paint stretch 32x32 to 200x150 bilinear | 2.32 ms |  |  | 362.8 us | 359.4 us | 6.39x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.69 ms |  |  | 1.12 ms | 1.13 ms | 6.85x |  |  |
| filled path heart 2 cubics |  |  | 21.0 us | 11.5 us | 11.1 us |  |  | 1.90x |
| filled path circle r100 2 arcs |  |  | 19.9 us | 14.7 us | 14.0 us |  |  | 1.43x |
| filled path cloud 7 quads |  |  | 11.4 us | 8412 ns | 7950 ns |  |  | 1.43x |
| paint rrect 200x150 conic |  |  |  | 122.4 us | 119.8 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 480.8 us | 487.0 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 19.3 us | 18.5 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 1.08 ms | 318.3 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 40.8 us | 25.5 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 17.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 18.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 10.9 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 13.0 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 10.5 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 15.5 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 14.8 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 14.4 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 10.4 us |  |  |  |
