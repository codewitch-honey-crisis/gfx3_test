## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x | 0 B | 0 B | 79 B | 0 B |
| sram | line vertical 40 |  | 4031 ns | 3042 ns | 1.33x | 0 B | 0 B | 111 B | 39 B |
| sram | line diagonal 300x40 |  | 70.5 us | 49.4 us | 1.43x | 0 B | 0 B | 111 B | 39 B |
| sram | rectangle 200x40 |  | 13.0 us | 8262 ns | 1.57x | 0 B | 0 B | 111 B | 39 B |
| sram | filled rectangle 200x40 |  | 38.5 us | 38.6 us | 1.00x | 0 B | 0 B | 0 B | 51 B |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x | 0 B | 0 B | 287 B | 271 B |
| sram | ellipse 120x40 |  | 109.2 us | 67.4 us | 1.62x | 0 B | 0 B | 99 B | 72 B |
| sram | filled ellipse 120x40 |  | 89.3 us | 61.1 us | 1.46x | 0 B | 0 B | 239 B | 151 B |
| sram | filled ellipse 120x40 alpha |  | 564.1 us | 369.8 us | 1.53x | 0 B | 0 B | 527 B | 383 B |
| sram | rounded rectangle 200x40 r20x4 |  | 93.2 us | 20.6 us | 4.52x | 0 B | 0 B | 164 B | 167 B |
| sram | filled rounded rect 200x40 r20x4 |  | 99.4 us | 62.0 us | 1.60x | 0 B | 0 B | 367 B | 167 B |
| sram | arc quarter 60x20 |  | 54.9 us | 32.0 us | 1.71x | 0 B | 0 B | 131 B | 359 B |
| sram | filled arc quarter 60x20 |  | 49.1 us | 30.2 us | 1.62x | 0 B | 0 B | 271 B | 359 B |
| sram | polygon star 10pt small |  | 88.7 us | 45.4 us | 1.95x | 0 B | 0 B | 111 B | 103 B |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 123.5 us | 1.87x | 0 B | 0 B | 79 B | 223 B |
| sram | aa line w1 300x40 | aa | 2.92 ms | 866.0 us | 3.37x | 308 B | 0 B | 451 B | 1599 B |
| sram | aa line w1 300x40 | aa+cache | 2.90 ms | 467.3 us | 6.21x | 308 B | 8192 B | 451 B | 1499 B |
| sram | aa line w3 short 20x6 | aa | 127.5 us | 98.5 us | 1.30x | 28 B | 0 B | 451 B | 1631 B |
| sram | aa line w3 short 20x6 | aa+cache | 115.0 us | 98.4 us | 1.17x | 28 B | 512 B | 451 B | 1631 B |
| sram | aa polyline 32pt w3 round | aa | 5.09 ms | 21.84 ms | 0.23x | 1332 B | 0 B | 531 B | 1855 B |
| sram | aa polyline 32pt w3 round | aa+cache | 5.07 ms | 3.37 ms | 1.51x | 1332 B | 8192 B | 531 B | 1743 B |
| sram | aa polygon star small w2 miter | aa | 1.25 ms | 1.17 ms | 1.07x | 3700 B | 0 B | 543 B | 1775 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.24 ms | 491.4 us | 2.53x | 3700 B | 8192 B | 499 B | 1667 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.13 ms | 729.2 us | 8.41x | 204 B | 0 B | 387 B | 1871 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.12 ms | 389.3 us | 15.72x | 204 B | 8192 B | 399 B | 1803 B |
| sram | aa arc 270deg r20 w4 | aa | 1.24 ms | 1.11 ms | 1.11x | 44 B | 0 B | 467 B | 1871 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.22 ms | 411.1 us | 2.97x | 44 B | 8192 B | 467 B | 1771 B |
| sram | aa filled circle r8 | aa | 181.9 us | 129.1 us | 1.41x | 20 B | 0 B | 435 B | 1415 B |
| sram | aa filled circle r8 | aa+cache | 169.4 us | 129.0 us | 1.31x | 20 B | 512 B | 435 B | 1415 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.41 ms | 303.7 us | 7.92x | 204 B | 0 B | 403 B | 1551 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.39 ms | 278.5 us | 8.59x | 204 B | 6640 B | 403 B | 1511 B |
| sram | ega 4bpp point x1000 |  | 4.18 ms | 4.38 ms | 0.95x | 0 B | 0 B | 175 B | 64 B |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 148.9 us | 6.55x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 338.1 us | 179.3 us | 1.89x | 0 B | 0 B | 319 B | 203 B |
| sram | 1bpp point x1000 |  | 377.0 us | 305.7 us | 1.23x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 0 B |
| sram | copy 888 to 565 64x40 |  | 1.55 ms | 279.8 us | 5.55x | 0 B | 0 B | 271 B | 0 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 506.5 us | 468.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 78.4 us | 72.2 us | 1.09x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 497.5 us | 306.8 us | 1.62x | 80 B | 0 B | 419 B | 1187 B |
| sram | text fon label | cached | 209.9 us | 227.9 us | 0.92x | 6212 B | 6985 B | 579 B | 1823 B |
| sram | text vlw label |  | 4.41 ms | 640.8 us | 6.88x | 120 B | 0 B | 623 B | 1064 B |
| sram | text vlw label | cached | 289.8 us | 287.2 us | 1.01x | 6232 B | 7731 B | 815 B | 1539 B |
| sram | text fon 3 lines |  | 3.95 ms | 2.43 ms | 1.62x | 80 B | 0 B | 340 B | 1311 B |
| sram | text fon 3 lines | cached | 1.71 ms | 1.81 ms | 0.95x | 17.2 KB | 7840 B | 623 B | 1619 B |
| sram | text vlw 3 lines |  | 43.92 ms | 5.45 ms | 8.06x | 120 B | 0 B | 623 B | 1343 B |
| sram | text vlw 3 lines | cached | 2.27 ms | 2.15 ms | 1.06x | 17.4 KB | 10010 B | 815 B | 1539 B |
| sram | text ttf label |  | 116.84 ms | 6.00 ms | 19.48x | 3488 B | 0 B | 1503 B | 3359 B |
| sram | text ttf label | cached | 332.1 us | 315.1 us | 1.05x | 9020 B | 7830 B | 1583 B | 3919 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.12 ms |  |  | 0 B |  | 1743 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 1.44 ms |  |  | 744 B |  | 1583 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 1.93 ms |  |  | 0 B |  | 3039 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 1.52 ms |  |  | 6528 B |  | 2943 B |
| draw | point x1000 |  | 318.4 us | 234.7 us | 1.36x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 2715 ns | 2023 ns | 1.34x | 0 B | 0 B | 111 B | 39 B |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x | 0 B | 0 B | 32 B | 39 B |
| draw | line diagonal 290x190 |  | 223.1 us | 120.0 us | 1.86x | 0 B | 0 B | 32 B | 39 B |
| draw | line short 20x6 |  | 9988 ns | 6092 ns | 1.64x | 0 B | 0 B | 111 B | 0 B |
| draw | line mostly offscreen |  | 249.3 us | 133.6 us | 1.87x | 0 B | 0 B | 32 B | 39 B |
| draw | rectangle 200x150 |  | 29.6 us | 21.2 us | 1.40x | 0 B | 0 B | 111 B | 0 B |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x | 0 B | 0 B | 0 B | 51 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1194 ns | 1240 ns | 0.96x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 320x240 |  | 348.3 us | 322.4 us | 1.08x | 0 B | 0 B | 0 B | 51 B |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x | 0 B | 0 B | 287 B | 271 B |
| draw | ellipse 200x150 |  | 217.6 us | 230.4 us | 0.94x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 200x150 |  | 346.3 us | 257.4 us | 1.35x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 16x16 |  | 27.0 us | 17.4 us | 1.55x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 200x150 clipped |  | 226.4 us | 114.1 us | 1.98x | 0 B | 0 B | 176 B | 103 B |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x | 0 B | 0 B | 527 B | 304 B |
| draw | rounded rectangle 200x150 r24x18 |  | 127.8 us | 69.7 us | 1.83x | 0 B | 0 B | 243 B | 88 B |
| draw | filled rounded rect 200x150 r24x18 |  | 294.0 us | 231.2 us | 1.27x | 0 B | 0 B | 367 B | 88 B |
| draw | arc quarter 100x75 |  | 94.0 us | 101.3 us | 0.93x | 0 B | 0 B | 131 B | 359 B |
| draw | filled arc quarter 100x75 |  | 162.7 us | 111.1 us | 1.46x | 0 B | 0 B | 192 B | 280 B |
| draw | polygon star 10pt |  | 390.9 us | 213.3 us | 1.83x | 0 B | 0 B | 111 B | 24 B |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 656.1 us | 1.82x | 0 B | 0 B | 287 B | 367 B |
| draw | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 79 B |
| draw | copy 888 to 565 64x40 |  | 1.55 ms | 279.8 us | 5.55x | 0 B | 0 B | 271 B | 0 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 506.6 us | 468.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 387.8 us | 353.5 us | 1.10x | 0 B | 0 B | 151 B | 0 B |
| text | text fon label |  | 497.5 us | 306.8 us | 1.62x | 80 B | 0 B | 419 B | 1187 B |
| text | text fon label | cached | 209.9 us | 228.0 us | 0.92x | 6212 B | 6985 B | 687 B | 1743 B |
| text | text vlw label |  | 4.41 ms | 640.8 us | 6.89x | 120 B | 0 B | 463 B | 1199 B |
| text | text vlw label | cached | 289.8 us | 287.1 us | 1.01x | 6232 B | 7731 B | 579 B | 1539 B |
| text | text fon paragraph |  | 12.04 ms | 7.43 ms | 1.62x | 80 B | 0 B | 623 B | 1152 B |
| text | text fon paragraph | cached | 5.29 ms | 5.53 ms | 0.96x | 24.4 KB | 9010 B | 767 B | 1619 B |
| text | text vlw paragraph |  | 122.70 ms | 16.52 ms | 7.43x | 168 B | 0 B | 623 B | 1264 B |
| text | text vlw paragraph | cached | 7.27 ms | 6.57 ms | 1.11x | 24.8 KB | 12.7 KB | 815 B | 1539 B |
| text | text fon paragraph alpha |  | 12.96 ms | 10.24 ms | 1.27x | 80 B | 0 B | 623 B | 1471 B |
| text | text fon paragraph alpha | cached | 6.21 ms | 8.32 ms | 0.75x | 24.4 KB | 9010 B | 815 B | 1743 B |
| text | text vlw paragraph alpha |  | 123.49 ms | 17.71 ms | 6.97x | 168 B | 0 B | 623 B | 1455 B |
| text | text vlw paragraph alpha | cached | 8.07 ms | 7.72 ms | 1.05x | 24.8 KB | 12.7 KB | 623 B | 1635 B |
| text | text vlw paragraph clipped 100x60 |  | 117.37 ms | 10.01 ms | 11.73x | 168 B | 0 B | 623 B | 1199 B |
| text | text vlw paragraph clipped 100x60 | cached | 1.92 ms | 1.98 ms | 0.97x | 24.8 KB | 9611 B | 815 B | 1539 B |
| text | text ttf label |  | 116.85 ms | 6.00 ms | 19.48x | 3488 B | 0 B | 1347 B | 3359 B |
| text | text ttf label | cached | 332.1 us | 315.1 us | 1.05x | 9020 B | 7830 B | 1347 B | 3791 B |
| text | text otf label |  | 8.08 ms | 7.66 ms | 1.05x | 3508 B | 0 B | 1347 B | 2895 B |
| text | text otf label | cached | 329.1 us | 322.4 us | 1.02x | 9036 B | 12.6 KB | 1347 B | 3375 B |
| text | text ttf paragraph |  | 3237.73 ms | 104.32 ms | 31.04x | 3740 B | 0 B | 1583 B | 3359 B |
| text | text ttf paragraph | cached | 7.02 ms | 5.70 ms | 1.23x | 28.1 KB | 13.1 KB | 1347 B | 3791 B |
| text | text otf paragraph |  | 176.53 ms | 160.30 ms | 1.10x | 4264 B | 0 B | 1583 B | 2943 B |
| text | text otf paragraph | cached | 7.59 ms | 10.29 ms | 0.74x | 28.0 KB | 18.0 KB | 1375 B | 3375 B |
| image | photo jpg 320x240 |  | 57.93 ms | 59.13 ms | 0.98x | 5548 B | 8372 B | 703 B | 1359 B |
| image | photo jpg at 1/2 |  | 54.42 ms | 28.44 ms | 1.91x | 5548 B | 7220 B | 624 B | 1359 B |
| image | photo jpg at 1/8 |  | 12.93 ms | 7.94 ms | 1.63x | 5548 B | 6860 B | 511 B | 991 B |
| image | photo jpg clipped to 100x60 |  | 45.01 ms | 10.26 ms | 4.39x | 5548 B | 8372 B | 703 B | 1311 B |
| image | photo jpg in 5 strips |  | 232.08 ms | 69.09 ms | 3.36x | 5548 B | 8372 B | 735 B | 1343 B |
| image | photo png 320x240 |  | 310.32 ms | 49.21 ms | 6.31x | 43.9 KB | 37.6 KB | 927 B | 1135 B |
| image | photo png clipped to 100x60 |  | 240.63 ms | 27.76 ms | 8.67x | 43.9 KB | 37.6 KB | 927 B | 855 B |
| image | sprite png 64x64 alpha |  | 18.49 ms | 3.39 ms | 5.45x | 43.3 KB | 36.2 KB | 927 B | 840 B |
| image | photo jpg dimensions |  | 41.3 us | 15.7 us | 2.64x | 5548 B | 0 B | 259 B | 99 B |
| image | photo png dimensions |  | 2836 ns | 13.3 us | 0.21x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 39.84 ms |  |  | 13.1 KB |  | 1359 B |
| image | photo png at 0.4 |  |  | 64.77 ms |  |  | 39.9 KB |  | 912 B |
| image | photo jpg turned 90 |  |  | 45.65 ms |  |  | 8372 B |  | 1280 B |
| image | photo png turned 90 |  |  | 69.46 ms |  |  | 37.6 KB |  | 919 B |
| image | photo jpg fit to 200x200 |  |  | 92.08 ms |  |  | 26.7 KB |  | 2223 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 92.07 ms |  |  | 26.7 KB |  | 2223 B |
| image | photo png fit to 200x200 |  |  | 82.08 ms |  |  | 41.1 KB |  | 1999 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 28.51 ms |  |  | 7220 B |  | 2223 B |
| image | photo jpg rotated 10deg |  |  | 331.49 ms |  |  | 26.8 KB |  | 3039 B |
| image | photo jpg rotated 10deg nearest |  |  | 137.85 ms |  |  | 24.9 KB |  | 2911 B |
| image | photo jpg in an ellipse |  |  | 80.22 ms |  |  | 48.5 KB |  | 3119 B |
| image | photo jpg dithered bayer |  |  | 112.13 ms |  |  | 36.7 KB |  | 3519 B |
| image | photo jpg either kind |  |  | 59.13 ms |  |  | 8372 B |  | 1423 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 88.63 ms | 52.59 ms | 1.69x | 3956 B | 11.6 KB | 355 B | 2495 B |
| dither | photo 160x120 to ega nearest |  |  | 40.98 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 99.96 ms |  |  | 17.9 KB |  | 2463 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 21.23 ms |  |  | 9328 B |  | 2255 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 19.14 ms |  |  | 7536 B |  | 2207 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 14.76 ms |  |  | 7536 B |  | 2191 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 12.80 ms |  |  | 11.2 KB |  | 2303 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 19.09 ms |  |  | 12.2 KB |  | 2639 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 25.89 ms |  |  | 12.2 KB |  | 2639 B |
| dither | linear rrect 200x150 ega bayer |  |  | 54.95 ms |  |  | 22.2 KB |  | 2863 B |
| dither | color rrect 200x150 ega bayer |  |  | 22.90 ms |  |  | 9912 B |  | 2111 B |
| fmt | 1bpp filled rectangle 200x150 |  | 66.6 us | 64.6 us | 1.03x | 0 B | 0 B | 0 B | 0 B |
| fmt | 1bpp filled ellipse 200x150 |  | 301.2 us | 228.1 us | 1.32x | 0 B | 0 B | 267 B | 67 B |
| fmt | 1bpp text fon paragraph |  | 20.53 ms | 9.66 ms | 2.12x | 80 B | 0 B | 511 B | 1407 B |
| fmt | 1bpp line diagonal 290x190 |  | 246.5 us | 163.1 us | 1.51x | 0 B | 0 B | 123 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 6.60 ms | 338.6 us | 19.50x | 0 B | 0 B | 159 B | 191 B |
| fmt | rgb888 filled ellipse 200x150 |  | 4.82 ms | 459.6 us | 10.49x | 0 B | 0 B | 463 B | 131 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 265.9 us | 90.1 us | 2.95x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 633.1 us | 363.0 us | 1.74x | 0 B | 0 B | 79 B | 0 B |
| pixel | bitmap fill 320x240 |  | 677.3 us | 322.0 us | 2.10x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 253.3 us | 256.3 us | 0.99x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 116.63 ms |  |  | 0 B |  | 3231 B |
| gfx3 | text ttf outlines | cached |  | 81.02 ms |  |  | 1044 B |  | 2863 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 125.30 ms |  |  | 1184 B |  | 3123 B |
| gfx3 | text ttf text_edges | cached |  | 231.61 ms |  |  | 32.0 KB |  | 3103 B |
| gfx3 | text ttf text_edges flattened | cached |  | 78.68 ms |  |  | 32.0 KB |  | 1471 B |
| gfx3 | text fon paragraph no wrap |  |  | 6.20 ms |  |  | 0 B |  | 1168 B |
| gfx3 | text fon paragraph no wrap | cached |  | 5.00 ms |  |  | 9010 B |  | 1635 B |
| gfx3 | text vlw wrapped at words |  |  | 16.99 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped at words | cached |  | 6.62 ms |  |  | 12.7 KB |  | 1759 B |
| gfx3 | text vlw wrapped centered |  |  | 21.83 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped centered | cached |  | 7.17 ms |  |  | 12.7 KB |  | 1743 B |
| gfx3 | text vlw wrapped r90 |  |  | 17.80 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped r90 | cached |  | 5.86 ms |  |  | 12.7 KB |  | 1683 B |
| gfx3 | text fon resized 13 to 18 |  |  | 108.46 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 10.75 ms |  |  | 17.7 KB |  | 1699 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 41.77 ms |  |  | 0 B |  | 1407 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 5.82 ms |  |  | 11.1 KB |  | 1663 B |
| gfx3 | text vlw gradient |  |  | 43.57 ms |  |  | 0 B |  | 1935 B |
| gfx3 | text vlw gradient | cached |  | 46.40 ms |  |  | 13.2 KB |  | 1935 B |
| gfx3 | arc 270deg 200x150 |  |  | 234.7 us |  |  | 0 B |  | 280 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 249.4 us |  |  | 0 B |  | 359 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 145.6 us |  |  | 0 B |  | 375 B |
| gfx3 | polyline zigzag 32pt |  |  | 664.1 us |  |  | 0 B |  | 335 B |
| gfx3 | polygon star 10pt alpha |  |  | 424.0 us |  |  | 0 B |  | 207 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 656.1 us |  |  | 0 B |  | 367 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 293.0 us |  |  | 0 B |  | 147 B |
| gfx3 | math isqrt x1024 |  |  | 726.5 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 111.6 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 592.8 us |  |  | 0 B |  | 79 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 72.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 710.5 us |  |  | 0 B |  | 95 B |
| gfx3 | math sin_deg x1024 |  |  | 148.6 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.1 us |  |  | 0 B |  | 272 B |
| shadow | button 120x40 r8 b16 | aa |  | 3.24 ms |  |  | 0 B |  | 1743 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 2.67 ms |  |  | 696 B |  | 1567 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 4.38 ms |  |  | 0 B |  | 3247 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 3.39 ms |  |  | 12.5 KB |  | 2623 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 2.26 ms |  |  | 0 B |  | 2991 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 1.72 ms |  |  | 6864 B |  | 2943 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 6.91 ms |  |  | 0 B |  | 3224 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.52 ms |  |  | 22.8 KB |  | 2719 B |
| shadow | card 240x160 r12 b8 | aa |  | 4.44 ms |  |  | 0 B |  | 1743 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 3.27 ms |  |  | 1120 B |  | 1679 B |
| shadow | card 240x160 r12 b24 | aa |  | 8.80 ms |  |  | 0 B |  | 1743 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 7.69 ms |  |  | 1000 B |  | 1679 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 8.95 ms |  |  | 0 B |  | 1711 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 7.94 ms |  |  | 1000 B |  | 1775 B |
| shadow | ellipse 120x120 b16 | aa |  | 8.84 ms |  |  | 0 B |  | 1791 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 9.82 ms |  |  | 528 B |  | 1791 B |
| shadow | path heart 2 cubics b16 | aa |  | 142.30 ms |  |  | 0 B |  | 3359 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 13.85 ms |  |  | 53.1 KB |  | 2815 B |
| aa | line w1 290x190 | aa | 12.37 ms | 1.36 ms | 9.08x | 308 B | 0 B | 451 B | 1759 B |
| aa | line w1 290x190 | aa+cache | 12.36 ms | 1.09 ms | 11.31x | 308 B | 13.4 KB | 451 B | 1647 B |
| aa | line w1 290x190 | canvas | 2.08 ms |  |  | 25.1 KB |  | 1167 B |  |
| aa | line w5 290x190 | aa | 13.01 ms | 1.70 ms | 7.65x | 308 B | 0 B | 451 B | 1759 B |
| aa | line w5 290x190 | aa+cache | 13.00 ms | 1.48 ms | 8.77x | 308 B | 15.1 KB | 451 B | 1499 B |
| aa | line w5 290x190 | canvas | 2.65 ms |  |  | 41.1 KB |  | 1279 B |  |
| aa | line w3 short 20x6 | aa | 127.5 us | 98.4 us | 1.30x | 28 B | 0 B | 372 B | 1631 B |
| aa | line w3 short 20x6 | aa+cache | 115.0 us | 98.3 us | 1.17x | 28 B | 512 B | 451 B | 1631 B |
| aa | line w3 short 20x6 | canvas | 393.4 us |  |  | 10.2 KB |  | 1383 B |  |
| aa | polyline 32pt w3 round | aa | 13.68 ms | 53.38 ms | 0.26x | 1332 B | 0 B | 531 B | 1823 B |
| aa | polyline 32pt w3 round | aa+cache | 13.67 ms | 9.08 ms | 1.51x | 1332 B | 117.0 KB | 531 B | 1967 B |
| aa | polyline 32pt w3 round | canvas | 79.54 ms |  |  | 267.7 KB |  | 1487 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.70 ms | 15.47 ms | 0.82x | 4980 B | 0 B | 575 B | 1855 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.69 ms | 2.94 ms | 4.32x | 4980 B | 100.4 KB | 607 B | 1695 B |
| aa | graph 101pt w4 bevel alpha | canvas | 8.74 ms |  |  | 45.5 KB |  | 1215 B |  |
| aa | graph tail 5pt clipped | aa | 233.9 us | 146.0 us | 1.60x | 3444 B | 0 B | 531 B | 1695 B |
| aa | graph tail 5pt clipped | aa+cache | 221.9 us | 151.7 us | 1.46x | 3444 B | 512 B | 531 B | 1567 B |
| aa | graph tail 5pt clipped | canvas | 460.4 us |  |  | 11.3 KB |  | 1139 B |  |
| aa | polygon star w2 miter | aa | 5.41 ms | 5.17 ms | 1.05x | 4340 B | 0 B | 499 B | 1775 B |
| aa | polygon star w2 miter | aa+cache | 5.40 ms | 2.17 ms | 2.49x | 4340 B | 33.9 KB | 499 B | 1839 B |
| aa | polygon star w2 miter | canvas | 8.65 ms |  |  | 73.4 KB |  | 1343 B |  |
| aa | filled rrect 24x24 r6 | aa | 482.5 us | 137.0 us | 3.52x | 28 B | 0 B | 324 B | 1511 B |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 136.9 us | 3.43x | 28 B | 512 B | 403 B | 1511 B |
| aa | filled rrect 24x24 r6 | canvas | 293.9 us |  |  | 11.5 KB |  | 1399 B |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 1.16 ms | 5.99x | 204 B | 0 B | 639 B | 1471 B |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 852.7 us | 8.17x | 204 B | 9912 B | 403 B | 1511 B |
| aa | filled rrect 200x150 r24 | canvas | 6.47 ms |  |  | 17.6 KB |  | 1320 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 20.98 ms | 3.00 ms | 6.99x | 204 B | 0 B | 511 B | 1999 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 20.97 ms | 1.17 ms | 17.98x | 204 B | 26.8 KB | 399 B | 1803 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.92 ms |  |  | 26.2 KB |  | 1399 B |  |
| aa | filled circle r8 | aa | 181.9 us | 129.2 us | 1.41x | 20 B | 0 B | 435 B | 1415 B |
| aa | filled circle r8 | aa+cache | 169.4 us | 138.4 us | 1.22x | 20 B | 512 B | 435 B | 1519 B |
| aa | filled circle r8 | canvas | 247.2 us |  |  | 11.5 KB |  | 1383 B |  |
| aa | filled circle r100 | aa | 8.18 ms | 3.02 ms | 2.71x | 204 B | 0 B | 435 B | 1519 B |
| aa | filled circle r100 | aa+cache | 8.16 ms | 1.54 ms | 5.29x | 204 B | 11.7 KB | 435 B | 1423 B |
| aa | filled circle r100 | canvas | 8.08 ms |  |  | 25.3 KB |  | 1383 B |  |
| aa | filled arc 270deg r60 | aa | 6.53 ms | 1.68 ms | 3.89x | 124 B | 0 B | 435 B | 1335 B |
| aa | filled arc 270deg r60 | aa+cache | 6.52 ms | 790.9 us | 8.24x | 124 B | 10.3 KB | 435 B | 1431 B |
| aa | filled arc 270deg r60 | canvas | 2.61 ms |  |  | 17.6 KB |  | 1399 B |  |
| aa | arc 270deg r60 w4 | aa | 5.60 ms | 4.46 ms | 1.25x | 124 B | 0 B | 388 B | 1967 B |
| aa | arc 270deg r60 w4 | aa+cache | 5.58 ms | 1.05 ms | 5.30x | 124 B | 19.7 KB | 467 B | 1935 B |
| aa | arc 270deg r60 w4 | canvas | 3.27 ms |  |  | 25.8 KB |  | 1519 B |  |
| aa | filled polygon star 10pt | canvas | 5.46 ms |  |  | 41.3 KB |  | 1311 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.47 ms |  |  | 41.3 KB |  | 1311 B |  |
| aa | paint rrect 200x150 linear | canvas | 15.01 ms |  |  | 18.7 KB |  | 1823 B |  |
| aa | paint rrect 200x150 radial | canvas | 26.41 ms |  |  | 18.7 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture | canvas | 18.10 ms |  |  | 17.7 KB |  | 1680 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 26.43 ms |  |  | 18.7 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 28.69 ms |  |  | 17.7 KB |  | 1903 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 16.25 ms |  |  | 18.8 KB |  | 1823 B |  |
| aa | paint circle r100 linear alpha | canvas | 21.55 ms |  |  | 26.5 KB |  | 1823 B |  |
| aa | paint rrect 24x24 linear | canvas | 811.2 us |  |  | 12.6 KB |  | 1611 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 7.06 ms |  |  | 43.3 KB |  | 1807 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 28.35 ms |  |  | 13.4 KB |  | 1871 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1149.50 ms | 67.58 ms | 17.01x | 0 B | 0 B | 543 B | 2480 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1543.05 ms | 221.82 ms | 6.96x | 0 B | 0 B | 735 B | 2607 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.23 ms | 15.29 ms | 1.98x | 0 B | 0 B | 367 B | 2447 B |
| aa | filled path heart 2 cubics | canvas | 5.04 ms |  |  | 25.2 KB |  | 1423 B |  |
| aa | filled path circle r100 2 arcs | canvas | 8.22 ms |  |  | 25.3 KB |  | 1399 B |  |
| aa | filled path cloud 7 quads | canvas | 4.52 ms |  |  | 25.4 KB |  | 1503 B |  |
| aa | filled polygon star 10pt | aa |  | 2.05 ms |  |  | 0 B |  | 1519 B |
| aa | filled polygon star 10pt | aa+cache |  | 1.56 ms |  |  | 12.7 KB |  | 1415 B |
| aa | filled polygon star 10pt evenodd | aa |  | 2.08 ms |  |  | 0 B |  | 1519 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.60 ms |  |  | 12.7 KB |  | 1415 B |
| aa | paint rrect 200x150 linear | aa |  | 21.62 ms |  |  | 0 B |  | 2287 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.81 ms |  |  | 11.2 KB |  | 2447 B |
| aa | paint rrect 200x150 radial | aa |  | 30.41 ms |  |  | 0 B |  | 2303 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.74 ms |  |  | 11.2 KB |  | 2399 B |
| aa | paint rrect 200x150 texture | aa |  | 15.65 ms |  |  | 0 B |  | 1983 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.35 ms |  |  | 9912 B |  | 2079 B |
| aa | paint rrect 200x150 radial focal | aa |  | 40.49 ms |  |  | 0 B |  | 2303 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 31.35 ms |  |  | 11.2 KB |  | 2399 B |
| aa | paint rrect 200x150 conic | aa |  | 28.25 ms |  |  | 0 B |  | 2127 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 19.09 ms |  |  | 11.2 KB |  | 2223 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.54 ms |  |  | 0 B |  | 2223 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.31 ms |  |  | 9912 B |  | 2319 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.31 ms |  |  | 0 B |  | 2111 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 16.99 ms |  |  | 9912 B |  | 2207 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 22.82 ms |  |  | 0 B |  | 2351 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 13.57 ms |  |  | 11.2 KB |  | 2447 B |
| aa | paint circle r100 linear alpha | aa |  | 28.35 ms |  |  | 0 B |  | 2015 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 17.20 ms |  |  | 13.7 KB |  | 2175 B |
| aa | paint rrect 24x24 linear | aa |  | 802.1 us |  |  | 0 B |  | 2251 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 684.0 us |  |  | 1536 B |  | 2251 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 7.87 ms |  |  | 0 B |  | 2016 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 4.60 ms |  |  | 35.2 KB |  | 2127 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.44 ms |  |  | 9336 B |  | 2543 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 222.00 ms |  |  | 9336 B |  | 2703 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.73 ms |  |  | 9336 B |  | 2655 B |
| aa | stroke circle r100 w3 | aa |  | 7.46 ms |  |  | 0 B |  | 1743 B |
| aa | stroke circle r100 w3 | aa+cache |  | 1.98 ms |  |  | 26.9 KB |  | 1451 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 283.04 ms |  |  | 0 B |  | 2047 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.81 ms |  |  | 173.5 KB |  | 1983 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 8.59 ms |  |  | 0 B |  | 2495 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.38 ms |  |  | 25.5 KB |  | 2383 B |
| aa | filled path heart 2 cubics | aa |  | 3.98 ms |  |  | 0 B |  | 2047 B |
| aa | filled path heart 2 cubics | aa+cache |  | 1.25 ms |  |  | 14.0 KB |  | 1887 B |
| aa | filled path circle r100 2 arcs | aa |  | 3.43 ms |  |  | 0 B |  | 2063 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.78 ms |  |  | 12.2 KB |  | 1903 B |
| aa | filled path cloud 7 quads | aa |  | 1.70 ms |  |  | 0 B |  | 1903 B |
| aa | filled path cloud 7 quads | aa+cache |  | 925.7 us |  |  | 10.9 KB |  | 1783 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.78 ms |  |  | 12.7 KB |  | 1391 B |
| aa | filled circle r100 alpha | aa+cache |  | 4.08 ms |  |  | 11.7 KB |  | 1567 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.26 ms |  |  | 14.0 KB |  | 1935 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.58 ms |  |  | 12.2 KB |  | 1471 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.14 ms |  |  | 20.6 KB |  | 1279 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.64 ms |  |  | 12.8 KB |  | 1463 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.68 ms |  |  | 13.4 KB |  | 1567 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.67 ms |  |  | 13.5 KB |  | 1535 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.21 ms |  |  | 18.5 KB |  | 1311 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.08 ms | 1.36 ms | 1.09 ms | 9.08x | 11.31x | 1.91x |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.65 ms | 1.70 ms | 1.48 ms | 7.65x | 8.77x | 1.79x |
| line w3 short 20x6 | 127.5 us | 115.0 us | 393.4 us | 98.4 us | 98.3 us | 1.30x | 1.17x | 4.00x |
| polyline 32pt w3 round | 13.68 ms | 13.67 ms | 79.54 ms | 53.38 ms | 9.08 ms | 0.26x | 1.51x | 8.76x |
| graph 101pt w4 bevel alpha | 12.70 ms | 12.69 ms | 8.74 ms | 15.47 ms | 2.94 ms | 0.82x | 4.32x | 2.97x |
| graph tail 5pt clipped | 233.9 us | 221.9 us | 460.4 us | 146.0 us | 151.7 us | 1.60x | 1.46x | 3.03x |
| polygon star w2 miter | 5.41 ms | 5.40 ms | 8.65 ms | 5.17 ms | 2.17 ms | 1.05x | 2.49x | 3.99x |
| filled rrect 24x24 r6 | 482.5 us | 470.0 us | 293.9 us | 137.0 us | 136.9 us | 3.52x | 3.43x | 2.15x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.47 ms | 1.16 ms | 852.7 us | 5.99x | 8.17x | 7.59x |
| rrect stroke 200x150 r24 w3 | 20.98 ms | 20.97 ms | 2.92 ms | 3.00 ms | 1.17 ms | 6.99x | 17.98x | 2.50x |
| filled circle r8 | 181.9 us | 169.4 us | 247.2 us | 129.2 us | 138.4 us | 1.41x | 1.22x | 1.79x |
| filled circle r100 | 8.18 ms | 8.16 ms | 8.08 ms | 3.02 ms | 1.54 ms | 2.71x | 5.29x | 5.24x |
| filled arc 270deg r60 | 6.53 ms | 6.52 ms | 2.61 ms | 1.68 ms | 790.9 us | 3.89x | 8.24x | 3.29x |
| arc 270deg r60 w4 | 5.60 ms | 5.58 ms | 3.27 ms | 4.46 ms | 1.05 ms | 1.25x | 5.30x | 3.10x |
| filled polygon star 10pt |  |  | 5.46 ms | 2.05 ms | 1.56 ms |  |  | 3.50x |
| filled polygon star 10pt evenodd |  |  | 5.47 ms | 2.08 ms | 1.60 ms |  |  | 3.42x |
| paint rrect 200x150 linear |  |  | 15.01 ms | 21.62 ms | 12.81 ms |  |  | 1.17x |
| paint rrect 200x150 radial |  |  | 26.41 ms | 30.41 ms | 21.74 ms |  |  | 1.21x |
| paint rrect 200x150 texture |  |  | 18.10 ms | 15.65 ms | 15.35 ms |  |  | 1.18x |
| paint rrect 200x150 radial focal |  |  | 26.43 ms | 40.49 ms | 31.35 ms |  |  | 0.84x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.69 ms | 17.31 ms | 16.99 ms |  |  | 1.69x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.25 ms | 22.82 ms | 13.57 ms |  |  | 1.20x |
| paint circle r100 linear alpha |  |  | 21.55 ms | 28.35 ms | 17.20 ms |  |  | 1.25x |
| paint rrect 24x24 linear |  |  | 811.2 us | 802.1 us | 684.0 us |  |  | 1.19x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.06 ms | 7.87 ms | 4.60 ms |  |  | 1.54x |
| paint stretch 32x32 to 200x150 nearest | 30.23 ms |  | 28.35 ms | 15.29 ms | 15.44 ms | 1.98x |  | 1.84x |
| paint stretch 32x32 to 200x150 bilinear | 1149.50 ms |  |  | 67.58 ms | 67.73 ms | 17.01x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1543.05 ms |  |  | 221.82 ms | 222.00 ms | 6.96x |  |  |
| filled path heart 2 cubics |  |  | 5.04 ms | 3.98 ms | 1.25 ms |  |  | 4.04x |
| filled path circle r100 2 arcs |  |  | 8.22 ms | 3.43 ms | 1.78 ms |  |  | 4.63x |
| filled path cloud 7 quads |  |  | 4.52 ms | 1.70 ms | 925.7 us |  |  | 4.88x |
| paint rrect 200x150 conic |  |  |  | 28.25 ms | 19.09 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.54 ms | 76.31 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 7.46 ms | 1.98 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 283.04 ms | 22.81 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 8.59 ms | 2.38 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.78 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.08 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.26 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.58 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.14 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.64 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.68 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.67 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.21 ms |  |  |  |

