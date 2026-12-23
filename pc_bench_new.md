## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 611 ns | 111 ns | 5.48x | 0 B | 0 B | 0 B | 16 B |
| sram | point x1000 |  | 7975 ns | 2380 ns | 3.35x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 77 ns | 18 ns | 4.40x | 0 B | 0 B | 248 B | 0 B |
| sram | line diagonal 300x40 |  | 1759 ns | 579 ns | 3.04x | 0 B | 0 B | 248 B | 24 B |
| sram | rectangle 200x40 |  | 257 ns | 59 ns | 4.35x | 0 B | 0 B | 296 B | 128 B |
| sram | filled rectangle 200x40 |  | 504 ns | 463 ns | 1.09x | 0 B | 0 B | 88 B | 160 B |
| sram | filled rectangle 200x40 alpha |  | 9218 ns | 2205 ns | 4.18x | 0 B | 0 B | 128 B | 128 B |
| sram | ellipse 120x40 |  | 1928 ns | 749 ns | 2.57x | 0 B | 0 B | 176 B | 288 B |
| sram | filled ellipse 120x40 |  | 1903 ns | 647 ns | 2.94x | 0 B | 0 B | 440 B | 224 B |
| sram | filled ellipse 120x40 alpha |  | 5842 ns | 1687 ns | 3.46x | 0 B | 0 B | 544 B | 368 B |
| sram | rounded rectangle 200x40 r20x4 |  | 1090 ns | 211 ns | 5.16x | 0 B | 0 B | 496 B | 304 B |
| sram | filled rounded rect 200x40 r20x4 |  | 1455 ns | 630 ns | 2.31x | 0 B | 0 B | 712 B | 256 B |
| sram | arc quarter 60x20 |  | 668 ns | 313 ns | 2.13x | 0 B | 0 B | 304 B | 552 B |
| sram | filled arc quarter 60x20 |  | 1058 ns | 365 ns | 2.90x | 0 B | 0 B | 568 B | 560 B |
| sram | polygon star 10pt small |  | 2196 ns | 431 ns | 5.10x | 0 B | 0 B | 328 B | 368 B |
| sram | filled polygon star 10pt small evenodd |  | 3310 ns | 1262 ns | 2.62x | 0 B | 0 B | 280 B | 352 B |
| sram | aa line w1 300x40 | aa | 21.5 us | 2383 ns | 9.03x | 302 B | 0 B | 1216 B | 1312 B |
| sram | aa line w1 300x40 | aa+cache | 21.4 us | 2416 ns | 8.84x | 302 B | 0 B | 1016 B | 1312 B |
| sram | aa line w3 short 20x6 | aa | 756 ns | 391 ns | 1.94x | 25 B | 0 B | 1016 B | 1312 B |
| sram | aa line w3 short 20x6 | aa+cache | 719 ns | 386 ns | 1.86x | 25 B | 0 B | 1016 B | 1312 B |
| sram | aa polyline 32pt w3 round | aa | 44.2 us | 32.3 us | 1.37x | 1324 B | 0 B | 1384 B | 1328 B |
| sram | aa polyline 32pt w3 round | aa+cache | 44.0 us | 40.3 us | 1.09x | 1324 B | 8192 B | 1160 B | 1712 B |
| sram | aa polygon star small w2 miter | aa | 11.2 us | 10.2 us | 1.09x | 3588 B | 0 B | 1352 B | 2632 B |
| sram | aa polygon star small w2 miter | aa+cache | 11.3 us | 4210 ns | 2.68x | 3588 B | 1456 B | 1128 B | 1592 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.9 us | 6917 ns | 2.88x | 202 B | 0 B | 1248 B | 2608 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 20.1 us | 3826 ns | 5.25x | 202 B | 2264 B | 968 B | 1512 B |
| sram | aa arc 270deg r20 w4 | aa | 5161 ns | 8335 ns | 0.62x | 42 B | 0 B | 1064 B | 2248 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 5112 ns | 3759 ns | 1.36x | 42 B | 1496 B | 1064 B | 1592 B |
| sram | aa filled circle r8 | aa | 993 ns | 903 ns | 1.10x | 18 B | 0 B | 984 B | 1712 B |
| sram | aa filled circle r8 | aa+cache | 964 ns | 902 ns | 1.07x | 18 B | 512 B | 984 B | 1104 B |
| sram | aa filled rrect 200x40 r12 | aa | 9412 ns | 2690 ns | 3.50x | 202 B | 0 B | 1016 B | 2048 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9523 ns | 2025 ns | 4.70x | 202 B | 1552 B | 1016 B | 1120 B |
| sram | ega 4bpp point x1000 |  | 59.7 us | 32.6 us | 1.83x | 0 B | 0 B | 104 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 15.2 us | 1427 ns | 10.64x | 0 B | 0 B | 296 B | 384 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 4497 ns | 1519 ns | 2.96x | 0 B | 0 B | 472 B | 384 B |
| sram | 1bpp point x1000 |  | 9453 ns | 3139 ns | 3.01x | 0 B | 0 B | 16 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 191 ns | 100 ns | 1.92x | 0 B | 0 B | 216 B | 96 B |
| sram | copy 888 to 565 64x40 |  | 26.1 us | 1651 ns | 15.78x | 0 B | 0 B | 328 B | 96 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4167 ns | 4118 ns | 1.01x | 0 B | 0 B | 305 B | 96 B |
| sram | copy scroll 300x40 within |  | 311 ns | 169 ns | 1.85x | 0 B | 0 B | 216 B | 80 B |
| sram | text fon label |  | 4646 ns | 1373 ns | 3.38x | 78 B | 0 B | 1344 B | 1432 B |
| sram | text fon label | cached | 2866 ns | 770 ns | 3.73x | 6788 B | 7449 B | 1560 B | 1912 B |
| sram | text vlw label |  | 43.7 us | 3706 ns | 11.78x | 117 B | 0 B | 2192 B | 1368 B |
| sram | text vlw label | cached | 3604 ns | 1385 ns | 2.60x | 6812 B | 8179 B | 1992 B | 1912 B |
| sram | text fon 3 lines |  | 38.6 us | 11.3 us | 3.42x | 78 B | 0 B | 1144 B | 1432 B |
| sram | text fon 3 lines | cached | 24.2 us | 6285 ns | 3.85x | 18.6 KB | 8608 B | 2560 B | 2344 B |
| sram | text vlw 3 lines |  | 435.8 us | 33.3 us | 13.10x | 117 B | 0 B | 1992 B | 1368 B |
| sram | text vlw 3 lines | cached | 28.6 us | 11.2 us | 2.56x | 18.8 KB | 10.5 KB | 2560 B | 1888 B |
| sram | text ttf label |  | 1.16 ms | 23.7 us | 48.97x | 2633 B | 1536 B | 2920 B | 3272 B |
| sram | text ttf label | cached | 3836 ns | 1522 ns | 2.52x | 8707 B | 9814 B | 3016 B | 2984 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 16.0 us |  |  | 0 B |  | 2336 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 9985 ns |  |  | 1024 B |  | 1728 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 14.4 us |  |  | 0 B |  | 3920 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 10.3 us |  |  | 3044 B |  | 2728 B |
| draw | point x1000 |  | 8861 ns | 2540 ns | 3.49x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 49 ns | 19 ns | 2.63x | 0 B | 0 B | 248 B | 0 B |
| draw | line vertical 220 |  | 258 ns | 59 ns | 4.40x | 0 B | 0 B | 248 B | 0 B |
| draw | line diagonal 290x190 |  | 6122 ns | 955 ns | 6.41x | 0 B | 0 B | 248 B | 24 B |
| draw | line short 20x6 |  | 283 ns | 81 ns | 3.50x | 0 B | 0 B | 248 B | 24 B |
| draw | line mostly offscreen |  | 6816 ns | 1026 ns | 6.64x | 0 B | 0 B | 248 B | 24 B |
| draw | rectangle 200x150 |  | 480 ns | 116 ns | 4.15x | 0 B | 0 B | 296 B | 128 B |
| draw | filled rectangle 200x150 |  | 1841 ns | 1727 ns | 1.07x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 62 ns | 44 ns | 1.40x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 320x240 |  | 2600 ns | 1887 ns | 1.38x | 0 B | 0 B | 88 B | 160 B |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 8358 ns | 4.08x | 0 B | 0 B | 128 B | 128 B |
| draw | ellipse 200x150 |  | 3774 ns | 1907 ns | 1.98x | 0 B | 0 B | 176 B | 288 B |
| draw | filled ellipse 200x150 |  | 7348 ns | 2555 ns | 2.88x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 16x16 |  | 750 ns | 246 ns | 3.05x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 clipped |  | 5231 ns | 1212 ns | 4.32x | 0 B | 0 B | 440 B | 224 B |
| draw | filled ellipse 200x150 alpha |  | 32.4 us | 8321 ns | 3.90x | 0 B | 0 B | 544 B | 368 B |
| draw | rounded rectangle 200x150 r24x18 |  | 1549 ns | 570 ns | 2.72x | 0 B | 0 B | 496 B | 304 B |
| draw | filled rounded rect 200x150 r24x18 |  | 5504 ns | 2336 ns | 2.36x | 0 B | 0 B | 712 B | 256 B |
| draw | arc quarter 100x75 |  | 1163 ns | 806 ns | 1.44x | 0 B | 0 B | 304 B | 576 B |
| draw | filled arc quarter 100x75 |  | 3759 ns | 1246 ns | 3.02x | 0 B | 0 B | 568 B | 560 B |
| draw | polygon star 10pt |  | 9564 ns | 1924 ns | 4.97x | 0 B | 0 B | 328 B | 368 B |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6521 ns | 2.63x | 0 B | 0 B | 280 B | 352 B |
| draw | copy 565 to 565 64x40 |  | 192 ns | 103 ns | 1.87x | 0 B | 0 B | 216 B | 96 B |
| draw | copy 888 to 565 64x40 |  | 24.9 us | 1656 ns | 15.02x | 0 B | 0 B | 328 B | 96 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4132 ns | 4114 ns | 1.00x | 0 B | 0 B | 304 B | 96 B |
| draw | copy scroll 300x200 within |  | 1897 ns | 1564 ns | 1.21x | 0 B | 0 B | 216 B | 80 B |
| text | text fon label |  | 4677 ns | 1376 ns | 3.40x | 78 B | 0 B | 1144 B | 1432 B |
| text | text fon label | cached | 2833 ns | 780 ns | 3.63x | 6788 B | 7449 B | 1528 B | 1888 B |
| text | text vlw label |  | 43.7 us | 3722 ns | 11.75x | 117 B | 0 B | 1992 B | 1368 B |
| text | text vlw label | cached | 3630 ns | 1377 ns | 2.64x | 6812 B | 8179 B | 1992 B | 1888 B |
| text | text fon paragraph |  | 120.0 us | 34.7 us | 3.46x | 78 B | 0 B | 1144 B | 1432 B |
| text | text fon paragraph | cached | 75.7 us | 19.9 us | 3.80x | 25.9 KB | 10194 B | 2560 B | 2344 B |
| text | text vlw paragraph |  | 1.21 ms | 104.2 us | 11.63x | 165 B | 0 B | 2216 B | 1368 B |
| text | text vlw paragraph | cached | 91.7 us | 35.8 us | 2.56x | 26.3 KB | 13.9 KB | 2264 B | 1888 B |
| text | text fon paragraph alpha |  | 105.5 us | 40.0 us | 2.64x | 78 B | 0 B | 1144 B | 1448 B |
| text | text fon paragraph alpha | cached | 64.6 us | 26.2 us | 2.46x | 25.9 KB | 10194 B | 2264 B | 1904 B |
| text | text vlw paragraph alpha |  | 1.20 ms | 109.3 us | 10.99x | 165 B | 0 B | 2216 B | 1384 B |
| text | text vlw paragraph alpha | cached | 82.6 us | 41.1 us | 2.01x | 26.3 KB | 13.9 KB | 2264 B | 1904 B |
| text | text vlw paragraph clipped 100x60 |  | 1.15 ms | 53.6 us | 21.51x | 165 B | 0 B | 2216 B | 1368 B |
| text | text vlw paragraph clipped 100x60 | cached | 20.2 us | 8538 ns | 2.37x | 26.3 KB | 10.1 KB | 2264 B | 1888 B |
| text | text ttf label |  | 1.15 ms | 23.7 us | 48.35x | 2633 B | 1536 B | 2992 B | 3272 B |
| text | text ttf label | cached | 3907 ns | 1527 ns | 2.56x | 8707 B | 9814 B | 2992 B | 2984 B |
| text | text otf label |  | 61.7 us | 32.2 us | 1.92x | 2636 B | 1536 B | 2696 B | 3288 B |
| text | text otf label | cached | 3846 ns | 1532 ns | 2.51x | 8727 B | 14.0 KB | 2912 B | 3000 B |
| text | text ttf paragraph |  | 32.39 ms | 486.9 us | 66.54x | 2886 B | 1536 B | 3016 B | 3272 B |
| text | text ttf paragraph | cached | 82.8 us | 30.4 us | 2.73x | 28.8 KB | 15.7 KB | 2696 B | 2984 B |
| text | text otf paragraph |  | 1.64 ms | 935.2 us | 1.75x | 3390 B | 1536 B | 2696 B | 3288 B |
| text | text otf paragraph | cached | 90.8 us | 46.7 us | 1.94x | 28.7 KB | 20.2 KB | 2888 B | 3000 B |
| image | photo jpg 320x240 |  | 505.1 us | 399.7 us | 1.26x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg at 1/2 |  | 478.9 us | 208.2 us | 2.30x | 5352 B | 7536 B | 1008 B | 1720 B |
| image | photo jpg at 1/8 |  | 191.8 us | 94.9 us | 2.02x | 5352 B | 7176 B | 1008 B | 1720 B |
| image | photo jpg clipped to 100x60 |  | 429.2 us | 77.4 us | 5.55x | 5352 B | 8688 B | 1008 B | 1720 B |
| image | photo jpg in 5 strips |  | 2.15 ms | 598.6 us | 3.60x | 5352 B | 8688 B | 1056 B | 1512 B |
| image | photo png 320x240 |  | 6.78 ms | 678.6 us | 9.99x | 43.9 KB | 37.7 KB | 1688 B | 2304 B |
| image | photo png clipped to 100x60 |  | 4.42 ms | 443.5 us | 9.97x | 43.9 KB | 37.7 KB | 1688 B | 2008 B |
| image | sprite png 64x64 alpha |  | 352.7 us | 38.4 us | 9.18x | 43.2 KB | 36.3 KB | 1464 B | 2008 B |
| image | tvg shield 24x24 |  | 4362 ns | 4546 ns | 0.96x | 14.1 KB | 3976 B | 2872 B | 3320 B |
| image | tvg shield at 8x |  | 28.0 us | 25.2 us | 1.11x | 42.1 KB | 6304 B | 3712 B | 3096 B |
| image | tvg everything at 0.3 |  | 376.6 us | 375.3 us | 1.00x | 15.6 KB | 6440 B | 4024 B | 3448 B |
| image | svg dial 24x24 |  | 30.8 us | 29.5 us | 1.04x | 14.6 KB | 7176 B | 4488 B | 3600 B |
| image | svg dial at 8x |  | 92.1 us | 111.8 us | 0.82x | 42.6 KB | 11.3 KB | 4488 B | 3472 B |
| image | svg harbor 320x240 |  | 1.19 ms | 369.8 us | 3.22x | 29.4 KB | 13.1 KB | 5640 B | 4360 B |
| image | photo jpg dimensions |  | 101 ns | 44 ns | 2.30x | 5352 B | 0 B | 840 B | 280 B |
| image | photo png dimensions |  | 28 ns | 24 ns | 1.16x | 0 B | 0 B | 136 B | 168 B |
| image | photo jpg at 0.4 |  |  | 279.6 us |  |  | 13.4 KB |  | 1592 B |
| image | photo png at 0.4 |  |  | 759.8 us |  |  | 40.0 KB |  | 2008 B |
| image | photo jpg turned 90 |  |  | 313.5 us |  |  | 8688 B |  | 1496 B |
| image | photo png turned 90 |  |  | 801.0 us |  |  | 37.7 KB |  | 2008 B |
| image | photo jpg fit to 200x200 |  |  | 558.9 us |  |  | 27.0 KB |  | 1944 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 565.3 us |  |  | 27.0 KB |  | 1944 B |
| image | photo png fit to 200x200 |  |  | 852.9 us |  |  | 41.2 KB |  | 2376 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 211.6 us |  |  | 7536 B |  | 1848 B |
| image | photo jpg rotated 10deg |  |  | 4.13 ms |  |  | 27.4 KB |  | 3656 B |
| image | photo jpg rotated 10deg nearest |  |  | 1.37 ms |  |  | 25.5 KB |  | 3424 B |
| image | photo jpg in an ellipse |  |  | 728.9 us |  |  | 49.1 KB |  | 3696 B |
| image | photo jpg dithered bayer |  |  | 1.05 ms |  |  | 25.2 KB |  | 3280 B |
| image | photo jpg either kind |  |  | 392.7 us |  |  | 8688 B |  | 1608 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 1.27 ms | 552.6 us | 2.30x | 3840 B | 5376 B | 1272 B | 2312 B |
| dither | photo 160x120 to ega nearest |  |  | 391.5 us |  |  | 0 B |  | 96 B |
| dither | photo 160x120 to ega bayer |  |  | 1.42 ms |  |  | 11.5 KB |  | 2488 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 181.4 us |  |  | 2816 B |  | 2008 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 144.9 us |  |  | 1024 B |  | 1952 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 118.9 us |  |  | 1024 B |  | 1984 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 49.3 us |  |  | 3280 B |  | 2128 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 132.5 us |  |  | 4304 B |  | 2432 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 172.8 us |  |  | 4304 B |  | 2400 B |
| dither | linear rrect 200x150 ega bayer |  |  | 690.0 us |  |  | 14.2 KB |  | 2672 B |
| dither | color rrect 200x150 ega bayer |  |  | 208.7 us |  |  | 1744 B |  | 1944 B |
| fmt | 1bpp filled rectangle 200x150 |  | 567 ns | 409 ns | 1.39x | 0 B | 0 B | 72 B | 32 B |
| fmt | 1bpp filled ellipse 200x150 |  | 6319 ns | 2299 ns | 2.75x | 0 B | 0 B | 424 B | 400 B |
| fmt | 1bpp text fon paragraph |  | 221.2 us | 33.7 us | 6.57x | 78 B | 0 B | 1080 B | 1352 B |
| fmt | 1bpp line diagonal 290x190 |  | 5856 ns | 2192 ns | 2.67x | 0 B | 0 B | 232 B | 288 B |
| fmt | rgb888 filled rectangle 200x150 |  | 33.9 us | 3568 ns | 9.51x | 0 B | 0 B | 88 B | 176 B |
| fmt | rgb888 filled ellipse 200x150 |  | 33.5 us | 3808 ns | 8.79x | 0 B | 0 B | 440 B | 328 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 7169 ns | 999 ns | 7.18x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4157 ns | 2.55x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 2568 ns | 1883 ns | 1.36x | 0 B | 0 B | 0 B | 16 B |
| pixel | bitmap clear 320x240 |  | 1950 ns | 1972 ns | 0.99x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 618.4 us |  |  | 2048 B |  | 2728 B |
| gfx3 | text ttf outlines | cached |  | 609.2 us |  |  | 2048 B |  | 2664 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 787.9 us |  |  | 2048 B |  | 2968 B |
| gfx3 | text ttf text_edges | cached |  | 3.03 ms |  |  | 32.0 KB |  | 3088 B |
| gfx3 | text ttf text_edges flattened | cached |  | 1.59 ms |  |  | 32.0 KB |  | 1352 B |
| gfx3 | text fon paragraph no wrap |  |  | 27.8 us |  |  | 0 B |  | 1368 B |
| gfx3 | text fon paragraph no wrap | cached |  | 17.9 us |  |  | 10194 B |  | 2432 B |
| gfx3 | text vlw wrapped at words |  |  | 107.2 us |  |  | 0 B |  | 1304 B |
| gfx3 | text vlw wrapped at words | cached |  | 36.2 us |  |  | 13.9 KB |  | 1904 B |
| gfx3 | text vlw wrapped centered |  |  | 137.3 us |  |  | 0 B |  | 1304 B |
| gfx3 | text vlw wrapped centered | cached |  | 38.5 us |  |  | 13.9 KB |  | 1904 B |
| gfx3 | text vlw wrapped r90 |  |  | 274.0 us |  |  | 0 B |  | 1840 B |
| gfx3 | text vlw wrapped r90 | cached |  | 36.9 us |  |  | 14.0 KB |  | 1904 B |
| gfx3 | text fon resized 13 to 18 |  |  | 876.3 us |  |  | 0 B |  | 2024 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 59.0 us |  |  | 18.9 KB |  | 2360 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 318.4 us |  |  | 0 B |  | 1928 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 29.1 us |  |  | 12.2 KB |  | 1904 B |
| gfx3 | text vlw gradient |  |  | 560.2 us |  |  | 512 B |  | 3352 B |
| gfx3 | text vlw gradient | cached |  | 477.6 us |  |  | 14.4 KB |  | 2904 B |
| gfx3 | arc 270deg 200x150 |  |  | 1920 ns |  |  | 0 B |  | 576 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2622 ns |  |  | 0 B |  | 560 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 1438 ns |  |  | 0 B |  | 824 B |
| gfx3 | polyline zigzag 32pt |  |  | 5795 ns |  |  | 0 B |  | 224 B |
| gfx3 | polygon star 10pt alpha |  |  | 4330 ns |  |  | 0 B |  | 336 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6541 ns |  |  | 0 B |  | 352 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 2559 ns |  |  | 0 B |  | 280 B |
| gfx3 | math isqrt x1024 |  |  | 27.4 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 295 ns |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1975 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1208 ns |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2012 ns |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 1454 ns |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5687 ns |  |  | 0 B |  | 384 B |
| shadow | button 120x40 r8 b16 | aa |  | 20.6 us |  |  | 1024 B |  | 1840 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 20.5 us |  |  | 1024 B |  | 1728 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 26.2 us |  |  | 5120 B |  | 3088 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 25.4 us |  |  | 12.8 KB |  | 2976 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 11.7 us |  |  | 3364 B |  | 2840 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 11.5 us |  |  | 3364 B |  | 2728 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 9146 ns |  |  | 4096 B |  | 2688 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 6631 ns |  |  | 22.1 KB |  | 2576 B |
| shadow | card 240x160 r12 b8 | aa |  | 23.9 us |  |  | 1120 B |  | 2024 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 23.7 us |  |  | 1120 B |  | 1728 B |
| shadow | card 240x160 r12 b24 | aa |  | 58.4 us |  |  | 1024 B |  | 1840 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 58.1 us |  |  | 1024 B |  | 1728 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 61.4 us |  |  | 1024 B |  | 1872 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 60.7 us |  |  | 1024 B |  | 1760 B |
| shadow | ellipse 120x120 b16 | aa |  | 82.5 us |  |  | 1024 B |  | 1968 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 82.7 us |  |  | 1024 B |  | 1856 B |
| shadow | path heart 2 cubics b16 | aa |  | 151.1 us |  |  | 4096 B |  | 3024 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 91.1 us |  |  | 41.9 KB |  | 2912 B |
| aa | line w1 290x190 | aa | 88.4 us | 5393 ns | 16.39x | 293 B | 0 B | 1016 B | 1424 B |
| aa | line w1 290x190 | aa+cache | 88.2 us | 5386 ns | 16.37x | 293 B | 0 B | 1016 B | 1312 B |
| aa | line w1 290x190 | canvas | 15.8 us |  |  | 25.3 KB |  | 2888 B |  |
| aa | line w5 290x190 | aa | 96.4 us | 12.6 us | 7.67x | 297 B | 1516 B | 1920 B | 1576 B |
| aa | line w5 290x190 | aa+cache | 97.0 us | 12.5 us | 7.75x | 297 B | 1516 B | 1016 B | 1304 B |
| aa | line w5 290x190 | canvas | 20.2 us |  |  | 41.3 KB |  | 2888 B |  |
| aa | line w3 short 20x6 | aa | 747 ns | 387 ns | 1.93x | 25 B | 0 B | 1016 B | 1424 B |
| aa | line w3 short 20x6 | aa+cache | 715 ns | 383 ns | 1.87x | 25 B | 0 B | 1016 B | 1312 B |
| aa | line w3 short 20x6 | canvas | 1914 ns |  |  | 10.4 KB |  | 1944 B |  |
| aa | polyline 32pt w3 round | aa | 132.8 us | 98.8 us | 1.34x | 1324 B | 0 B | 1160 B | 1440 B |
| aa | polyline 32pt w3 round | aa+cache | 133.6 us | 115.3 us | 1.16x | 1324 B | 8956 B | 1160 B | 1712 B |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  | 267.9 KB |  | 2960 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 131.8 us | 65.9 us | 2.00x | 4944 B | 4096 B | 1456 B | 2192 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 131.5 us | 32.4 us | 4.06x | 4944 B | 10.4 KB | 1160 B | 1560 B |
| aa | graph 101pt w4 bevel alpha | canvas | 90.7 us |  |  | 45.6 KB |  | 2960 B |  |
| aa | graph tail 5pt clipped | aa | 1776 ns | 1176 ns | 1.51x | 3376 B | 512 B | 1384 B | 1672 B |
| aa | graph tail 5pt clipped | aa+cache | 1735 ns | 1121 ns | 1.55x | 3376 B | 512 B | 1160 B | 1560 B |
| aa | graph tail 5pt clipped | canvas | 2651 ns |  |  | 11.4 KB |  | 1800 B |  |
| aa | polygon star w2 miter | aa | 52.7 us | 18.3 us | 2.88x | 4260 B | 2340 B | 1424 B | 1704 B |
| aa | polygon star w2 miter | aa+cache | 52.3 us | 17.4 us | 3.01x | 4260 B | 2340 B | 1128 B | 1592 B |
| aa | polygon star w2 miter | canvas | 69.8 us |  |  | 73.6 KB |  | 2888 B |  |
| aa | filled rrect 24x24 r6 | aa | 1598 ns | 1099 ns | 1.45x | 26 B | 512 B | 1016 B | 1368 B |
| aa | filled rrect 24x24 r6 | aa+cache | 1528 ns | 1070 ns | 1.43x | 26 B | 512 B | 1016 B | 1120 B |
| aa | filled rrect 24x24 r6 | canvas | 1510 ns |  |  | 11.6 KB |  | 1960 B |  |
| aa | filled rrect 200x150 r24 | aa | 22.7 us | 6636 ns | 3.42x | 202 B | 1744 B | 1016 B | 1512 B |
| aa | filled rrect 200x150 r24 | aa+cache | 22.6 us | 6311 ns | 3.59x | 202 B | 1744 B | 1016 B | 1176 B |
| aa | filled rrect 200x150 r24 | canvas | 6954 ns |  |  | 17.6 KB |  | 2200 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.7 us | 11.9 us | 5.86x | 202 B | 2648 B | 968 B | 1672 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.5 us | 11.5 us | 6.05x | 202 B | 2648 B | 968 B | 1512 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.8 us |  |  | 26.4 KB |  | 3000 B |  |
| aa | filled circle r8 | aa | 990 ns | 929 ns | 1.07x | 18 B | 512 B | 984 B | 1216 B |
| aa | filled circle r8 | aa+cache | 955 ns | 894 ns | 1.07x | 18 B | 512 B | 984 B | 1104 B |
| aa | filled circle r8 | canvas | 1635 ns |  |  | 11.5 KB |  | 1944 B |  |
| aa | filled circle r100 | aa | 59.1 us | 11.8 us | 5.01x | 202 B | 2496 B | 984 B | 1496 B |
| aa | filled circle r100 | aa+cache | 59.1 us | 11.8 us | 5.03x | 202 B | 2496 B | 984 B | 1160 B |
| aa | filled circle r100 | canvas | 19.5 us |  |  | 25.5 KB |  | 2864 B |  |
| aa | filled arc 270deg r60 | aa | 40.2 us | 7565 ns | 5.31x | 122 B | 1588 B | 984 B | 1528 B |
| aa | filled arc 270deg r60 | aa+cache | 40.1 us | 7112 ns | 5.63x | 122 B | 1588 B | 984 B | 1192 B |
| aa | filled arc 270deg r60 | canvas | 9888 ns |  |  | 17.5 KB |  | 2200 B |  |
| aa | arc 270deg r60 w4 | aa | 27.4 us | 11.5 us | 2.39x | 122 B | 2544 B | 1064 B | 1704 B |
| aa | arc 270deg r60 w4 | aa+cache | 27.3 us | 10.5 us | 2.59x | 122 B | 2544 B | 1064 B | 1592 B |
| aa | arc 270deg r60 w4 | canvas | 23.3 us |  |  | 26.0 KB |  | 2984 B |  |
| aa | filled polygon star 10pt | canvas | 26.9 us |  |  | 41.5 KB |  | 2864 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.1 us |  |  | 41.5 KB |  | 2864 B |  |
| aa | paint rrect 200x150 linear | canvas | 301.0 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 radial | canvas | 311.8 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture | canvas | 355.0 us |  |  | 17.7 KB |  | 2200 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 310.2 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 440.3 us |  |  | 17.7 KB |  | 2392 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 295.0 us |  |  | 18.7 KB |  | 2296 B |  |
| aa | paint circle r100 linear alpha | canvas | 368.1 us |  |  | 26.7 KB |  | 2976 B |  |
| aa | paint rrect 24x24 linear | canvas | 8905 ns |  |  | 12.7 KB |  | 2352 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 97.4 us |  |  | 43.5 KB |  | 3600 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 404.8 us |  |  | 13.4 KB |  | 1992 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 362.1 us | 6.37x | 0 B | 1024 B | 632 B | 2304 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.75 ms | 1.11 ms | 6.99x | 0 B | 1024 B | 944 B | 2336 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 457.9 us | 80.9 us | 5.66x | 0 B | 1024 B | 408 B | 2140 B |
| aa | filled path heart 2 cubics | canvas | 20.8 us |  |  | 25.4 KB |  | 2912 B |  |
| aa | filled path circle r100 2 arcs | canvas | 19.7 us |  |  | 25.5 KB |  | 2896 B |  |
| aa | filled path cloud 7 quads | canvas | 11.5 us |  |  | 25.6 KB |  | 2712 B |  |
| aa | filled polygon star 10pt | aa |  | 13.5 us |  |  | 1240 B |  | 1480 B |
| aa | filled polygon star 10pt | aa+cache |  | 13.3 us |  |  | 1240 B |  | 1144 B |
| aa | filled polygon star 10pt evenodd | aa |  | 17.3 us |  |  | 1240 B |  | 1256 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 16.8 us |  |  | 1240 B |  | 1144 B |
| aa | paint rrect 200x150 linear | aa |  | 49.1 us |  |  | 3280 B |  | 2256 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 49.8 us |  |  | 3280 B |  | 2144 B |
| aa | paint rrect 200x150 radial | aa |  | 197.0 us |  |  | 3280 B |  | 2608 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 197.5 us |  |  | 3280 B |  | 2496 B |
| aa | paint rrect 200x150 texture | aa |  | 95.0 us |  |  | 1744 B |  | 1888 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 94.6 us |  |  | 1744 B |  | 1776 B |
| aa | paint rrect 200x150 radial focal | aa |  | 493.4 us |  |  | 3280 B |  | 2664 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 492.2 us |  |  | 3280 B |  | 2552 B |
| aa | paint rrect 200x150 conic | aa |  | 141.3 us |  |  | 3280 B |  | 2488 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 139.9 us |  |  | 3280 B |  | 2376 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 484.5 us |  |  | 1744 B |  | 2080 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 478.3 us |  |  | 1744 B |  | 1968 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 138.5 us |  |  | 1744 B |  | 1916 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 137.6 us |  |  | 1744 B |  | 1804 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 65.1 us |  |  | 3280 B |  | 2256 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 64.2 us |  |  | 3280 B |  | 2144 B |
| aa | paint circle r100 linear alpha | aa |  | 111.6 us |  |  | 4544 B |  | 2144 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 112.3 us |  |  | 4544 B |  | 2032 B |
| aa | paint rrect 24x24 linear | aa |  | 13.5 us |  |  | 1536 B |  | 2256 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 13.5 us |  |  | 1536 B |  | 2144 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 37.5 us |  |  | 4460 B |  | 2224 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 37.6 us |  |  | 4460 B |  | 2112 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 79.3 us |  |  | 1024 B |  | 2028 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.11 ms |  |  | 1024 B |  | 2224 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 362.5 us |  |  | 1024 B |  | 2192 B |
| aa | stroke circle r100 w3 | aa |  | 19.8 us |  |  | 4052 B |  | 1528 B |
| aa | stroke circle r100 w3 | aa+cache |  | 19.4 us |  |  | 4052 B |  | 1336 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 1.06 ms |  |  | 4096 B |  | 2224 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 304.9 us |  |  | 122.9 KB |  | 1808 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 31.3 us |  |  | 4096 B |  | 2640 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 21.1 us |  |  | 8684 B |  | 2480 B |
| aa | filled path heart 2 cubics | aa |  | 10.5 us |  |  | 2996 B |  | 1960 B |
| aa | filled path heart 2 cubics | aa+cache |  | 9944 ns |  |  | 2996 B |  | 1624 B |
| aa | filled path circle r100 2 arcs | aa |  | 13.5 us |  |  | 2784 B |  | 1976 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 12.9 us |  |  | 2784 B |  | 1640 B |
| aa | filled path cloud 7 quads | aa |  | 7932 ns |  |  | 2956 B |  | 1976 B |
| aa | filled path cloud 7 quads | aa+cache |  | 7348 ns |  |  | 2956 B |  | 1640 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 15.5 us |  |  | 1240 B |  | 1144 B |
| aa | filled circle r100 alpha | aa+cache |  | 20.5 us |  |  | 2496 B |  | 1160 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 10.1 us |  |  | 2996 B |  | 1784 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 12.0 us |  |  | 2784 B |  | 1160 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9161 ns |  |  | 20.6 KB |  | 1664 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 14.0 us |  |  | 1536 B |  | 1224 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 13.7 us |  |  | 2124 B |  | 1576 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 13.5 us |  |  | 2124 B |  | 1640 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9933 ns |  |  | 18.5 KB |  | 1552 B |
| strips | text ttf paragraph | whole | 83.7 us | 29.9 us | 2.80x | 28.8 KB | 15.7 KB | 2696 B | 2984 B |
| strips | text ttf paragraph | strips | 120.7 us | 38.6 us | 3.12x | 28.8 KB | 15.2 KB | 2880 B | 3016 B |
| strips | filled rrect 200x150 r24 | whole | 22.8 us | 6149 ns | 3.70x | 202 B | 1744 B | 1016 B | 1464 B |
| strips | filled rrect 200x150 r24 | strips | 22.7 us | 6766 ns | 3.35x | 202 B | 1104 B | 1064 B | 1408 B |
| strips | rrect stroke 200x150 r24 w3 | whole | 69.1 us | 11.4 us | 6.05x | 202 B | 2648 B | 968 B | 1496 B |
| strips | rrect stroke 200x150 r24 w3 | strips | 69.3 us | 12.8 us | 5.42x | 202 B | 2512 B | 1016 B | 1512 B |
| strips | graph 101pt w4 bevel alpha | whole | 135.3 us | 35.1 us | 3.85x | 4960 B | 10.5 KB | 1384 B | 1952 B |
| strips | graph 101pt w4 bevel alpha | strips | 139.5 us | 40.4 us | 3.46x | 4960 B | 7400 B | 1400 B | 1704 B |
| strips | filled rectangle 200x150 | whole | 1848 ns | 1718 ns | 1.08x | 0 B | 0 B | 88 B | 208 B |
| strips | filled rectangle 200x150 | strips | 1981 ns | 1812 ns | 1.09x | 0 B | 0 B | 136 B | 176 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.4 us | 88.2 us | 15.8 us | 5393 ns | 5386 ns | 16.39x | 16.37x | 2.93x |
| line w5 290x190 | 96.4 us | 97.0 us | 20.2 us | 12.6 us | 12.5 us | 7.67x | 7.75x | 1.61x |
| line w3 short 20x6 | 747 ns | 715 ns | 1914 ns | 387 ns | 383 ns | 1.93x | 1.87x | 5.00x |
| polyline 32pt w3 round | 132.8 us | 133.6 us | 1.09 ms | 98.8 us | 115.3 us | 1.34x | 1.16x | 9.48x |
| graph 101pt w4 bevel alpha | 131.8 us | 131.5 us | 90.7 us | 65.9 us | 32.4 us | 2.00x | 4.06x | 2.80x |
| graph tail 5pt clipped | 1776 ns | 1735 ns | 2651 ns | 1176 ns | 1121 ns | 1.51x | 1.55x | 2.36x |
| polygon star w2 miter | 52.7 us | 52.3 us | 69.8 us | 18.3 us | 17.4 us | 2.88x | 3.01x | 4.01x |
| filled rrect 24x24 r6 | 1598 ns | 1528 ns | 1510 ns | 1099 ns | 1070 ns | 1.45x | 1.43x | 1.41x |
| filled rrect 200x150 r24 | 22.7 us | 22.6 us | 6954 ns | 6636 ns | 6311 ns | 3.42x | 3.59x | 1.10x |
| rrect stroke 200x150 r24 w3 | 69.7 us | 69.5 us | 23.8 us | 11.9 us | 11.5 us | 5.86x | 6.05x | 2.07x |
| filled circle r8 | 990 ns | 955 ns | 1635 ns | 929 ns | 894 ns | 1.07x | 1.07x | 1.83x |
| filled circle r100 | 59.1 us | 59.1 us | 19.5 us | 11.8 us | 11.8 us | 5.01x | 5.03x | 1.66x |
| filled arc 270deg r60 | 40.2 us | 40.1 us | 9888 ns | 7565 ns | 7112 ns | 5.31x | 5.63x | 1.39x |
| arc 270deg r60 w4 | 27.4 us | 27.3 us | 23.3 us | 11.5 us | 10.5 us | 2.39x | 2.59x | 2.21x |
| filled polygon star 10pt |  |  | 26.9 us | 13.5 us | 13.3 us |  |  | 2.03x |
| filled polygon star 10pt evenodd |  |  | 27.1 us | 17.3 us | 16.8 us |  |  | 1.61x |
| paint rrect 200x150 linear |  |  | 301.0 us | 49.1 us | 49.8 us |  |  | 6.05x |
| paint rrect 200x150 radial |  |  | 311.8 us | 197.0 us | 197.5 us |  |  | 1.58x |
| paint rrect 200x150 texture |  |  | 355.0 us | 95.0 us | 94.6 us |  |  | 3.75x |
| paint rrect 200x150 radial focal |  |  | 310.2 us | 493.4 us | 492.2 us |  |  | 0.63x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 440.3 us | 138.5 us | 137.6 us |  |  | 3.20x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 295.0 us | 65.1 us | 64.2 us |  |  | 4.60x |
| paint circle r100 linear alpha |  |  | 368.1 us | 111.6 us | 112.3 us |  |  | 3.28x |
| paint rrect 24x24 linear |  |  | 8905 ns | 13.5 us | 13.5 us |  |  | 0.66x |
| paint stroke rrect 200x150 w8 linear |  |  | 97.4 us | 37.5 us | 37.6 us |  |  | 2.59x |
| paint stretch 32x32 to 200x150 nearest | 457.9 us |  | 404.8 us | 80.9 us | 79.3 us | 5.66x |  | 5.10x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 362.1 us | 362.5 us | 6.37x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.75 ms |  |  | 1.11 ms | 1.11 ms | 6.99x |  |  |
| filled path heart 2 cubics |  |  | 20.8 us | 10.5 us | 9944 ns |  |  | 2.10x |
| filled path circle r100 2 arcs |  |  | 19.7 us | 13.5 us | 12.9 us |  |  | 1.53x |
| filled path cloud 7 quads |  |  | 11.5 us | 7932 ns | 7348 ns |  |  | 1.56x |
| paint rrect 200x150 conic |  |  |  | 141.3 us | 139.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 484.5 us | 478.3 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 19.8 us | 19.4 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 1.06 ms | 304.9 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 31.3 us | 21.1 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 15.5 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 20.5 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 10.1 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 12.0 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9161 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 14.0 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 13.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 13.5 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9933 ns |  |  |  |
