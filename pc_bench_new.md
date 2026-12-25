## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 606 ns | 111 ns | 5.46x | 0 B | 0 B | 0 B | 16 B |
| sram | point x1000 |  | 7946 ns | 2360 ns | 3.37x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 78 ns | 17 ns | 4.48x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1733 ns | 596 ns | 2.91x | 0 B | 0 B | 248 B | 24 B |
| sram | rectangle 200x40 |  | 255 ns | 58 ns | 4.40x | 0 B | 0 B | 296 B | 128 B |
| sram | filled rectangle 200x40 |  | 500 ns | 461 ns | 1.08x | 0 B | 0 B | 88 B | 160 B |
| sram | filled rectangle 200x40 alpha |  | 9091 ns | 790 ns | 11.50x | 0 B | 0 B | 128 B | 176 B |
| sram | ellipse 120x40 |  | 1900 ns | 739 ns | 2.57x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1883 ns | 641 ns | 2.94x | 0 B | 0 B | 440 B | 224 B |
| sram | filled ellipse 120x40 alpha |  | 5780 ns | 709 ns | 8.16x | 0 B | 0 B | 544 B | 416 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1084 ns | 209 ns | 5.20x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1460 ns | 629 ns | 2.32x | 0 B | 0 B | 712 B | 256 B |
| sram | arc quarter 60x20 |  | 649 ns | 311 ns | 2.08x | 0 B | 0 B | 304 B | 552 B |
| sram | filled arc quarter 60x20 |  | 1037 ns | 359 ns | 2.89x | 0 B | 0 B | 568 B | 560 B |
| sram | polygon star 10pt small |  | 2209 ns | 424 ns | 5.21x | 0 B | 0 B | 328 B | 368 B |
| sram | filled polygon star 10pt small evenodd |  | 3305 ns | 1248 ns | 2.65x | 0 B | 0 B | 280 B | 352 B |
| sram | aa line w1 300x40 | aa | 21.2 us | 2311 ns | 9.18x | 302 B | 0 B | 1216 B | 1552 B |
| sram | aa line w1 300x40 | aa+cache | 21.1 us | 2316 ns | 9.11x | 302 B | 0 B | 1016 B | 1552 B |
| sram | aa line w3 short 20x6 | aa | 733 ns | 397 ns | 1.85x | 25 B | 0 B | 1016 B | 1552 B |
| sram | aa line w3 short 20x6 | aa+cache | 720 ns | 394 ns | 1.82x | 25 B | 0 B | 1016 B | 1552 B |
| sram | aa polyline 32pt w3 round | aa | 44.2 us | 34.6 us | 1.28x | 1324 B | 0 B | 1384 B | 1568 B |
| sram | aa polyline 32pt w3 round | aa+cache | 43.9 us | 40.1 us | 1.09x | 1324 B | 8192 B | 1160 B | 1728 B |
| sram | aa polygon star small w2 miter | aa | 11.2 us | 10.2 us | 1.10x | 3588 B | 0 B | 1352 B | 2696 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.0 us | 4225 ns | 2.60x | 3588 B | 1456 B | 1128 B | 1640 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.9 us | 1392 ns | 14.31x | 202 B | 0 B | 1896 B | 2848 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 20.1 us | 1262 ns | 15.91x | 202 B | 896 B | 968 B | 2256 B |
| sram | aa arc 270deg r20 w4 | aa | 5027 ns | 8163 ns | 0.62x | 42 B | 0 B | 1064 B | 2280 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 5044 ns | 3783 ns | 1.33x | 42 B | 1496 B | 1064 B | 1624 B |
| sram | aa filled circle r8 | aa | 995 ns | 470 ns | 2.11x | 18 B | 0 B | 984 B | 2176 B |
| sram | aa filled circle r8 | aa+cache | 957 ns | 467 ns | 2.05x | 18 B | 0 B | 984 B | 2176 B |
| sram | aa filled rrect 200x40 r12 | aa | 9472 ns | 1078 ns | 8.79x | 202 B | 0 B | 1016 B | 2304 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9456 ns | 1020 ns | 9.27x | 202 B | 780 B | 1016 B | 1712 B |
| sram | ega 4bpp point x1000 |  | 59.1 us | 32.4 us | 1.82x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 15.0 us | 1397 ns | 10.74x | 0 B | 0 B | 296 B | 384 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4460 ns | 1525 ns | 2.92x | 0 B | 0 B | 472 B | 384 B |
| sram | 1bpp point x1000 |  | 9269 ns | 3016 ns | 3.07x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 194 ns | 100 ns | 1.93x | 0 B | 0 B | 216 B | 96 B |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 1651 ns | 15.13x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4147 ns | 4138 ns | 1.00x | 0 B | 0 B | 304 B | 96 B |
| sram | copy scroll 300x40 within |  | 341 ns | 161 ns | 2.12x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4625 ns | 1490 ns | 3.10x | 78 B | 0 B | 1368 B | 1416 B |
| sram | text fon label | cached | 2834 ns | 923 ns | 3.07x | 6788 B | 7449 B | 1560 B | 1896 B |
| sram | text vlw label |  | 43.5 us | 3844 ns | 11.32x | 117 B | 0 B | 1560 B | 1352 B |
| sram | text vlw label | cached | 3556 ns | 1494 ns | 2.38x | 6812 B | 8179 B | 1992 B | 1896 B |
| sram | text fon 3 lines |  | 38.5 us | 12.0 us | 3.20x | 78 B | 0 B | 1144 B | 1416 B |
| sram | text fon 3 lines | cached | 24.1 us | 7331 ns | 3.29x | 18.6 KB | 8608 B | 2560 B | 2624 B |
| sram | text vlw 3 lines |  | 432.4 us | 34.6 us | 12.51x | 117 B | 0 B | 1992 B | 1352 B |
| sram | text vlw 3 lines | cached | 28.8 us | 12.1 us | 2.37x | 18.8 KB | 10.5 KB | 2496 B | 1896 B |
| sram | text ttf label |  | 1.14 ms | 23.7 us | 48.38x | 2633 B | 1536 B | 2920 B | 3288 B |
| sram | text ttf label | cached | 3821 ns | 1704 ns | 2.24x | 8707 B | 9814 B | 2992 B | 3000 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 17.1 us |  |  | 0 B |  | 2400 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 9802 ns |  |  | 1024 B |  | 1792 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 15.1 us |  |  | 0 B |  | 4144 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.3 us |  |  | 3044 B |  | 2920 B |
| draw | point x1000 |  | 8840 ns | 2514 ns | 3.52x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 19 ns | 2.63x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 256 ns | 59 ns | 4.36x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6123 ns | 922 ns | 6.64x | 0 B | 0 B | 248 B | 24 B |
| draw | line short 20x6 |  | 279 ns | 80 ns | 3.47x | 0 B | 0 B | 248 B | 24 B |
| draw | line mostly offscreen |  | 6786 ns | 1002 ns | 6.77x | 0 B | 0 B | 248 B | 24 B |
| draw | rectangle 200x150 |  | 477 ns | 115 ns | 4.16x | 0 B | 0 B | 296 B | 128 B |
| draw | filled rectangle 200x150 |  | 1813 ns | 1730 ns | 1.05x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 45 ns | 1.32x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 320x240 |  | 3036 ns | 1906 ns | 1.59x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 2923 ns | 11.68x | 0 B | 0 B | 128 B | 176 B |
| draw | ellipse 200x150 |  | 3766 ns | 1833 ns | 2.05x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7278 ns | 2514 ns | 2.90x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 16x16 |  | 737 ns | 248 ns | 2.97x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 clipped |  | 5123 ns | 1194 ns | 4.29x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 alpha |  | 32.2 us | 3248 ns | 9.90x | 0 B | 0 B | 544 B | 416 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1541 ns | 580 ns | 2.66x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5452 ns | 2322 ns | 2.35x | 0 B | 0 B | 712 B | 256 B |
| draw | arc quarter 100x75 |  | 1161 ns | 786 ns | 1.48x | 0 B | 0 B | 304 B | 576 B |
| draw | filled arc quarter 100x75 |  | 3746 ns | 1237 ns | 3.03x | 0 B | 0 B | 568 B | 560 B |
| draw | polygon star 10pt |  | 9596 ns | 1917 ns | 5.00x | 0 B | 0 B | 328 B | 368 B |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6490 ns | 2.63x | 0 B | 0 B | 280 B | 352 B |
| draw | copy 565 to 565 64x40 |  | 194 ns | 104 ns | 1.87x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 25.0 us | 1651 ns | 15.15x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4123 ns | 4129 ns | 1.00x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1920 ns | 1559 ns | 1.23x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4599 ns | 1480 ns | 3.11x | 78 B | 0 B | 1144 B | 1416 B |
| text | text fon label | cached | 2837 ns | 922 ns | 3.08x | 6788 B | 7449 B | 1528 B | 1896 B |
| text | text vlw label |  | 43.4 us | 3833 ns | 11.34x | 117 B | 0 B | 1992 B | 1352 B |
| text | text vlw label | cached | 3544 ns | 1524 ns | 2.32x | 6812 B | 8179 B | 1992 B | 1896 B |
| text | text fon paragraph |  | 119.3 us | 37.0 us | 3.22x | 78 B | 0 B | 1144 B | 1416 B |
| text | text fon paragraph | cached | 75.0 us | 22.6 us | 3.32x | 25.9 KB | 10194 B | 2264 B | 1896 B |
| text | text vlw paragraph |  | 1.22 ms | 106.4 us | 11.44x | 165 B | 0 B | 2216 B | 1352 B |
| text | text vlw paragraph | cached | 92.5 us | 38.3 us | 2.41x | 26.3 KB | 13.9 KB | 2312 B | 1896 B |
| text | text fon paragraph alpha |  | 105.4 us | 38.7 us | 2.73x | 78 B | 0 B | 1144 B | 1432 B |
| text | text fon paragraph alpha | cached | 64.0 us | 25.2 us | 2.54x | 25.9 KB | 10194 B | 2496 B | 1912 B |
| text | text vlw paragraph alpha |  | 1.20 ms | 110.4 us | 10.91x | 165 B | 0 B | 2216 B | 1368 B |
| text | text vlw paragraph alpha | cached | 83.4 us | 41.8 us | 2.00x | 26.3 KB | 13.9 KB | 2264 B | 2392 B |
| text | text vlw paragraph clipped 100x60 |  | 1.14 ms | 54.6 us | 20.95x | 165 B | 0 B | 2216 B | 1352 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.3 us | 8854 ns | 2.29x | 26.3 KB | 10.1 KB | 2264 B | 1896 B |
| text | text ttf label |  | 1.15 ms | 23.6 us | 48.95x | 2633 B | 1536 B | 2696 B | 3288 B |
| text | text ttf label | cached | 3866 ns | 1684 ns | 2.29x | 8707 B | 9814 B | 3016 B | 3000 B |
| text | text otf label |  | 62.2 us | 33.4 us | 1.86x | 2636 B | 1536 B | 2696 B | 3304 B |
| text | text otf label | cached | 3808 ns | 1713 ns | 2.22x | 8727 B | 14.0 KB | 2912 B | 3016 B |
| text | text ttf paragraph |  | 32.06 ms | 503.1 us | 63.73x | 2886 B | 1536 B | 3016 B | 3288 B |
| text | text ttf paragraph | cached | 83.1 us | 33.8 us | 2.46x | 28.8 KB | 15.7 KB | 2696 B | 3000 B |
| text | text otf paragraph |  | 1.67 ms | 976.1 us | 1.71x | 3390 B | 1536 B | 2696 B | 3304 B |
| text | text otf paragraph | cached | 90.9 us | 49.5 us | 1.84x | 28.7 KB | 20.2 KB | 3088 B | 3016 B |
| image | photo jpg 320x240 |  | 496.7 us | 381.9 us | 1.30x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg at 1/2 |  | 470.5 us | 205.6 us | 2.29x | 5352 B | 7536 B | 1008 B | 1720 B |
| image | photo jpg at 1/8 |  | 188.7 us | 92.7 us | 2.03x | 5352 B | 7176 B | 1008 B | 1720 B |
| image | photo jpg clipped to 100x60 |  | 423.4 us | 75.6 us | 5.60x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg in 5 strips |  | 2.14 ms | 568.7 us | 3.76x | 5352 B | 8688 B | 1056 B | 1512 B |
| image | photo png 320x240 |  | 6.67 ms | 673.8 us | 9.90x | 43.9 KB | 37.7 KB | 1664 B | 2304 B |
| image | photo png clipped to 100x60 |  | 4.41 ms | 435.9 us | 10.12x | 43.9 KB | 37.7 KB | 1464 B | 2008 B |
| image | sprite png 64x64 alpha |  | 349.6 us | 38.9 us | 9.00x | 43.2 KB | 36.3 KB | 1464 B | 2008 B |
| image | tvg shield 24x24 |  | 4338 ns | 4627 ns | 0.94x | 14.1 KB | 3976 B | 2872 B | 3336 B |
| image | tvg shield at 8x |  | 27.7 us | 24.7 us | 1.12x | 42.1 KB | 6304 B | 3736 B | 3112 B |
| image | tvg everything at 0.3 |  | 372.0 us | 368.7 us | 1.01x | 15.6 KB | 6440 B | 3832 B | 3464 B |
| image | svg dial 24x24 |  | 30.2 us | 29.4 us | 1.03x | 14.6 KB | 7176 B | 4488 B | 3728 B |
| image | svg dial at 8x |  | 90.5 us | 110.5 us | 0.82x | 42.6 KB | 11.3 KB | 4488 B | 3600 B |
| image | svg harbor 320x240 |  | 1.16 ms | 372.8 us | 3.12x | 29.4 KB | 13.1 KB | 5832 B | 4376 B |
| image | photo jpg dimensions |  | 101 ns | 45 ns | 2.25x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 28 ns | 15 ns | 1.93x | 0 B | 0 B | 136 B | 136 B |
| image | photo jpg at 0.4 |  |  | 270.7 us |  |  | 13.4 KB |  | 1592 B |
| image | photo png at 0.4 |  |  | 756.7 us |  |  | 40.0 KB |  | 2304 B |
| image | photo jpg turned 90 |  |  | 305.2 us |  |  | 8688 B |  | 1496 B |
| image | photo png turned 90 |  |  | 788.1 us |  |  | 37.7 KB |  | 2008 B |
| image | photo jpg fit to 200x200 |  |  | 556.6 us |  |  | 27.0 KB |  | 1944 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 558.1 us |  |  | 27.0 KB |  | 1944 B |
| image | photo png fit to 200x200 |  |  | 842.5 us |  |  | 41.2 KB |  | 2376 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 211.2 us |  |  | 7536 B |  | 1848 B |
| image | photo jpg rotated 10deg |  |  | 4.08 ms |  |  | 27.4 KB |  | 3768 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.34 ms |  |  | 25.5 KB |  | 3536 B |
| image | photo jpg in an ellipse |  |  | 692.1 us |  |  | 49.1 KB |  | 3840 B |
| image | photo jpg dithered bayer |  |  | 1.02 ms |  |  | 25.2 KB |  | 3312 B |
| image | photo jpg either kind |  |  | 383.2 us |  |  | 8688 B |  | 1608 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.27 ms | 549.2 us | 2.31x | 3840 B | 5376 B | 1272 B | 2344 B |
| dither | photo 160x120 to ega nearest |  |  | 389.8 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.42 ms |  |  | 11.5 KB |  | 2376 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 179.5 us |  |  | 2816 B |  | 2040 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 145.3 us |  |  | 1024 B |  | 1984 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 117.3 us |  |  | 1024 B |  | 2016 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 42.1 us |  |  | 3724 B |  | 2560 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 131.9 us |  |  | 4304 B |  | 2464 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 171.3 us |  |  | 4304 B |  | 2432 B |
| dither | linear rrect 200x150 ega bayer |  |  | 711.9 us |  |  | 14.2 KB |  | 2704 B |
| dither | color rrect 200x150 ega bayer |  |  | 211.5 us |  |  | 1744 B |  | 1976 B |
| fmt | 1bpp filled rectangle 200x150 |  | 444 ns | 401 ns | 1.11x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6202 ns | 2312 ns | 2.68x | 0 B | 0 B | 424 B | 400 B |
| fmt | 1bpp text fon paragraph |  | 221.5 us | 34.2 us | 6.48x | 78 B | 0 B | 1080 B | 1336 B |
| fmt | 1bpp line diagonal 290x190 |  | 5833 ns | 2066 ns | 2.82x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3571 ns | 9.52x | 0 B | 0 B | 88 B | 176 B |
| fmt | rgb888 filled ellipse 200x150 |  | 32.9 us | 3665 ns | 8.98x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 7152 ns | 999 ns | 7.16x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4147 ns | 2.56x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2952 ns | 1881 ns | 1.57x | 0 B | 0 B | 0 B | 16 B |
| pixel | bitmap clear 320x240 |  | 1888 ns | 1877 ns | 1.01x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 618.4 us |  |  | 2048 B |  | 2760 B |
| gfx3 | text ttf outlines | cached |  | 615.9 us |  |  | 2048 B |  | 2696 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 795.8 us |  |  | 2048 B |  | 3064 B |
| gfx3 | text ttf text_edges | cached |  | 3.08 ms |  |  | 32.0 KB |  | 3184 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.60 ms |  |  | 32.0 KB |  | 1440 B |
| gfx3 | text fon paragraph no wrap |  |  | 29.5 us |  |  | 0 B |  | 1352 B |
| gfx3 | text fon paragraph no wrap | cached |  | 20.0 us |  |  | 10194 B |  | 2344 B |
| gfx3 | text vlw wrapped at words |  |  | 110.5 us |  |  | 0 B |  | 1288 B |
| gfx3 | text vlw wrapped at words | cached |  | 39.2 us |  |  | 13.9 KB |  | 1888 B |
| gfx3 | text vlw wrapped centered |  |  | 143.1 us |  |  | 0 B |  | 1288 B |
| gfx3 | text vlw wrapped centered | cached |  | 41.5 us |  |  | 13.9 KB |  | 1888 B |
| gfx3 | text vlw wrapped r90 |  |  | 273.3 us |  |  | 0 B |  | 1824 B |
| gfx3 | text vlw wrapped r90 | cached |  | 39.1 us |  |  | 14.0 KB |  | 2488 B |
| gfx3 | text fon resized 13 to 18 |  |  | 869.6 us |  |  | 0 B |  | 2008 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 61.0 us |  |  | 18.9 KB |  | 2344 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 320.5 us |  |  | 0 B |  | 1912 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 30.7 us |  |  | 12.2 KB |  | 1888 B |
| gfx3 | text vlw gradient |  |  | 554.3 us |  |  | 512 B |  | 3368 B |
| gfx3 | text vlw gradient | cached |  | 476.6 us |  |  | 14.4 KB |  | 2920 B |
| gfx3 | arc 270deg 200x150 |  |  | 1877 ns |  |  | 0 B |  | 576 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2604 ns |  |  | 0 B |  | 560 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1432 ns |  |  | 0 B |  | 824 B |
| gfx3 | polyline zigzag 32pt |  |  | 4885 ns |  |  | 0 B |  | 224 B |
| gfx3 | polygon star 10pt alpha |  |  | 3509 ns |  |  | 0 B |  | 384 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6509 ns |  |  | 0 B |  | 352 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 2556 ns |  |  | 0 B |  | 304 B |
| gfx3 | math isqrt x1024 |  |  | 30.6 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 297 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1984 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1206 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2010 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1456 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5717 ns |  |  | 0 B |  | 384 B |
| shadow | button 120x40 r8 b16 | aa |  | 21.1 us |  |  | 1024 B |  | 1904 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 21.0 us |  |  | 1024 B |  | 1792 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 27.2 us |  |  | 5120 B |  | 3376 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 25.9 us |  |  | 12.8 KB |  | 3264 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 12.1 us |  |  | 3364 B |  | 3032 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 11.8 us |  |  | 3364 B |  | 2920 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 9090 ns |  |  | 4096 B |  | 3008 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 6730 ns |  |  | 22.1 KB |  | 2896 B |
| shadow | card 240x160 r12 b8 | aa |  | 23.8 us |  |  | 1120 B |  | 2056 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 23.6 us |  |  | 1120 B |  | 1792 B |
| shadow | card 240x160 r12 b24 | aa |  | 59.5 us |  |  | 1024 B |  | 1904 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 58.9 us |  |  | 1024 B |  | 1792 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 62.1 us |  |  | 1024 B |  | 1936 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 61.3 us |  |  | 1024 B |  | 1824 B |
| shadow | ellipse 120x120 b16 | aa |  | 85.2 us |  |  | 1024 B |  | 2032 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 85.9 us |  |  | 1024 B |  | 1920 B |
| shadow | path heart 2 cubics b16 | aa |  | 147.7 us |  |  | 4096 B |  | 3296 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 90.0 us |  |  | 41.9 KB |  | 3184 B |
| aa | line w1 290x190 | aa | 88.0 us | 5473 ns | 16.07x | 293 B | 0 B | 1016 B | 1664 B |
| aa | line w1 290x190 | aa+cache | 88.0 us | 5469 ns | 16.09x | 293 B | 0 B | 1016 B | 1552 B |
| aa | line w1 290x190 | canvas | 15.9 us |  |  | 25.3 KB |  | 2888 B |  |
| aa | line w5 290x190 | aa | 96.4 us | 12.6 us | 7.65x | 297 B | 1516 B | 1016 B | 1576 B |
| aa | line w5 290x190 | aa+cache | 96.4 us | 12.4 us | 7.78x | 297 B | 1516 B | 1016 B | 1240 B |
| aa | line w5 290x190 | canvas | 20.2 us |  |  | 41.3 KB |  | 2888 B |  |
| aa | line w3 short 20x6 | aa | 737 ns | 410 ns | 1.80x | 25 B | 0 B | 1016 B | 1664 B |
| aa | line w3 short 20x6 | aa+cache | 720 ns | 406 ns | 1.78x | 25 B | 0 B | 1016 B | 1552 B |
| aa | line w3 short 20x6 | canvas | 1912 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 133.2 us | 106.8 us | 1.25x | 1324 B | 0 B | 1160 B | 1680 B |
| aa | polyline 32pt w3 round | aa+cache | 133.3 us | 114.1 us | 1.17x | 1324 B | 8956 B | 1160 B | 1728 B |
| aa | polyline 32pt w3 round | canvas | 1.08 ms |  |  | 267.9 KB |  | 3744 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 129.0 us | 67.9 us | 1.90x | 4944 B | 4096 B | 1384 B | 2224 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 129.4 us | 32.3 us | 4.01x | 4944 B | 10.4 KB | 1160 B | 1576 B |
| aa | graph 101pt w4 bevel alpha | canvas | 89.8 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1744 ns | 1194 ns | 1.46x | 3376 B | 512 B | 1384 B | 1688 B |
| aa | graph tail 5pt clipped | aa+cache | 1706 ns | 1154 ns | 1.48x | 3376 B | 512 B | 1160 B | 1576 B |
| aa | graph tail 5pt clipped | canvas | 2643 ns |  |  | 11.4 KB |  | 2376 B |  |
| aa | polygon star w2 miter | aa | 52.2 us | 18.4 us | 2.84x | 4260 B | 2340 B | 1352 B | 1752 B |
| aa | polygon star w2 miter | aa+cache | 51.5 us | 17.8 us | 2.89x | 4260 B | 2340 B | 1128 B | 1640 B |
| aa | polygon star w2 miter | canvas | 70.6 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1629 ns | 550 ns | 2.96x | 26 B | 0 B | 1016 B | 2416 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1558 ns | 548 ns | 2.84x | 26 B | 0 B | 1016 B | 2304 B |
| aa | filled rrect 24x24 r6 | canvas | 1520 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 22.5 us | 2794 ns | 8.04x | 202 B | 2700 B | 1016 B | 1824 B |
| aa | filled rrect 200x150 r24 | aa+cache | 23.1 us | 2727 ns | 8.45x | 202 B | 2700 B | 1016 B | 1712 B |
| aa | filled rrect 200x150 r24 | canvas | 6890 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.2 us | 3326 ns | 20.80x | 202 B | 2912 B | 968 B | 2368 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.3 us | 3264 ns | 21.22x | 202 B | 2912 B | 968 B | 2256 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 996 ns | 471 ns | 2.11x | 18 B | 0 B | 984 B | 2288 B |
| aa | filled circle r8 | aa+cache | 957 ns | 469 ns | 2.04x | 18 B | 0 B | 984 B | 2176 B |
| aa | filled circle r8 | canvas | 1634 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 59.3 us | 11.9 us | 4.97x | 202 B | 2496 B | 984 B | 1608 B |
| aa | filled circle r100 | aa+cache | 59.2 us | 11.6 us | 5.11x | 202 B | 2496 B | 984 B | 1272 B |
| aa | filled circle r100 | canvas | 19.6 us |  |  | 25.5 KB |  | 2888 B |  |
| aa | filled arc 270deg r60 | aa | 39.8 us | 7580 ns | 5.25x | 122 B | 1588 B | 984 B | 1544 B |
| aa | filled arc 270deg r60 | aa+cache | 40.3 us | 7073 ns | 5.69x | 122 B | 1588 B | 984 B | 1208 B |
| aa | filled arc 270deg r60 | canvas | 9887 ns |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 27.5 us | 11.4 us | 2.42x | 122 B | 2544 B | 1064 B | 1736 B |
| aa | arc 270deg r60 w4 | aa+cache | 27.7 us | 10.5 us | 2.64x | 122 B | 2544 B | 1064 B | 1624 B |
| aa | arc 270deg r60 w4 | canvas | 23.5 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 26.8 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.9 us |  |  | 41.5 KB |  | 2888 B |  |
| aa | paint rrect 200x150 linear | canvas | 296.4 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 309.0 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 348.4 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 307.2 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 442.3 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 295.9 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 363.9 us |  |  | 26.7 KB |  | 3000 B |  |
| aa | paint rrect 24x24 linear | canvas | 8896 ns |  |  | 12.7 KB |  | 2376 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.8 us |  |  | 43.5 KB |  | 3096 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 406.8 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.30 ms | 93.7 us | 24.55x | 0 B | 0 B | 632 B | 2000 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.65 ms | 1.09 ms | 7.01x | 0 B | 0 B | 944 B | 1888 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 454.9 us | 60.2 us | 7.55x | 0 B | 0 B | 408 B | 1692 B |
| aa | filled path heart 2 cubics | canvas | 20.8 us |  |  | 25.4 KB |  | 2936 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.7 us |  |  | 25.5 KB |  | 2920 B |  |
| aa | filled path cloud 7 quads | canvas | 11.3 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 13.3 us |  |  | 1240 B |  | 1512 B |
| aa | filled polygon star 10pt | aa+cache |  | 13.2 us |  |  | 1240 B |  | 1176 B |
| aa | filled polygon star 10pt evenodd | aa |  | 17.1 us |  |  | 1240 B |  | 1288 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.6 us |  |  | 1240 B |  | 1176 B |
| aa | paint rrect 200x150 linear | aa |  | 42.2 us |  |  | 3724 B |  | 2688 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 42.5 us |  |  | 3724 B |  | 2576 B |
| aa | paint rrect 200x150 radial | aa |  | 195.7 us |  |  | 3724 B |  | 3072 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 196.2 us |  |  | 3724 B |  | 2960 B |
| aa | paint rrect 200x150 texture | aa |  | 69.4 us |  |  | 2700 B |  | 2352 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 69.6 us |  |  | 2700 B |  | 2240 B |
| aa | paint rrect 200x150 radial focal | aa |  | 489.2 us |  |  | 3724 B |  | 3112 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 487.7 us |  |  | 3724 B |  | 3000 B |
| aa | paint rrect 200x150 conic | aa |  | 129.7 us |  |  | 3724 B |  | 2968 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 129.4 us |  |  | 3724 B |  | 2856 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 292.6 us |  |  | 2700 B |  | 2688 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 291.1 us |  |  | 2700 B |  | 2576 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 115.3 us |  |  | 2700 B |  | 2380 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 115.5 us |  |  | 2700 B |  | 2268 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 58.7 us |  |  | 3724 B |  | 2688 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 58.5 us |  |  | 3724 B |  | 2576 B |
| aa | paint circle r100 linear alpha | aa |  | 127.9 us |  |  | 4544 B |  | 2304 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 129.2 us |  |  | 4544 B |  | 2192 B |
| aa | paint rrect 24x24 linear | aa |  | 12.9 us |  |  | 512 B |  | 3296 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 12.9 us |  |  | 512 B |  | 3184 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 20.7 us |  |  | 4608 B |  | 2704 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 20.7 us |  |  | 4620 B |  | 2592 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 60.0 us |  |  | 0 B |  | 1580 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.09 ms |  |  | 0 B |  | 1776 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.9 us |  |  | 0 B |  | 1888 B |
| aa | stroke circle r100 w3 | aa |  | 20.0 us |  |  | 4052 B |  | 1640 B |
| aa | stroke circle r100 w3 | aa+cache |  | 19.5 us |  |  | 4052 B |  | 1464 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 189.3 us |  |  | 0 B |  | 1976 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 192.2 us |  |  | 0 B |  | 1864 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 33.4 us |  |  | 4096 B |  | 2672 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 21.5 us |  |  | 8684 B |  | 2512 B |
| aa | filled path heart 2 cubics | aa |  | 10.5 us |  |  | 2996 B |  | 1960 B |
| aa | filled path heart 2 cubics | aa+cache |  | 10.1 us |  |  | 2996 B |  | 1624 B |
| aa | filled path circle r100 2 arcs | aa |  | 13.3 us |  |  | 2784 B |  | 1976 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 12.7 us |  |  | 2784 B |  | 1640 B |
| aa | filled path cloud 7 quads | aa |  | 7902 ns |  |  | 2956 B |  | 1976 B |
| aa | filled path cloud 7 quads | aa+cache |  | 7451 ns |  |  | 2956 B |  | 1640 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 12.8 us |  |  | 1240 B |  | 1176 B |
| aa | filled circle r100 alpha | aa+cache |  | 12.6 us |  |  | 2496 B |  | 1272 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 9955 ns |  |  | 2996 B |  | 1800 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 12.1 us |  |  | 2784 B |  | 1160 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9087 ns |  |  | 20.6 KB |  | 1792 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 13.9 us |  |  | 1536 B |  | 1256 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 13.6 us |  |  | 2124 B |  | 1608 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 13.4 us |  |  | 2124 B |  | 1672 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9797 ns |  |  | 18.5 KB |  | 1664 B |
| strips | text ttf paragraph | whole | 85.1 us | 32.9 us | 2.59x | 28.8 KB | 15.7 KB | 2888 B | 3000 B |
| strips | text ttf paragraph | strips | 119.2 us | 41.9 us | 2.85x | 28.8 KB | 15.2 KB | 2816 B | 3032 B |
| strips | filled rrect 200x150 r24 | whole | 22.8 us | 2728 ns | 8.35x | 202 B | 2700 B | 1016 B | 1776 B |
| strips | filled rrect 200x150 r24 | strips | 22.6 us | 3800 ns | 5.93x | 202 B | 2700 B | 1064 B | 1744 B |
| strips | rrect stroke 200x150 r24 w3 | whole | 69.5 us | 3256 ns | 21.34x | 202 B | 2912 B | 968 B | 2192 B |
| strips | rrect stroke 200x150 r24 w3 | strips | 69.4 us | 4915 ns | 14.12x | 202 B | 2912 B | 1016 B | 2216 B |
| strips | graph 101pt w4 bevel alpha | whole | 133.8 us | 34.5 us | 3.88x | 4960 B | 10.5 KB | 1384 B | 1752 B |
| strips | graph 101pt w4 bevel alpha | strips | 135.9 us | 40.6 us | 3.35x | 4960 B | 7400 B | 1400 B | 1720 B |
| strips | filled rectangle 200x150 | whole | 1854 ns | 1742 ns | 1.06x | 0 B | 0 B | 88 B | 208 B |
| strips | filled rectangle 200x150 | strips | 1975 ns | 1813 ns | 1.09x | 0 B | 0 B | 136 B | 176 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.0 us | 88.0 us | 15.9 us | 5473 ns | 5469 ns | 16.07x | 16.09x | 2.90x |
| line w5 290x190 | 96.4 us | 96.4 us | 20.2 us | 12.6 us | 12.4 us | 7.65x | 7.78x | 1.63x |
| line w3 short 20x6 | 737 ns | 720 ns | 1912 ns | 410 ns | 406 ns | 1.80x | 1.78x | 4.71x |
| polyline 32pt w3 round | 133.2 us | 133.3 us | 1.08 ms | 106.8 us | 114.1 us | 1.25x | 1.17x | 9.49x |
| graph 101pt w4 bevel alpha | 129.0 us | 129.4 us | 89.8 us | 67.9 us | 32.3 us | 1.90x | 4.01x | 2.78x |
| graph tail 5pt clipped | 1744 ns | 1706 ns | 2643 ns | 1194 ns | 1154 ns | 1.46x | 1.48x | 2.29x |
| polygon star w2 miter | 52.2 us | 51.5 us | 70.6 us | 18.4 us | 17.8 us | 2.84x | 2.89x | 3.97x |
| filled rrect 24x24 r6 | 1629 ns | 1558 ns | 1520 ns | 550 ns | 548 ns | 2.96x | 2.84x | 2.77x |
| filled rrect 200x150 r24 | 22.5 us | 23.1 us | 6890 ns | 2794 ns | 2727 ns | 8.04x | 8.45x | 2.53x |
| rrect stroke 200x150 r24 w3 | 69.2 us | 69.3 us | 23.6 us | 3326 ns | 3264 ns | 20.80x | 21.22x | 7.24x |
| filled circle r8 | 996 ns | 957 ns | 1634 ns | 471 ns | 469 ns | 2.11x | 2.04x | 3.49x |
| filled circle r100 | 59.3 us | 59.2 us | 19.6 us | 11.9 us | 11.6 us | 4.97x | 5.11x | 1.69x |
| filled arc 270deg r60 | 39.8 us | 40.3 us | 9887 ns | 7580 ns | 7073 ns | 5.25x | 5.69x | 1.40x |
| arc 270deg r60 w4 | 27.5 us | 27.7 us | 23.5 us | 11.4 us | 10.5 us | 2.42x | 2.64x | 2.24x |
| filled polygon star 10pt |  |  | 26.8 us | 13.3 us | 13.2 us |  |  | 2.04x |
| filled polygon star 10pt evenodd |  |  | 26.9 us | 17.1 us | 16.6 us |  |  | 1.62x |
| paint rrect 200x150 linear |  |  | 296.4 us | 42.2 us | 42.5 us |  |  | 6.98x |
| paint rrect 200x150 radial |  |  | 309.0 us | 195.7 us | 196.2 us |  |  | 1.58x |
| paint rrect 200x150 texture |  |  | 348.4 us | 69.4 us | 69.6 us |  |  | 5.01x |
| paint rrect 200x150 radial focal |  |  | 307.2 us | 489.2 us | 487.7 us |  |  | 0.63x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 442.3 us | 115.3 us | 115.5 us |  |  | 3.83x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 295.9 us | 58.7 us | 58.5 us |  |  | 5.06x |
| paint circle r100 linear alpha |  |  | 363.9 us | 127.9 us | 129.2 us |  |  | 2.82x |
| paint rrect 24x24 linear |  |  | 8896 ns | 12.9 us | 12.9 us |  |  | 0.69x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.8 us | 20.7 us | 20.7 us |  |  | 4.74x |
| paint stretch 32x32 to 200x150 nearest | 454.9 us |  | 406.8 us | 60.2 us | 60.0 us | 7.55x |  | 6.78x |
| paint stretch 32x32 to 200x150 bilinear | 2.30 ms |  |  | 93.7 us | 92.9 us | 24.55x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.65 ms |  |  | 1.09 ms | 1.09 ms | 7.01x |  |  |
| filled path heart 2 cubics |  |  | 20.8 us | 10.5 us | 10.1 us |  |  | 2.07x |
| filled path circle r100 2 arcs |  |  | 19.7 us | 13.3 us | 12.7 us |  |  | 1.54x |
| filled path cloud 7 quads |  |  | 11.3 us | 7902 ns | 7451 ns |  |  | 1.51x |
| paint rrect 200x150 conic |  |  |  | 129.7 us | 129.4 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 292.6 us | 291.1 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 20.0 us | 19.5 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 189.3 us | 192.2 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 33.4 us | 21.5 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 12.8 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 12.6 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 9955 ns |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 12.1 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9087 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 13.9 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 13.6 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 13.4 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9797 ns |  |  |  |
