## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x | 0 B | 0 B | 111 B | 79 B |
| sram | line vertical 40 |  | 5814 ns | 5436 ns | 1.07x | 0 B | 0 B | 111 B | 79 B |
| sram | line diagonal 300x40 |  | 85.9 us | 59.9 us | 1.43x | 0 B | 0 B | 111 B | 39 B |
| sram | rectangle 200x40 |  | 17.4 us | 13.0 us | 1.34x | 0 B | 0 B | 111 B | 39 B |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.97x | 0 B | 0 B | 0 B | 51 B |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x | 0 B | 0 B | 271 B | 287 B |
| sram | ellipse 120x40 |  | 145.2 us | 84.8 us | 1.71x | 0 B | 0 B | 99 B | 167 B |
| sram | filled ellipse 120x40 |  | 114.5 us | 70.8 us | 1.62x | 0 B | 0 B | 239 B | 167 B |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 488.4 us | 1.59x | 0 B | 0 B | 511 B | 399 B |
| sram | rounded rectangle 200x40 r20x4 |  | 111.3 us | 27.8 us | 4.00x | 0 B | 0 B | 243 B | 167 B |
| sram | filled rounded rect 200x40 r20x4 |  | 112.6 us | 68.8 us | 1.64x | 0 B | 0 B | 367 B | 167 B |
| sram | arc quarter 60x20 |  | 66.2 us | 39.9 us | 1.66x | 0 B | 0 B | 131 B | 359 B |
| sram | filled arc quarter 60x20 |  | 60.5 us | 36.5 us | 1.66x | 0 B | 0 B | 271 B | 359 B |
| sram | polygon star 10pt small |  | 114.0 us | 58.6 us | 1.95x | 0 B | 0 B | 111 B | 103 B |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 198.7 us | 1.82x | 0 B | 0 B | 287 B | 367 B |
| sram | aa line w1 300x40 | aa | 4.06 ms | 1.19 ms | 3.41x | 308 B | 0 B | 435 B | 1727 B |
| sram | aa line w1 300x40 | aa+cache | 4.05 ms | 635.6 us | 6.38x | 308 B | 8192 B | 435 B | 959 B |
| sram | aa line w3 short 20x6 | aa | 164.2 us | 224.9 us | 0.73x | 28 B | 0 B | 435 B | 1455 B |
| sram | aa line w3 short 20x6 | aa+cache | 152.4 us | 224.3 us | 0.68x | 28 B | 512 B | 435 B | 879 B |
| sram | aa polyline 32pt w3 round | aa | 6.62 ms | 28.00 ms | 0.24x | 1396 B | 0 B | 531 B | 1839 B |
| sram | aa polyline 32pt w3 round | aa+cache | 6.61 ms | 4.35 ms | 1.52x | 1396 B | 8192 B | 531 B | 1215 B |
| sram | aa polygon star small w2 miter | aa | 1.61 ms | 2.22 ms | 0.73x | 3828 B | 0 B | 420 B | 1775 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.59 ms | 671.1 us | 2.38x | 3828 B | 8192 B | 575 B | 1039 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.62 ms | 1.06 ms | 7.20x | 212 B | 0 B | 419 B | 1984 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.61 ms | 741.5 us | 10.27x | 212 B | 8192 B | 419 B | 1067 B |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 1.51 ms | 1.00x | 44 B | 0 B | 404 B | 1967 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 740.7 us | 2.02x | 44 B | 8192 B | 483 B | 1035 B |
| sram | aa filled circle r8 | aa | 219.8 us | 321.5 us | 0.68x | 20 B | 0 B | 356 B | 1439 B |
| sram | aa filled circle r8 | aa+cache | 208.0 us | 321.0 us | 0.65x | 20 B | 512 B | 435 B | 863 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 448.2 us | 6.37x | 212 B | 0 B | 403 B | 1399 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 522.3 us | 5.45x | 212 B | 6640 B | 403 B | 895 B |
| sram | ega 4bpp point x1000 |  | 4.76 ms | 5.44 ms | 0.88x | 0 B | 0 B | 175 B | 143 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.1 us | 5.68x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.1 us | 1.73x | 0 B | 0 B | 495 B | 203 B |
| sram | 1bpp point x1000 |  | 489.4 us | 380.6 us | 1.29x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x | 0 B | 0 B | 151 B | 79 B |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 654.1 us | 608.3 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 620.0 us | 1.09 ms | 0.57x | 84 B | 0 B | 415 B | 1279 B |
| sram | text fon label | cached | 266.0 us | 368.4 us | 0.72x | 6492 B | 6985 B | 579 B | 819 B |
| sram | text vlw label |  | 6.12 ms | 1.47 ms | 4.16x | 120 B | 0 B | 575 B | 1335 B |
| sram | text vlw label | cached | 365.7 us | 462.4 us | 0.79x | 6488 B | 7731 B | 687 B | 1023 B |
| sram | text fon 3 lines |  | 5.01 ms | 8.00 ms | 0.63x | 84 B | 0 B | 591 B | 1423 B |
| sram | text fon 3 lines | cached | 2.16 ms | 2.95 ms | 0.73x | 17.5 KB | 7840 B | 815 B | 975 B |
| sram | text vlw 3 lines |  | 61.13 ms | 10.70 ms | 5.72x | 120 B | 0 B | 496 B | 1535 B |
| sram | text vlw 3 lines | cached | 2.86 ms | 3.32 ms | 0.86x | 17.7 KB | 10010 B | 579 B | 1023 B |
| sram | text ttf label |  | 164.93 ms | 6.76 ms | 24.39x | 3584 B | 1536 B | 1347 B | 2403 B |
| sram | text ttf label | cached | 411.1 us | 607.7 us | 0.68x | 9312 B | 9366 B | 1347 B | 2111 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.94 ms |  |  | 0 B |  | 1871 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.00 ms |  |  | 1024 B |  | 1103 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 2.58 ms |  |  | 0 B |  | 2975 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.01 ms |  |  | 6528 B |  | 1967 B |
| draw | point x1000 |  | 1.14 ms | 1.05 ms | 1.08x | 0 B | 0 B | 111 B | 127 B |
| draw | line horizontal 300 |  | 3186 ns | 2223 ns | 1.43x | 0 B | 0 B | 111 B | 79 B |
| draw | line vertical 220 |  | 25.6 us | 27.0 us | 0.95x | 0 B | 0 B | 32 B | 79 B |
| draw | line diagonal 290x190 |  | 283.6 us | 148.1 us | 1.91x | 0 B | 0 B | 335 B | 255 B |
| draw | line short 20x6 |  | 12.4 us | 7365 ns | 1.69x | 0 B | 0 B | 111 B | 39 B |
| draw | line mostly offscreen |  | 318.9 us | 165.4 us | 1.93x | 0 B | 0 B | 32 B | 0 B |
| draw | rectangle 200x150 |  | 42.4 us | 39.4 us | 1.08x | 0 B | 0 B | 335 B | 255 B |
| draw | filled rectangle 200x150 |  | 4.72 ms | 4.75 ms | 0.99x | 0 B | 0 B | 143 B | 271 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1485 ns | 1578 ns | 0.94x | 0 B | 0 B | 79 B | 51 B |
| draw | filled rectangle 320x240 |  | 10.84 ms | 10.90 ms | 0.99x | 0 B | 0 B | 64 B | 192 B |
| draw | filled rectangle 200x150 alpha |  | 9.94 ms | 8.09 ms | 1.23x | 0 B | 0 B | 271 B | 208 B |
| draw | ellipse 200x150 |  | 383.9 us | 378.5 us | 1.01x | 0 B | 0 B | 167 B | 383 B |
| draw | filled ellipse 200x150 |  | 3.55 ms | 3.46 ms | 1.03x | 0 B | 0 B | 463 B | 304 B |
| draw | filled ellipse 16x16 |  | 35.7 us | 21.2 us | 1.69x | 0 B | 0 B | 239 B | 167 B |
| draw | filled ellipse 200x150 clipped |  | 297.5 us | 140.1 us | 2.12x | 0 B | 0 B | 400 B | 319 B |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.06 ms | 1.26x | 0 B | 0 B | 511 B | 399 B |
| draw | rounded rectangle 200x150 r24x18 |  | 173.9 us | 113.4 us | 1.53x | 0 B | 0 B | 304 B | 383 B |
| draw | filled rounded rect 200x150 r24x18 |  | 4.82 ms | 4.77 ms | 1.01x | 0 B | 0 B | 591 B | 383 B |
| draw | arc quarter 100x75 |  | 113.8 us | 126.6 us | 0.90x | 0 B | 0 B | 131 B | 359 B |
| draw | filled arc quarter 100x75 |  | 202.1 us | 134.7 us | 1.50x | 0 B | 0 B | 495 B | 575 B |
| draw | polygon star 10pt |  | 699.8 us | 455.3 us | 1.54x | 0 B | 0 B | 335 B | 319 B |
| draw | filled polygon star 10pt evenodd |  | 2.83 ms | 2.01 ms | 1.41x | 0 B | 0 B | 319 B | 352 B |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.2 us | 1.27x | 0 B | 0 B | 303 B | 0 B |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 436.1 us | 4.32x | 0 B | 0 B | 271 B | 191 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 663.1 us | 611.9 us | 1.08x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 9.16 ms | 9.11 ms | 1.01x | 0 B | 0 B | 303 B | 175 B |
| text | text fon label |  | 620.0 us | 1.08 ms | 0.58x | 84 B | 0 B | 415 B | 1279 B |
| text | text fon label | cached | 266.0 us | 326.5 us | 0.81x | 6492 B | 6985 B | 579 B | 819 B |
| text | text vlw label |  | 6.12 ms | 1.47 ms | 4.15x | 120 B | 0 B | 463 B | 1391 B |
| text | text vlw label | cached | 365.7 us | 425.6 us | 0.86x | 6488 B | 7731 B | 579 B | 879 B |
| text | text fon paragraph |  | 17.08 ms | 26.15 ms | 0.65x | 84 B | 0 B | 575 B | 1423 B |
| text | text fon paragraph | cached | 8.57 ms | 9.99 ms | 0.86x | 24.8 KB | 9010 B | 579 B | 832 B |
| text | text vlw paragraph |  | 174.94 ms | 36.67 ms | 4.77x | 168 B | 0 B | 575 B | 1535 B |
| text | text vlw paragraph | cached | 13.69 ms | 14.16 ms | 0.97x | 25.2 KB | 12.7 KB | 579 B | 1023 B |
| text | text fon paragraph alpha |  | 17.68 ms | 27.00 ms | 0.65x | 84 B | 0 B | 575 B | 1679 B |
| text | text fon paragraph alpha | cached | 9.73 ms | 13.62 ms | 0.71x | 24.8 KB | 9010 B | 736 B | 1071 B |
| text | text vlw paragraph alpha |  | 175.93 ms | 29.40 ms | 5.98x | 168 B | 0 B | 575 B | 1568 B |
| text | text vlw paragraph alpha | cached | 14.65 ms | 15.27 ms | 0.96x | 25.2 KB | 12.7 KB | 815 B | 1039 B |
| text | text vlw paragraph clipped 100x60 |  | 163.87 ms | 15.22 ms | 10.77x | 168 B | 0 B | 575 B | 1535 B |
| text | text vlw paragraph clipped 100x60 | cached | 2.37 ms | 2.79 ms | 0.85x | 25.2 KB | 9611 B | 687 B | 1023 B |
| text | text ttf label |  | 164.90 ms | 6.63 ms | 24.88x | 3584 B | 1536 B | 1347 B | 2403 B |
| text | text ttf label | cached | 411.2 us | 612.7 us | 0.67x | 9312 B | 9366 B | 1347 B | 2051 B |
| text | text otf label |  | 9.66 ms | 10.10 ms | 0.96x | 3580 B | 1536 B | 1391 B | 2431 B |
| text | text otf label | cached | 406.8 us | 628.1 us | 0.65x | 9344 B | 14.1 KB | 1347 B | 1999 B |
| text | text ttf paragraph |  | 4567.67 ms | 127.73 ms | 35.76x | 3836 B | 1536 B | 1583 B | 2463 B |
| text | text ttf paragraph | cached | 12.68 ms | 14.82 ms | 0.86x | 28.5 KB | 14.6 KB | 1268 B | 1972 B |
| text | text otf paragraph |  | 216.40 ms | 227.86 ms | 0.95x | 4360 B | 1536 B | 1583 B | 2384 B |
| text | text otf paragraph | cached | 14.10 ms | 23.97 ms | 0.59x | 28.4 KB | 19.5 KB | 1391 B | 2079 B |
| image | photo jpg 320x240 |  | 88.07 ms | 97.02 ms | 0.91x | 5868 B | 8628 B | 703 B | 911 B |
| image | photo jpg at 1/2 |  | 70.10 ms | 43.47 ms | 1.61x | 5868 B | 7476 B | 703 B | 927 B |
| image | photo jpg at 1/8 |  | 18.83 ms | 11.09 ms | 1.70x | 5868 B | 7116 B | 751 B | 927 B |
| image | photo jpg clipped to 100x60 |  | 60.09 ms | 14.93 ms | 4.02x | 5868 B | 8628 B | 624 B | 927 B |
| image | photo jpg in 5 strips |  | 319.96 ms | 111.78 ms | 2.86x | 5868 B | 8628 B | 735 B | 991 B |
| image | photo png 320x240 |  | 443.91 ms | 98.47 ms | 4.51x | 44.0 KB | 37.6 KB | 943 B | 975 B |
| image | photo png clipped to 100x60 |  | 334.29 ms | 44.15 ms | 7.57x | 44.0 KB | 37.6 KB | 943 B | 951 B |
| image | sprite png 64x64 alpha |  | 27.62 ms | 5.69 ms | 4.85x | 43.3 KB | 36.2 KB | 959 B | 1151 B |
| image | tvg shield 24x24 |  | 877.7 us | 1.21 ms | 0.72x | 14.4 KB | 6024 B | 1800 B | 1807 B |
| image | tvg shield at 8x |  | 11.97 ms | 5.33 ms | 2.24x | 41.9 KB | 18.3 KB | 1999 B | 1823 B |
| image | tvg everything at 0.3 |  | 55.38 ms | 70.17 ms | 0.79x | 16.0 KB | 6628 B | 2415 B | 2287 B |
| image | svg dial 24x24 |  | 10.48 ms | 10.60 ms | 0.99x | 35.7 KB | 8116 B | 2656 B | 2387 B |
| image | svg dial at 8x |  | 24.64 ms | 18.36 ms | 1.34x | 63.4 KB | 19.3 KB | 2847 B | 2387 B |
| image | svg harbor 320x240 |  | 116.65 ms | 75.81 ms | 1.54x | 50.2 KB | 22.7 KB | 3103 B | 2479 B |
| image | photo jpg dimensions |  | 46.8 us | 19.8 us | 2.37x | 5868 B | 0 B | 259 B | 99 B |
| image | photo png dimensions |  | 3588 ns | 17.0 us | 0.21x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 58.99 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 101.71 ms |  |  | 39.9 KB |  | 1023 B |
| image | photo jpg turned 90 |  |  | 78.46 ms |  |  | 8628 B |  | 959 B |
| image | photo png turned 90 |  |  | 152.45 ms |  |  | 37.6 KB |  | 975 B |
| image | photo jpg fit to 200x200 |  |  | 141.72 ms |  |  | 26.9 KB |  | 1312 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 141.71 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 133.22 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 44.14 ms |  |  | 7476 B |  | 1327 B |
| image | photo jpg rotated 10deg |  |  | 445.12 ms |  |  | 27.3 KB |  | 2432 B |
| image | photo jpg rotated 10deg nearest |  |  | 204.92 ms |  |  | 25.4 KB |  | 2383 B |
| image | photo jpg in an ellipse |  |  | 122.38 ms |  |  | 48.9 KB |  | 2671 B |
| image | photo jpg dithered bayer |  |  | 178.33 ms |  |  | 37.2 KB |  | 2431 B |
| image | photo jpg either kind |  |  | 97.05 ms |  |  | 8628 B |  | 1023 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 100.48 ms | 70.93 ms | 1.42x | 4084 B | 11.6 KB | 371 B | 1759 B |
| dither | photo 160x120 to ega nearest |  |  | 46.44 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 125.85 ms |  |  | 17.9 KB |  | 1775 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 29.36 ms |  |  | 9328 B |  | 1519 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 24.00 ms |  |  | 7536 B |  | 1471 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 23.05 ms |  |  | 7536 B |  | 1455 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 22.70 ms |  |  | 11.2 KB |  | 1599 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 29.40 ms |  |  | 12.2 KB |  | 1839 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 31.02 ms |  |  | 12.2 KB |  | 1887 B |
| dither | linear rrect 200x150 ega bayer |  |  | 74.74 ms |  |  | 22.2 KB |  | 2111 B |
| dither | color rrect 200x150 ega bayer |  |  | 29.00 ms |  |  | 9912 B |  | 1487 B |
| fmt | 1bpp filled rectangle 200x150 |  | 77.0 us | 77.7 us | 0.99x | 0 B | 0 B | 0 B | 79 B |
| fmt | 1bpp filled ellipse 200x150 |  | 414.8 us | 275.6 us | 1.51x | 0 B | 0 B | 511 B | 79 B |
| fmt | 1bpp text fon paragraph |  | 24.00 ms | 13.16 ms | 1.82x | 84 B | 0 B | 511 B | 1503 B |
| fmt | 1bpp line diagonal 290x190 |  | 336.7 us | 193.3 us | 1.74x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 14.92 ms | 6.78 ms | 2.20x | 0 B | 0 B | 159 B | 191 B |
| fmt | rgb888 filled ellipse 200x150 |  | 11.64 ms | 5.68 ms | 2.05x | 0 B | 0 B | 463 B | 351 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 278.4 us | 90.0 us | 3.09x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 747.7 us | 388.2 us | 1.93x | 0 B | 0 B | 111 B | 79 B |
| pixel | bitmap fill 320x240 |  | 10.97 ms | 10.90 ms | 1.01x | 0 B | 0 B | 111 B | 159 B |
| pixel | bitmap clear 320x240 |  | 10.84 ms | 10.92 ms | 0.99x | 0 B | 0 B | 79 B | 79 B |
| gfx3 | text ttf outlines |  |  | 130.18 ms |  |  | 1044 B |  | 1935 B |
| gfx3 | text ttf outlines | cached |  | 131.20 ms |  |  | 1044 B |  | 1839 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 178.26 ms |  |  | 1184 B |  | 2079 B |
| gfx3 | text ttf text_edges | cached |  | 599.96 ms |  |  | 32.0 KB |  | 2175 B |
| gfx3 | text ttf text_edges flattened | cached |  | 142.77 ms |  |  | 32.0 KB |  | 879 B |
| gfx3 | text fon paragraph no wrap |  |  | 24.55 ms |  |  | 0 B |  | 1439 B |
| gfx3 | text fon paragraph no wrap | cached |  | 10.37 ms |  |  | 9010 B |  | 991 B |
| gfx3 | text vlw wrapped at words |  |  | 38.20 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped at words | cached |  | 15.03 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped centered |  |  | 44.74 ms |  |  | 0 B |  | 1551 B |
| gfx3 | text vlw wrapped centered | cached |  | 15.97 ms |  |  | 12.7 KB |  | 1039 B |
| gfx3 | text vlw wrapped r90 |  |  | 39.90 ms |  |  | 0 B |  | 1472 B |
| gfx3 | text vlw wrapped r90 | cached |  | 14.44 ms |  |  | 12.9 KB |  | 1039 B |
| gfx3 | text fon resized 13 to 18 |  |  | 164.76 ms |  |  | 0 B |  | 1759 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 21.06 ms |  |  | 17.7 KB |  | 1295 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 73.71 ms |  |  | 0 B |  | 1695 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 11.64 ms |  |  | 11.1 KB |  | 1199 B |
| gfx3 | text vlw gradient |  |  | 81.61 ms |  |  | 512 B |  | 2115 B |
| gfx3 | text vlw gradient | cached |  | 72.74 ms |  |  | 13.2 KB |  | 1603 B |
| gfx3 | arc 270deg 200x150 |  |  | 336.0 us |  |  | 0 B |  | 511 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.10 ms |  |  | 0 B |  | 575 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 213.7 us |  |  | 0 B |  | 559 B |
| gfx3 | polyline zigzag 32pt |  |  | 5.80 ms |  |  | 0 B |  | 319 B |
| gfx3 | polygon star 10pt alpha |  |  | 691.6 us |  |  | 0 B |  | 271 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |  | 0 B |  | 431 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.50 ms |  |  | 0 B |  | 287 B |
| gfx3 | math isqrt x1024 |  |  | 873.2 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.0 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 695.3 us |  |  | 0 B |  | 111 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 709.9 us |  |  | 0 B |  | 63 B |
| gfx3 | math sin_deg x1024 |  |  | 188.0 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.30 ms |  |  | 0 B |  | 415 B |
| shadow | button 120x40 r8 b16 | aa |  | 3.67 ms |  |  | 1024 B |  | 1263 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 3.65 ms |  |  | 1024 B |  | 1231 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 4.50 ms |  |  | 5120 B |  | 2095 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 4.70 ms |  |  | 12.8 KB |  | 2063 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 2.39 ms |  |  | 5472 B |  | 1904 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 2.30 ms |  |  | 6864 B |  | 1903 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.56 ms |  |  | 4096 B |  | 1967 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.77 ms |  |  | 22.8 KB |  | 2063 B |
| shadow | card 240x160 r12 b8 | aa |  | 5.13 ms |  |  | 1120 B |  | 1184 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 5.10 ms |  |  | 1120 B |  | 1231 B |
| shadow | card 240x160 r12 b24 | aa |  | 12.58 ms |  |  | 1024 B |  | 1199 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 12.55 ms |  |  | 1024 B |  | 1231 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 12.97 ms |  |  | 1024 B |  | 1200 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 12.97 ms |  |  | 1024 B |  | 1247 B |
| shadow | ellipse 120x120 b16 | aa |  | 13.73 ms |  |  | 1024 B |  | 1311 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 13.72 ms |  |  | 1024 B |  | 1279 B |
| shadow | path heart 2 cubics b16 | aa |  | 27.56 ms |  |  | 4096 B |  | 2224 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 19.91 ms |  |  | 53.1 KB |  | 2271 B |
| aa | line w1 290x190 | aa | 17.39 ms | 1.55 ms | 11.19x | 308 B | 4096 B | 435 B | 976 B |
| aa | line w1 290x190 | aa+cache | 17.38 ms | 1.57 ms | 11.09x | 308 B | 13.4 KB | 356 B | 944 B |
| aa | line w1 290x190 | canvas | 3.46 ms |  |  | 25.1 KB |  | 1343 B |  |
| aa | line w5 290x190 | aa | 18.33 ms | 2.13 ms | 8.62x | 308 B | 4096 B | 435 B | 1055 B |
| aa | line w5 290x190 | aa+cache | 18.32 ms | 2.20 ms | 8.34x | 308 B | 15.1 KB | 356 B | 944 B |
| aa | line w5 290x190 | canvas | 4.80 ms |  |  | 41.1 KB |  | 1343 B |  |
| aa | line w3 short 20x6 | aa | 164.2 us | 245.2 us | 0.67x | 28 B | 512 B | 435 B | 911 B |
| aa | line w3 short 20x6 | aa+cache | 152.4 us | 221.4 us | 0.69x | 28 B | 512 B | 356 B | 879 B |
| aa | line w3 short 20x6 | canvas | 513.3 us |  |  | 10.3 KB |  | 1367 B |  |
| aa | polyline 32pt w3 round | aa | 23.12 ms | 29.28 ms | 0.79x | 1396 B | 4096 B | 452 B | 1471 B |
| aa | polyline 32pt w3 round | aa+cache | 23.12 ms | 17.40 ms | 1.33x | 1396 B | 117.0 KB | 531 B | 1055 B |
| aa | polyline 32pt w3 round | canvas | 120.04 ms |  |  | 267.8 KB |  | 1583 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.37 ms | 7.16 ms | 2.29x | 4980 B | 4096 B | 575 B | 1247 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.34 ms | 4.23 ms | 3.87x | 4980 B | 100.4 KB | 607 B | 1135 B |
| aa | graph 101pt w4 bevel alpha | canvas | 13.82 ms |  |  | 45.8 KB |  | 1327 B |  |
| aa | graph tail 5pt clipped | aa | 298.1 us | 229.0 us | 1.30x | 3444 B | 512 B | 531 B | 1071 B |
| aa | graph tail 5pt clipped | aa+cache | 276.6 us | 199.1 us | 1.39x | 3444 B | 512 B | 531 B | 839 B |
| aa | graph tail 5pt clipped | canvas | 563.8 us |  |  | 11.5 KB |  | 1056 B |  |
| aa | polygon star w2 miter | aa | 7.73 ms | 3.26 ms | 2.37x | 4340 B | 4096 B | 499 B | 1071 B |
| aa | polygon star w2 miter | aa+cache | 7.70 ms | 3.36 ms | 2.30x | 4340 B | 33.9 KB | 420 B | 1039 B |
| aa | polygon star w2 miter | canvas | 15.00 ms |  |  | 73.4 KB |  | 1248 B |  |
| aa | filled rrect 24x24 r6 | aa | 560.8 us | 354.0 us | 1.58x | 28 B | 512 B | 324 B | 919 B |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 309.9 us | 1.77x | 28 B | 512 B | 324 B | 808 B |
| aa | filled rrect 24x24 r6 | canvas | 359.3 us |  |  | 11.7 KB |  | 1383 B |  |
| aa | filled rrect 200x150 r24 | aa | 12.70 ms | 5.90 ms | 2.15x | 212 B | 4096 B | 403 B | 1023 B |
| aa | filled rrect 200x150 r24 | aa+cache | 12.69 ms | 6.00 ms | 2.12x | 212 B | 9912 B | 403 B | 991 B |
| aa | filled rrect 200x150 r24 | canvas | 13.53 ms |  |  | 17.7 KB |  | 1383 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.33 ms | 2.16 ms | 12.16x | 212 B | 4096 B | 419 B | 1167 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.31 ms | 2.18 ms | 12.08x | 212 B | 26.8 KB | 340 B | 1056 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.92 ms |  |  | 26.2 KB |  | 1615 B |  |
| aa | filled circle r8 | aa | 219.8 us | 351.0 us | 0.63x | 20 B | 512 B | 435 B | 823 B |
| aa | filled circle r8 | aa+cache | 208.0 us | 327.3 us | 0.64x | 20 B | 512 B | 356 B | 791 B |
| aa | filled circle r8 | canvas | 305.1 us |  |  | 11.6 KB |  | 1367 B |  |
| aa | filled circle r100 | aa | 16.74 ms | 7.24 ms | 2.31x | 212 B | 4096 B | 435 B | 1023 B |
| aa | filled circle r100 | aa+cache | 16.71 ms | 7.44 ms | 2.25x | 212 B | 11.7 KB | 435 B | 991 B |
| aa | filled circle r100 | canvas | 16.92 ms |  |  | 25.4 KB |  | 1599 B |  |
| aa | filled arc 270deg r60 | aa | 9.31 ms | 1.51 ms | 6.18x | 132 B | 4096 B | 356 B | 943 B |
| aa | filled arc 270deg r60 | aa+cache | 9.30 ms | 1.61 ms | 5.78x | 132 B | 10.3 KB | 435 B | 1007 B |
| aa | filled arc 270deg r60 | canvas | 4.75 ms |  |  | 17.6 KB |  | 1383 B |  |
| aa | arc 270deg r60 w4 | aa | 6.79 ms | 1.79 ms | 3.79x | 132 B | 4096 B | 483 B | 1056 B |
| aa | arc 270deg r60 w4 | aa+cache | 6.78 ms | 1.72 ms | 3.95x | 132 B | 19.7 KB | 483 B | 1035 B |
| aa | arc 270deg r60 w4 | canvas | 4.62 ms |  |  | 25.8 KB |  | 1504 B |  |
| aa | filled polygon star 10pt | canvas | 11.72 ms |  |  | 41.4 KB |  | 1295 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.76 ms |  |  | 41.4 KB |  | 1295 B |  |
| aa | paint rrect 200x150 linear | canvas | 21.92 ms |  |  | 18.8 KB |  | 1744 B |  |
| aa | paint rrect 200x150 radial | canvas | 35.14 ms |  |  | 18.8 KB |  | 1935 B |  |
| aa | paint rrect 200x150 texture | canvas | 25.24 ms |  |  | 17.7 KB |  | 1759 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 35.15 ms |  |  | 18.8 KB |  | 1856 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 36.57 ms |  |  | 17.7 KB |  | 1903 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 23.66 ms |  |  | 18.9 KB |  | 1823 B |  |
| aa | paint circle r100 linear alpha | canvas | 30.57 ms |  |  | 26.5 KB |  | 1744 B |  |
| aa | paint rrect 24x24 linear | canvas | 854.0 us |  |  | 12.8 KB |  | 1611 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 10.69 ms |  |  | 43.3 KB |  | 1823 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 35.70 ms |  |  | 13.7 KB |  | 1792 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1207.74 ms | 92.53 ms | 13.05x | 0 B | 4096 B | 448 B | 1967 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1654.43 ms | 285.35 ms | 5.80x | 0 B | 4096 B | 735 B | 1936 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.39 ms | 26.69 ms | 1.48x | 0 B | 4096 B | 367 B | 1855 B |
| aa | filled path heart 2 cubics | canvas | 10.61 ms |  |  | 25.2 KB |  | 1399 B |  |
| aa | filled path circle r100 2 arcs | canvas | 17.04 ms |  |  | 25.4 KB |  | 1383 B |  |
| aa | filled path cloud 7 quads | canvas | 9.15 ms |  |  | 25.4 KB |  | 1367 B |  |
| aa | filled polygon star 10pt | aa |  | 3.28 ms |  |  | 4096 B |  | 927 B |
| aa | filled polygon star 10pt | aa+cache |  | 3.48 ms |  |  | 12.7 KB |  | 895 B |
| aa | filled polygon star 10pt evenodd | aa |  | 3.34 ms |  |  | 4096 B |  | 928 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 3.53 ms |  |  | 12.7 KB |  | 975 B |
| aa | paint rrect 200x150 linear | aa |  | 21.99 ms |  |  | 5120 B |  | 1727 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 22.11 ms |  |  | 11.2 KB |  | 1695 B |
| aa | paint rrect 200x150 radial | aa |  | 33.49 ms |  |  | 5120 B |  | 1711 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 33.62 ms |  |  | 11.2 KB |  | 1711 B |
| aa | paint rrect 200x150 texture | aa |  | 24.99 ms |  |  | 4096 B |  | 1375 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 25.02 ms |  |  | 9912 B |  | 1343 B |
| aa | paint rrect 200x150 radial focal | aa |  | 44.71 ms |  |  | 5120 B |  | 1711 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 44.82 ms |  |  | 11.2 KB |  | 1679 B |
| aa | paint rrect 200x150 conic | aa |  | 31.93 ms |  |  | 5120 B |  | 1424 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 32.04 ms |  |  | 11.2 KB |  | 1471 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 104.05 ms |  |  | 4096 B |  | 1615 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 104.10 ms |  |  | 9912 B |  | 1583 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.44 ms |  |  | 4096 B |  | 1503 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.48 ms |  |  | 9912 B |  | 1471 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 23.03 ms |  |  | 5120 B |  | 1727 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 23.17 ms |  |  | 11.2 KB |  | 1695 B |
| aa | paint circle r100 linear alpha | aa |  | 27.24 ms |  |  | 5376 B |  | 1455 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 27.50 ms |  |  | 13.7 KB |  | 1423 B |
| aa | paint rrect 24x24 linear | aa |  | 1.84 ms |  |  | 1536 B |  | 1547 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 1.82 ms |  |  | 1536 B |  | 1515 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 7.61 ms |  |  | 5120 B |  | 1295 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 7.69 ms |  |  | 35.2 KB |  | 1360 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.70 ms |  |  | 9336 B |  | 1823 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 285.34 ms |  |  | 9336 B |  | 1983 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.56 ms |  |  | 9336 B |  | 1935 B |
| aa | stroke circle r100 w3 | aa |  | 3.15 ms |  |  | 4096 B |  | 1039 B |
| aa | stroke circle r100 w3 | aa+cache |  | 3.35 ms |  |  | 26.9 KB |  | 1007 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 100.84 ms |  |  | 4096 B |  | 1519 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.73 ms |  |  | 173.5 KB |  | 1263 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 9.82 ms |  |  | 4096 B |  | 1999 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.78 ms |  |  | 25.5 KB |  | 1663 B |
| aa | filled path heart 2 cubics | aa |  | 3.61 ms |  |  | 4096 B |  | 1216 B |
| aa | filled path heart 2 cubics | aa+cache |  | 3.92 ms |  |  | 14.0 KB |  | 1359 B |
| aa | filled path circle r100 2 arcs | aa |  | 7.61 ms |  |  | 4096 B |  | 1328 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.76 ms |  |  | 12.2 KB |  | 1295 B |
| aa | filled path cloud 7 quads | aa |  | 3.20 ms |  |  | 4096 B |  | 1312 B |
| aa | filled path cloud 7 quads | aa+cache |  | 3.46 ms |  |  | 10.9 KB |  | 1359 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 5.03 ms |  |  | 12.7 KB |  | 959 B |
| aa | filled circle r100 alpha | aa+cache |  | 10.48 ms |  |  | 11.7 KB |  | 959 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 3.91 ms |  |  | 14.0 KB |  | 1215 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 7.55 ms |  |  | 12.2 KB |  | 943 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.82 ms |  |  | 20.6 KB |  | 1183 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 3.92 ms |  |  | 12.8 KB |  | 1039 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 7.17 ms |  |  | 13.4 KB |  | 1119 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 7.16 ms |  |  | 13.5 KB |  | 1103 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.29 ms |  |  | 18.5 KB |  | 1343 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.39 ms | 17.38 ms | 3.46 ms | 1.55 ms | 1.57 ms | 11.19x | 11.09x | 2.21x |
| line w5 290x190 | 18.33 ms | 18.32 ms | 4.80 ms | 2.13 ms | 2.20 ms | 8.62x | 8.34x | 2.18x |
| line w3 short 20x6 | 164.2 us | 152.4 us | 513.3 us | 245.2 us | 221.4 us | 0.67x | 0.69x | 2.32x |
| polyline 32pt w3 round | 23.12 ms | 23.12 ms | 120.04 ms | 29.28 ms | 17.40 ms | 0.79x | 1.33x | 6.90x |
| graph 101pt w4 bevel alpha | 16.37 ms | 16.34 ms | 13.82 ms | 7.16 ms | 4.23 ms | 2.29x | 3.87x | 3.27x |
| graph tail 5pt clipped | 298.1 us | 276.6 us | 563.8 us | 229.0 us | 199.1 us | 1.30x | 1.39x | 2.83x |
| polygon star w2 miter | 7.73 ms | 7.70 ms | 15.00 ms | 3.26 ms | 3.36 ms | 2.37x | 2.30x | 4.47x |
| filled rrect 24x24 r6 | 560.8 us | 549.2 us | 359.3 us | 354.0 us | 309.9 us | 1.58x | 1.77x | 1.16x |
| filled rrect 200x150 r24 | 12.70 ms | 12.69 ms | 13.53 ms | 5.90 ms | 6.00 ms | 2.15x | 2.12x | 2.26x |
| rrect stroke 200x150 r24 w3 | 26.33 ms | 26.31 ms | 4.92 ms | 2.16 ms | 2.18 ms | 12.16x | 12.08x | 2.26x |
| filled circle r8 | 219.8 us | 208.0 us | 305.1 us | 351.0 us | 327.3 us | 0.63x | 0.64x | 0.93x |
| filled circle r100 | 16.74 ms | 16.71 ms | 16.92 ms | 7.24 ms | 7.44 ms | 2.31x | 2.25x | 2.27x |
| filled arc 270deg r60 | 9.31 ms | 9.30 ms | 4.75 ms | 1.51 ms | 1.61 ms | 6.18x | 5.78x | 2.95x |
| arc 270deg r60 w4 | 6.79 ms | 6.78 ms | 4.62 ms | 1.79 ms | 1.72 ms | 3.79x | 3.95x | 2.69x |
| filled polygon star 10pt |  |  | 11.72 ms | 3.28 ms | 3.48 ms |  |  | 3.37x |
| filled polygon star 10pt evenodd |  |  | 11.76 ms | 3.34 ms | 3.53 ms |  |  | 3.33x |
| paint rrect 200x150 linear |  |  | 21.92 ms | 21.99 ms | 22.11 ms |  |  | 0.99x |
| paint rrect 200x150 radial |  |  | 35.14 ms | 33.49 ms | 33.62 ms |  |  | 1.05x |
| paint rrect 200x150 texture |  |  | 25.24 ms | 24.99 ms | 25.02 ms |  |  | 1.01x |
| paint rrect 200x150 radial focal |  |  | 35.15 ms | 44.71 ms | 44.82 ms |  |  | 0.78x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.57 ms | 27.44 ms | 27.48 ms |  |  | 1.33x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.66 ms | 23.03 ms | 23.17 ms |  |  | 1.02x |
| paint circle r100 linear alpha |  |  | 30.57 ms | 27.24 ms | 27.50 ms |  |  | 1.11x |
| paint rrect 24x24 linear |  |  | 854.0 us | 1.84 ms | 1.82 ms |  |  | 0.47x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.69 ms | 7.61 ms | 7.69 ms |  |  | 1.39x |
| paint stretch 32x32 to 200x150 nearest | 39.39 ms |  | 35.70 ms | 26.69 ms | 26.70 ms | 1.48x |  | 1.34x |
| paint stretch 32x32 to 200x150 bilinear | 1207.74 ms |  |  | 92.53 ms | 92.56 ms | 13.05x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1654.43 ms |  |  | 285.35 ms | 285.34 ms | 5.80x |  |  |
| filled path heart 2 cubics |  |  | 10.61 ms | 3.61 ms | 3.92 ms |  |  | 2.70x |
| filled path circle r100 2 arcs |  |  | 17.04 ms | 7.61 ms | 7.76 ms |  |  | 2.19x |
| filled path cloud 7 quads |  |  | 9.15 ms | 3.20 ms | 3.46 ms |  |  | 2.64x |
| paint rrect 200x150 conic |  |  |  | 31.93 ms | 32.04 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 104.05 ms | 104.10 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 3.15 ms | 3.35 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 100.84 ms | 48.73 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 9.82 ms | 3.78 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 5.03 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.48 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 3.91 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 7.55 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.82 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 3.92 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 7.17 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 7.16 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.29 ms |  |  |  |

