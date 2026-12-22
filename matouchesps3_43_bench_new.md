## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x | 0 B | 0 B | 79 B | 0 B |
| sram | line vertical 40 |  | 4031 ns | 3046 ns | 1.32x | 0 B | 0 B | 111 B | 39 B |
| sram | line diagonal 300x40 |  | 70.5 us | 49.4 us | 1.43x | 0 B | 0 B | 111 B | 39 B |
| sram | rectangle 200x40 |  | 13.0 us | 8265 ns | 1.57x | 0 B | 0 B | 111 B | 39 B |
| sram | filled rectangle 200x40 |  | 38.5 us | 38.6 us | 1.00x | 0 B | 0 B | 0 B | 51 B |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x | 0 B | 0 B | 287 B | 271 B |
| sram | ellipse 120x40 |  | 109.2 us | 67.4 us | 1.62x | 0 B | 0 B | 99 B | 72 B |
| sram | filled ellipse 120x40 |  | 89.3 us | 61.1 us | 1.46x | 0 B | 0 B | 239 B | 151 B |
| sram | filled ellipse 120x40 alpha |  | 564.1 us | 369.8 us | 1.53x | 0 B | 0 B | 527 B | 383 B |
| sram | rounded rectangle 200x40 r20x4 |  | 93.2 us | 20.6 us | 4.52x | 0 B | 0 B | 243 B | 167 B |
| sram | filled rounded rect 200x40 r20x4 |  | 99.4 us | 62.0 us | 1.60x | 0 B | 0 B | 367 B | 167 B |
| sram | arc quarter 60x20 |  | 54.9 us | 32.1 us | 1.71x | 0 B | 0 B | 131 B | 359 B |
| sram | filled arc quarter 60x20 |  | 49.1 us | 30.3 us | 1.62x | 0 B | 0 B | 271 B | 359 B |
| sram | polygon star 10pt small |  | 88.7 us | 45.4 us | 1.95x | 0 B | 0 B | 111 B | 103 B |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 123.5 us | 1.87x | 0 B | 0 B | 79 B | 223 B |
| sram | aa line w1 300x40 | aa | 2.92 ms | 879.3 us | 3.32x | 308 B | 0 B | 451 B | 1599 B |
| sram | aa line w1 300x40 | aa+cache | 2.90 ms | 487.6 us | 5.95x | 308 B | 8192 B | 451 B | 959 B |
| sram | aa line w3 short 20x6 | aa | 127.5 us | 102.4 us | 1.25x | 28 B | 0 B | 451 B | 1471 B |
| sram | aa line w3 short 20x6 | aa+cache | 115.0 us | 103.6 us | 1.11x | 28 B | 512 B | 451 B | 895 B |
| sram | aa polyline 32pt w3 round | aa | 5.09 ms | 21.88 ms | 0.23x | 1332 B | 0 B | 531 B | 1855 B |
| sram | aa polyline 32pt w3 round | aa+cache | 5.07 ms | 3.35 ms | 1.51x | 1332 B | 8192 B | 531 B | 1007 B |
| sram | aa polygon star small w2 miter | aa | 1.25 ms | 1.15 ms | 1.09x | 3700 B | 0 B | 499 B | 1775 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.24 ms | 567.4 us | 2.19x | 3700 B | 8192 B | 499 B | 959 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.13 ms | 727.5 us | 8.43x | 204 B | 0 B | 387 B | 1871 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.12 ms | 413.2 us | 14.81x | 204 B | 8192 B | 399 B | 1067 B |
| sram | aa arc 270deg r20 w4 | aa | 1.24 ms | 1.15 ms | 1.07x | 44 B | 0 B | 467 B | 1871 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.22 ms | 555.5 us | 2.20x | 44 B | 8192 B | 467 B | 1035 B |
| sram | aa filled circle r8 | aa | 181.9 us | 136.8 us | 1.33x | 20 B | 0 B | 435 B | 1351 B |
| sram | aa filled circle r8 | aa+cache | 169.4 us | 136.6 us | 1.24x | 20 B | 512 B | 435 B | 775 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.41 ms | 303.7 us | 7.92x | 204 B | 0 B | 403 B | 1415 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.39 ms | 300.1 us | 7.98x | 204 B | 6640 B | 403 B | 911 B |
| sram | ega 4bpp point x1000 |  | 4.18 ms | 4.38 ms | 0.95x | 0 B | 0 B | 175 B | 64 B |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 148.9 us | 6.55x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 338.1 us | 179.2 us | 1.89x | 0 B | 0 B | 319 B | 203 B |
| sram | 1bpp point x1000 |  | 377.0 us | 305.7 us | 1.23x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 0 B |
| sram | copy 888 to 565 64x40 |  | 1.55 ms | 279.8 us | 5.55x | 0 B | 0 B | 271 B | 79 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 506.6 us | 468.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 78.4 us | 72.2 us | 1.09x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 497.5 us | 323.3 us | 1.54x | 80 B | 0 B | 623 B | 1207 B |
| sram | text fon label | cached | 209.9 us | 225.2 us | 0.93x | 6212 B | 6985 B | 579 B | 975 B |
| sram | text vlw label |  | 4.41 ms | 650.6 us | 6.78x | 120 B | 0 B | 479 B | 1256 B |
| sram | text vlw label | cached | 289.8 us | 284.7 us | 1.02x | 6232 B | 7731 B | 815 B | 1023 B |
| sram | text fon 3 lines |  | 3.95 ms | 2.47 ms | 1.60x | 80 B | 0 B | 544 B | 1423 B |
| sram | text fon 3 lines | cached | 1.71 ms | 1.79 ms | 0.96x | 17.2 KB | 7840 B | 799 B | 911 B |
| sram | text vlw 3 lines |  | 43.93 ms | 5.47 ms | 8.03x | 120 B | 0 B | 623 B | 1535 B |
| sram | text vlw 3 lines | cached | 2.27 ms | 2.13 ms | 1.07x | 17.4 KB | 10010 B | 623 B | 1023 B |
| sram | text ttf label |  | 116.94 ms | 6.67 ms | 17.55x | 3488 B | 1536 B | 1347 B | 2511 B |
| sram | text ttf label | cached | 332.1 us | 312.6 us | 1.06x | 9020 B | 9366 B | 1347 B | 2127 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.12 ms |  |  | 0 B |  | 1823 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 1.44 ms |  |  | 1024 B |  | 1167 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 1.92 ms |  |  | 0 B |  | 3103 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 1.59 ms |  |  | 6528 B |  | 1731 B |
| draw | point x1000 |  | 318.4 us | 234.7 us | 1.36x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 2715 ns | 2019 ns | 1.34x | 0 B | 0 B | 111 B | 39 B |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x | 0 B | 0 B | 32 B | 39 B |
| draw | line diagonal 290x190 |  | 223.1 us | 120.0 us | 1.86x | 0 B | 0 B | 32 B | 39 B |
| draw | line short 20x6 |  | 9988 ns | 6088 ns | 1.64x | 0 B | 0 B | 111 B | 0 B |
| draw | line mostly offscreen |  | 249.3 us | 133.6 us | 1.87x | 0 B | 0 B | 32 B | 39 B |
| draw | rectangle 200x150 |  | 29.6 us | 21.2 us | 1.40x | 0 B | 0 B | 111 B | 0 B |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x | 0 B | 0 B | 0 B | 51 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1194 ns | 1236 ns | 0.97x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 320x240 |  | 348.3 us | 322.4 us | 1.08x | 0 B | 0 B | 0 B | 51 B |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x | 0 B | 0 B | 287 B | 271 B |
| draw | ellipse 200x150 |  | 217.6 us | 230.4 us | 0.94x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 200x150 |  | 346.3 us | 257.3 us | 1.35x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 16x16 |  | 27.0 us | 17.4 us | 1.55x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 200x150 clipped |  | 226.4 us | 114.1 us | 1.98x | 0 B | 0 B | 176 B | 103 B |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x | 0 B | 0 B | 527 B | 304 B |
| draw | rounded rectangle 200x150 r24x18 |  | 127.8 us | 69.7 us | 1.83x | 0 B | 0 B | 243 B | 72 B |
| draw | filled rounded rect 200x150 r24x18 |  | 294.0 us | 231.2 us | 1.27x | 0 B | 0 B | 367 B | 88 B |
| draw | arc quarter 100x75 |  | 94.0 us | 101.4 us | 0.93x | 0 B | 0 B | 131 B | 359 B |
| draw | filled arc quarter 100x75 |  | 162.7 us | 111.1 us | 1.46x | 0 B | 0 B | 192 B | 280 B |
| draw | polygon star 10pt |  | 390.9 us | 213.3 us | 1.83x | 0 B | 0 B | 111 B | 24 B |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 656.1 us | 1.82x | 0 B | 0 B | 287 B | 367 B |
| draw | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 79 B |
| draw | copy 888 to 565 64x40 |  | 1.55 ms | 279.8 us | 5.55x | 0 B | 0 B | 271 B | 0 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 506.6 us | 468.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 387.8 us | 353.5 us | 1.10x | 0 B | 0 B | 151 B | 0 B |
| text | text fon label |  | 497.5 us | 323.3 us | 1.54x | 80 B | 0 B | 623 B | 1207 B |
| text | text fon label | cached | 209.9 us | 225.2 us | 0.93x | 6212 B | 6985 B | 579 B | 835 B |
| text | text vlw label |  | 4.41 ms | 649.8 us | 6.79x | 120 B | 0 B | 495 B | 1535 B |
| text | text vlw label | cached | 289.7 us | 284.6 us | 1.02x | 6232 B | 7731 B | 579 B | 863 B |
| text | text fon paragraph |  | 12.04 ms | 7.52 ms | 1.60x | 80 B | 0 B | 623 B | 1344 B |
| text | text fon paragraph | cached | 5.29 ms | 5.46 ms | 0.97x | 24.4 KB | 9010 B | 623 B | 911 B |
| text | text vlw paragraph |  | 122.70 ms | 16.55 ms | 7.41x | 168 B | 0 B | 623 B | 1535 B |
| text | text vlw paragraph | cached | 7.27 ms | 6.51 ms | 1.12x | 24.8 KB | 12.7 KB | 623 B | 1023 B |
| text | text fon paragraph alpha |  | 12.96 ms | 10.32 ms | 1.26x | 80 B | 0 B | 623 B | 1695 B |
| text | text fon paragraph alpha | cached | 6.21 ms | 8.26 ms | 0.75x | 24.4 KB | 9010 B | 687 B | 1071 B |
| text | text vlw paragraph alpha |  | 123.49 ms | 17.73 ms | 6.96x | 168 B | 0 B | 623 B | 1663 B |
| text | text vlw paragraph alpha | cached | 8.07 ms | 7.67 ms | 1.05x | 24.8 KB | 12.7 KB | 687 B | 1039 B |
| text | text vlw paragraph clipped 100x60 |  | 117.37 ms | 10.00 ms | 11.74x | 168 B | 0 B | 623 B | 1391 B |
| text | text vlw paragraph clipped 100x60 | cached | 1.92 ms | 1.95 ms | 0.98x | 24.8 KB | 9611 B | 687 B | 975 B |
| text | text ttf label |  | 116.92 ms | 6.66 ms | 17.56x | 3488 B | 1536 B | 1347 B | 2419 B |
| text | text ttf label | cached | 332.1 us | 312.5 us | 1.06x | 9020 B | 9366 B | 1359 B | 2067 B |
| text | text otf label |  | 8.26 ms | 7.97 ms | 1.04x | 3508 B | 1536 B | 1347 B | 2231 B |
| text | text otf label | cached | 329.1 us | 319.9 us | 1.03x | 9036 B | 14.1 KB | 1347 B | 2063 B |
| text | text ttf paragraph |  | 3240.30 ms | 115.03 ms | 28.17x | 3740 B | 1536 B | 1583 B | 2479 B |
| text | text ttf paragraph | cached | 7.02 ms | 5.65 ms | 1.24x | 28.1 KB | 14.6 KB | 1347 B | 2111 B |
| text | text otf paragraph |  | 179.33 ms | 166.75 ms | 1.08x | 4264 B | 1536 B | 1583 B | 2463 B |
| text | text otf paragraph | cached | 7.59 ms | 10.24 ms | 0.74x | 28.0 KB | 19.5 KB | 1583 B | 2079 B |
| image | photo jpg 320x240 |  | 57.91 ms | 57.83 ms | 1.00x | 5548 B | 8628 B | 703 B | 943 B |
| image | photo jpg at 1/2 |  | 54.41 ms | 28.06 ms | 1.94x | 5548 B | 7476 B | 703 B | 864 B |
| image | photo jpg at 1/8 |  | 12.93 ms | 7.95 ms | 1.63x | 5548 B | 7116 B | 751 B | 927 B |
| image | photo jpg clipped to 100x60 |  | 45.00 ms | 10.14 ms | 4.44x | 5548 B | 8628 B | 703 B | 927 B |
| image | photo jpg in 5 strips |  | 231.98 ms | 67.84 ms | 3.42x | 5548 B | 8628 B | 735 B | 975 B |
| image | photo png 320x240 |  | 310.16 ms | 49.30 ms | 6.29x | 43.9 KB | 37.6 KB | 927 B | 872 B |
| image | photo png clipped to 100x60 |  | 240.47 ms | 27.80 ms | 8.65x | 43.9 KB | 37.6 KB | 927 B | 1151 B |
| image | sprite png 64x64 alpha |  | 18.54 ms | 3.40 ms | 5.46x | 43.3 KB | 36.2 KB | 911 B | 880 B |
| image | tvg shield 24x24 |  | 841.1 us | 1.17 ms | 0.72x | 14.2 KB | 5864 B | 1895 B | 1575 B |
| image | tvg shield at 8x |  | 5.89 ms | 3.05 ms | 1.93x | 41.9 KB | 18.1 KB | 1904 B | 1775 B |
| image | tvg everything at 0.3 |  | 52.33 ms | 57.70 ms | 0.91x | 15.7 KB | 6468 B | 2367 B | 2140 B |
| image | photo jpg dimensions |  | 41.3 us | 15.7 us | 2.64x | 5548 B | 0 B | 180 B | 99 B |
| image | photo png dimensions |  | 2836 ns | 13.3 us | 0.21x | 0 B | 0 B | 79 B | 115 B |
| image | photo jpg at 0.4 |  |  | 39.40 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 64.82 ms |  |  | 39.9 KB |  | 1023 B |
| image | photo jpg turned 90 |  |  | 44.70 ms |  |  | 8628 B |  | 864 B |
| image | photo png turned 90 |  |  | 69.57 ms |  |  | 37.6 KB |  | 1039 B |
| image | photo jpg fit to 200x200 |  |  | 90.58 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 90.59 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 82.18 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 28.08 ms |  |  | 7476 B |  | 1327 B |
| image | photo jpg rotated 10deg |  |  | 331.74 ms |  |  | 27.3 KB |  | 2479 B |
| image | photo jpg rotated 10deg nearest |  |  | 137.23 ms |  |  | 25.4 KB |  | 2351 B |
| image | photo jpg in an ellipse |  |  | 78.38 ms |  |  | 48.9 KB |  | 2671 B |
| image | photo jpg dithered bayer |  |  | 110.90 ms |  |  | 37.2 KB |  | 2415 B |
| image | photo jpg either kind |  |  | 57.90 ms |  |  | 8628 B |  | 991 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 88.63 ms | 52.46 ms | 1.69x | 3956 B | 11.6 KB | 355 B | 1759 B |
| dither | photo 160x120 to ega nearest |  |  | 40.98 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 99.80 ms |  |  | 17.9 KB |  | 1743 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 21.08 ms |  |  | 9328 B |  | 1487 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 18.97 ms |  |  | 7536 B |  | 1439 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 14.60 ms |  |  | 7536 B |  | 1423 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 12.02 ms |  |  | 11.2 KB |  | 1583 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 18.70 ms |  |  | 12.2 KB |  | 1871 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 25.42 ms |  |  | 12.2 KB |  | 1871 B |
| dither | linear rrect 200x150 ega bayer |  |  | 54.54 ms |  |  | 22.2 KB |  | 2095 B |
| dither | color rrect 200x150 ega bayer |  |  | 23.00 ms |  |  | 9912 B |  | 1471 B |
| fmt | 1bpp filled rectangle 200x150 |  | 65.5 us | 64.6 us | 1.01x | 0 B | 0 B | 0 B | 159 B |
| fmt | 1bpp filled ellipse 200x150 |  | 316.9 us | 228.1 us | 1.39x | 0 B | 0 B | 303 B | 67 B |
| fmt | 1bpp text fon paragraph |  | 20.53 ms | 9.67 ms | 2.12x | 80 B | 0 B | 511 B | 1503 B |
| fmt | 1bpp line diagonal 290x190 |  | 268.1 us | 163.1 us | 1.64x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 6.60 ms | 338.6 us | 19.50x | 0 B | 0 B | 159 B | 191 B |
| fmt | rgb888 filled ellipse 200x150 |  | 4.82 ms | 459.6 us | 10.49x | 0 B | 0 B | 463 B | 131 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 265.9 us | 90.1 us | 2.95x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 633.0 us | 363.0 us | 1.74x | 0 B | 0 B | 111 B | 0 B |
| pixel | bitmap fill 320x240 |  | 677.3 us | 322.0 us | 2.10x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 254.2 us | 256.2 us | 0.99x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 130.00 ms |  |  | 1044 B |  | 1983 B |
| gfx3 | text ttf outlines | cached |  | 130.00 ms |  |  | 1044 B |  | 1871 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 152.77 ms |  |  | 1184 B |  | 2079 B |
| gfx3 | text ttf text_edges | cached |  | 245.19 ms |  |  | 32.0 KB |  | 2031 B |
| gfx3 | text ttf text_edges flattened | cached |  | 78.68 ms |  |  | 32.0 KB |  | 895 B |
| gfx3 | text fon paragraph no wrap |  |  | 6.28 ms |  |  | 0 B |  | 1360 B |
| gfx3 | text fon paragraph no wrap | cached |  | 4.93 ms |  |  | 9010 B |  | 927 B |
| gfx3 | text vlw wrapped at words |  |  | 17.03 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped at words | cached |  | 6.56 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped centered |  |  | 21.86 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped centered | cached |  | 7.12 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped r90 |  |  | 17.83 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped r90 | cached |  | 5.80 ms |  |  | 12.9 KB |  | 1039 B |
| gfx3 | text fon resized 13 to 18 |  |  | 107.69 ms |  |  | 0 B |  | 1711 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 10.68 ms |  |  | 17.7 KB |  | 1171 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 41.74 ms |  |  | 0 B |  | 1679 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 5.76 ms |  |  | 11.1 KB |  | 1295 B |
| gfx3 | text vlw gradient |  |  | 56.24 ms |  |  | 512 B |  | 2099 B |
| gfx3 | text vlw gradient | cached |  | 45.65 ms |  |  | 13.2 KB |  | 1679 B |
| gfx3 | arc 270deg 200x150 |  |  | 234.7 us |  |  | 0 B |  | 543 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 249.4 us |  |  | 0 B |  | 359 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 145.7 us |  |  | 0 B |  | 375 B |
| gfx3 | polyline zigzag 32pt |  |  | 664.1 us |  |  | 0 B |  | 335 B |
| gfx3 | polygon star 10pt alpha |  |  | 424.1 us |  |  | 0 B |  | 351 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 656.1 us |  |  | 0 B |  | 367 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 293.0 us |  |  | 0 B |  | 147 B |
| gfx3 | math isqrt x1024 |  |  | 726.5 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.2 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 592.8 us |  |  | 0 B |  | 79 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 72.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 714.7 us |  |  | 0 B |  | 95 B |
| gfx3 | math sin_deg x1024 |  |  | 148.6 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.1 us |  |  | 0 B |  | 336 B |
| shadow | button 120x40 r8 b16 | aa |  | 2.72 ms |  |  | 1024 B |  | 1119 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 2.68 ms |  |  | 1024 B |  | 1215 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 3.53 ms |  |  | 5120 B |  | 2031 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 3.39 ms |  |  | 12.8 KB |  | 2079 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 1.93 ms |  |  | 5472 B |  | 1951 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 1.78 ms |  |  | 6864 B |  | 1791 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.36 ms |  |  | 4096 B |  | 1904 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.54 ms |  |  | 22.8 KB |  | 1879 B |
| shadow | card 240x160 r12 b8 | aa |  | 3.34 ms |  |  | 1120 B |  | 1247 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 3.28 ms |  |  | 1120 B |  | 1279 B |
| shadow | card 240x160 r12 b24 | aa |  | 7.74 ms |  |  | 1024 B |  | 1247 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 7.70 ms |  |  | 1024 B |  | 1167 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 8.00 ms |  |  | 1024 B |  | 1263 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 7.95 ms |  |  | 1024 B |  | 1183 B |
| shadow | ellipse 120x120 b16 | aa |  | 9.86 ms |  |  | 1024 B |  | 1295 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 9.83 ms |  |  | 1024 B |  | 1263 B |
| shadow | path heart 2 cubics b16 | aa |  | 22.46 ms |  |  | 4096 B |  | 2240 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 13.88 ms |  |  | 53.1 KB |  | 2287 B |
| aa | line w1 290x190 | aa | 12.37 ms | 1.24 ms | 9.95x | 308 B | 4096 B | 451 B | 927 B |
| aa | line w1 290x190 | aa+cache | 12.36 ms | 1.19 ms | 10.39x | 308 B | 13.4 KB | 451 B | 895 B |
| aa | line w1 290x190 | canvas | 2.18 ms |  |  | 25.1 KB |  | 1155 B |  |
| aa | line w5 290x190 | aa | 13.01 ms | 1.66 ms | 7.83x | 308 B | 4096 B | 451 B | 991 B |
| aa | line w5 290x190 | aa+cache | 13.00 ms | 1.59 ms | 8.19x | 308 B | 15.1 KB | 451 B | 959 B |
| aa | line w5 290x190 | canvas | 2.78 ms |  |  | 41.1 KB |  | 1359 B |  |
| aa | line w3 short 20x6 | aa | 127.5 us | 148.6 us | 0.86x | 28 B | 512 B | 372 B | 927 B |
| aa | line w3 short 20x6 | aa+cache | 115.0 us | 102.8 us | 1.12x | 28 B | 512 B | 451 B | 895 B |
| aa | line w3 short 20x6 | canvas | 528.1 us |  |  | 10.2 KB |  | 1383 B |  |
| aa | polyline 32pt w3 round | aa | 13.68 ms | 18.09 ms | 0.76x | 1332 B | 4096 B | 531 B | 1455 B |
| aa | polyline 32pt w3 round | aa+cache | 13.67 ms | 9.04 ms | 1.51x | 1332 B | 117.0 KB | 531 B | 1023 B |
| aa | polyline 32pt w3 round | canvas | 79.63 ms |  |  | 267.7 KB |  | 1487 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.78 ms | 5.32 ms | 2.40x | 4980 B | 4096 B | 575 B | 1279 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.78 ms | 3.02 ms | 4.23x | 4980 B | 100.4 KB | 575 B | 1023 B |
| aa | graph 101pt w4 bevel alpha | canvas | 8.85 ms |  |  | 45.5 KB |  | 1343 B |  |
| aa | graph tail 5pt clipped | aa | 233.8 us | 275.1 us | 0.85x | 3444 B | 512 B | 531 B | 943 B |
| aa | graph tail 5pt clipped | aa+cache | 221.8 us | 238.4 us | 0.93x | 3444 B | 512 B | 531 B | 911 B |
| aa | graph tail 5pt clipped | canvas | 579.7 us |  |  | 11.3 KB |  | 1139 B |  |
| aa | polygon star w2 miter | aa | 5.41 ms | 2.40 ms | 2.25x | 4340 B | 4096 B | 499 B | 1007 B |
| aa | polygon star w2 miter | aa+cache | 5.40 ms | 2.29 ms | 2.35x | 4340 B | 33.9 KB | 499 B | 931 B |
| aa | polygon star w2 miter | canvas | 8.72 ms |  |  | 73.4 KB |  | 1343 B |  |
| aa | filled rrect 24x24 r6 | aa | 482.5 us | 203.8 us | 2.37x | 28 B | 512 B | 324 B | 943 B |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 151.5 us | 3.10x | 28 B | 512 B | 403 B | 1023 B |
| aa | filled rrect 24x24 r6 | canvas | 288.0 us |  |  | 11.5 KB |  | 1399 B |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 1.03 ms | 6.75x | 204 B | 4096 B | 403 B | 1103 B |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 945.6 us | 7.37x | 204 B | 9912 B | 403 B | 871 B |
| aa | filled rrect 200x150 r24 | canvas | 6.46 ms |  |  | 17.6 KB |  | 1320 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 20.98 ms | 1.39 ms | 15.11x | 204 B | 4096 B | 399 B | 1099 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 20.97 ms | 1.25 ms | 16.75x | 204 B | 26.8 KB | 399 B | 1119 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.95 ms |  |  | 26.2 KB |  | 1399 B |  |
| aa | filled circle r8 | aa | 181.9 us | 180.2 us | 1.01x | 20 B | 512 B | 435 B | 807 B |
| aa | filled circle r8 | aa+cache | 169.4 us | 137.6 us | 1.23x | 20 B | 512 B | 435 B | 863 B |
| aa | filled circle r8 | canvas | 243.9 us |  |  | 11.5 KB |  | 1383 B |  |
| aa | filled circle r100 | aa | 8.18 ms | 1.71 ms | 4.79x | 204 B | 4096 B | 435 B | 1007 B |
| aa | filled circle r100 | aa+cache | 8.16 ms | 1.64 ms | 4.96x | 204 B | 11.7 KB | 435 B | 975 B |
| aa | filled circle r100 | canvas | 8.06 ms |  |  | 25.3 KB |  | 1383 B |  |
| aa | filled arc 270deg r60 | aa | 6.53 ms | 951.3 us | 6.86x | 124 B | 4096 B | 435 B | 1023 B |
| aa | filled arc 270deg r60 | aa+cache | 6.52 ms | 868.4 us | 7.50x | 124 B | 10.3 KB | 435 B | 943 B |
| aa | filled arc 270deg r60 | canvas | 2.63 ms |  |  | 17.6 KB |  | 1399 B |  |
| aa | arc 270deg r60 w4 | aa | 5.60 ms | 1.35 ms | 4.16x | 124 B | 4096 B | 388 B | 1231 B |
| aa | arc 270deg r60 w4 | aa+cache | 5.58 ms | 1.23 ms | 4.54x | 124 B | 19.7 KB | 467 B | 1167 B |
| aa | arc 270deg r60 w4 | canvas | 3.25 ms |  |  | 25.8 KB |  | 1519 B |  |
| aa | filled polygon star 10pt | canvas | 5.47 ms |  |  | 41.3 KB |  | 1231 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.49 ms |  |  | 41.3 KB |  | 1311 B |  |
| aa | paint rrect 200x150 linear | canvas | 15.05 ms |  |  | 18.7 KB |  | 1823 B |  |
| aa | paint rrect 200x150 radial | canvas | 26.42 ms |  |  | 18.7 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture | canvas | 18.11 ms |  |  | 17.7 KB |  | 1680 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 26.42 ms |  |  | 18.7 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 28.76 ms |  |  | 17.7 KB |  | 1903 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 16.33 ms |  |  | 18.8 KB |  | 1823 B |  |
| aa | paint circle r100 linear alpha | canvas | 21.59 ms |  |  | 26.5 KB |  | 1823 B |  |
| aa | paint rrect 24x24 linear | canvas | 845.9 us |  |  | 12.6 KB |  | 1807 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 7.07 ms |  |  | 43.3 KB |  | 1823 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 28.38 ms |  |  | 13.4 KB |  | 1871 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1149.48 ms | 67.93 ms | 16.92x | 0 B | 4096 B | 543 B | 1935 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1543.04 ms | 222.23 ms | 6.94x | 0 B | 4096 B | 735 B | 1904 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.23 ms | 15.87 ms | 1.90x | 0 B | 4096 B | 367 B | 1823 B |
| aa | filled path heart 2 cubics | canvas | 5.03 ms |  |  | 25.2 KB |  | 1423 B |  |
| aa | filled path circle r100 2 arcs | canvas | 8.24 ms |  |  | 25.3 KB |  | 1599 B |  |
| aa | filled path cloud 7 quads | canvas | 4.52 ms |  |  | 25.4 KB |  | 1535 B |  |
| aa | filled polygon star 10pt | aa |  | 1.75 ms |  |  | 4096 B |  | 1007 B |
| aa | filled polygon star 10pt | aa+cache |  | 1.68 ms |  |  | 12.7 KB |  | 863 B |
| aa | filled polygon star 10pt evenodd | aa |  | 1.76 ms |  |  | 4096 B |  | 1007 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.69 ms |  |  | 12.7 KB |  | 783 B |
| aa | paint rrect 200x150 linear | aa |  | 12.16 ms |  |  | 5120 B |  | 1663 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.04 ms |  |  | 11.2 KB |  | 1615 B |
| aa | paint rrect 200x150 radial | aa |  | 21.95 ms |  |  | 5120 B |  | 1663 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.83 ms |  |  | 11.2 KB |  | 1663 B |
| aa | paint rrect 200x150 texture | aa |  | 15.46 ms |  |  | 4096 B |  | 1359 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.38 ms |  |  | 9912 B |  | 1327 B |
| aa | paint rrect 200x150 radial focal | aa |  | 31.24 ms |  |  | 5120 B |  | 1663 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 31.14 ms |  |  | 11.2 KB |  | 1631 B |
| aa | paint rrect 200x150 conic | aa |  | 19.03 ms |  |  | 5120 B |  | 1487 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 18.91 ms |  |  | 11.2 KB |  | 1455 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.51 ms |  |  | 4096 B |  | 1599 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.40 ms |  |  | 9912 B |  | 1567 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.34 ms |  |  | 4096 B |  | 1487 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 17.24 ms |  |  | 9912 B |  | 1455 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 12.91 ms |  |  | 5120 B |  | 1711 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 12.81 ms |  |  | 11.2 KB |  | 1679 B |
| aa | paint circle r100 linear alpha | aa |  | 16.49 ms |  |  | 5376 B |  | 1439 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 16.40 ms |  |  | 13.7 KB |  | 1407 B |
| aa | paint rrect 24x24 linear | aa |  | 819.1 us |  |  | 1536 B |  | 1515 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 714.6 us |  |  | 1536 B |  | 1483 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 4.61 ms |  |  | 5120 B |  | 1376 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 4.46 ms |  |  | 35.2 KB |  | 1359 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.78 ms |  |  | 9336 B |  | 1791 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 222.11 ms |  |  | 9336 B |  | 1951 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.85 ms |  |  | 9336 B |  | 1903 B |
| aa | stroke circle r100 w3 | aa |  | 2.20 ms |  |  | 4096 B |  | 1023 B |
| aa | stroke circle r100 w3 | aa+cache |  | 2.09 ms |  |  | 26.9 KB |  | 991 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 72.29 ms |  |  | 4096 B |  | 1551 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.49 ms |  |  | 173.5 KB |  | 1247 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 6.95 ms |  |  | 4096 B |  | 1951 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.52 ms |  |  | 25.5 KB |  | 1647 B |
| aa | filled path heart 2 cubics | aa |  | 1.47 ms |  |  | 4096 B |  | 1375 B |
| aa | filled path heart 2 cubics | aa+cache |  | 1.36 ms |  |  | 14.0 KB |  | 1247 B |
| aa | filled path circle r100 2 arcs | aa |  | 2.08 ms |  |  | 4096 B |  | 1343 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.95 ms |  |  | 12.2 KB |  | 1359 B |
| aa | filled path cloud 7 quads | aa |  | 1.13 ms |  |  | 4096 B |  | 1375 B |
| aa | filled path cloud 7 quads | aa+cache |  | 999.8 us |  |  | 10.9 KB |  | 1343 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.90 ms |  |  | 12.7 KB |  | 927 B |
| aa | filled circle r100 alpha | aa+cache |  | 4.21 ms |  |  | 11.7 KB |  | 927 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.37 ms |  |  | 14.0 KB |  | 1199 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.69 ms |  |  | 12.2 KB |  | 927 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.14 ms |  |  | 20.6 KB |  | 1095 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.74 ms |  |  | 12.8 KB |  | 975 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.81 ms |  |  | 13.4 KB |  | 927 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.81 ms |  |  | 13.5 KB |  | 975 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.20 ms |  |  | 18.5 KB |  | 1096 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.37 ms | 12.36 ms | 2.18 ms | 1.24 ms | 1.19 ms | 9.95x | 10.39x | 1.83x |
| line w5 290x190 | 13.01 ms | 13.00 ms | 2.78 ms | 1.66 ms | 1.59 ms | 7.83x | 8.19x | 1.75x |
| line w3 short 20x6 | 127.5 us | 115.0 us | 528.1 us | 148.6 us | 102.8 us | 0.86x | 1.12x | 5.14x |
| polyline 32pt w3 round | 13.68 ms | 13.67 ms | 79.63 ms | 18.09 ms | 9.04 ms | 0.76x | 1.51x | 8.80x |
| graph 101pt w4 bevel alpha | 12.78 ms | 12.78 ms | 8.85 ms | 5.32 ms | 3.02 ms | 2.40x | 4.23x | 2.93x |
| graph tail 5pt clipped | 233.8 us | 221.8 us | 579.7 us | 275.1 us | 238.4 us | 0.85x | 0.93x | 2.43x |
| polygon star w2 miter | 5.41 ms | 5.40 ms | 8.72 ms | 2.40 ms | 2.29 ms | 2.25x | 2.35x | 3.80x |
| filled rrect 24x24 r6 | 482.5 us | 470.0 us | 288.0 us | 203.8 us | 151.5 us | 2.37x | 3.10x | 1.90x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.46 ms | 1.03 ms | 945.6 us | 6.75x | 7.37x | 6.83x |
| rrect stroke 200x150 r24 w3 | 20.98 ms | 20.97 ms | 2.95 ms | 1.39 ms | 1.25 ms | 15.11x | 16.75x | 2.36x |
| filled circle r8 | 181.9 us | 169.4 us | 243.9 us | 180.2 us | 137.6 us | 1.01x | 1.23x | 1.77x |
| filled circle r100 | 8.18 ms | 8.16 ms | 8.06 ms | 1.71 ms | 1.64 ms | 4.79x | 4.96x | 4.90x |
| filled arc 270deg r60 | 6.53 ms | 6.52 ms | 2.63 ms | 951.3 us | 868.4 us | 6.86x | 7.50x | 3.03x |
| arc 270deg r60 w4 | 5.60 ms | 5.58 ms | 3.25 ms | 1.35 ms | 1.23 ms | 4.16x | 4.54x | 2.65x |
| filled polygon star 10pt |  |  | 5.47 ms | 1.75 ms | 1.68 ms |  |  | 3.26x |
| filled polygon star 10pt evenodd |  |  | 5.49 ms | 1.76 ms | 1.69 ms |  |  | 3.24x |
| paint rrect 200x150 linear |  |  | 15.05 ms | 12.16 ms | 12.04 ms |  |  | 1.25x |
| paint rrect 200x150 radial |  |  | 26.42 ms | 21.95 ms | 21.83 ms |  |  | 1.21x |
| paint rrect 200x150 texture |  |  | 18.11 ms | 15.46 ms | 15.38 ms |  |  | 1.18x |
| paint rrect 200x150 radial focal |  |  | 26.42 ms | 31.24 ms | 31.14 ms |  |  | 0.85x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.76 ms | 17.34 ms | 17.24 ms |  |  | 1.67x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.33 ms | 12.91 ms | 12.81 ms |  |  | 1.27x |
| paint circle r100 linear alpha |  |  | 21.59 ms | 16.49 ms | 16.40 ms |  |  | 1.32x |
| paint rrect 24x24 linear |  |  | 845.9 us | 819.1 us | 714.6 us |  |  | 1.18x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.07 ms | 4.61 ms | 4.46 ms |  |  | 1.58x |
| paint stretch 32x32 to 200x150 nearest | 30.23 ms |  | 28.38 ms | 15.87 ms | 15.78 ms | 1.90x |  | 1.80x |
| paint stretch 32x32 to 200x150 bilinear | 1149.48 ms |  |  | 67.93 ms | 67.85 ms | 16.92x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1543.04 ms |  |  | 222.23 ms | 222.11 ms | 6.94x |  |  |
| filled path heart 2 cubics |  |  | 5.03 ms | 1.47 ms | 1.36 ms |  |  | 3.70x |
| filled path circle r100 2 arcs |  |  | 8.24 ms | 2.08 ms | 1.95 ms |  |  | 4.22x |
| filled path cloud 7 quads |  |  | 4.52 ms | 1.13 ms | 999.8 us |  |  | 4.52x |
| paint rrect 200x150 conic |  |  |  | 19.03 ms | 18.91 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.51 ms | 76.40 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.20 ms | 2.09 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 72.29 ms | 22.49 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 6.95 ms | 2.52 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.90 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.21 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.37 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.69 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.14 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.74 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.81 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.81 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.20 ms |  |  |  |

