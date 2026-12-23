## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 37.0 us | 1.89x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x | 0 B | 0 B | 79 B | 0 B |
| sram | line vertical 40 |  | 4027 ns | 2870 ns | 1.40x | 0 B | 0 B | 111 B | 55 B |
| sram | line diagonal 300x40 |  | 70.5 us | 50.7 us | 1.39x | 0 B | 0 B | 111 B | 67 B |
| sram | rectangle 200x40 |  | 13.0 us | 7583 ns | 1.71x | 0 B | 0 B | 111 B | 67 B |
| sram | filled rectangle 200x40 |  | 38.5 us | 31.6 us | 1.22x | 0 B | 0 B | 0 B | 79 B |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 690.0 us | 1.48x | 0 B | 0 B | 287 B | 287 B |
| sram | ellipse 120x40 |  | 109.2 us | 59.3 us | 1.84x | 0 B | 0 B | 99 B | 84 B |
| sram | filled ellipse 120x40 |  | 89.3 us | 55.7 us | 1.60x | 0 B | 0 B | 239 B | 163 B |
| sram | filled ellipse 120x40 alpha |  | 564.1 us | 372.6 us | 1.51x | 0 B | 0 B | 527 B | 243 B |
| sram | rounded rectangle 200x40 r20x4 |  | 93.2 us | 18.6 us | 5.01x | 0 B | 0 B | 164 B | 179 B |
| sram | filled rounded rect 200x40 r20x4 |  | 99.4 us | 49.0 us | 2.03x | 0 B | 0 B | 367 B | 179 B |
| sram | arc quarter 60x20 |  | 54.9 us | 29.4 us | 1.87x | 0 B | 0 B | 131 B | 387 B |
| sram | filled arc quarter 60x20 |  | 49.0 us | 29.8 us | 1.65x | 0 B | 0 B | 271 B | 387 B |
| sram | polygon star 10pt small |  | 88.7 us | 46.1 us | 1.92x | 0 B | 0 B | 111 B | 207 B |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 120.8 us | 1.91x | 0 B | 0 B | 79 B | 227 B |
| sram | aa line w1 300x40 | aa | 2.86 ms | 298.9 us | 9.56x | 308 B | 0 B | 435 B | 1119 B |
| sram | aa line w1 300x40 | aa+cache | 2.85 ms | 298.9 us | 9.52x | 308 B | 0 B | 435 B | 1111 B |
| sram | aa line w3 short 20x6 | aa | 126.8 us | 47.7 us | 2.66x | 28 B | 0 B | 435 B | 1111 B |
| sram | aa line w3 short 20x6 | aa+cache | 114.3 us | 47.7 us | 2.40x | 28 B | 0 B | 435 B | 1111 B |
| sram | aa polyline 32pt w3 round | aa | 5.09 ms | 2.82 ms | 1.80x | 1332 B | 0 B | 531 B | 1119 B |
| sram | aa polyline 32pt w3 round | aa+cache | 5.07 ms | 3.11 ms | 1.63x | 1332 B | 8192 B | 531 B | 1215 B |
| sram | aa polygon star small w2 miter | aa | 1.25 ms | 940.7 us | 1.33x | 3700 B | 0 B | 499 B | 1843 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.24 ms | 425.5 us | 2.92x | 3700 B | 1456 B | 499 B | 979 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.16 ms | 768.1 us | 8.02x | 204 B | 0 B | 419 B | 1887 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.15 ms | 362.0 us | 16.99x | 204 B | 2264 B | 419 B | 1083 B |
| sram | aa arc 270deg r20 w4 | aa | 1.24 ms | 837.0 us | 1.48x | 44 B | 0 B | 467 B | 1659 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.22 ms | 399.8 us | 3.06x | 44 B | 1496 B | 467 B | 1051 B |
| sram | aa filled circle r8 | aa | 181.9 us | 91.1 us | 2.00x | 20 B | 0 B | 435 B | 1251 B |
| sram | aa filled circle r8 | aa+cache | 169.4 us | 90.7 us | 1.87x | 20 B | 512 B | 435 B | 675 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.41 ms | 291.9 us | 8.24x | 204 B | 0 B | 403 B | 1487 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.39 ms | 232.1 us | 10.31x | 204 B | 1552 B | 403 B | 723 B |
| sram | ega 4bpp point x1000 |  | 4.19 ms | 4.26 ms | 0.98x | 0 B | 0 B | 175 B | 64 B |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 148.9 us | 6.55x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 338.1 us | 179.3 us | 1.89x | 0 B | 0 B | 319 B | 203 B |
| sram | 1bpp point x1000 |  | 372.8 us | 305.7 us | 1.22x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 4 B |
| sram | copy 888 to 565 64x40 |  | 1.55 ms | 279.7 us | 5.55x | 0 B | 0 B | 271 B | 79 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 506.4 us | 475.4 us | 1.07x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 78.4 us | 72.1 us | 1.09x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 497.5 us | 195.2 us | 2.55x | 80 B | 0 B | 419 B | 1155 B |
| sram | text fon label | cached | 209.9 us | 106.2 us | 1.98x | 6212 B | 6985 B | 579 B | 975 B |
| sram | text vlw label |  | 4.41 ms | 559.8 us | 7.88x | 120 B | 0 B | 623 B | 1075 B |
| sram | text vlw label | cached | 289.7 us | 199.4 us | 1.45x | 6232 B | 7731 B | 815 B | 867 B |
| sram | text fon 3 lines |  | 3.95 ms | 1.49 ms | 2.66x | 80 B | 0 B | 544 B | 1155 B |
| sram | text fon 3 lines | cached | 1.71 ms | 814.9 us | 2.10x | 17.2 KB | 7840 B | 815 B | 975 B |
| sram | text vlw 3 lines |  | 43.93 ms | 4.85 ms | 9.05x | 120 B | 0 B | 623 B | 1279 B |
| sram | text vlw 3 lines | cached | 2.27 ms | 1.53 ms | 1.48x | 17.4 KB | 10010 B | 815 B | 867 B |
| sram | text ttf label |  | 116.87 ms | 5.98 ms | 19.54x | 3488 B | 1536 B | 1347 B | 2435 B |
| sram | text ttf label | cached | 332.1 us | 228.9 us | 1.45x | 9020 B | 9366 B | 1347 B | 2083 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.12 ms |  |  | 0 B |  | 1871 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 1.44 ms |  |  | 1024 B |  | 1103 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 1.96 ms |  |  | 0 B |  | 2975 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 1.59 ms |  |  | 3028 B |  | 1951 B |
| draw | point x1000 |  | 318.5 us | 234.7 us | 1.36x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 2719 ns | 1655 ns | 1.64x | 0 B | 0 B | 111 B | 67 B |
| draw | line vertical 220 |  | 16.1 us | 12.7 us | 1.27x | 0 B | 0 B | 32 B | 79 B |
| draw | line diagonal 290x190 |  | 223.1 us | 104.8 us | 2.13x | 0 B | 0 B | 32 B | 79 B |
| draw | line short 20x6 |  | 9993 ns | 6050 ns | 1.65x | 0 B | 0 B | 111 B | 79 B |
| draw | line mostly offscreen |  | 249.3 us | 116.4 us | 2.14x | 0 B | 0 B | 32 B | 79 B |
| draw | rectangle 200x150 |  | 29.6 us | 19.6 us | 1.51x | 0 B | 0 B | 111 B | 79 B |
| draw | filled rectangle 200x150 |  | 142.6 us | 116.4 us | 1.23x | 0 B | 0 B | 0 B | 79 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1198 ns | 1374 ns | 0.87x | 0 B | 0 B | 0 B | 79 B |
| draw | filled rectangle 320x240 |  | 348.3 us | 181.9 us | 1.91x | 0 B | 0 B | 0 B | 303 B |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.59 ms | 1.48x | 0 B | 0 B | 287 B | 287 B |
| draw | ellipse 200x150 |  | 217.6 us | 198.7 us | 1.10x | 0 B | 0 B | 239 B | 163 B |
| draw | filled ellipse 200x150 |  | 346.3 us | 219.0 us | 1.58x | 0 B | 0 B | 239 B | 163 B |
| draw | filled ellipse 16x16 |  | 27.0 us | 16.5 us | 1.64x | 0 B | 0 B | 239 B | 163 B |
| draw | filled ellipse 200x150 clipped |  | 226.4 us | 101.7 us | 2.23x | 0 B | 0 B | 176 B | 131 B |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.17 ms | 1.50x | 0 B | 0 B | 527 B | 447 B |
| draw | rounded rectangle 200x150 r24x18 |  | 127.8 us | 61.5 us | 2.08x | 0 B | 0 B | 243 B | 179 B |
| draw | filled rounded rect 200x150 r24x18 |  | 294.0 us | 181.8 us | 1.62x | 0 B | 0 B | 367 B | 415 B |
| draw | arc quarter 100x75 |  | 94.0 us | 91.2 us | 1.03x | 0 B | 0 B | 131 B | 387 B |
| draw | filled arc quarter 100x75 |  | 162.7 us | 103.9 us | 1.57x | 0 B | 0 B | 192 B | 527 B |
| draw | polygon star 10pt |  | 390.9 us | 211.7 us | 1.85x | 0 B | 0 B | 111 B | 255 B |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 634.2 us | 1.88x | 0 B | 0 B | 287 B | 227 B |
| draw | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 0 B |
| draw | copy 888 to 565 64x40 |  | 1.55 ms | 279.7 us | 5.55x | 0 B | 0 B | 271 B | 79 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 506.4 us | 475.4 us | 1.07x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 387.8 us | 353.5 us | 1.10x | 0 B | 0 B | 151 B | 0 B |
| text | text fon label |  | 497.5 us | 195.1 us | 2.55x | 80 B | 0 B | 623 B | 1155 B |
| text | text fon label | cached | 209.9 us | 106.2 us | 1.98x | 6212 B | 6985 B | 687 B | 927 B |
| text | text vlw label |  | 4.41 ms | 559.7 us | 7.88x | 120 B | 0 B | 479 B | 1075 B |
| text | text vlw label | cached | 289.8 us | 199.3 us | 1.45x | 6232 B | 7731 B | 579 B | 867 B |
| text | text fon paragraph |  | 12.04 ms | 4.52 ms | 2.66x | 80 B | 0 B | 623 B | 1311 B |
| text | text fon paragraph | cached | 5.29 ms | 2.48 ms | 2.13x | 24.4 KB | 9010 B | 767 B | 975 B |
| text | text vlw paragraph |  | 122.70 ms | 14.74 ms | 8.32x | 168 B | 0 B | 623 B | 1295 B |
| text | text vlw paragraph | cached | 7.27 ms | 4.68 ms | 1.56x | 24.8 KB | 12.7 KB | 623 B | 911 B |
| text | text fon paragraph alpha |  | 12.96 ms | 5.14 ms | 2.52x | 80 B | 0 B | 623 B | 1311 B |
| text | text fon paragraph alpha | cached | 6.21 ms | 3.10 ms | 2.01x | 24.4 KB | 9010 B | 623 B | 975 B |
| text | text vlw paragraph alpha |  | 123.49 ms | 15.52 ms | 7.96x | 168 B | 0 B | 623 B | 1295 B |
| text | text vlw paragraph alpha | cached | 8.07 ms | 5.46 ms | 1.48x | 24.8 KB | 12.7 KB | 623 B | 895 B |
| text | text vlw paragraph clipped 100x60 |  | 117.37 ms | 7.55 ms | 15.54x | 168 B | 0 B | 623 B | 1075 B |
| text | text vlw paragraph clipped 100x60 | cached | 1.92 ms | 1.14 ms | 1.67x | 24.8 KB | 9611 B | 815 B | 911 B |
| text | text ttf label |  | 116.86 ms | 5.99 ms | 19.52x | 3488 B | 1536 B | 1347 B | 2435 B |
| text | text ttf label | cached | 332.1 us | 228.8 us | 1.45x | 9020 B | 9366 B | 1347 B | 2083 B |
| text | text otf label |  | 8.12 ms | 6.58 ms | 1.23x | 3508 B | 1536 B | 1347 B | 2247 B |
| text | text otf label | cached | 329.1 us | 235.7 us | 1.40x | 9036 B | 13.6 KB | 1347 B | 1895 B |
| text | text ttf paragraph |  | 3238.32 ms | 104.00 ms | 31.14x | 3740 B | 1536 B | 1583 B | 2435 B |
| text | text ttf paragraph | cached | 7.02 ms | 4.26 ms | 1.65x | 28.1 KB | 14.6 KB | 1583 B | 2032 B |
| text | text otf paragraph |  | 176.52 ms | 137.84 ms | 1.28x | 4264 B | 1536 B | 1503 B | 2479 B |
| text | text otf paragraph | cached | 7.59 ms | 6.31 ms | 1.20x | 28.0 KB | 19.0 KB | 1503 B | 1935 B |
| image | photo jpg 320x240 |  | 57.91 ms | 57.85 ms | 1.00x | 5548 B | 8628 B | 703 B | 927 B |
| image | photo jpg at 1/2 |  | 54.41 ms | 28.06 ms | 1.94x | 5548 B | 7476 B | 624 B | 943 B |
| image | photo jpg at 1/8 |  | 12.93 ms | 7.92 ms | 1.63x | 5548 B | 7116 B | 511 B | 816 B |
| image | photo jpg clipped to 100x60 |  | 45.01 ms | 10.17 ms | 4.43x | 5548 B | 8628 B | 703 B | 927 B |
| image | photo jpg in 5 strips |  | 231.99 ms | 67.86 ms | 3.42x | 5548 B | 8628 B | 735 B | 959 B |
| image | photo png 320x240 |  | 310.34 ms | 49.29 ms | 6.30x | 43.9 KB | 37.6 KB | 927 B | 975 B |
| image | photo png clipped to 100x60 |  | 240.65 ms | 27.81 ms | 8.65x | 43.9 KB | 37.6 KB | 927 B | 951 B |
| image | sprite png 64x64 alpha |  | 18.47 ms | 3.43 ms | 5.38x | 43.3 KB | 36.2 KB | 911 B | 959 B |
| image | tvg shield 24x24 |  | 875.7 us | 1.22 ms | 0.72x | 14.2 KB | 3688 B | 1895 B | 1687 B |
| image | tvg shield at 8x |  | 5.93 ms | 3.19 ms | 1.86x | 41.9 KB | 6016 B | 2032 B | 1744 B |
| image | tvg everything at 0.3 |  | 52.18 ms | 56.40 ms | 0.93x | 15.7 KB | 6152 B | 2367 B | 2256 B |
| image | svg dial 24x24 |  | 9.07 ms | 9.00 ms | 1.01x | 35.6 KB | 6780 B | 2719 B | 2403 B |
| image | svg dial at 8x |  | 16.66 ms | 13.50 ms | 1.23x | 63.4 KB | 11.0 KB | 2688 B | 2447 B |
| image | svg harbor 320x240 |  | 83.49 ms | 45.79 ms | 1.82x | 50.0 KB | 12.5 KB | 3087 B | 2435 B |
| image | photo jpg dimensions |  | 41.3 us | 15.7 us | 2.63x | 5548 B | 0 B | 259 B | 99 B |
| image | photo png dimensions |  | 2836 ns | 13.3 us | 0.21x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 39.45 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 64.79 ms |  |  | 39.9 KB |  | 1151 B |
| image | photo jpg turned 90 |  |  | 44.71 ms |  |  | 8628 B |  | 927 B |
| image | photo png turned 90 |  |  | 69.53 ms |  |  | 37.6 KB |  | 975 B |
| image | photo jpg fit to 200x200 |  |  | 90.61 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 90.61 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 82.15 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 28.09 ms |  |  | 7476 B |  | 1295 B |
| image | photo jpg rotated 10deg |  |  | 327.05 ms |  |  | 27.3 KB |  | 2463 B |
| image | photo jpg rotated 10deg nearest |  |  | 132.67 ms |  |  | 25.4 KB |  | 2335 B |
| image | photo jpg in an ellipse |  |  | 77.32 ms |  |  | 49.0 KB |  | 2687 B |
| image | photo jpg dithered bayer |  |  | 111.37 ms |  |  | 25.1 KB |  | 2303 B |
| image | photo jpg either kind |  |  | 57.87 ms |  |  | 8628 B |  | 991 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 88.63 ms | 52.33 ms | 1.69x | 3956 B | 5376 B | 355 B | 1759 B |
| dither | photo 160x120 to ega nearest |  |  | 40.98 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 99.76 ms |  |  | 11.5 KB |  | 1743 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 20.99 ms |  |  | 2816 B |  | 1471 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 18.92 ms |  |  | 1024 B |  | 1487 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 14.55 ms |  |  | 1024 B |  | 1471 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 5.78 ms |  |  | 3280 B |  | 1599 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 16.45 ms |  |  | 4304 B |  | 1871 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 23.15 ms |  |  | 4304 B |  | 1871 B |
| dither | linear rrect 200x150 ega bayer |  |  | 52.21 ms |  |  | 14.2 KB |  | 2031 B |
| dither | color rrect 200x150 ega bayer |  |  | 22.94 ms |  |  | 1744 B |  | 1487 B |
| fmt | 1bpp filled rectangle 200x150 |  | 65.5 us | 64.6 us | 1.01x | 0 B | 0 B | 0 B | 79 B |
| fmt | 1bpp filled ellipse 200x150 |  | 316.9 us | 228.1 us | 1.39x | 0 B | 0 B | 303 B | 67 B |
| fmt | 1bpp text fon paragraph |  | 20.53 ms | 4.42 ms | 4.65x | 80 B | 0 B | 511 B | 1151 B |
| fmt | 1bpp line diagonal 290x190 |  | 268.1 us | 163.2 us | 1.64x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 6.22 ms | 338.4 us | 18.39x | 0 B | 0 B | 159 B | 159 B |
| fmt | rgb888 filled ellipse 200x150 |  | 4.82 ms | 440.4 us | 10.95x | 0 B | 0 B | 463 B | 87 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 265.9 us | 90.1 us | 2.95x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 633.0 us | 363.0 us | 1.74x | 0 B | 0 B | 116 B | 0 B |
| pixel | bitmap fill 320x240 |  | 677.3 us | 181.6 us | 3.73x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 254.2 us | 258.3 us | 0.98x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 74.40 ms |  |  | 2048 B |  | 2063 B |
| gfx3 | text ttf outlines | cached |  | 74.49 ms |  |  | 2048 B |  | 1951 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 120.77 ms |  |  | 2048 B |  | 2019 B |
| gfx3 | text ttf text_edges | cached |  | 241.69 ms |  |  | 32.0 KB |  | 2079 B |
| gfx3 | text ttf text_edges flattened | cached |  | 80.88 ms |  |  | 32.0 KB |  | 911 B |
| gfx3 | text fon paragraph no wrap |  |  | 3.49 ms |  |  | 0 B |  | 1295 B |
| gfx3 | text fon paragraph no wrap | cached |  | 2.15 ms |  |  | 9010 B |  | 883 B |
| gfx3 | text vlw wrapped at words |  |  | 15.20 ms |  |  | 0 B |  | 1295 B |
| gfx3 | text vlw wrapped at words | cached |  | 4.71 ms |  |  | 12.7 KB |  | 927 B |
| gfx3 | text vlw wrapped centered |  |  | 19.80 ms |  |  | 0 B |  | 1232 B |
| gfx3 | text vlw wrapped centered | cached |  | 5.09 ms |  |  | 12.7 KB |  | 991 B |
| gfx3 | text vlw wrapped r90 |  |  | 22.95 ms |  |  | 0 B |  | 1599 B |
| gfx3 | text vlw wrapped r90 | cached |  | 4.48 ms |  |  | 12.9 KB |  | 991 B |
| gfx3 | text fon resized 13 to 18 |  |  | 104.31 ms |  |  | 0 B |  | 1679 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 7.21 ms |  |  | 17.7 KB |  | 1171 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 40.41 ms |  |  | 0 B |  | 1631 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 4.36 ms |  |  | 11.1 KB |  | 1279 B |
| gfx3 | text vlw gradient |  |  | 54.92 ms |  |  | 512 B |  | 2271 B |
| gfx3 | text vlw gradient | cached |  | 44.29 ms |  |  | 13.2 KB |  | 1715 B |
| gfx3 | arc 270deg 200x150 |  |  | 209.4 us |  |  | 0 B |  | 387 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 223.6 us |  |  | 0 B |  | 308 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 144.4 us |  |  | 0 B |  | 296 B |
| gfx3 | polyline zigzag 32pt |  |  | 632.2 us |  |  | 0 B |  | 56 B |
| gfx3 | polygon star 10pt alpha |  |  | 447.8 us |  |  | 0 B |  | 255 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 638.3 us |  |  | 0 B |  | 431 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 219.7 us |  |  | 0 B |  | 319 B |
| gfx3 | math isqrt x1024 |  |  | 726.5 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.2 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 592.8 us |  |  | 0 B |  | 79 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 72.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 714.7 us |  |  | 0 B |  | 95 B |
| gfx3 | math sin_deg x1024 |  |  | 148.6 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.1 us |  |  | 0 B |  | 320 B |
| shadow | button 120x40 r8 b16 | aa |  | 2.70 ms |  |  | 1024 B |  | 1263 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 2.68 ms |  |  | 1024 B |  | 1183 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 3.55 ms |  |  | 5120 B |  | 2191 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 3.41 ms |  |  | 12.8 KB |  | 2111 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 1.94 ms |  |  | 3364 B |  | 1855 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 1.80 ms |  |  | 3364 B |  | 1951 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.48 ms |  |  | 4096 B |  | 1971 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.56 ms |  |  | 22.1 KB |  | 1967 B |
| shadow | card 240x160 r12 b8 | aa |  | 3.33 ms |  |  | 1120 B |  | 1215 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 3.29 ms |  |  | 1120 B |  | 1231 B |
| shadow | card 240x160 r12 b24 | aa |  | 7.73 ms |  |  | 1024 B |  | 1263 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 7.70 ms |  |  | 1024 B |  | 1231 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 8.05 ms |  |  | 1024 B |  | 1279 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 7.99 ms |  |  | 1024 B |  | 1247 B |
| shadow | ellipse 120x120 b16 | aa |  | 9.85 ms |  |  | 1024 B |  | 1232 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 9.83 ms |  |  | 1024 B |  | 1279 B |
| shadow | path heart 2 cubics b16 | aa |  | 22.35 ms |  |  | 4096 B |  | 2335 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 13.82 ms |  |  | 41.9 KB |  | 2207 B |
| aa | line w1 290x190 | aa | 12.13 ms | 685.5 us | 17.70x | 308 B | 0 B | 435 B | 1151 B |
| aa | line w1 290x190 | aa+cache | 12.12 ms | 681.0 us | 17.80x | 308 B | 0 B | 435 B | 1119 B |
| aa | line w1 290x190 | canvas | 2.18 ms |  |  | 25.1 KB |  | 1280 B |  |
| aa | line w5 290x190 | aa | 12.76 ms | 1.27 ms | 10.02x | 308 B | 1516 B | 435 B | 959 B |
| aa | line w5 290x190 | aa+cache | 12.74 ms | 1.22 ms | 10.43x | 308 B | 1516 B | 435 B | 943 B |
| aa | line w5 290x190 | canvas | 2.76 ms |  |  | 41.1 KB |  | 1280 B |  |
| aa | line w3 short 20x6 | aa | 126.8 us | 52.2 us | 2.43x | 28 B | 0 B | 356 B | 1143 B |
| aa | line w3 short 20x6 | aa+cache | 114.3 us | 47.7 us | 2.40x | 28 B | 0 B | 435 B | 1111 B |
| aa | line w3 short 20x6 | canvas | 500.2 us |  |  | 10.2 KB |  | 1383 B |  |
| aa | polyline 32pt w3 round | aa | 13.68 ms | 8.64 ms | 1.58x | 1332 B | 0 B | 531 B | 1343 B |
| aa | polyline 32pt w3 round | aa+cache | 13.67 ms | 8.38 ms | 1.63x | 1332 B | 8956 B | 531 B | 1343 B |
| aa | polyline 32pt w3 round | canvas | 79.58 ms |  |  | 267.7 KB |  | 1375 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.78 ms | 4.61 ms | 2.77x | 4980 B | 4096 B | 575 B | 1379 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.78 ms | 2.64 ms | 4.85x | 4980 B | 10.4 KB | 575 B | 1151 B |
| aa | graph 101pt w4 bevel alpha | canvas | 8.83 ms |  |  | 45.5 KB |  | 1343 B |  |
| aa | graph tail 5pt clipped | aa | 233.7 us | 220.6 us | 1.06x | 3444 B | 512 B | 531 B | 991 B |
| aa | graph tail 5pt clipped | aa+cache | 221.8 us | 127.1 us | 1.74x | 3444 B | 512 B | 531 B | 1023 B |
| aa | graph tail 5pt clipped | canvas | 587.1 us |  |  | 11.3 KB |  | 1139 B |  |
| aa | polygon star w2 miter | aa | 5.41 ms | 1.99 ms | 2.72x | 4340 B | 2340 B | 499 B | 1011 B |
| aa | polygon star w2 miter | aa+cache | 5.40 ms | 1.88 ms | 2.88x | 4340 B | 2340 B | 499 B | 979 B |
| aa | polygon star w2 miter | canvas | 8.75 ms |  |  | 73.4 KB |  | 1343 B |  |
| aa | filled rrect 24x24 r6 | aa | 482.5 us | 141.4 us | 3.41x | 28 B | 512 B | 324 B | 755 B |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 99.3 us | 4.73x | 28 B | 512 B | 403 B | 723 B |
| aa | filled rrect 24x24 r6 | canvas | 328.9 us |  |  | 11.5 KB |  | 1399 B |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 796.8 us | 8.76x | 204 B | 1744 B | 403 B | 880 B |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 726.3 us | 9.59x | 204 B | 1744 B | 403 B | 863 B |
| aa | filled rrect 200x150 r24 | canvas | 6.50 ms |  |  | 17.6 KB |  | 1320 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.09 ms | 1.21 ms | 17.48x | 204 B | 2648 B | 419 B | 1036 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.08 ms | 1.09 ms | 19.38x | 204 B | 2648 B | 419 B | 1083 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.95 ms |  |  | 26.2 KB |  | 1519 B |  |
| aa | filled circle r8 | aa | 181.9 us | 108.0 us | 1.68x | 20 B | 512 B | 435 B | 831 B |
| aa | filled circle r8 | aa+cache | 169.4 us | 90.7 us | 1.87x | 20 B | 512 B | 435 B | 675 B |
| aa | filled circle r8 | canvas | 274.8 us |  |  | 11.5 KB |  | 1383 B |  |
| aa | filled circle r100 | aa | 8.18 ms | 1.31 ms | 6.24x | 204 B | 2496 B | 435 B | 768 B |
| aa | filled circle r100 | aa+cache | 8.16 ms | 1.26 ms | 6.46x | 204 B | 2496 B | 435 B | 815 B |
| aa | filled circle r100 | canvas | 8.10 ms |  |  | 25.3 KB |  | 1383 B |  |
| aa | filled arc 270deg r60 | aa | 6.53 ms | 756.8 us | 8.63x | 124 B | 1588 B | 435 B | 847 B |
| aa | filled arc 270deg r60 | aa+cache | 6.52 ms | 675.2 us | 9.65x | 124 B | 1588 B | 435 B | 831 B |
| aa | filled arc 270deg r60 | canvas | 2.66 ms |  |  | 17.6 KB |  | 1399 B |  |
| aa | arc 270deg r60 w4 | aa | 5.60 ms | 1.30 ms | 4.31x | 124 B | 2544 B | 388 B | 1083 B |
| aa | arc 270deg r60 w4 | aa+cache | 5.58 ms | 1000.0 us | 5.58x | 124 B | 2544 B | 467 B | 1183 B |
| aa | arc 270deg r60 w4 | canvas | 3.26 ms |  |  | 25.8 KB |  | 1407 B |  |
| aa | filled polygon star 10pt | canvas | 5.47 ms |  |  | 41.3 KB |  | 1311 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 5.47 ms |  |  | 41.3 KB |  | 1199 B |  |
| aa | paint rrect 200x150 linear | canvas | 15.06 ms |  |  | 18.7 KB |  | 1823 B |  |
| aa | paint rrect 200x150 radial | canvas | 26.49 ms |  |  | 18.7 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture | canvas | 18.11 ms |  |  | 17.7 KB |  | 1759 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 26.47 ms |  |  | 18.7 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 28.75 ms |  |  | 17.7 KB |  | 1903 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 16.31 ms |  |  | 18.8 KB |  | 1823 B |  |
| aa | paint circle r100 linear alpha | canvas | 21.59 ms |  |  | 26.5 KB |  | 1823 B |  |
| aa | paint rrect 24x24 linear | canvas | 857.6 us |  |  | 12.6 KB |  | 1759 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 7.09 ms |  |  | 43.3 KB |  | 1823 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 28.37 ms |  |  | 13.4 KB |  | 1871 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1149.48 ms | 67.77 ms | 16.96x | 0 B | 1024 B | 543 B | 1967 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1543.04 ms | 222.08 ms | 6.95x | 0 B | 1024 B | 735 B | 2015 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.23 ms | 15.73 ms | 1.92x | 0 B | 1024 B | 367 B | 1855 B |
| aa | filled path heart 2 cubics | canvas | 5.06 ms |  |  | 25.2 KB |  | 1423 B |  |
| aa | filled path circle r100 2 arcs | canvas | 8.32 ms |  |  | 25.3 KB |  | 1399 B |  |
| aa | filled path cloud 7 quads | canvas | 4.57 ms |  |  | 25.4 KB |  | 1503 B |  |
| aa | filled polygon star 10pt | aa |  | 1.29 ms |  |  | 1240 B |  | 863 B |
| aa | filled polygon star 10pt | aa+cache |  | 1.23 ms |  |  | 1240 B |  | 847 B |
| aa | filled polygon star 10pt evenodd | aa |  | 1.61 ms |  |  | 1240 B |  | 959 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.57 ms |  |  | 1240 B |  | 863 B |
| aa | paint rrect 200x150 linear | aa |  | 5.99 ms |  |  | 3280 B |  | 1727 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 5.78 ms |  |  | 3280 B |  | 1631 B |
| aa | paint rrect 200x150 radial | aa |  | 16.69 ms |  |  | 3280 B |  | 1679 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 16.48 ms |  |  | 3280 B |  | 1647 B |
| aa | paint rrect 200x150 texture | aa |  | 15.30 ms |  |  | 1744 B |  | 1375 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.15 ms |  |  | 1744 B |  | 1343 B |
| aa | paint rrect 200x150 radial focal | aa |  | 24.84 ms |  |  | 3280 B |  | 1679 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 24.65 ms |  |  | 3280 B |  | 1647 B |
| aa | paint rrect 200x150 conic | aa |  | 12.54 ms |  |  | 3280 B |  | 1503 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 12.40 ms |  |  | 3280 B |  | 1471 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.30 ms |  |  | 1744 B |  | 1615 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.17 ms |  |  | 1744 B |  | 1583 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.14 ms |  |  | 1744 B |  | 1503 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 17.00 ms |  |  | 1744 B |  | 1471 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 6.76 ms |  |  | 3280 B |  | 1679 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 6.55 ms |  |  | 3280 B |  | 1695 B |
| aa | paint circle r100 linear alpha | aa |  | 16.52 ms |  |  | 4544 B |  | 1391 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 16.31 ms |  |  | 4544 B |  | 1423 B |
| aa | paint rrect 24x24 linear | aa |  | 767.9 us |  |  | 1536 B |  | 1615 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 600.0 us |  |  | 1536 B |  | 1499 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 3.92 ms |  |  | 4460 B |  | 1471 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 3.72 ms |  |  | 4460 B |  | 1279 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.54 ms |  |  | 1024 B |  | 1823 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 221.92 ms |  |  | 1024 B |  | 1983 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.61 ms |  |  | 1024 B |  | 1935 B |
| aa | stroke circle r100 w3 | aa |  | 1.93 ms |  |  | 4052 B |  | 863 B |
| aa | stroke circle r100 w3 | aa+cache |  | 1.86 ms |  |  | 4052 B |  | 911 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 76.21 ms |  |  | 4096 B |  | 1567 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 21.58 ms |  |  | 122.9 KB |  | 1311 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 3.09 ms |  |  | 4096 B |  | 1727 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.03 ms |  |  | 8684 B |  | 1663 B |
| aa | filled path heart 2 cubics | aa |  | 1.16 ms |  |  | 2996 B |  | 1199 B |
| aa | filled path heart 2 cubics | aa+cache |  | 1.04 ms |  |  | 2996 B |  | 1247 B |
| aa | filled path circle r100 2 arcs | aa |  | 1.66 ms |  |  | 2784 B |  | 1295 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.48 ms |  |  | 2784 B |  | 1279 B |
| aa | filled path cloud 7 quads | aa |  | 938.3 us |  |  | 2956 B |  | 1295 B |
| aa | filled path cloud 7 quads | aa+cache |  | 786.4 us |  |  | 2956 B |  | 1183 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 1.71 ms |  |  | 1240 B |  | 831 B |
| aa | filled circle r100 alpha | aa+cache |  | 2.26 ms |  |  | 2496 B |  | 863 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.08 ms |  |  | 2996 B |  | 1015 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.31 ms |  |  | 2784 B |  | 767 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.11 ms |  |  | 20.6 KB |  | 1183 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.33 ms |  |  | 1536 B |  | 831 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.42 ms |  |  | 2124 B |  | 1007 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.40 ms |  |  | 2124 B |  | 975 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.21 ms |  |  | 18.5 KB |  | 1175 B |
| strips | text ttf paragraph | whole |  | 4.21 ms |  |  | 14.6 KB |  | 2099 B |
| strips | text ttf paragraph | strips |  | 5.54 ms |  |  | 14.3 KB |  | 2115 B |
| strips | filled rrect 200x150 r24 | whole |  | 700.7 us |  |  | 1744 B |  | 735 B |
| strips | filled rrect 200x150 r24 | strips |  | 735.9 us |  |  | 1104 B |  | 831 B |
| strips | rrect stroke 200x150 r24 w3 | whole |  | 1.09 ms |  |  | 2648 B |  | 955 B |
| strips | rrect stroke 200x150 r24 w3 | strips |  | 1.18 ms |  |  | 2512 B |  | 971 B |
| strips | graph 101pt w4 bevel alpha | whole |  | 2.66 ms |  |  | 10.5 KB |  | 1119 B |
| strips | graph 101pt w4 bevel alpha | strips |  | 2.89 ms |  |  | 7400 B |  | 1135 B |
| strips | filled rectangle 200x150 | whole |  | 116.8 us |  |  | 0 B |  | 47 B |
| strips | filled rectangle 200x150 | strips |  | 121.3 us |  |  | 0 B |  | 47 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.13 ms | 12.12 ms | 2.18 ms | 685.5 us | 681.0 us | 17.70x | 17.80x | 3.19x |
| line w5 290x190 | 12.76 ms | 12.74 ms | 2.76 ms | 1.27 ms | 1.22 ms | 10.02x | 10.43x | 2.26x |
| line w3 short 20x6 | 126.8 us | 114.3 us | 500.2 us | 52.2 us | 47.7 us | 2.43x | 2.40x | 10.49x |
| polyline 32pt w3 round | 13.68 ms | 13.67 ms | 79.58 ms | 8.64 ms | 8.38 ms | 1.58x | 1.63x | 9.50x |
| graph 101pt w4 bevel alpha | 12.78 ms | 12.78 ms | 8.83 ms | 4.61 ms | 2.64 ms | 2.77x | 4.85x | 3.35x |
| graph tail 5pt clipped | 233.7 us | 221.8 us | 587.1 us | 220.6 us | 127.1 us | 1.06x | 1.74x | 4.62x |
| polygon star w2 miter | 5.41 ms | 5.40 ms | 8.75 ms | 1.99 ms | 1.88 ms | 2.72x | 2.88x | 4.66x |
| filled rrect 24x24 r6 | 482.5 us | 470.0 us | 328.9 us | 141.4 us | 99.3 us | 3.41x | 4.73x | 3.31x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.50 ms | 796.8 us | 726.3 us | 8.76x | 9.59x | 8.96x |
| rrect stroke 200x150 r24 w3 | 21.09 ms | 21.08 ms | 2.95 ms | 1.21 ms | 1.09 ms | 17.48x | 19.38x | 2.71x |
| filled circle r8 | 181.9 us | 169.4 us | 274.8 us | 108.0 us | 90.7 us | 1.68x | 1.87x | 3.03x |
| filled circle r100 | 8.18 ms | 8.16 ms | 8.10 ms | 1.31 ms | 1.26 ms | 6.24x | 6.46x | 6.41x |
| filled arc 270deg r60 | 6.53 ms | 6.52 ms | 2.66 ms | 756.8 us | 675.2 us | 8.63x | 9.65x | 3.93x |
| arc 270deg r60 w4 | 5.60 ms | 5.58 ms | 3.26 ms | 1.30 ms | 1000.0 us | 4.31x | 5.58x | 3.26x |
| filled polygon star 10pt |  |  | 5.47 ms | 1.29 ms | 1.23 ms |  |  | 4.44x |
| filled polygon star 10pt evenodd |  |  | 5.47 ms | 1.61 ms | 1.57 ms |  |  | 3.49x |
| paint rrect 200x150 linear |  |  | 15.06 ms | 5.99 ms | 5.78 ms |  |  | 2.61x |
| paint rrect 200x150 radial |  |  | 26.49 ms | 16.69 ms | 16.48 ms |  |  | 1.61x |
| paint rrect 200x150 texture |  |  | 18.11 ms | 15.30 ms | 15.15 ms |  |  | 1.20x |
| paint rrect 200x150 radial focal |  |  | 26.47 ms | 24.84 ms | 24.65 ms |  |  | 1.07x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.75 ms | 17.14 ms | 17.00 ms |  |  | 1.69x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.31 ms | 6.76 ms | 6.55 ms |  |  | 2.49x |
| paint circle r100 linear alpha |  |  | 21.59 ms | 16.52 ms | 16.31 ms |  |  | 1.32x |
| paint rrect 24x24 linear |  |  | 857.6 us | 767.9 us | 600.0 us |  |  | 1.43x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.09 ms | 3.92 ms | 3.72 ms |  |  | 1.91x |
| paint stretch 32x32 to 200x150 nearest | 30.23 ms |  | 28.37 ms | 15.73 ms | 15.54 ms | 1.92x |  | 1.83x |
| paint stretch 32x32 to 200x150 bilinear | 1149.48 ms |  |  | 67.77 ms | 67.61 ms | 16.96x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1543.04 ms |  |  | 222.08 ms | 221.92 ms | 6.95x |  |  |
| filled path heart 2 cubics |  |  | 5.06 ms | 1.16 ms | 1.04 ms |  |  | 4.87x |
| filled path circle r100 2 arcs |  |  | 8.32 ms | 1.66 ms | 1.48 ms |  |  | 5.61x |
| filled path cloud 7 quads |  |  | 4.57 ms | 938.3 us | 786.4 us |  |  | 5.81x |
| paint rrect 200x150 conic |  |  |  | 12.54 ms | 12.40 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.30 ms | 76.17 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 1.93 ms | 1.86 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 76.21 ms | 21.58 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 3.09 ms | 2.03 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 1.71 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 2.26 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.08 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.31 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.11 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.33 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.42 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.40 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.21 ms |  |  |  |

