## esp32s3@240MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 69.9 us | 64.9 us | 1.08x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 318.4 us | 230.5 us | 1.38x | 0 B | 0 B | 79 B | 0 B |
| sram | line vertical 40 |  | 4027 ns | 3046 ns | 1.32x | 0 B | 0 B | 111 B | 39 B |
| sram | line diagonal 300x40 |  | 70.5 us | 49.4 us | 1.43x | 0 B | 0 B | 111 B | 39 B |
| sram | rectangle 200x40 |  | 13.0 us | 8265 ns | 1.57x | 0 B | 0 B | 111 B | 39 B |
| sram | filled rectangle 200x40 |  | 38.5 us | 38.6 us | 1.00x | 0 B | 0 B | 0 B | 51 B |
| sram | filled rectangle 200x40 alpha |  | 1.02 ms | 689.5 us | 1.48x | 0 B | 0 B | 287 B | 67 B |
| sram | ellipse 120x40 |  | 109.2 us | 67.4 us | 1.62x | 0 B | 0 B | 99 B | 72 B |
| sram | filled ellipse 120x40 |  | 89.3 us | 61.1 us | 1.46x | 0 B | 0 B | 239 B | 151 B |
| sram | filled ellipse 120x40 alpha |  | 564.1 us | 369.8 us | 1.53x | 0 B | 0 B | 527 B | 383 B |
| sram | rounded rectangle 200x40 r20x4 |  | 93.2 us | 20.6 us | 4.52x | 0 B | 0 B | 164 B | 167 B |
| sram | filled rounded rect 200x40 r20x4 |  | 99.4 us | 62.0 us | 1.60x | 0 B | 0 B | 367 B | 167 B |
| sram | arc quarter 60x20 |  | 54.9 us | 32.1 us | 1.71x | 0 B | 0 B | 131 B | 359 B |
| sram | filled arc quarter 60x20 |  | 49.0 us | 30.3 us | 1.62x | 0 B | 0 B | 271 B | 359 B |
| sram | polygon star 10pt small |  | 88.7 us | 45.4 us | 1.95x | 0 B | 0 B | 111 B | 103 B |
| sram | filled polygon star 10pt small evenodd |  | 230.6 us | 123.5 us | 1.87x | 0 B | 0 B | 79 B | 223 B |
| sram | aa line w1 300x40 | aa | 2.86 ms | 867.0 us | 3.30x | 308 B | 0 B | 435 B | 1567 B |
| sram | aa line w1 300x40 | aa+cache | 2.85 ms | 487.7 us | 5.84x | 308 B | 8192 B | 435 B | 959 B |
| sram | aa line w3 short 20x6 | aa | 126.8 us | 114.1 us | 1.11x | 28 B | 0 B | 435 B | 1439 B |
| sram | aa line w3 short 20x6 | aa+cache | 114.3 us | 104.6 us | 1.09x | 28 B | 512 B | 435 B | 863 B |
| sram | aa polyline 32pt w3 round | aa | 5.09 ms | 21.90 ms | 0.23x | 1332 B | 0 B | 531 B | 1999 B |
| sram | aa polyline 32pt w3 round | aa+cache | 5.07 ms | 3.32 ms | 1.53x | 1332 B | 8192 B | 531 B | 1023 B |
| sram | aa polygon star small w2 miter | aa | 1.25 ms | 1.19 ms | 1.05x | 3700 B | 0 B | 499 B | 1823 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.24 ms | 523.5 us | 2.37x | 3700 B | 8192 B | 499 B | 931 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 6.16 ms | 733.4 us | 8.40x | 204 B | 0 B | 419 B | 1871 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 6.15 ms | 407.6 us | 15.09x | 204 B | 8192 B | 419 B | 1067 B |
| sram | aa arc 270deg r20 w4 | aa | 1.24 ms | 1.14 ms | 1.09x | 44 B | 0 B | 467 B | 1871 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.22 ms | 485.7 us | 2.52x | 44 B | 8192 B | 467 B | 1035 B |
| sram | aa filled circle r8 | aa | 181.9 us | 127.9 us | 1.42x | 20 B | 0 B | 435 B | 1351 B |
| sram | aa filled circle r8 | aa+cache | 169.4 us | 127.5 us | 1.33x | 20 B | 512 B | 435 B | 775 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.41 ms | 303.7 us | 7.92x | 204 B | 0 B | 403 B | 1487 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.39 ms | 295.6 us | 8.10x | 204 B | 6640 B | 403 B | 871 B |
| sram | ega 4bpp point x1000 |  | 4.19 ms | 4.26 ms | 0.98x | 0 B | 0 B | 175 B | 64 B |
| sram | ega 4bpp ellipse 120x40 |  | 975.3 us | 148.9 us | 6.55x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 338.1 us | 179.2 us | 1.89x | 0 B | 0 B | 319 B | 203 B |
| sram | 1bpp point x1000 |  | 372.8 us | 305.7 us | 1.22x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 4 B |
| sram | copy 888 to 565 64x40 |  | 1.55 ms | 279.8 us | 5.55x | 0 B | 0 B | 271 B | 79 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 506.4 us | 468.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 78.4 us | 72.2 us | 1.09x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 497.5 us | 314.3 us | 1.58x | 80 B | 0 B | 419 B | 1207 B |
| sram | text fon label | cached | 209.9 us | 225.2 us | 0.93x | 6212 B | 6985 B | 579 B | 975 B |
| sram | text vlw label |  | 4.41 ms | 656.1 us | 6.72x | 120 B | 0 B | 623 B | 1256 B |
| sram | text vlw label | cached | 289.7 us | 284.7 us | 1.02x | 6232 B | 7731 B | 815 B | 975 B |
| sram | text fon 3 lines |  | 3.95 ms | 2.46 ms | 1.61x | 80 B | 0 B | 544 B | 1423 B |
| sram | text fon 3 lines | cached | 1.71 ms | 1.79 ms | 0.96x | 17.2 KB | 7840 B | 815 B | 911 B |
| sram | text vlw 3 lines |  | 43.93 ms | 5.46 ms | 8.04x | 120 B | 0 B | 623 B | 1535 B |
| sram | text vlw 3 lines | cached | 2.27 ms | 2.13 ms | 1.07x | 17.4 KB | 10010 B | 815 B | 1023 B |
| sram | text ttf label |  | 116.87 ms | 5.97 ms | 19.57x | 3488 B | 1536 B | 1347 B | 2419 B |
| sram | text ttf label | cached | 332.1 us | 312.6 us | 1.06x | 9020 B | 9366 B | 1347 B | 2067 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.12 ms |  |  | 0 B |  | 1855 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 1.44 ms |  |  | 1024 B |  | 1215 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 1.94 ms |  |  | 0 B |  | 3103 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 1.60 ms |  |  | 6528 B |  | 1919 B |
| draw | point x1000 |  | 318.5 us | 234.7 us | 1.36x | 0 B | 0 B | 0 B | 95 B |
| draw | line horizontal 300 |  | 2719 ns | 2019 ns | 1.35x | 0 B | 0 B | 111 B | 39 B |
| draw | line vertical 220 |  | 16.1 us | 13.6 us | 1.18x | 0 B | 0 B | 32 B | 39 B |
| draw | line diagonal 290x190 |  | 223.1 us | 120.0 us | 1.86x | 0 B | 0 B | 32 B | 39 B |
| draw | line short 20x6 |  | 9993 ns | 6088 ns | 1.64x | 0 B | 0 B | 111 B | 0 B |
| draw | line mostly offscreen |  | 249.3 us | 133.6 us | 1.87x | 0 B | 0 B | 32 B | 39 B |
| draw | rectangle 200x150 |  | 29.6 us | 21.2 us | 1.40x | 0 B | 0 B | 111 B | 0 B |
| draw | filled rectangle 200x150 |  | 142.6 us | 142.7 us | 1.00x | 0 B | 0 B | 0 B | 51 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1198 ns | 1236 ns | 0.97x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 320x240 |  | 348.3 us | 322.4 us | 1.08x | 0 B | 0 B | 0 B | 51 B |
| draw | filled rectangle 200x150 alpha |  | 3.83 ms | 2.58 ms | 1.48x | 0 B | 0 B | 287 B | 271 B |
| draw | ellipse 200x150 |  | 217.6 us | 230.4 us | 0.94x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 200x150 |  | 346.3 us | 257.4 us | 1.35x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 16x16 |  | 27.0 us | 17.4 us | 1.55x | 0 B | 0 B | 239 B | 151 B |
| draw | filled ellipse 200x150 clipped |  | 226.4 us | 114.1 us | 1.98x | 0 B | 0 B | 176 B | 103 B |
| draw | filled ellipse 200x150 alpha |  | 3.26 ms | 2.16 ms | 1.51x | 0 B | 0 B | 527 B | 304 B |
| draw | rounded rectangle 200x150 r24x18 |  | 127.8 us | 69.7 us | 1.83x | 0 B | 0 B | 243 B | 88 B |
| draw | filled rounded rect 200x150 r24x18 |  | 294.0 us | 231.2 us | 1.27x | 0 B | 0 B | 367 B | 88 B |
| draw | arc quarter 100x75 |  | 94.0 us | 101.4 us | 0.93x | 0 B | 0 B | 131 B | 359 B |
| draw | filled arc quarter 100x75 |  | 162.7 us | 111.2 us | 1.46x | 0 B | 0 B | 192 B | 280 B |
| draw | polygon star 10pt |  | 390.9 us | 213.3 us | 1.83x | 0 B | 0 B | 111 B | 24 B |
| draw | filled polygon star 10pt evenodd |  | 1.19 ms | 656.1 us | 1.82x | 0 B | 0 B | 287 B | 367 B |
| draw | copy 565 to 565 64x40 |  | 29.2 us | 22.9 us | 1.27x | 0 B | 0 B | 151 B | 79 B |
| draw | copy 888 to 565 64x40 |  | 1.55 ms | 279.8 us | 5.55x | 0 B | 0 B | 271 B | 79 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 506.4 us | 468.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 387.8 us | 353.5 us | 1.10x | 0 B | 0 B | 151 B | 0 B |
| text | text fon label |  | 497.5 us | 314.3 us | 1.58x | 80 B | 0 B | 623 B | 1207 B |
| text | text fon label | cached | 209.9 us | 225.2 us | 0.93x | 6212 B | 6985 B | 687 B | 835 B |
| text | text vlw label |  | 4.41 ms | 653.2 us | 6.75x | 120 B | 0 B | 479 B | 1535 B |
| text | text vlw label | cached | 289.8 us | 284.6 us | 1.02x | 6232 B | 7731 B | 579 B | 863 B |
| text | text fon paragraph |  | 12.04 ms | 7.50 ms | 1.60x | 80 B | 0 B | 623 B | 1344 B |
| text | text fon paragraph | cached | 5.29 ms | 5.46 ms | 0.97x | 24.4 KB | 9010 B | 767 B | 911 B |
| text | text vlw paragraph |  | 122.70 ms | 16.52 ms | 7.43x | 168 B | 0 B | 623 B | 1456 B |
| text | text vlw paragraph | cached | 7.27 ms | 6.51 ms | 1.12x | 24.8 KB | 12.7 KB | 623 B | 1023 B |
| text | text fon paragraph alpha |  | 12.96 ms | 10.31 ms | 1.26x | 80 B | 0 B | 623 B | 1695 B |
| text | text fon paragraph alpha | cached | 6.21 ms | 8.26 ms | 0.75x | 24.4 KB | 9010 B | 623 B | 1071 B |
| text | text vlw paragraph alpha |  | 123.49 ms | 17.68 ms | 6.98x | 168 B | 0 B | 623 B | 1663 B |
| text | text vlw paragraph alpha | cached | 8.07 ms | 7.67 ms | 1.05x | 24.8 KB | 12.7 KB | 623 B | 1039 B |
| text | text vlw paragraph clipped 100x60 |  | 117.37 ms | 9.98 ms | 11.76x | 168 B | 0 B | 623 B | 1335 B |
| text | text vlw paragraph clipped 100x60 | cached | 1.92 ms | 1.95 ms | 0.98x | 24.8 KB | 9611 B | 815 B | 975 B |
| text | text ttf label |  | 116.86 ms | 5.98 ms | 19.54x | 3488 B | 1536 B | 1347 B | 2419 B |
| text | text ttf label | cached | 332.1 us | 312.5 us | 1.06x | 9020 B | 9366 B | 1347 B | 2067 B |
| text | text otf label |  | 8.12 ms | 8.00 ms | 1.01x | 3508 B | 1536 B | 1347 B | 2231 B |
| text | text otf label | cached | 329.1 us | 319.9 us | 1.03x | 9036 B | 14.1 KB | 1347 B | 2079 B |
| text | text ttf paragraph |  | 3238.32 ms | 102.48 ms | 31.60x | 3740 B | 1536 B | 1583 B | 2479 B |
| text | text ttf paragraph | cached | 7.02 ms | 5.65 ms | 1.24x | 28.1 KB | 14.6 KB | 1583 B | 2067 B |
| text | text otf paragraph |  | 176.52 ms | 165.28 ms | 1.07x | 4264 B | 1536 B | 1503 B | 2463 B |
| text | text otf paragraph | cached | 7.59 ms | 10.23 ms | 0.74x | 28.0 KB | 19.5 KB | 1503 B | 2079 B |
| image | photo jpg 320x240 |  | 57.91 ms | 57.86 ms | 1.00x | 5548 B | 8628 B | 703 B | 959 B |
| image | photo jpg at 1/2 |  | 54.41 ms | 28.09 ms | 1.94x | 5548 B | 7476 B | 624 B | 848 B |
| image | photo jpg at 1/8 |  | 12.93 ms | 7.91 ms | 1.64x | 5548 B | 7116 B | 511 B | 943 B |
| image | photo jpg clipped to 100x60 |  | 45.01 ms | 10.16 ms | 4.43x | 5548 B | 8628 B | 703 B | 927 B |
| image | photo jpg in 5 strips |  | 231.99 ms | 67.85 ms | 3.42x | 5548 B | 8628 B | 735 B | 975 B |
| image | photo png 320x240 |  | 310.34 ms | 49.33 ms | 6.29x | 43.9 KB | 37.6 KB | 927 B | 872 B |
| image | photo png clipped to 100x60 |  | 240.65 ms | 27.80 ms | 8.66x | 43.9 KB | 37.6 KB | 927 B | 1151 B |
| image | sprite png 64x64 alpha |  | 18.47 ms | 3.42 ms | 5.41x | 43.3 KB | 36.2 KB | 911 B | 880 B |
| image | tvg shield 24x24 |  | 875.7 us | 1.18 ms | 0.74x | 14.2 KB | 6024 B | 1895 B | 1655 B |
| image | tvg shield at 8x |  | 5.93 ms | 3.09 ms | 1.92x | 41.9 KB | 18.3 KB | 2032 B | 1791 B |
| image | tvg everything at 0.3 |  | 52.18 ms | 55.72 ms | 0.94x | 15.7 KB | 6628 B | 2367 B | 2303 B |
| image | svg dial 24x24 |  | 9.07 ms | 8.97 ms | 1.01x | 35.6 KB | 8116 B | 2719 B | 2387 B |
| image | svg dial at 8x |  | 16.66 ms | 13.50 ms | 1.23x | 63.4 KB | 19.3 KB | 2688 B | 2308 B |
| image | svg harbor 320x240 |  | 83.49 ms | 45.75 ms | 1.82x | 50.0 KB | 22.7 KB | 3087 B | 2463 B |
| image | photo jpg dimensions |  | 41.3 us | 15.7 us | 2.63x | 5548 B | 0 B | 259 B | 99 B |
| image | photo png dimensions |  | 2836 ns | 13.3 us | 0.21x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 39.46 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 64.91 ms |  |  | 39.9 KB |  | 1023 B |
| image | photo jpg turned 90 |  |  | 44.70 ms |  |  | 8628 B |  | 848 B |
| image | photo png turned 90 |  |  | 69.59 ms |  |  | 37.6 KB |  | 1071 B |
| image | photo jpg fit to 200x200 |  |  | 90.64 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 90.69 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 82.26 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 28.11 ms |  |  | 7476 B |  | 1295 B |
| image | photo jpg rotated 10deg |  |  | 331.41 ms |  |  | 27.3 KB |  | 2463 B |
| image | photo jpg rotated 10deg nearest |  |  | 136.58 ms |  |  | 25.4 KB |  | 2335 B |
| image | photo jpg in an ellipse |  |  | 78.16 ms |  |  | 48.9 KB |  | 2671 B |
| image | photo jpg dithered bayer |  |  | 110.93 ms |  |  | 37.2 KB |  | 2415 B |
| image | photo jpg either kind |  |  | 57.87 ms |  |  | 8628 B |  | 944 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 88.63 ms | 52.44 ms | 1.69x | 3956 B | 11.6 KB | 355 B | 1743 B |
| dither | photo 160x120 to ega nearest |  |  | 40.98 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 99.81 ms |  |  | 17.9 KB |  | 1743 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 21.07 ms |  |  | 9328 B |  | 1487 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 18.99 ms |  |  | 7536 B |  | 1439 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 14.60 ms |  |  | 7536 B |  | 1423 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 12.03 ms |  |  | 11.2 KB |  | 1583 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 18.73 ms |  |  | 12.2 KB |  | 1871 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 25.46 ms |  |  | 12.2 KB |  | 1871 B |
| dither | linear rrect 200x150 ega bayer |  |  | 54.49 ms |  |  | 22.2 KB |  | 2095 B |
| dither | color rrect 200x150 ega bayer |  |  | 22.97 ms |  |  | 9912 B |  | 1471 B |
| fmt | 1bpp filled rectangle 200x150 |  | 65.5 us | 64.6 us | 1.01x | 0 B | 0 B | 0 B | 159 B |
| fmt | 1bpp filled ellipse 200x150 |  | 316.9 us | 228.1 us | 1.39x | 0 B | 0 B | 303 B | 67 B |
| fmt | 1bpp text fon paragraph |  | 20.53 ms | 9.66 ms | 2.13x | 80 B | 0 B | 511 B | 1503 B |
| fmt | 1bpp line diagonal 290x190 |  | 268.1 us | 163.1 us | 1.64x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 6.22 ms | 338.6 us | 18.38x | 0 B | 0 B | 159 B | 191 B |
| fmt | rgb888 filled ellipse 200x150 |  | 4.82 ms | 459.6 us | 10.49x | 0 B | 0 B | 463 B | 131 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 265.9 us | 90.1 us | 2.95x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 633.0 us | 363.0 us | 1.74x | 0 B | 0 B | 116 B | 0 B |
| pixel | bitmap fill 320x240 |  | 677.3 us | 322.0 us | 2.10x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 254.2 us | 259.3 us | 0.98x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 94.37 ms |  |  | 1044 B |  | 1999 B |
| gfx3 | text ttf outlines | cached |  | 94.12 ms |  |  | 1044 B |  | 1855 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 131.84 ms |  |  | 1184 B |  | 2079 B |
| gfx3 | text ttf text_edges | cached |  | 237.69 ms |  |  | 32.0 KB |  | 2031 B |
| gfx3 | text ttf text_edges flattened | cached |  | 78.68 ms |  |  | 32.0 KB |  | 895 B |
| gfx3 | text fon paragraph no wrap |  |  | 6.27 ms |  |  | 0 B |  | 1360 B |
| gfx3 | text fon paragraph no wrap | cached |  | 4.93 ms |  |  | 9010 B |  | 991 B |
| gfx3 | text vlw wrapped at words |  |  | 16.98 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped at words | cached |  | 6.56 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped centered |  |  | 21.80 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped centered | cached |  | 7.12 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped r90 |  |  | 17.78 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped r90 | cached |  | 5.80 ms |  |  | 12.9 KB |  | 1071 B |
| gfx3 | text fon resized 13 to 18 |  |  | 107.67 ms |  |  | 0 B |  | 1679 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 10.68 ms |  |  | 17.7 KB |  | 1171 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 41.70 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 5.76 ms |  |  | 11.1 KB |  | 1135 B |
| gfx3 | text vlw gradient |  |  | 56.41 ms |  |  | 512 B |  | 2099 B |
| gfx3 | text vlw gradient | cached |  | 46.08 ms |  |  | 13.2 KB |  | 1587 B |
| gfx3 | arc 270deg 200x150 |  |  | 235.0 us |  |  | 0 B |  | 575 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 249.7 us |  |  | 0 B |  | 359 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 145.9 us |  |  | 0 B |  | 375 B |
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
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 885.1 us |  |  | 0 B |  | 320 B |
| shadow | button 120x40 r8 b16 | aa |  | 2.70 ms |  |  | 1024 B |  | 1199 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 2.68 ms |  |  | 1024 B |  | 1279 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 3.54 ms |  |  | 5120 B |  | 2111 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 3.38 ms |  |  | 12.8 KB |  | 2127 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 1.90 ms |  |  | 5472 B |  | 1951 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 1.78 ms |  |  | 6864 B |  | 1871 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.40 ms |  |  | 4096 B |  | 1920 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.57 ms |  |  | 22.8 KB |  | 2063 B |
| shadow | card 240x160 r12 b8 | aa |  | 3.31 ms |  |  | 1120 B |  | 1247 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 3.28 ms |  |  | 1120 B |  | 1279 B |
| shadow | card 240x160 r12 b24 | aa |  | 7.71 ms |  |  | 1024 B |  | 1247 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 7.70 ms |  |  | 1024 B |  | 1215 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 7.97 ms |  |  | 1024 B |  | 1263 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 7.95 ms |  |  | 1024 B |  | 1295 B |
| shadow | ellipse 120x120 b16 | aa |  | 9.84 ms |  |  | 1024 B |  | 1295 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 9.83 ms |  |  | 1024 B |  | 1263 B |
| shadow | path heart 2 cubics b16 | aa |  | 22.30 ms |  |  | 4096 B |  | 2319 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 13.86 ms |  |  | 53.1 KB |  | 2287 B |
| aa | line w1 290x190 | aa | 12.13 ms | 1.23 ms | 9.89x | 308 B | 4096 B | 435 B | 927 B |
| aa | line w1 290x190 | aa+cache | 12.12 ms | 1.19 ms | 10.19x | 308 B | 13.4 KB | 435 B | 1007 B |
| aa | line w1 290x190 | canvas | 2.18 ms |  |  | 25.1 KB |  | 1280 B |  |
| aa | line w5 290x190 | aa | 12.76 ms | 1.63 ms | 7.81x | 308 B | 4096 B | 435 B | 1039 B |
| aa | line w5 290x190 | aa+cache | 12.74 ms | 1.59 ms | 8.03x | 308 B | 15.1 KB | 435 B | 959 B |
| aa | line w5 290x190 | canvas | 2.76 ms |  |  | 41.1 KB |  | 1280 B |  |
| aa | line w3 short 20x6 | aa | 126.8 us | 199.7 us | 0.63x | 28 B | 512 B | 356 B | 895 B |
| aa | line w3 short 20x6 | aa+cache | 114.3 us | 134.9 us | 0.85x | 28 B | 512 B | 435 B | 959 B |
| aa | line w3 short 20x6 | canvas | 500.2 us |  |  | 10.2 KB |  | 1383 B |  |
| aa | polyline 32pt w3 round | aa | 13.68 ms | 18.10 ms | 0.76x | 1332 B | 4096 B | 531 B | 1487 B |
| aa | polyline 32pt w3 round | aa+cache | 13.67 ms | 9.02 ms | 1.52x | 1332 B | 117.0 KB | 531 B | 1231 B |
| aa | polyline 32pt w3 round | canvas | 79.58 ms |  |  | 267.7 KB |  | 1375 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 12.78 ms | 5.36 ms | 2.38x | 4980 B | 4096 B | 575 B | 1247 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 12.78 ms | 2.97 ms | 4.30x | 4980 B | 100.4 KB | 575 B | 959 B |
| aa | graph 101pt w4 bevel alpha | canvas | 8.83 ms |  |  | 45.5 KB |  | 1343 B |  |
| aa | graph tail 5pt clipped | aa | 233.7 us | 249.8 us | 0.94x | 3444 B | 512 B | 531 B | 1007 B |
| aa | graph tail 5pt clipped | aa+cache | 221.8 us | 190.6 us | 1.16x | 3444 B | 512 B | 531 B | 911 B |
| aa | graph tail 5pt clipped | canvas | 587.1 us |  |  | 11.3 KB |  | 1139 B |  |
| aa | polygon star w2 miter | aa | 5.41 ms | 2.35 ms | 2.30x | 4340 B | 4096 B | 499 B | 1055 B |
| aa | polygon star w2 miter | aa+cache | 5.40 ms | 2.24 ms | 2.41x | 4340 B | 33.9 KB | 499 B | 975 B |
| aa | polygon star w2 miter | canvas | 8.75 ms |  |  | 73.4 KB |  | 1343 B |  |
| aa | filled rrect 24x24 r6 | aa | 482.5 us | 164.3 us | 2.94x | 28 B | 512 B | 324 B | 943 B |
| aa | filled rrect 24x24 r6 | aa+cache | 470.0 us | 147.1 us | 3.20x | 28 B | 512 B | 403 B | 871 B |
| aa | filled rrect 24x24 r6 | canvas | 328.9 us |  |  | 11.5 KB |  | 1399 B |  |
| aa | filled rrect 200x150 r24 | aa | 6.98 ms | 952.2 us | 7.33x | 204 B | 4096 B | 403 B | 1103 B |
| aa | filled rrect 200x150 r24 | aa+cache | 6.97 ms | 921.7 us | 7.56x | 204 B | 9912 B | 403 B | 871 B |
| aa | filled rrect 200x150 r24 | canvas | 6.50 ms |  |  | 17.6 KB |  | 1320 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 21.09 ms | 1.32 ms | 15.93x | 204 B | 4096 B | 419 B | 1099 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 21.08 ms | 1.24 ms | 17.06x | 204 B | 26.8 KB | 419 B | 1067 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 2.95 ms |  |  | 26.2 KB |  | 1519 B |  |
| aa | filled circle r8 | aa | 181.9 us | 156.6 us | 1.16x | 20 B | 512 B | 435 B | 807 B |
| aa | filled circle r8 | aa+cache | 169.4 us | 128.5 us | 1.32x | 20 B | 512 B | 435 B | 863 B |
| aa | filled circle r8 | canvas | 274.8 us |  |  | 11.5 KB |  | 1383 B |  |
| aa | filled circle r100 | aa | 8.18 ms | 1.68 ms | 4.86x | 204 B | 4096 B | 435 B | 1007 B |
| aa | filled circle r100 | aa+cache | 8.16 ms | 1.64 ms | 4.99x | 204 B | 11.7 KB | 435 B | 975 B |
| aa | filled circle r100 | canvas | 8.10 ms |  |  | 25.3 KB |  | 1383 B |  |
| aa | filled arc 270deg r60 | aa | 6.53 ms | 905.8 us | 7.21x | 124 B | 4096 B | 435 B | 831 B |
| aa | filled arc 270deg r60 | aa+cache | 6.52 ms | 865.8 us | 7.53x | 124 B | 10.3 KB | 435 B | 879 B |
| aa | filled arc 270deg r60 | canvas | 2.66 ms |  |  | 17.6 KB |  | 1399 B |  |
| aa | arc 270deg r60 w4 | aa | 5.60 ms | 1.36 ms | 4.12x | 124 B | 4096 B | 388 B | 1199 B |
| aa | arc 270deg r60 w4 | aa+cache | 5.58 ms | 1.22 ms | 4.57x | 124 B | 19.7 KB | 467 B | 1167 B |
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
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1149.48 ms | 67.84 ms | 16.94x | 0 B | 4096 B | 543 B | 1935 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1543.04 ms | 222.15 ms | 6.95x | 0 B | 4096 B | 735 B | 1904 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 30.23 ms | 15.79 ms | 1.91x | 0 B | 4096 B | 367 B | 1823 B |
| aa | filled path heart 2 cubics | canvas | 5.06 ms |  |  | 25.2 KB |  | 1423 B |  |
| aa | filled path circle r100 2 arcs | canvas | 8.32 ms |  |  | 25.3 KB |  | 1399 B |  |
| aa | filled path cloud 7 quads | canvas | 4.57 ms |  |  | 25.4 KB |  | 1503 B |  |
| aa | filled polygon star 10pt | aa |  | 1.68 ms |  |  | 4096 B |  | 895 B |
| aa | filled polygon star 10pt | aa+cache |  | 1.65 ms |  |  | 12.7 KB |  | 783 B |
| aa | filled polygon star 10pt evenodd | aa |  | 1.73 ms |  |  | 4096 B |  | 1007 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 1.69 ms |  |  | 12.7 KB |  | 863 B |
| aa | paint rrect 200x150 linear | aa |  | 12.19 ms |  |  | 5120 B |  | 1663 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.04 ms |  |  | 11.2 KB |  | 1679 B |
| aa | paint rrect 200x150 radial | aa |  | 22.01 ms |  |  | 5120 B |  | 1695 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 21.84 ms |  |  | 11.2 KB |  | 1695 B |
| aa | paint rrect 200x150 texture | aa |  | 15.46 ms |  |  | 4096 B |  | 1359 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 15.37 ms |  |  | 9912 B |  | 1327 B |
| aa | paint rrect 200x150 radial focal | aa |  | 31.26 ms |  |  | 5120 B |  | 1695 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 31.14 ms |  |  | 11.2 KB |  | 1663 B |
| aa | paint rrect 200x150 conic | aa |  | 18.92 ms |  |  | 5120 B |  | 1487 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 18.83 ms |  |  | 11.2 KB |  | 1455 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 76.49 ms |  |  | 4096 B |  | 1599 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 76.42 ms |  |  | 9912 B |  | 1567 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 17.31 ms |  |  | 4096 B |  | 1487 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 17.23 ms |  |  | 9912 B |  | 1455 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 12.94 ms |  |  | 5120 B |  | 1711 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 12.82 ms |  |  | 11.2 KB |  | 1631 B |
| aa | paint circle r100 linear alpha | aa |  | 16.51 ms |  |  | 5376 B |  | 1375 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 16.36 ms |  |  | 13.7 KB |  | 1407 B |
| aa | paint rrect 24x24 linear | aa |  | 820.5 us |  |  | 1536 B |  | 1515 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 696.7 us |  |  | 1536 B |  | 1483 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 4.69 ms |  |  | 5120 B |  | 1312 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 4.47 ms |  |  | 35.2 KB |  | 1423 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 15.75 ms |  |  | 9336 B |  | 1791 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 222.09 ms |  |  | 9336 B |  | 1951 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 67.80 ms |  |  | 9336 B |  | 1903 B |
| aa | stroke circle r100 w3 | aa |  | 2.12 ms |  |  | 4096 B |  | 944 B |
| aa | stroke circle r100 w3 | aa+cache |  | 2.07 ms |  |  | 26.9 KB |  | 991 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 72.26 ms |  |  | 4096 B |  | 1503 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 22.43 ms |  |  | 173.5 KB |  | 1215 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 6.97 ms |  |  | 4096 B |  | 1951 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 2.44 ms |  |  | 25.5 KB |  | 1647 B |
| aa | filled path heart 2 cubics | aa |  | 1.44 ms |  |  | 4096 B |  | 1375 B |
| aa | filled path heart 2 cubics | aa+cache |  | 1.35 ms |  |  | 14.0 KB |  | 1279 B |
| aa | filled path circle r100 2 arcs | aa |  | 2.07 ms |  |  | 4096 B |  | 1391 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 1.86 ms |  |  | 12.2 KB |  | 1311 B |
| aa | filled path cloud 7 quads | aa |  | 1.14 ms |  |  | 4096 B |  | 1279 B |
| aa | filled path cloud 7 quads | aa+cache |  | 999.9 us |  |  | 10.9 KB |  | 1151 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 2.88 ms |  |  | 12.7 KB |  | 927 B |
| aa | filled circle r100 alpha | aa+cache |  | 4.17 ms |  |  | 11.7 KB |  | 927 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 1.33 ms |  |  | 14.0 KB |  | 1199 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 1.67 ms |  |  | 12.2 KB |  | 831 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 1.15 ms |  |  | 20.6 KB |  | 1183 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 1.74 ms |  |  | 12.8 KB |  | 911 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 1.81 ms |  |  | 13.4 KB |  | 927 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 1.77 ms |  |  | 13.5 KB |  | 1087 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 1.21 ms |  |  | 18.5 KB |  | 1096 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 12.13 ms | 12.12 ms | 2.18 ms | 1.23 ms | 1.19 ms | 9.89x | 10.19x | 1.83x |
| line w5 290x190 | 12.76 ms | 12.74 ms | 2.76 ms | 1.63 ms | 1.59 ms | 7.81x | 8.03x | 1.74x |
| line w3 short 20x6 | 126.8 us | 114.3 us | 500.2 us | 199.7 us | 134.9 us | 0.63x | 0.85x | 3.71x |
| polyline 32pt w3 round | 13.68 ms | 13.67 ms | 79.58 ms | 18.10 ms | 9.02 ms | 0.76x | 1.52x | 8.82x |
| graph 101pt w4 bevel alpha | 12.78 ms | 12.78 ms | 8.83 ms | 5.36 ms | 2.97 ms | 2.38x | 4.30x | 2.97x |
| graph tail 5pt clipped | 233.7 us | 221.8 us | 587.1 us | 249.8 us | 190.6 us | 0.94x | 1.16x | 3.08x |
| polygon star w2 miter | 5.41 ms | 5.40 ms | 8.75 ms | 2.35 ms | 2.24 ms | 2.30x | 2.41x | 3.90x |
| filled rrect 24x24 r6 | 482.5 us | 470.0 us | 328.9 us | 164.3 us | 147.1 us | 2.94x | 3.20x | 2.24x |
| filled rrect 200x150 r24 | 6.98 ms | 6.97 ms | 6.50 ms | 952.2 us | 921.7 us | 7.33x | 7.56x | 7.06x |
| rrect stroke 200x150 r24 w3 | 21.09 ms | 21.08 ms | 2.95 ms | 1.32 ms | 1.24 ms | 15.93x | 17.06x | 2.39x |
| filled circle r8 | 181.9 us | 169.4 us | 274.8 us | 156.6 us | 128.5 us | 1.16x | 1.32x | 2.14x |
| filled circle r100 | 8.18 ms | 8.16 ms | 8.10 ms | 1.68 ms | 1.64 ms | 4.86x | 4.99x | 4.95x |
| filled arc 270deg r60 | 6.53 ms | 6.52 ms | 2.66 ms | 905.8 us | 865.8 us | 7.21x | 7.53x | 3.07x |
| arc 270deg r60 w4 | 5.60 ms | 5.58 ms | 3.26 ms | 1.36 ms | 1.22 ms | 4.12x | 4.57x | 2.67x |
| filled polygon star 10pt |  |  | 5.47 ms | 1.68 ms | 1.65 ms |  |  | 3.31x |
| filled polygon star 10pt evenodd |  |  | 5.47 ms | 1.73 ms | 1.69 ms |  |  | 3.23x |
| paint rrect 200x150 linear |  |  | 15.06 ms | 12.19 ms | 12.04 ms |  |  | 1.25x |
| paint rrect 200x150 radial |  |  | 26.49 ms | 22.01 ms | 21.84 ms |  |  | 1.21x |
| paint rrect 200x150 texture |  |  | 18.11 ms | 15.46 ms | 15.37 ms |  |  | 1.18x |
| paint rrect 200x150 radial focal |  |  | 26.47 ms | 31.26 ms | 31.14 ms |  |  | 0.85x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 28.75 ms | 17.31 ms | 17.23 ms |  |  | 1.67x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 16.31 ms | 12.94 ms | 12.82 ms |  |  | 1.27x |
| paint circle r100 linear alpha |  |  | 21.59 ms | 16.51 ms | 16.36 ms |  |  | 1.32x |
| paint rrect 24x24 linear |  |  | 857.6 us | 820.5 us | 696.7 us |  |  | 1.23x |
| paint stroke rrect 200x150 w8 linear |  |  | 7.09 ms | 4.69 ms | 4.47 ms |  |  | 1.58x |
| paint stretch 32x32 to 200x150 nearest | 30.23 ms |  | 28.37 ms | 15.79 ms | 15.75 ms | 1.91x |  | 1.80x |
| paint stretch 32x32 to 200x150 bilinear | 1149.48 ms |  |  | 67.84 ms | 67.80 ms | 16.94x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1543.04 ms |  |  | 222.15 ms | 222.09 ms | 6.95x |  |  |
| filled path heart 2 cubics |  |  | 5.06 ms | 1.44 ms | 1.35 ms |  |  | 3.76x |
| filled path circle r100 2 arcs |  |  | 8.32 ms | 2.07 ms | 1.86 ms |  |  | 4.48x |
| filled path cloud 7 quads |  |  | 4.57 ms | 1.14 ms | 999.9 us |  |  | 4.57x |
| paint rrect 200x150 conic |  |  |  | 18.92 ms | 18.83 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 76.49 ms | 76.42 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.12 ms | 2.07 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 72.26 ms | 22.43 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 6.97 ms | 2.44 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 2.88 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 4.17 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 1.33 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 1.67 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 1.15 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 1.74 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 1.81 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 1.77 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 1.21 ms |  |  |  |

