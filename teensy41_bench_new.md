## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 27.2 us | 25.8 us | 1.05x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 76.7 us | 33.4 us | 2.30x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 1178 ns | 590 ns | 2.00x | 0 B | 0 B | 107 B | 3 B |
| sram | line diagonal 300x40 |  | 20.1 us | 13.8 us | 1.46x | 0 B | 0 B | 107 B | 43 B |
| sram | rectangle 200x40 |  | 4340 ns | 2004 ns | 2.17x | 0 B | 0 B | 107 B | 11 B |
| sram | filled rectangle 200x40 |  | 14.8 us | 14.4 us | 1.03x | 0 B | 0 B | 0 B | 0 B |
| sram | filled rectangle 200x40 alpha |  | 246.1 us | 111.8 us | 2.20x | 0 B | 0 B | 27 B | 0 B |
| sram | ellipse 120x40 |  | 29.7 us | 26.7 us | 1.11x | 0 B | 0 B | 35 B | 131 B |
| sram | filled ellipse 120x40 |  | 33.3 us | 24.9 us | 1.34x | 0 B | 0 B | 235 B | 131 B |
| sram | filled ellipse 120x40 alpha |  | 148.6 us | 66.1 us | 2.25x | 0 B | 0 B | 267 B | 123 B |
| sram | rounded rectangle 200x40 r20x4 |  | 26.1 us | 7442 ns | 3.51x | 0 B | 0 B | 203 B | 155 B |
| sram | filled rounded rect 200x40 r20x4 |  | 33.1 us | 21.7 us | 1.53x | 0 B | 0 B | 331 B | 163 B |
| sram | arc quarter 60x20 |  | 16.9 us | 12.4 us | 1.37x | 0 B | 0 B | 51 B | 379 B |
| sram | filled arc quarter 60x20 |  | 17.9 us | 13.8 us | 1.30x | 0 B | 0 B | 251 B | 379 B |
| sram | polygon star 10pt small |  | 32.5 us | 16.9 us | 1.93x | 0 B | 0 B | 131 B | 83 B |
| sram | filled polygon star 10pt small evenodd |  | 75.8 us | 32.7 us | 2.32x | 0 B | 0 B | 75 B | 203 B |
| sram | aa line w1 300x40 | aa | 517.2 us | 251.2 us | 2.06x | 308 B | 0 B | 287 B | 1387 B |
| sram | aa line w1 300x40 | aa+cache | 516.5 us | 133.8 us | 3.86x | 308 B | 8192 B | 215 B | 663 B |
| sram | aa line w3 short 20x6 | aa | 21.6 us | 32.9 us | 0.66x | 28 B | 0 B | 195 B | 1259 B |
| sram | aa line w3 short 20x6 | aa+cache | 20.9 us | 32.9 us | 0.64x | 28 B | 512 B | 195 B | 723 B |
| sram | aa polyline 32pt w3 round | aa | 1.18 ms | 7.71 ms | 0.15x | 1324 B | 0 B | 295 B | 1703 B |
| sram | aa polyline 32pt w3 round | aa+cache | 1.18 ms | 934.1 us | 1.26x | 1324 B | 8192 B | 295 B | 867 B |
| sram | aa polygon star small w2 miter | aa | 330.4 us | 396.9 us | 0.83x | 3588 B | 0 B | 359 B | 1579 B |
| sram | aa polygon star small w2 miter | aa+cache | 329.9 us | 150.7 us | 2.19x | 3588 B | 8192 B | 359 B | 811 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 811.1 us | 240.3 us | 3.38x | 204 B | 0 B | 207 B | 1611 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 810.6 us | 120.5 us | 6.73x | 204 B | 8192 B | 207 B | 843 B |
| sram | aa arc 270deg r20 w4 | aa | 184.8 us | 367.0 us | 0.50x | 44 B | 0 B | 235 B | 1699 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 184.2 us | 125.5 us | 1.47x | 44 B | 8192 B | 235 B | 931 B |
| sram | aa filled circle r8 | aa | 28.0 us | 43.4 us | 0.65x | 20 B | 0 B | 195 B | 1159 B |
| sram | aa filled circle r8 | aa+cache | 27.5 us | 43.4 us | 0.63x | 20 B | 512 B | 195 B | 623 B |
| sram | aa filled rrect 200x40 r12 | aa | 284.0 us | 106.8 us | 2.66x | 204 B | 0 B | 171 B | 1171 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 283.5 us | 101.2 us | 2.80x | 204 B | 6640 B | 263 B | 631 B |
| sram | ega 4bpp point x1000 |  | 881.8 us | 895.1 us | 0.99x | 0 B | 0 B | 63 B | 39 B |
| sram | ega 4bpp ellipse 120x40 |  | 272.5 us | 34.4 us | 7.92x | 0 B | 0 B | 107 B | 103 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 75.8 us | 24.1 us | 3.14x | 0 B | 0 B | 299 B | 63 B |
| sram | 1bpp point x1000 |  | 111.8 us | 46.7 us | 2.39x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 6490 ns | 4840 ns | 1.34x | 0 B | 0 B | 135 B | 19 B |
| sram | copy 888 to 565 64x40 |  | 382.6 us | 61.7 us | 6.20x | 0 B | 0 B | 123 B | 27 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 131.1 us | 104.8 us | 1.25x | 0 B | 0 B | 139 B | 103 B |
| sram | copy scroll 300x40 within |  | 15.3 us | 13.8 us | 1.11x | 0 B | 0 B | 135 B | 11 B |
| sram | text fon label |  | 115.0 us | 92.5 us | 1.24x | 84 B | 0 B | 275 B | 1075 B |
| sram | text fon label | cached | 55.5 us | 59.1 us | 0.94x | 6268 B | 6985 B | 355 B | 683 B |
| sram | text vlw label |  | 989.8 us | 185.7 us | 5.33x | 124 B | 0 B | 303 B | 1247 B |
| sram | text vlw label | cached | 77.8 us | 89.0 us | 0.87x | 6252 B | 7731 B | 355 B | 695 B |
| sram | text fon 3 lines |  | 924.8 us | 732.0 us | 1.26x | 84 B | 0 B | 287 B | 1075 B |
| sram | text fon 3 lines | cached | 453.4 us | 465.0 us | 0.97x | 17.4 KB | 7840 B | 383 B | 683 B |
| sram | text vlw 3 lines |  | 9.82 ms | 1.54 ms | 6.36x | 124 B | 0 B | 383 B | 1167 B |
| sram | text vlw 3 lines | cached | 606.5 us | 660.6 us | 0.92x | 17.5 KB | 10010 B | 355 B | 695 B |
| sram | text ttf label |  | 65.28 ms | 763.9 us | 85.46x | 3408 B | 1536 B | 1083 B | 1947 B |
| sram | text ttf label | cached | 88.2 us | 94.3 us | 0.94x | 8984 B | 9366 B | 1083 B | 1651 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 530.0 us |  |  | 0 B |  | 1523 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 386.5 us |  |  | 1024 B |  | 979 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 482.5 us |  |  | 0 B |  | 2667 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 384.9 us |  |  | 6528 B |  | 1571 B |
| draw | point x1000 |  | 76.7 us | 33.4 us | 2.30x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 1072 ns | 667 ns | 1.61x | 0 B | 0 B | 107 B | 43 B |
| draw | line vertical 220 |  | 4177 ns | 2088 ns | 2.00x | 0 B | 0 B | 107 B | 3 B |
| draw | line diagonal 290x190 |  | 76.2 us | 42.2 us | 1.81x | 0 B | 0 B | 107 B | 43 B |
| draw | line short 20x6 |  | 3524 ns | 2027 ns | 1.74x | 0 B | 0 B | 107 B | 43 B |
| draw | line mostly offscreen |  | 85.2 us | 47.0 us | 1.81x | 0 B | 0 B | 107 B | 79 B |
| draw | rectangle 200x150 |  | 9248 ns | 6062 ns | 1.53x | 0 B | 0 B | 107 B | 11 B |
| draw | filled rectangle 200x150 |  | 65.5 us | 64.7 us | 1.01x | 0 B | 0 B | 0 B | 71 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 414 ns | 333 ns | 1.24x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 320x240 |  | 210.5 us | 210.5 us | 1.00x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 200x150 alpha |  | 967.6 us | 466.2 us | 2.08x | 0 B | 0 B | 135 B | 0 B |
| draw | ellipse 200x150 |  | 58.6 us | 88.3 us | 0.66x | 0 B | 0 B | 35 B | 131 B |
| draw | filled ellipse 200x150 |  | 140.7 us | 108.5 us | 1.30x | 0 B | 0 B | 235 B | 131 B |
| draw | filled ellipse 16x16 |  | 10.7 us | 7870 ns | 1.36x | 0 B | 0 B | 235 B | 131 B |
| draw | filled ellipse 200x150 clipped |  | 94.3 us | 48.1 us | 1.96x | 0 B | 0 B | 243 B | 123 B |
| draw | filled ellipse 200x150 alpha |  | 864.7 us | 402.9 us | 2.15x | 0 B | 0 B | 375 B | 123 B |
| draw | rounded rectangle 200x150 r24x18 |  | 35.5 us | 24.1 us | 1.48x | 0 B | 0 B | 203 B | 155 B |
| draw | filled rounded rect 200x150 r24x18 |  | 116.8 us | 93.3 us | 1.25x | 0 B | 0 B | 331 B | 163 B |
| draw | arc quarter 100x75 |  | 29.0 us | 35.5 us | 0.82x | 0 B | 0 B | 51 B | 379 B |
| draw | filled arc quarter 100x75 |  | 61.9 us | 49.6 us | 1.25x | 0 B | 0 B | 251 B | 379 B |
| draw | polygon star 10pt |  | 130.3 us | 70.1 us | 1.86x | 0 B | 0 B | 131 B | 83 B |
| draw | filled polygon star 10pt evenodd |  | 392.4 us | 178.1 us | 2.20x | 0 B | 0 B | 143 B | 203 B |
| draw | copy 565 to 565 64x40 |  | 6490 ns | 4902 ns | 1.32x | 0 B | 0 B | 135 B | 19 B |
| draw | copy 888 to 565 64x40 |  | 374.1 us | 61.8 us | 6.05x | 0 B | 0 B | 207 B | 95 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 131.3 us | 104.8 us | 1.25x | 0 B | 0 B | 139 B | 91 B |
| draw | copy scroll 300x200 within |  | 222.5 us | 210.5 us | 1.06x | 0 B | 0 B | 191 B | 11 B |
| text | text fon label |  | 115.0 us | 92.6 us | 1.24x | 84 B | 0 B | 275 B | 1075 B |
| text | text fon label | cached | 55.5 us | 59.1 us | 0.94x | 6268 B | 6985 B | 355 B | 683 B |
| text | text vlw label |  | 989.8 us | 185.7 us | 5.33x | 124 B | 0 B | 303 B | 1247 B |
| text | text vlw label | cached | 77.8 us | 88.9 us | 0.87x | 6252 B | 7731 B | 355 B | 695 B |
| text | text fon paragraph |  | 2.85 ms | 2.27 ms | 1.25x | 84 B | 0 B | 287 B | 1199 B |
| text | text fon paragraph | cached | 1.41 ms | 1.42 ms | 0.99x | 24.7 KB | 9010 B | 383 B | 751 B |
| text | text vlw paragraph |  | 27.95 ms | 5.00 ms | 5.59x | 172 B | 0 B | 327 B | 1143 B |
| text | text vlw paragraph | cached | 2.03 ms | 2.10 ms | 0.97x | 25.0 KB | 12.7 KB | 383 B | 711 B |
| text | text fon paragraph alpha |  | 3.15 ms | 3.11 ms | 1.01x | 84 B | 0 B | 287 B | 1391 B |
| text | text fon paragraph alpha | cached | 1.72 ms | 2.27 ms | 0.76x | 24.7 KB | 9010 B | 383 B | 831 B |
| text | text vlw paragraph alpha |  | 28.20 ms | 5.35 ms | 5.27x | 172 B | 0 B | 327 B | 1367 B |
| text | text vlw paragraph alpha | cached | 2.30 ms | 2.49 ms | 0.93x | 25.0 KB | 12.7 KB | 383 B | 727 B |
| text | text vlw paragraph clipped 100x60 |  | 26.12 ms | 2.70 ms | 9.68x | 172 B | 0 B | 327 B | 1143 B |
| text | text vlw paragraph clipped 100x60 | cached | 512.8 us | 538.1 us | 0.95x | 25.0 KB | 9611 B | 355 B | 719 B |
| text | text ttf label |  | 65.28 ms | 763.8 us | 85.47x | 3408 B | 1536 B | 1083 B | 1947 B |
| text | text ttf label | cached | 88.2 us | 94.2 us | 0.94x | 8984 B | 9366 B | 1083 B | 1651 B |
| text | text otf label |  | 2.03 ms | 1.13 ms | 1.80x | 3408 B | 1536 B | 1159 B | 1787 B |
| text | text otf label | cached | 87.7 us | 96.9 us | 0.90x | 9008 B | 14.1 KB | 1151 B | 1583 B |
| text | text ttf paragraph |  | 1817.96 ms | 13.81 ms | 131.63x | 3656 B | 1536 B | 1119 B | 1947 B |
| text | text ttf paragraph | cached | 1.96 ms | 1.77 ms | 1.11x | 28.2 KB | 14.6 KB | 1119 B | 1651 B |
| text | text otf paragraph |  | 44.94 ms | 25.78 ms | 1.74x | 4160 B | 1536 B | 1223 B | 1895 B |
| text | text otf paragraph | cached | 2.12 ms | 3.39 ms | 0.63x | 28.1 KB | 19.5 KB | 1223 B | 1583 B |
| image | photo jpg 320x240 |  | 14.14 ms | 13.50 ms | 1.05x | 5260 B | 8628 B | 615 B | 839 B |
| image | photo jpg at 1/2 |  | 13.83 ms | 6.93 ms | 1.99x | 5260 B | 7476 B | 647 B | 839 B |
| image | photo jpg at 1/8 |  | 3.87 ms | 2.23 ms | 1.74x | 5260 B | 7116 B | 539 B | 783 B |
| image | photo jpg clipped to 100x60 |  | 11.67 ms | 2.39 ms | 4.89x | 5260 B | 8628 B | 555 B | 815 B |
| image | photo jpg in 5 strips |  | 59.81 ms | 15.98 ms | 3.74x | 5260 B | 8628 B | 655 B | 847 B |
| image | photo png 320x240 |  | 123.94 ms | 12.93 ms | 9.59x | 43.8 KB | 37.6 KB | 815 B | 891 B |
| image | photo png clipped to 100x60 |  | 80.12 ms | 7.87 ms | 10.19x | 43.8 KB | 37.6 KB | 839 B | 891 B |
| image | sprite png 64x64 alpha |  | 6.70 ms | 875.3 us | 7.65x | 43.1 KB | 36.2 KB | 775 B | 883 B |
| image | tvg shield 24x24 |  | 130.2 us | 121.3 us | 1.07x | 13.8 KB | 6024 B | 1839 B | 1327 B |
| image | tvg shield at 8x |  | 883.1 us | 758.7 us | 1.16x | 41.8 KB | 18.3 KB | 1839 B | 1327 B |
| image | tvg everything at 0.3 |  | 7.72 ms | 6.54 ms | 1.18x | 15.3 KB | 6628 B | 2047 B | 1959 B |
| image | svg dial 24x24 |  | 769.8 us | 869.2 us | 0.89x | 35.0 KB | 8116 B | 2231 B | 2075 B |
| image | svg dial at 8x |  | 2.04 ms | 2.22 ms | 0.92x | 63.0 KB | 19.3 KB | 2231 B | 2075 B |
| image | svg harbor 320x240 |  | 14.27 ms | 7.61 ms | 1.88x | 49.6 KB | 22.7 KB | 2455 B | 2079 B |
| image | photo jpg dimensions |  | 3279 ns | 2090 ns | 1.57x | 5260 B | 0 B | 43 B | 75 B |
| image | photo png dimensions |  | 897 ns | 1662 ns | 0.54x | 0 B | 0 B | 0 B | 75 B |
| image | photo jpg at 0.4 |  |  | 10.22 ms |  |  | 13.3 KB |  | 911 B |
| image | photo png at 0.4 |  |  | 18.07 ms |  |  | 39.9 KB |  | 891 B |
| image | photo jpg turned 90 |  |  | 10.44 ms |  |  | 8628 B |  | 839 B |
| image | photo png turned 90 |  |  | 17.19 ms |  |  | 37.6 KB |  | 891 B |
| image | photo jpg fit to 200x200 |  |  | 22.86 ms |  |  | 26.9 KB |  | 1231 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 22.86 ms |  |  | 26.9 KB |  | 1231 B |
| image | photo png fit to 200x200 |  |  | 22.39 ms |  |  | 41.1 KB |  | 1203 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 6.93 ms |  |  | 7476 B |  | 1159 B |
| image | photo jpg rotated 10deg |  |  | 87.20 ms |  |  | 27.3 KB |  | 2271 B |
| image | photo jpg rotated 10deg nearest |  |  | 29.79 ms |  |  | 25.4 KB |  | 2175 B |
| image | photo jpg in an ellipse |  |  | 17.88 ms |  |  | 48.9 KB |  | 2503 B |
| image | photo jpg dithered bayer |  |  | 25.51 ms |  |  | 37.2 KB |  | 2143 B |
| image | photo jpg either kind |  |  | 13.49 ms |  |  | 8628 B |  | 855 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 22.16 ms | 14.67 ms | 1.51x | 3844 B | 11.6 KB | 239 B | 1455 B |
| dither | photo 160x120 to ega nearest |  |  | 9.83 ms |  |  | 0 B |  | 127 B |
| dither | photo 160x120 to ega bayer |  |  | 27.44 ms |  |  | 17.9 KB |  | 1487 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 4.38 ms |  |  | 9328 B |  | 1231 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 4.29 ms |  |  | 7536 B |  | 1199 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 2.93 ms |  |  | 7536 B |  | 1135 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 2.19 ms |  |  | 11.2 KB |  | 1343 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 3.68 ms |  |  | 12.2 KB |  | 1631 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 5.73 ms |  |  | 12.2 KB |  | 1623 B |
| dither | linear rrect 200x150 ega bayer |  |  | 13.49 ms |  |  | 22.2 KB |  | 1879 B |
| dither | color rrect 200x150 ega bayer |  |  | 5.38 ms |  |  | 9912 B |  | 1207 B |
| fmt | 1bpp filled rectangle 200x150 |  | 18.6 us | 26.9 us | 0.69x | 0 B | 0 B | 0 B | 63 B |
| fmt | 1bpp filled ellipse 200x150 |  | 125.0 us | 83.8 us | 1.49x | 0 B | 0 B | 227 B | 87 B |
| fmt | 1bpp text fon paragraph |  | 4.47 ms | 2.88 ms | 1.55x | 84 B | 0 B | 367 B | 1303 B |
| fmt | 1bpp line diagonal 290x190 |  | 91.3 us | 43.7 us | 2.09x | 0 B | 0 B | 171 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 235.2 us | 140.3 us | 1.68x | 0 B | 0 B | 0 B | 0 B |
| fmt | rgb888 filled ellipse 200x150 |  | 268.5 us | 128.1 us | 2.10x | 0 B | 0 B | 335 B | 47 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 63.2 us | 27.3 us | 2.31x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 168.3 us | 63.0 us | 2.67x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 230.1 us | 220.1 us | 1.05x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 204.9 us | 211.2 us | 0.97x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 16.76 ms |  |  | 1044 B |  | 1567 B |
| gfx3 | text ttf outlines | cached |  | 16.73 ms |  |  | 1044 B |  | 1551 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 19.47 ms |  |  | 1184 B |  | 1647 B |
| gfx3 | text ttf text_edges | cached |  | 72.20 ms |  |  | 32.0 KB |  | 1699 B |
| gfx3 | text ttf text_edges flattened | cached |  | 22.36 ms |  |  | 32.0 KB |  | 663 B |
| gfx3 | text fon paragraph no wrap |  |  | 1.81 ms |  |  | 0 B |  | 1143 B |
| gfx3 | text fon paragraph no wrap | cached |  | 1.29 ms |  |  | 9010 B |  | 691 B |
| gfx3 | text vlw wrapped at words |  |  | 5.12 ms |  |  | 0 B |  | 1263 B |
| gfx3 | text vlw wrapped at words | cached |  | 2.11 ms |  |  | 12.7 KB |  | 807 B |
| gfx3 | text vlw wrapped centered |  |  | 6.39 ms |  |  | 0 B |  | 1263 B |
| gfx3 | text vlw wrapped centered | cached |  | 2.26 ms |  |  | 12.7 KB |  | 807 B |
| gfx3 | text vlw wrapped r90 |  |  | 5.39 ms |  |  | 0 B |  | 1263 B |
| gfx3 | text vlw wrapped r90 | cached |  | 1.87 ms |  |  | 12.9 KB |  | 807 B |
| gfx3 | text fon resized 13 to 18 |  |  | 28.23 ms |  |  | 0 B |  | 1439 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 3.30 ms |  |  | 17.7 KB |  | 1027 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 11.57 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 1.76 ms |  |  | 11.1 KB |  | 1079 B |
| gfx3 | text vlw gradient |  |  | 14.44 ms |  |  | 512 B |  | 1871 B |
| gfx3 | text vlw gradient | cached |  | 11.44 ms |  |  | 13.2 KB |  | 1471 B |
| gfx3 | arc 270deg 200x150 |  |  | 84.9 us |  |  | 0 B |  | 379 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 108.2 us |  |  | 0 B |  | 379 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 66.9 us |  |  | 0 B |  | 371 B |
| gfx3 | polyline zigzag 32pt |  |  | 172.4 us |  |  | 0 B |  | 127 B |
| gfx3 | polygon star 10pt alpha |  |  | 103.5 us |  |  | 0 B |  | 123 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 178.4 us |  |  | 0 B |  | 239 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 95.6 us |  |  | 0 B |  | 91 B |
| gfx3 | math isqrt x1024 |  |  | 197.1 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 22.2 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 170.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 28.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 215.0 us |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 34.5 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 91.8 us |  |  | 0 B |  | 63 B |
| shadow | button 120x40 r8 b16 | aa |  | 718.7 us |  |  | 1024 B |  | 1019 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 718.4 us |  |  | 1024 B |  | 971 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 922.3 us |  |  | 5120 B |  | 1923 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 911.4 us |  |  | 12.8 KB |  | 1875 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 445.2 us |  |  | 5472 B |  | 1611 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 441.5 us |  |  | 6864 B |  | 1563 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 335.5 us |  |  | 4096 B |  | 1743 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 278.8 us |  |  | 22.8 KB |  | 1683 B |
| shadow | card 240x160 r12 b8 | aa |  | 926.3 us |  |  | 1120 B |  | 1019 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 925.9 us |  |  | 1120 B |  | 1031 B |
| shadow | card 240x160 r12 b24 | aa |  | 2.05 ms |  |  | 1024 B |  | 1019 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 2.05 ms |  |  | 1024 B |  | 971 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 2.12 ms |  |  | 1024 B |  | 1035 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 2.12 ms |  |  | 1024 B |  | 987 B |
| shadow | ellipse 120x120 b16 | aa |  | 2.49 ms |  |  | 1024 B |  | 1135 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 2.49 ms |  |  | 1024 B |  | 979 B |
| shadow | path heart 2 cubics b16 | aa |  | 4.88 ms |  |  | 4096 B |  | 1983 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 3.00 ms |  |  | 53.1 KB |  | 1935 B |
| aa | line w1 290x190 | aa | 2.16 ms | 336.9 us | 6.42x | 300 B | 4096 B | 287 B | 711 B |
| aa | line w1 290x190 | aa+cache | 2.16 ms | 335.3 us | 6.45x | 300 B | 13.4 KB | 215 B | 663 B |
| aa | line w1 290x190 | canvas | 499.7 us |  |  | 25.0 KB |  | 1095 B |  |
| aa | line w5 290x190 | aa | 2.29 ms | 514.4 us | 4.45x | 300 B | 4096 B | 287 B | 711 B |
| aa | line w5 290x190 | aa+cache | 2.29 ms | 512.6 us | 4.46x | 300 B | 15.1 KB | 287 B | 767 B |
| aa | line w5 290x190 | canvas | 585.8 us |  |  | 41.0 KB |  | 1095 B |  |
| aa | line w3 short 20x6 | aa | 21.6 us | 33.5 us | 0.64x | 28 B | 512 B | 195 B | 771 B |
| aa | line w3 short 20x6 | aa+cache | 20.9 us | 32.9 us | 0.64x | 28 B | 512 B | 195 B | 723 B |
| aa | line w3 short 20x6 | canvas | 55.3 us |  |  | 10.0 KB |  | 1279 B |  |
| aa | polyline 32pt w3 round | aa | 3.55 ms | 5.70 ms | 0.62x | 1324 B | 4096 B | 295 B | 1139 B |
| aa | polyline 32pt w3 round | aa+cache | 3.55 ms | 2.56 ms | 1.38x | 1324 B | 117.0 KB | 295 B | 867 B |
| aa | polyline 32pt w3 round | canvas | 16.86 ms |  |  | 182.5 KB |  | 1279 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.90 ms | 1.74 ms | 1.66x | 4948 B | 4096 B | 391 B | 1059 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.90 ms | 856.6 us | 3.39x | 4948 B | 100.4 KB | 391 B | 779 B |
| aa | graph 101pt w4 bevel alpha | canvas | 2.15 ms |  |  | 45.3 KB |  | 1055 B |  |
| aa | graph tail 5pt clipped | aa | 60.1 us | 47.9 us | 1.25x | 3380 B | 512 B | 391 B | 827 B |
| aa | graph tail 5pt clipped | aa+cache | 59.6 us | 47.4 us | 1.26x | 3380 B | 512 B | 391 B | 779 B |
| aa | graph tail 5pt clipped | canvas | 72.5 us |  |  | 11.1 KB |  | 987 B |  |
| aa | polygon star w2 miter | aa | 1.28 ms | 650.2 us | 1.96x | 4260 B | 4096 B | 359 B | 859 B |
| aa | polygon star w2 miter | aa+cache | 1.28 ms | 648.0 us | 1.97x | 4260 B | 33.9 KB | 359 B | 811 B |
| aa | polygon star w2 miter | canvas | 1.79 ms |  |  | 73.3 KB |  | 987 B |  |
| aa | filled rrect 24x24 r6 | aa | 51.5 us | 53.3 us | 0.97x | 28 B | 512 B | 171 B | 679 B |
| aa | filled rrect 24x24 r6 | aa+cache | 51.0 us | 52.8 us | 0.97x | 28 B | 512 B | 171 B | 631 B |
| aa | filled rrect 24x24 r6 | canvas | 47.5 us |  |  | 11.3 KB |  | 1295 B |  |
| aa | filled rrect 200x150 r24 | aa | 772.1 us | 336.1 us | 2.30x | 204 B | 4096 B | 191 B | 679 B |
| aa | filled rrect 200x150 r24 | aa+cache | 771.6 us | 335.0 us | 2.30x | 204 B | 9912 B | 191 B | 631 B |
| aa | filled rrect 200x150 r24 | canvas | 274.4 us |  |  | 17.3 KB |  | 1295 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.86 ms | 353.5 us | 8.09x | 204 B | 4096 B | 279 B | 891 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.86 ms | 351.7 us | 8.13x | 204 B | 26.8 KB | 207 B | 843 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 569.3 us |  |  | 26.0 KB |  | 1295 B |  |
| aa | filled circle r8 | aa | 28.0 us | 44.0 us | 0.64x | 20 B | 512 B | 195 B | 671 B |
| aa | filled circle r8 | aa+cache | 27.5 us | 43.4 us | 0.63x | 20 B | 512 B | 195 B | 623 B |
| aa | filled circle r8 | canvas | 53.8 us |  |  | 11.2 KB |  | 1279 B |  |
| aa | filled circle r100 | aa | 1.57 ms | 568.8 us | 2.75x | 204 B | 4096 B | 231 B | 719 B |
| aa | filled circle r100 | aa+cache | 1.57 ms | 567.8 us | 2.76x | 204 B | 11.7 KB | 215 B | 623 B |
| aa | filled circle r100 | canvas | 653.2 us |  |  | 25.2 KB |  | 1279 B |  |
| aa | filled arc 270deg r60 | aa | 1.08 ms | 290.8 us | 3.72x | 124 B | 4096 B | 215 B | 711 B |
| aa | filled arc 270deg r60 | aa+cache | 1.08 ms | 289.5 us | 3.74x | 124 B | 10.3 KB | 215 B | 735 B |
| aa | filled arc 270deg r60 | canvas | 279.4 us |  |  | 17.2 KB |  | 1287 B |  |
| aa | arc 270deg r60 w4 | aa | 890.6 us | 328.8 us | 2.71x | 124 B | 4096 B | 327 B | 979 B |
| aa | arc 270deg r60 w4 | aa+cache | 890.1 us | 327.2 us | 2.72x | 124 B | 19.7 KB | 255 B | 931 B |
| aa | arc 270deg r60 w4 | canvas | 712.5 us |  |  | 25.6 KB |  | 1279 B |  |
| aa | filled polygon star 10pt | canvas | 755.8 us |  |  | 41.2 KB |  | 987 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 763.8 us |  |  | 41.2 KB |  | 987 B |  |
| aa | paint rrect 200x150 linear | canvas | 3.14 ms |  |  | 18.4 KB |  | 1591 B |  |
| aa | paint rrect 200x150 radial | canvas | 4.88 ms |  |  | 18.4 KB |  | 1615 B |  |
| aa | paint rrect 200x150 texture | canvas | 4.06 ms |  |  | 17.3 KB |  | 1511 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 4.88 ms |  |  | 18.4 KB |  | 1615 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 7.51 ms |  |  | 17.3 KB |  | 1671 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 3.34 ms |  |  | 18.4 KB |  | 1591 B |  |
| aa | paint circle r100 linear alpha | canvas | 4.67 ms |  |  | 26.3 KB |  | 1583 B |  |
| aa | paint rrect 24x24 linear | canvas | 161.2 us |  |  | 12.4 KB |  | 1483 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.62 ms |  |  | 43.1 KB |  | 1575 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 7.12 ms |  |  | 13.1 KB |  | 1623 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 62.70 ms | 18.60 ms | 3.37x | 0 B | 4096 B | 343 B | 1791 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 165.63 ms | 62.90 ms | 2.63x | 0 B | 4096 B | 647 B | 1831 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 7.26 ms | 3.04 ms | 2.39x | 0 B | 4096 B | 215 B | 1679 B |
| aa | filled path heart 2 cubics | canvas | 542.2 us |  |  | 25.1 KB |  | 1311 B |  |
| aa | filled path circle r100 2 arcs | canvas | 664.8 us |  |  | 25.2 KB |  | 1311 B |  |
| aa | filled path cloud 7 quads | canvas | 404.2 us |  |  | 25.3 KB |  | 1303 B |  |
| aa | filled polygon star 10pt | aa |  | 565.4 us |  |  | 4096 B |  | 727 B |
| aa | filled polygon star 10pt | aa+cache |  | 562.6 us |  |  | 12.7 KB |  | 631 B |
| aa | filled polygon star 10pt evenodd | aa |  | 585.3 us |  |  | 4096 B |  | 711 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 583.4 us |  |  | 12.7 KB |  | 631 B |
| aa | paint rrect 200x150 linear | aa |  | 2.20 ms |  |  | 5120 B |  | 1551 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 2.19 ms |  |  | 11.2 KB |  | 1387 B |
| aa | paint rrect 200x150 radial | aa |  | 4.18 ms |  |  | 5120 B |  | 1471 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 4.18 ms |  |  | 11.2 KB |  | 1423 B |
| aa | paint rrect 200x150 texture | aa |  | 3.15 ms |  |  | 4096 B |  | 1167 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 3.14 ms |  |  | 9912 B |  | 1047 B |
| aa | paint rrect 200x150 radial focal | aa |  | 6.77 ms |  |  | 5120 B |  | 1471 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 6.77 ms |  |  | 11.2 KB |  | 1423 B |
| aa | paint rrect 200x150 conic | aa |  | 4.52 ms |  |  | 5120 B |  | 1319 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 4.52 ms |  |  | 11.2 KB |  | 1271 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 22.14 ms |  |  | 4096 B |  | 1407 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 22.14 ms |  |  | 9912 B |  | 1359 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 3.79 ms |  |  | 4096 B |  | 1295 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 3.79 ms |  |  | 9912 B |  | 1247 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 2.33 ms |  |  | 5120 B |  | 1503 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 2.33 ms |  |  | 11.2 KB |  | 1503 B |
| aa | paint circle r100 linear alpha | aa |  | 3.44 ms |  |  | 5376 B |  | 1231 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 3.44 ms |  |  | 13.7 KB |  | 1183 B |
| aa | paint rrect 24x24 linear | aa |  | 159.4 us |  |  | 1536 B |  | 1447 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 157.5 us |  |  | 1536 B |  | 1399 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 1.17 ms |  |  | 5120 B |  | 1203 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 1.16 ms |  |  | 35.2 KB |  | 1263 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 3.04 ms |  |  | 9336 B |  | 1631 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 62.90 ms |  |  | 9336 B |  | 1783 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 18.60 ms |  |  | 9336 B |  | 1743 B |
| aa | stroke circle r100 w3 | aa |  | 606.2 us |  |  | 4096 B |  | 687 B |
| aa | stroke circle r100 w3 | aa+cache |  | 604.6 us |  |  | 26.9 KB |  | 639 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 23.08 ms |  |  | 4096 B |  | 1207 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 5.64 ms |  |  | 173.5 KB |  | 923 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 2.18 ms |  |  | 4096 B |  | 1723 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 682.9 us |  |  | 25.5 KB |  | 1451 B |
| aa | filled path heart 2 cubics | aa |  | 446.6 us |  |  | 4096 B |  | 1015 B |
| aa | filled path heart 2 cubics | aa+cache |  | 444.6 us |  |  | 14.0 KB |  | 967 B |
| aa | filled path circle r100 2 arcs | aa |  | 595.1 us |  |  | 4096 B |  | 1079 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 593.3 us |  |  | 12.2 KB |  | 1015 B |
| aa | filled path cloud 7 quads | aa |  | 325.7 us |  |  | 4096 B |  | 1055 B |
| aa | filled path cloud 7 quads | aa+cache |  | 322.8 us |  |  | 10.9 KB |  | 1007 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 770.0 us |  |  | 12.7 KB |  | 703 B |
| aa | filled circle r100 alpha | aa+cache |  | 1.01 ms |  |  | 11.7 KB |  | 703 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 441.6 us |  |  | 14.0 KB |  | 991 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 576.0 us |  |  | 12.2 KB |  | 655 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 452.8 us |  |  | 20.6 KB |  | 999 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 589.4 us |  |  | 12.8 KB |  | 727 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 617.8 us |  |  | 13.4 KB |  | 767 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 622.3 us |  |  | 13.5 KB |  | 735 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 423.0 us |  |  | 18.5 KB |  | 1071 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.16 ms | 2.16 ms | 499.7 us | 336.9 us | 335.3 us | 6.42x | 6.45x | 1.49x |
| line w5 290x190 | 2.29 ms | 2.29 ms | 585.8 us | 514.4 us | 512.6 us | 4.45x | 4.46x | 1.14x |
| line w3 short 20x6 | 21.6 us | 20.9 us | 55.3 us | 33.5 us | 32.9 us | 0.64x | 0.64x | 1.68x |
| polyline 32pt w3 round | 3.55 ms | 3.55 ms | 16.86 ms | 5.70 ms | 2.56 ms | 0.62x | 1.38x | 6.58x |
| graph 101pt w4 bevel alpha | 2.90 ms | 2.90 ms | 2.15 ms | 1.74 ms | 856.6 us | 1.66x | 3.39x | 2.51x |
| graph tail 5pt clipped | 60.1 us | 59.6 us | 72.5 us | 47.9 us | 47.4 us | 1.25x | 1.26x | 1.53x |
| polygon star w2 miter | 1.28 ms | 1.28 ms | 1.79 ms | 650.2 us | 648.0 us | 1.96x | 1.97x | 2.77x |
| filled rrect 24x24 r6 | 51.5 us | 51.0 us | 47.5 us | 53.3 us | 52.8 us | 0.97x | 0.97x | 0.90x |
| filled rrect 200x150 r24 | 772.1 us | 771.6 us | 274.4 us | 336.1 us | 335.0 us | 2.30x | 2.30x | 0.82x |
| rrect stroke 200x150 r24 w3 | 2.86 ms | 2.86 ms | 569.3 us | 353.5 us | 351.7 us | 8.09x | 8.13x | 1.62x |
| filled circle r8 | 28.0 us | 27.5 us | 53.8 us | 44.0 us | 43.4 us | 0.64x | 0.63x | 1.24x |
| filled circle r100 | 1.57 ms | 1.57 ms | 653.2 us | 568.8 us | 567.8 us | 2.75x | 2.76x | 1.15x |
| filled arc 270deg r60 | 1.08 ms | 1.08 ms | 279.4 us | 290.8 us | 289.5 us | 3.72x | 3.74x | 0.97x |
| arc 270deg r60 w4 | 890.6 us | 890.1 us | 712.5 us | 328.8 us | 327.2 us | 2.71x | 2.72x | 2.18x |
| filled polygon star 10pt |  |  | 755.8 us | 565.4 us | 562.6 us |  |  | 1.34x |
| filled polygon star 10pt evenodd |  |  | 763.8 us | 585.3 us | 583.4 us |  |  | 1.31x |
| paint rrect 200x150 linear |  |  | 3.14 ms | 2.20 ms | 2.19 ms |  |  | 1.43x |
| paint rrect 200x150 radial |  |  | 4.88 ms | 4.18 ms | 4.18 ms |  |  | 1.17x |
| paint rrect 200x150 texture |  |  | 4.06 ms | 3.15 ms | 3.14 ms |  |  | 1.29x |
| paint rrect 200x150 radial focal |  |  | 4.88 ms | 6.77 ms | 6.77 ms |  |  | 0.72x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 7.51 ms | 3.79 ms | 3.79 ms |  |  | 1.98x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 3.34 ms | 2.33 ms | 2.33 ms |  |  | 1.43x |
| paint circle r100 linear alpha |  |  | 4.67 ms | 3.44 ms | 3.44 ms |  |  | 1.36x |
| paint rrect 24x24 linear |  |  | 161.2 us | 159.4 us | 157.5 us |  |  | 1.02x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.62 ms | 1.17 ms | 1.16 ms |  |  | 1.39x |
| paint stretch 32x32 to 200x150 nearest | 7.26 ms |  | 7.12 ms | 3.04 ms | 3.04 ms | 2.39x |  | 2.34x |
| paint stretch 32x32 to 200x150 bilinear | 62.70 ms |  |  | 18.60 ms | 18.60 ms | 3.37x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 165.63 ms |  |  | 62.90 ms | 62.90 ms | 2.63x |  |  |
| filled path heart 2 cubics |  |  | 542.2 us | 446.6 us | 444.6 us |  |  | 1.22x |
| filled path circle r100 2 arcs |  |  | 664.8 us | 595.1 us | 593.3 us |  |  | 1.12x |
| filled path cloud 7 quads |  |  | 404.2 us | 325.7 us | 322.8 us |  |  | 1.25x |
| paint rrect 200x150 conic |  |  |  | 4.52 ms | 4.52 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 22.14 ms | 22.14 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 606.2 us | 604.6 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 23.08 ms | 5.64 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 2.18 ms | 682.9 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 770.0 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 1.01 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 441.6 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 576.0 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 452.8 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 589.4 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 617.8 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 622.3 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 423.0 us |  |  |  |

