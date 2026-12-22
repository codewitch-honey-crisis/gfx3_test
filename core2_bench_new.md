## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x | 0 B | 0 B | 79 B | 0 B |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x | 0 B | 0 B | 111 B | 79 B |
| sram | line vertical 40 |  | 5814 ns | 5436 ns | 1.07x | 0 B | 0 B | 111 B | 79 B |
| sram | line diagonal 300x40 |  | 85.9 us | 59.9 us | 1.43x | 0 B | 0 B | 111 B | 39 B |
| sram | rectangle 200x40 |  | 17.4 us | 13.0 us | 1.34x | 0 B | 0 B | 111 B | 39 B |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.97x | 0 B | 0 B | 0 B | 51 B |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x | 0 B | 0 B | 271 B | 287 B |
| sram | ellipse 120x40 |  | 145.2 us | 84.8 us | 1.71x | 0 B | 0 B | 99 B | 167 B |
| sram | filled ellipse 120x40 |  | 114.5 us | 70.8 us | 1.62x | 0 B | 0 B | 239 B | 167 B |
| sram | filled ellipse 120x40 alpha |  | 776.6 us | 488.4 us | 1.59x | 0 B | 0 B | 511 B | 399 B |
| sram | rounded rectangle 200x40 r20x4 |  | 111.3 us | 27.8 us | 4.00x | 0 B | 0 B | 243 B | 167 B |
| sram | filled rounded rect 200x40 r20x4 |  | 112.6 us | 68.8 us | 1.64x | 0 B | 0 B | 367 B | 167 B |
| sram | arc quarter 60x20 |  | 66.2 us | 40.0 us | 1.66x | 0 B | 0 B | 131 B | 375 B |
| sram | filled arc quarter 60x20 |  | 60.5 us | 36.5 us | 1.66x | 0 B | 0 B | 271 B | 375 B |
| sram | polygon star 10pt small |  | 114.0 us | 58.6 us | 1.95x | 0 B | 0 B | 111 B | 103 B |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 198.7 us | 1.82x | 0 B | 0 B | 287 B | 223 B |
| sram | aa line w1 300x40 | aa | 4.12 ms | 1.19 ms | 3.46x | 308 B | 0 B | 451 B | 1599 B |
| sram | aa line w1 300x40 | aa+cache | 4.11 ms | 1.13 ms | 3.62x | 308 B | 8192 B | 451 B | 831 B |
| sram | aa line w3 short 20x6 | aa | 166.2 us | 248.8 us | 0.67x | 28 B | 0 B | 451 B | 1567 B |
| sram | aa line w3 short 20x6 | aa+cache | 154.4 us | 248.4 us | 0.62x | 28 B | 512 B | 451 B | 911 B |
| sram | aa polyline 32pt w3 round | aa | 6.62 ms | 27.82 ms | 0.24x | 1396 B | 0 B | 531 B | 2047 B |
| sram | aa polyline 32pt w3 round | aa+cache | 6.61 ms | 4.34 ms | 1.52x | 1396 B | 8192 B | 531 B | 1215 B |
| sram | aa polygon star small w2 miter | aa | 1.61 ms | 1.51 ms | 1.07x | 3828 B | 0 B | 420 B | 1791 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.59 ms | 1.02 ms | 1.57x | 3828 B | 8192 B | 499 B | 1039 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.67 ms | 1.09 ms | 7.02x | 212 B | 0 B | 308 B | 1919 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.66 ms | 1.00 ms | 7.65x | 212 B | 8192 B | 387 B | 1067 B |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 1.45 ms | 1.04x | 44 B | 0 B | 483 B | 1871 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 941.1 us | 1.59x | 44 B | 8192 B | 483 B | 1035 B |
| sram | aa filled circle r8 | aa | 219.8 us | 236.9 us | 0.93x | 20 B | 0 B | 356 B | 1367 B |
| sram | aa filled circle r8 | aa+cache | 208.0 us | 236.4 us | 0.88x | 20 B | 512 B | 435 B | 791 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 430.3 us | 6.64x | 212 B | 0 B | 403 B | 1399 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 451.9 us | 6.30x | 212 B | 6640 B | 403 B | 887 B |
| sram | ega 4bpp point x1000 |  | 4.78 ms | 5.46 ms | 0.87x | 0 B | 0 B | 175 B | 143 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.1 us | 5.68x | 0 B | 0 B | 303 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.1 us | 1.73x | 0 B | 0 B | 383 B | 203 B |
| sram | 1bpp point x1000 |  | 485.3 us | 380.6 us | 1.27x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x | 0 B | 0 B | 151 B | 79 B |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.8 us | 608.3 us | 1.07x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 748.2 us | 1.09 ms | 0.68x | 84 B | 0 B | 511 B | 1279 B |
| sram | text fon label | cached | 265.1 us | 319.5 us | 0.83x | 6492 B | 6985 B | 579 B | 819 B |
| sram | text vlw label |  | 6.12 ms | 1.31 ms | 4.68x | 120 B | 0 B | 495 B | 1335 B |
| sram | text vlw label | cached | 364.9 us | 364.8 us | 1.00x | 6488 B | 7731 B | 579 B | 823 B |
| sram | text fon 3 lines |  | 6.13 ms | 8.59 ms | 0.71x | 84 B | 0 B | 575 B | 1279 B |
| sram | text fon 3 lines | cached | 2.15 ms | 2.28 ms | 0.94x | 17.5 KB | 7840 B | 579 B | 911 B |
| sram | text vlw 3 lines |  | 61.05 ms | 11.32 ms | 5.39x | 120 B | 0 B | 495 B | 1535 B |
| sram | text vlw 3 lines | cached | 2.85 ms | 2.73 ms | 1.04x | 17.7 KB | 10010 B | 687 B | 1023 B |
| sram | text ttf label |  | 166.18 ms | 7.25 ms | 22.93x | 3584 B | 1536 B | 1347 B | 2403 B |
| sram | text ttf label | cached | 410.3 us | 396.0 us | 1.04x | 9312 B | 9366 B | 1347 B | 2051 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 3.27 ms |  |  | 0 B |  | 1760 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.32 ms |  |  | 1024 B |  | 1231 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 2.65 ms |  |  | 0 B |  | 3103 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 4.34 ms |  |  | 6528 B |  | 1967 B |
| draw | point x1000 |  | 1.13 ms | 1.01 ms | 1.12x | 0 B | 0 B | 111 B | 48 B |
| draw | line horizontal 300 |  | 3182 ns | 2207 ns | 1.44x | 0 B | 0 B | 111 B | 39 B |
| draw | line vertical 220 |  | 24.8 us | 27.2 us | 0.91x | 0 B | 0 B | 32 B | 0 B |
| draw | line diagonal 290x190 |  | 282.0 us | 146.1 us | 1.93x | 0 B | 0 B | 335 B | 255 B |
| draw | line short 20x6 |  | 12.4 us | 7365 ns | 1.69x | 0 B | 0 B | 111 B | 39 B |
| draw | line mostly offscreen |  | 320.5 us | 163.8 us | 1.96x | 0 B | 0 B | 256 B | 0 B |
| draw | rectangle 200x150 |  | 42.4 us | 38.6 us | 1.10x | 0 B | 0 B | 335 B | 255 B |
| draw | filled rectangle 200x150 |  | 4.73 ms | 4.74 ms | 1.00x | 0 B | 0 B | 143 B | 271 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1481 ns | 1578 ns | 0.94x | 0 B | 0 B | 79 B | 79 B |
| draw | filled rectangle 320x240 |  | 10.86 ms | 10.86 ms | 1.00x | 0 B | 0 B | 64 B | 192 B |
| draw | filled rectangle 200x150 alpha |  | 9.95 ms | 8.08 ms | 1.23x | 0 B | 0 B | 271 B | 287 B |
| draw | ellipse 200x150 |  | 380.6 us | 392.9 us | 0.97x | 0 B | 0 B | 160 B | 304 B |
| draw | filled ellipse 200x150 |  | 3.55 ms | 3.44 ms | 1.03x | 0 B | 0 B | 463 B | 383 B |
| draw | filled ellipse 16x16 |  | 35.6 us | 21.2 us | 1.68x | 0 B | 0 B | 239 B | 167 B |
| draw | filled ellipse 200x150 clipped |  | 300.6 us | 133.6 us | 2.25x | 0 B | 0 B | 400 B | 240 B |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.04 ms | 1.27x | 0 B | 0 B | 511 B | 399 B |
| draw | rounded rectangle 200x150 r24x18 |  | 170.9 us | 111.1 us | 1.54x | 0 B | 0 B | 368 B | 383 B |
| draw | filled rounded rect 200x150 r24x18 |  | 4.83 ms | 4.76 ms | 1.01x | 0 B | 0 B | 367 B | 383 B |
| draw | arc quarter 100x75 |  | 113.8 us | 126.7 us | 0.90x | 0 B | 0 B | 131 B | 415 B |
| draw | filled arc quarter 100x75 |  | 202.1 us | 133.0 us | 1.52x | 0 B | 0 B | 495 B | 591 B |
| draw | polygon star 10pt |  | 703.1 us | 471.1 us | 1.49x | 0 B | 0 B | 335 B | 319 B |
| draw | filled polygon star 10pt evenodd |  | 2.86 ms | 2.04 ms | 1.40x | 0 B | 0 B | 319 B | 431 B |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.0 us | 1.28x | 0 B | 0 B | 303 B | 175 B |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 79 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.9 us | 608.3 us | 1.09x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 9.15 ms | 9.06 ms | 1.01x | 0 B | 0 B | 303 B | 175 B |
| text | text fon label |  | 748.2 us | 1.09 ms | 0.68x | 84 B | 0 B | 383 B | 1207 B |
| text | text fon label | cached | 265.1 us | 319.6 us | 0.83x | 6492 B | 6985 B | 815 B | 819 B |
| text | text vlw label |  | 6.12 ms | 1.31 ms | 4.69x | 120 B | 0 B | 495 B | 1335 B |
| text | text vlw label | cached | 364.9 us | 364.8 us | 1.00x | 6488 B | 7731 B | 579 B | 879 B |
| text | text fon paragraph |  | 20.49 ms | 27.92 ms | 0.73x | 84 B | 0 B | 575 B | 1344 B |
| text | text fon paragraph | cached | 8.75 ms | 8.92 ms | 0.98x | 24.8 KB | 9010 B | 815 B | 975 B |
| text | text vlw paragraph |  | 174.77 ms | 39.60 ms | 4.41x | 168 B | 0 B | 575 B | 1535 B |
| text | text vlw paragraph | cached | 13.86 ms | 13.05 ms | 1.06x | 25.2 KB | 12.7 KB | 815 B | 1023 B |
| text | text fon paragraph alpha |  | 21.24 ms | 23.90 ms | 0.89x | 84 B | 0 B | 575 B | 1679 B |
| text | text fon paragraph alpha | cached | 9.92 ms | 12.53 ms | 0.79x | 24.8 KB | 9010 B | 579 B | 992 B |
| text | text vlw paragraph alpha |  | 175.80 ms | 40.65 ms | 4.33x | 168 B | 0 B | 575 B | 1647 B |
| text | text vlw paragraph alpha | cached | 14.83 ms | 14.29 ms | 1.04x | 25.2 KB | 12.7 KB | 815 B | 1039 B |
| text | text vlw paragraph clipped 100x60 |  | 163.71 ms | 24.52 ms | 6.68x | 168 B | 0 B | 575 B | 1335 B |
| text | text vlw paragraph clipped 100x60 | cached | 2.52 ms | 2.59 ms | 0.97x | 25.2 KB | 9611 B | 815 B | 1023 B |
| text | text ttf label |  | 166.22 ms | 7.24 ms | 22.95x | 3584 B | 1536 B | 1347 B | 2324 B |
| text | text ttf label | cached | 410.3 us | 396.0 us | 1.04x | 9312 B | 9366 B | 1503 B | 1972 B |
| text | text otf label |  | 10.19 ms | 9.88 ms | 1.03x | 3580 B | 1536 B | 1347 B | 2231 B |
| text | text otf label | cached | 405.9 us | 405.9 us | 1.00x | 9344 B | 14.1 KB | 1347 B | 1919 B |
| text | text ttf paragraph |  | 4593.03 ms | 129.20 ms | 35.55x | 3836 B | 1536 B | 1583 B | 2403 B |
| text | text ttf paragraph | cached | 12.71 ms | 10.77 ms | 1.18x | 28.5 KB | 14.6 KB | 1583 B | 2111 B |
| text | text otf paragraph |  | 228.06 ms | 225.45 ms | 1.01x | 4360 B | 1536 B | 1504 B | 2463 B |
| text | text otf paragraph | cached | 14.27 ms | 19.11 ms | 0.75x | 28.4 KB | 19.5 KB | 1503 B | 2079 B |
| image | photo jpg 320x240 |  | 88.42 ms | 96.24 ms | 0.92x | 5868 B | 8628 B | 751 B | 959 B |
| image | photo jpg at 1/2 |  | 70.37 ms | 43.11 ms | 1.63x | 5868 B | 7476 B | 751 B | 927 B |
| image | photo jpg at 1/8 |  | 19.05 ms | 11.06 ms | 1.72x | 5868 B | 7116 B | 703 B | 911 B |
| image | photo jpg clipped to 100x60 |  | 60.38 ms | 14.84 ms | 4.07x | 5868 B | 8628 B | 703 B | 911 B |
| image | photo jpg in 5 strips |  | 321.44 ms | 111.35 ms | 2.89x | 5868 B | 8628 B | 735 B | 959 B |
| image | photo png 320x240 |  | 442.96 ms | 99.31 ms | 4.46x | 44.0 KB | 37.6 KB | 943 B | 1151 B |
| image | photo png clipped to 100x60 |  | 333.80 ms | 44.50 ms | 7.50x | 44.0 KB | 37.6 KB | 943 B | 1071 B |
| image | sprite png 64x64 alpha |  | 27.48 ms | 5.70 ms | 4.82x | 43.3 KB | 36.2 KB | 959 B | 1103 B |
| image | tvg shield 24x24 |  | 968.7 us | 1.34 ms | 0.72x | 14.4 KB | 5864 B | 1800 B | 1775 B |
| image | tvg shield at 8x |  | 12.05 ms | 8.18 ms | 1.47x | 41.9 KB | 18.1 KB | 1879 B | 1759 B |
| image | tvg everything at 0.3 |  | 58.14 ms | 69.00 ms | 0.84x | 16.0 KB | 6468 B | 2415 B | 2319 B |
| image | photo jpg dimensions |  | 46.8 us | 32.1 us | 1.46x | 5868 B | 0 B | 180 B | 99 B |
| image | photo png dimensions |  | 9699 ns | 23.1 us | 0.42x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 58.53 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 102.23 ms |  |  | 39.9 KB |  | 1167 B |
| image | photo jpg turned 90 |  |  | 77.83 ms |  |  | 8628 B |  | 959 B |
| image | photo png turned 90 |  |  | 152.98 ms |  |  | 37.6 KB |  | 975 B |
| image | photo jpg fit to 200x200 |  |  | 140.58 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 140.60 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 133.87 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 43.93 ms |  |  | 7476 B |  | 1327 B |
| image | photo jpg rotated 10deg |  |  | 443.26 ms |  |  | 27.3 KB |  | 2511 B |
| image | photo jpg rotated 10deg nearest |  |  | 204.15 ms |  |  | 25.4 KB |  | 2383 B |
| image | photo jpg in an ellipse |  |  | 124.99 ms |  |  | 48.9 KB |  | 2671 B |
| image | photo jpg dithered bayer |  |  | 177.33 ms |  |  | 37.2 KB |  | 2431 B |
| image | photo jpg either kind |  |  | 96.31 ms |  |  | 8628 B |  | 991 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 100.48 ms | 67.97 ms | 1.48x | 4084 B | 11.6 KB | 371 B | 1759 B |
| dither | photo 160x120 to ega nearest |  |  | 46.45 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 122.33 ms |  |  | 17.9 KB |  | 1775 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 28.34 ms |  |  | 9328 B |  | 1519 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 23.98 ms |  |  | 7536 B |  | 1471 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 23.06 ms |  |  | 7536 B |  | 1455 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 21.57 ms |  |  | 11.2 KB |  | 1599 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 28.89 ms |  |  | 12.2 KB |  | 1887 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 28.92 ms |  |  | 12.2 KB |  | 1887 B |
| dither | linear rrect 200x150 ega bayer |  |  | 66.22 ms |  |  | 22.2 KB |  | 2063 B |
| dither | color rrect 200x150 ega bayer |  |  | 26.71 ms |  |  | 9912 B |  | 1487 B |
| fmt | 1bpp filled rectangle 200x150 |  | 77.0 us | 77.3 us | 1.00x | 0 B | 0 B | 0 B | 159 B |
| fmt | 1bpp filled ellipse 200x150 |  | 414.8 us | 274.1 us | 1.51x | 0 B | 0 B | 447 B | 67 B |
| fmt | 1bpp text fon paragraph |  | 27.26 ms | 21.66 ms | 1.26x | 84 B | 0 B | 559 B | 1503 B |
| fmt | 1bpp line diagonal 290x190 |  | 336.6 us | 192.4 us | 1.75x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 15.28 ms | 6.74 ms | 2.27x | 0 B | 0 B | 159 B | 191 B |
| fmt | rgb888 filled ellipse 200x150 |  | 11.63 ms | 5.67 ms | 2.05x | 0 B | 0 B | 463 B | 351 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 278.4 us | 90.0 us | 3.09x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 747.7 us | 388.2 us | 1.93x | 0 B | 0 B | 111 B | 0 B |
| pixel | bitmap fill 320x240 |  | 10.99 ms | 10.86 ms | 1.01x | 0 B | 0 B | 111 B | 159 B |
| pixel | bitmap clear 320x240 |  | 10.86 ms | 10.88 ms | 1.00x | 0 B | 0 B | 79 B | 79 B |
| gfx3 | text ttf outlines |  |  | 105.15 ms |  |  | 1044 B |  | 1935 B |
| gfx3 | text ttf outlines | cached |  | 105.00 ms |  |  | 1044 B |  | 1791 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 169.26 ms |  |  | 1184 B |  | 2000 B |
| gfx3 | text ttf text_edges | cached |  | 371.09 ms |  |  | 32.0 KB |  | 2015 B |
| gfx3 | text ttf text_edges flattened | cached |  | 141.68 ms |  |  | 32.0 KB |  | 879 B |
| gfx3 | text fon paragraph no wrap |  |  | 26.38 ms |  |  | 0 B |  | 1439 B |
| gfx3 | text fon paragraph no wrap | cached |  | 8.28 ms |  |  | 9010 B |  | 848 B |
| gfx3 | text vlw wrapped at words |  |  | 40.28 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped at words | cached |  | 13.11 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped centered |  |  | 48.65 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped centered | cached |  | 14.05 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped r90 |  |  | 41.93 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped r90 | cached |  | 12.52 ms |  |  | 12.9 KB |  | 1039 B |
| gfx3 | text fon resized 13 to 18 |  |  | 166.18 ms |  |  | 0 B |  | 1679 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 18.89 ms |  |  | 17.7 KB |  | 1327 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 81.07 ms |  |  | 0 B |  | 1695 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 9.71 ms |  |  | 11.1 KB |  | 1247 B |
| gfx3 | text vlw gradient |  |  | 102.70 ms |  |  | 512 B |  | 2207 B |
| gfx3 | text vlw gradient | cached |  | 65.74 ms |  |  | 13.2 KB |  | 1603 B |
| gfx3 | arc 270deg 200x150 |  |  | 345.7 us |  |  | 0 B |  | 591 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.07 ms |  |  | 0 B |  | 591 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 189.5 us |  |  | 0 B |  | 400 B |
| gfx3 | polyline zigzag 32pt |  |  | 5.77 ms |  |  | 0 B |  | 319 B |
| gfx3 | polygon star 10pt alpha |  |  | 715.3 us |  |  | 0 B |  | 367 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.04 ms |  |  | 0 B |  | 431 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.48 ms |  |  | 0 B |  | 208 B |
| gfx3 | math isqrt x1024 |  |  | 873.2 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.0 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 695.3 us |  |  | 0 B |  | 79 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 709.9 us |  |  | 0 B |  | 63 B |
| gfx3 | math sin_deg x1024 |  |  | 188.0 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.28 ms |  |  | 0 B |  | 415 B |
| shadow | button 120x40 r8 b16 | aa |  | 4.28 ms |  |  | 1024 B |  | 1263 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 4.27 ms |  |  | 1024 B |  | 1167 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 4.70 ms |  |  | 5120 B |  | 2159 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 4.86 ms |  |  | 12.8 KB |  | 2159 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 4.65 ms |  |  | 5472 B |  | 1856 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 4.59 ms |  |  | 6864 B |  | 1775 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.43 ms |  |  | 4096 B |  | 2095 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.73 ms |  |  | 22.8 KB |  | 1863 B |
| shadow | card 240x160 r12 b8 | aa |  | 5.59 ms |  |  | 1120 B |  | 1199 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 5.56 ms |  |  | 1120 B |  | 1152 B |
| shadow | card 240x160 r12 b24 | aa |  | 13.57 ms |  |  | 1024 B |  | 1199 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 13.54 ms |  |  | 1024 B |  | 1152 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 13.96 ms |  |  | 1024 B |  | 1200 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 13.94 ms |  |  | 1024 B |  | 1184 B |
| shadow | ellipse 120x120 b16 | aa |  | 14.42 ms |  |  | 1024 B |  | 1311 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 14.40 ms |  |  | 1024 B |  | 1279 B |
| shadow | path heart 2 cubics b16 | aa |  | 27.72 ms |  |  | 4096 B |  | 2303 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 19.94 ms |  |  | 53.1 KB |  | 2271 B |
| aa | line w1 290x190 | aa | 17.63 ms | 3.70 ms | 4.76x | 308 B | 4096 B | 451 B | 1055 B |
| aa | line w1 290x190 | aa+cache | 17.62 ms | 3.71 ms | 4.75x | 308 B | 13.4 KB | 372 B | 944 B |
| aa | line w1 290x190 | canvas | 3.44 ms |  |  | 25.1 KB |  | 1343 B |  |
| aa | line w5 290x190 | aa | 18.57 ms | 4.11 ms | 4.52x | 308 B | 4096 B | 451 B | 976 B |
| aa | line w5 290x190 | aa+cache | 18.56 ms | 4.17 ms | 4.45x | 308 B | 15.1 KB | 372 B | 944 B |
| aa | line w5 290x190 | canvas | 4.80 ms |  |  | 41.1 KB |  | 1247 B |  |
| aa | line w3 short 20x6 | aa | 166.2 us | 290.5 us | 0.57x | 28 B | 512 B | 372 B | 943 B |
| aa | line w3 short 20x6 | aa+cache | 154.4 us | 272.7 us | 0.57x | 28 B | 512 B | 451 B | 911 B |
| aa | line w3 short 20x6 | canvas | 545.4 us |  |  | 10.3 KB |  | 1367 B |  |
| aa | polyline 32pt w3 round | aa | 23.11 ms | 29.23 ms | 0.79x | 1396 B | 4096 B | 452 B | 1471 B |
| aa | polyline 32pt w3 round | aa+cache | 23.11 ms | 17.22 ms | 1.34x | 1396 B | 117.0 KB | 531 B | 1039 B |
| aa | polyline 32pt w3 round | canvas | 119.93 ms |  |  | 267.8 KB |  | 1375 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.35 ms | 7.19 ms | 2.27x | 4980 B | 4096 B | 607 B | 1279 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.33 ms | 5.76 ms | 2.84x | 4980 B | 100.4 KB | 575 B | 1055 B |
| aa | graph 101pt w4 bevel alpha | canvas | 13.88 ms |  |  | 45.8 KB |  | 1327 B |  |
| aa | graph tail 5pt clipped | aa | 298.1 us | 357.1 us | 0.83x | 3444 B | 512 B | 531 B | 871 B |
| aa | graph tail 5pt clipped | aa+cache | 276.6 us | 321.0 us | 0.86x | 3444 B | 512 B | 531 B | 839 B |
| aa | graph tail 5pt clipped | canvas | 604.3 us |  |  | 11.5 KB |  | 1056 B |  |
| aa | polygon star w2 miter | aa | 7.70 ms | 4.93 ms | 1.56x | 4340 B | 4096 B | 499 B | 1071 B |
| aa | polygon star w2 miter | aa+cache | 7.67 ms | 4.99 ms | 1.54x | 4340 B | 33.9 KB | 420 B | 960 B |
| aa | polygon star w2 miter | canvas | 15.00 ms |  |  | 73.4 KB |  | 1327 B |  |
| aa | filled rrect 24x24 r6 | aa | 560.8 us | 321.3 us | 1.75x | 28 B | 512 B | 403 B | 1007 B |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 273.1 us | 2.01x | 28 B | 512 B | 324 B | 808 B |
| aa | filled rrect 24x24 r6 | canvas | 466.2 us |  |  | 11.7 KB |  | 1383 B |  |
| aa | filled rrect 200x150 r24 | aa | 12.71 ms | 5.99 ms | 2.12x | 212 B | 4096 B | 403 B | 1119 B |
| aa | filled rrect 200x150 r24 | aa+cache | 12.69 ms | 6.08 ms | 2.09x | 212 B | 9912 B | 403 B | 1087 B |
| aa | filled rrect 200x150 r24 | canvas | 13.65 ms |  |  | 17.7 KB |  | 1304 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.54 ms | 2.54 ms | 10.45x | 212 B | 4096 B | 387 B | 1167 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.53 ms | 2.58 ms | 10.27x | 212 B | 26.8 KB | 308 B | 1056 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.99 ms |  |  | 26.2 KB |  | 1383 B |  |
| aa | filled circle r8 | aa | 219.8 us | 278.4 us | 0.79x | 20 B | 512 B | 435 B | 744 B |
| aa | filled circle r8 | aa+cache | 208.0 us | 236.4 us | 0.88x | 20 B | 512 B | 435 B | 791 B |
| aa | filled circle r8 | canvas | 402.6 us |  |  | 11.6 KB |  | 1367 B |  |
| aa | filled circle r100 | aa | 16.73 ms | 8.15 ms | 2.05x | 212 B | 4096 B | 435 B | 1023 B |
| aa | filled circle r100 | aa+cache | 16.72 ms | 8.31 ms | 2.01x | 212 B | 11.7 KB | 435 B | 991 B |
| aa | filled circle r100 | canvas | 16.96 ms |  |  | 25.4 KB |  | 1599 B |  |
| aa | filled arc 270deg r60 | aa | 9.33 ms | 1.76 ms | 5.30x | 132 B | 4096 B | 356 B | 1039 B |
| aa | filled arc 270deg r60 | aa+cache | 9.32 ms | 1.81 ms | 5.14x | 132 B | 10.3 KB | 435 B | 911 B |
| aa | filled arc 270deg r60 | canvas | 4.82 ms |  |  | 17.6 KB |  | 1383 B |  |
| aa | arc 270deg r60 w4 | aa | 6.78 ms | 2.27 ms | 2.99x | 132 B | 4096 B | 483 B | 1135 B |
| aa | arc 270deg r60 w4 | aa+cache | 6.77 ms | 2.19 ms | 3.09x | 132 B | 19.7 KB | 483 B | 1039 B |
| aa | arc 270deg r60 w4 | canvas | 4.62 ms |  |  | 25.8 KB |  | 1424 B |  |
| aa | filled polygon star 10pt | canvas | 11.82 ms |  |  | 41.4 KB |  | 1216 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.86 ms |  |  | 41.4 KB |  | 1199 B |  |
| aa | paint rrect 200x150 linear | canvas | 22.03 ms |  |  | 18.8 KB |  | 1744 B |  |
| aa | paint rrect 200x150 radial | canvas | 35.27 ms |  |  | 18.8 KB |  | 1935 B |  |
| aa | paint rrect 200x150 texture | canvas | 25.34 ms |  |  | 17.7 KB |  | 1759 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 35.30 ms |  |  | 18.8 KB |  | 1935 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 36.67 ms |  |  | 17.7 KB |  | 1903 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 23.81 ms |  |  | 18.9 KB |  | 1823 B |  |
| aa | paint circle r100 linear alpha | canvas | 30.60 ms |  |  | 26.5 KB |  | 1823 B |  |
| aa | paint rrect 24x24 linear | canvas | 956.5 us |  |  | 12.8 KB |  | 1611 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 10.72 ms |  |  | 43.3 KB |  | 1823 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 35.76 ms |  |  | 13.7 KB |  | 1871 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1207.73 ms | 92.51 ms | 13.05x | 0 B | 4096 B | 448 B | 1967 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1837.66 ms | 286.17 ms | 6.42x | 0 B | 4096 B | 656 B | 2015 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.39 ms | 26.65 ms | 1.48x | 0 B | 4096 B | 288 B | 1855 B |
| aa | filled path heart 2 cubics | canvas | 10.64 ms |  |  | 25.2 KB |  | 1631 B |  |
| aa | filled path circle r100 2 arcs | canvas | 17.16 ms |  |  | 25.4 KB |  | 1383 B |  |
| aa | filled path cloud 7 quads | canvas | 9.21 ms |  |  | 25.4 KB |  | 1391 B |  |
| aa | filled polygon star 10pt | aa |  | 4.62 ms |  |  | 4096 B |  | 959 B |
| aa | filled polygon star 10pt | aa+cache |  | 4.81 ms |  |  | 12.7 KB |  | 991 B |
| aa | filled polygon star 10pt evenodd | aa |  | 4.10 ms |  |  | 4096 B |  | 1007 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 4.29 ms |  |  | 12.7 KB |  | 879 B |
| aa | paint rrect 200x150 linear | aa |  | 21.46 ms |  |  | 5120 B |  | 1584 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 21.62 ms |  |  | 11.2 KB |  | 1695 B |
| aa | paint rrect 200x150 radial | aa |  | 35.66 ms |  |  | 5120 B |  | 1711 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 35.80 ms |  |  | 11.2 KB |  | 1679 B |
| aa | paint rrect 200x150 texture | aa |  | 24.87 ms |  |  | 4096 B |  | 1375 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.93 ms |  |  | 9912 B |  | 1343 B |
| aa | paint rrect 200x150 radial focal | aa |  | 46.91 ms |  |  | 5120 B |  | 1600 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 47.04 ms |  |  | 11.2 KB |  | 1647 B |
| aa | paint rrect 200x150 conic | aa |  | 28.99 ms |  |  | 5120 B |  | 1424 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 29.12 ms |  |  | 11.2 KB |  | 1471 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 103.93 ms |  |  | 4096 B |  | 1615 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.98 ms |  |  | 9912 B |  | 1583 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.28 ms |  |  | 4096 B |  | 1424 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.35 ms |  |  | 9912 B |  | 1471 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 22.21 ms |  |  | 5120 B |  | 1727 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 22.36 ms |  |  | 11.2 KB |  | 1695 B |
| aa | paint circle r100 linear alpha | aa |  | 26.66 ms |  |  | 5376 B |  | 1455 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 26.87 ms |  |  | 13.7 KB |  | 1423 B |
| aa | paint rrect 24x24 linear | aa |  | 870.9 us |  |  | 1536 B |  | 1631 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 814.4 us |  |  | 1536 B |  | 1647 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 6.59 ms |  |  | 5120 B |  | 1471 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 6.73 ms |  |  | 35.2 KB |  | 1296 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.68 ms |  |  | 9336 B |  | 1823 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 286.19 ms |  |  | 9336 B |  | 1983 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.54 ms |  |  | 9336 B |  | 1935 B |
| aa | stroke circle r100 w3 | aa |  | 4.16 ms |  |  | 4096 B |  | 1039 B |
| aa | stroke circle r100 w3 | aa+cache |  | 4.27 ms |  |  | 26.9 KB |  | 928 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 101.50 ms |  |  | 4096 B |  | 1519 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.28 ms |  |  | 173.5 KB |  | 1311 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 9.44 ms |  |  | 4096 B |  | 1999 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 4.68 ms |  |  | 25.5 KB |  | 1663 B |
| aa | filled path heart 2 cubics | aa |  | 4.00 ms |  |  | 4096 B |  | 1295 B |
| aa | filled path heart 2 cubics | aa+cache |  | 4.33 ms |  |  | 14.0 KB |  | 1359 B |
| aa | filled path circle r100 2 arcs | aa |  | 8.08 ms |  |  | 4096 B |  | 1407 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 8.21 ms |  |  | 12.2 KB |  | 1279 B |
| aa | filled path cloud 7 quads | aa |  | 3.33 ms |  |  | 4096 B |  | 1327 B |
| aa | filled path cloud 7 quads | aa+cache |  | 3.64 ms |  |  | 10.9 KB |  | 1359 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 15.03 ms |  |  | 12.7 KB |  | 959 B |
| aa | filled circle r100 alpha | aa+cache |  | 20.85 ms |  |  | 11.7 KB |  | 959 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 4.45 ms |  |  | 14.0 KB |  | 1215 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 8.25 ms |  |  | 12.2 KB |  | 943 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 6.47 ms |  |  | 20.6 KB |  | 1167 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 5.43 ms |  |  | 12.8 KB |  | 1039 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 9.16 ms |  |  | 13.4 KB |  | 1119 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 9.00 ms |  |  | 13.5 KB |  | 1103 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.53 ms |  |  | 18.5 KB |  | 1359 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.63 ms | 17.62 ms | 3.44 ms | 3.70 ms | 3.71 ms | 4.76x | 4.75x | 0.93x |
| line w5 290x190 | 18.57 ms | 18.56 ms | 4.80 ms | 4.11 ms | 4.17 ms | 4.52x | 4.45x | 1.15x |
| line w3 short 20x6 | 166.2 us | 154.4 us | 545.4 us | 290.5 us | 272.7 us | 0.57x | 0.57x | 2.00x |
| polyline 32pt w3 round | 23.11 ms | 23.11 ms | 119.93 ms | 29.23 ms | 17.22 ms | 0.79x | 1.34x | 6.96x |
| graph 101pt w4 bevel alpha | 16.35 ms | 16.33 ms | 13.88 ms | 7.19 ms | 5.76 ms | 2.27x | 2.84x | 2.41x |
| graph tail 5pt clipped | 298.1 us | 276.6 us | 604.3 us | 357.1 us | 321.0 us | 0.83x | 0.86x | 1.88x |
| polygon star w2 miter | 7.70 ms | 7.67 ms | 15.00 ms | 4.93 ms | 4.99 ms | 1.56x | 1.54x | 3.01x |
| filled rrect 24x24 r6 | 560.8 us | 549.2 us | 466.2 us | 321.3 us | 273.1 us | 1.75x | 2.01x | 1.71x |
| filled rrect 200x150 r24 | 12.71 ms | 12.69 ms | 13.65 ms | 5.99 ms | 6.08 ms | 2.12x | 2.09x | 2.24x |
| rrect stroke 200x150 r24 w3 | 26.54 ms | 26.53 ms | 4.99 ms | 2.54 ms | 2.58 ms | 10.45x | 10.27x | 1.93x |
| filled circle r8 | 219.8 us | 208.0 us | 402.6 us | 278.4 us | 236.4 us | 0.79x | 0.88x | 1.70x |
| filled circle r100 | 16.73 ms | 16.72 ms | 16.96 ms | 8.15 ms | 8.31 ms | 2.05x | 2.01x | 2.04x |
| filled arc 270deg r60 | 9.33 ms | 9.32 ms | 4.82 ms | 1.76 ms | 1.81 ms | 5.30x | 5.14x | 2.66x |
| arc 270deg r60 w4 | 6.78 ms | 6.77 ms | 4.62 ms | 2.27 ms | 2.19 ms | 2.99x | 3.09x | 2.11x |
| filled polygon star 10pt |  |  | 11.82 ms | 4.62 ms | 4.81 ms |  |  | 2.46x |
| filled polygon star 10pt evenodd |  |  | 11.86 ms | 4.10 ms | 4.29 ms |  |  | 2.76x |
| paint rrect 200x150 linear |  |  | 22.03 ms | 21.46 ms | 21.62 ms |  |  | 1.02x |
| paint rrect 200x150 radial |  |  | 35.27 ms | 35.66 ms | 35.80 ms |  |  | 0.99x |
| paint rrect 200x150 texture |  |  | 25.34 ms | 24.87 ms | 24.93 ms |  |  | 1.02x |
| paint rrect 200x150 radial focal |  |  | 35.30 ms | 46.91 ms | 47.04 ms |  |  | 0.75x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.67 ms | 27.28 ms | 27.35 ms |  |  | 1.34x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.81 ms | 22.21 ms | 22.36 ms |  |  | 1.06x |
| paint circle r100 linear alpha |  |  | 30.60 ms | 26.66 ms | 26.87 ms |  |  | 1.14x |
| paint rrect 24x24 linear |  |  | 956.5 us | 870.9 us | 814.4 us |  |  | 1.17x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.72 ms | 6.59 ms | 6.73 ms |  |  | 1.59x |
| paint stretch 32x32 to 200x150 nearest | 39.39 ms |  | 35.76 ms | 26.65 ms | 26.68 ms | 1.48x |  | 1.34x |
| paint stretch 32x32 to 200x150 bilinear | 1207.73 ms |  |  | 92.51 ms | 92.54 ms | 13.05x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1837.66 ms |  |  | 286.17 ms | 286.19 ms | 6.42x |  |  |
| filled path heart 2 cubics |  |  | 10.64 ms | 4.00 ms | 4.33 ms |  |  | 2.46x |
| filled path circle r100 2 arcs |  |  | 17.16 ms | 8.08 ms | 8.21 ms |  |  | 2.09x |
| filled path cloud 7 quads |  |  | 9.21 ms | 3.33 ms | 3.64 ms |  |  | 2.53x |
| paint rrect 200x150 conic |  |  |  | 28.99 ms | 29.12 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 103.93 ms | 103.98 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 4.16 ms | 4.27 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 101.50 ms | 48.28 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 9.44 ms | 4.68 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 15.03 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 20.85 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 4.45 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 8.25 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 6.47 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 5.43 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 9.16 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 9.00 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.53 ms |  |  |  |

