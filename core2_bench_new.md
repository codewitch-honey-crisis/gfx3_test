## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 65.1 us | 1.09x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x | 0 B | 0 B | 111 B | 79 B |
| sram | line vertical 40 |  | 5814 ns | 5432 ns | 1.07x | 0 B | 0 B | 111 B | 79 B |
| sram | line diagonal 300x40 |  | 85.9 us | 59.9 us | 1.43x | 0 B | 0 B | 111 B | 39 B |
| sram | rectangle 200x40 |  | 17.4 us | 13.0 us | 1.34x | 0 B | 0 B | 111 B | 39 B |
| sram | filled rectangle 200x40 |  | 39.6 us | 40.6 us | 0.98x | 0 B | 0 B | 0 B | 51 B |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 925.8 us | 1.54x | 0 B | 0 B | 271 B | 287 B |
| sram | ellipse 120x40 |  | 145.2 us | 84.8 us | 1.71x | 0 B | 0 B | 99 B | 167 B |
| sram | filled ellipse 120x40 |  | 114.5 us | 70.8 us | 1.62x | 0 B | 0 B | 239 B | 167 B |
| sram | filled ellipse 120x40 alpha |  | 776.6 us | 488.4 us | 1.59x | 0 B | 0 B | 511 B | 399 B |
| sram | rounded rectangle 200x40 r20x4 |  | 111.3 us | 27.8 us | 4.00x | 0 B | 0 B | 243 B | 167 B |
| sram | filled rounded rect 200x40 r20x4 |  | 112.6 us | 68.8 us | 1.64x | 0 B | 0 B | 367 B | 167 B |
| sram | arc quarter 60x20 |  | 66.2 us | 39.9 us | 1.66x | 0 B | 0 B | 131 B | 359 B |
| sram | filled arc quarter 60x20 |  | 60.5 us | 36.4 us | 1.66x | 0 B | 0 B | 271 B | 359 B |
| sram | polygon star 10pt small |  | 114.0 us | 58.6 us | 1.95x | 0 B | 0 B | 111 B | 103 B |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 198.7 us | 1.82x | 0 B | 0 B | 287 B | 223 B |
| sram | aa line w1 300x40 | aa | 4.12 ms | 1.51 ms | 2.72x | 308 B | 0 B | 372 B | 1791 B |
| sram | aa line w1 300x40 | aa+cache | 4.11 ms | 681.2 us | 6.03x | 308 B | 8192 B | 451 B | 1499 B |
| sram | aa line w3 short 20x6 | aa | 166.2 us | 239.5 us | 0.69x | 28 B | 0 B | 451 B | 1568 B |
| sram | aa line w3 short 20x6 | aa+cache | 154.4 us | 242.6 us | 0.64x | 28 B | 512 B | 451 B | 1647 B |
| sram | aa polyline 32pt w3 round | aa | 6.62 ms | 30.62 ms | 0.22x | 1396 B | 0 B | 531 B | 2015 B |
| sram | aa polyline 32pt w3 round | aa+cache | 6.61 ms | 4.44 ms | 1.49x | 1396 B | 8192 B | 531 B | 1951 B |
| sram | aa polygon star small w2 miter | aa | 1.63 ms | 1.94 ms | 0.84x | 3828 B | 0 B | 420 B | 1775 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.63 ms | 710.4 us | 2.29x | 3828 B | 8192 B | 543 B | 1667 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.67 ms | 1.04 ms | 7.36x | 212 B | 0 B | 387 B | 1871 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.66 ms | 619.6 us | 12.36x | 212 B | 8192 B | 387 B | 1803 B |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 1.61 ms | 0.94x | 44 B | 0 B | 483 B | 1871 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 578.7 us | 2.59x | 44 B | 8192 B | 483 B | 1771 B |
| sram | aa filled circle r8 | aa | 219.8 us | 191.5 us | 1.15x | 20 B | 0 B | 356 B | 1439 B |
| sram | aa filled circle r8 | aa+cache | 208.0 us | 185.2 us | 1.12x | 20 B | 512 B | 435 B | 1431 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 426.8 us | 6.69x | 212 B | 0 B | 403 B | 1399 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 363.4 us | 7.83x | 212 B | 6640 B | 403 B | 1527 B |
| sram | ega 4bpp point x1000 |  | 4.78 ms | 5.46 ms | 0.87x | 0 B | 0 B | 175 B | 64 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.1 us | 5.68x | 0 B | 0 B | 303 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.1 us | 1.73x | 0 B | 0 B | 511 B | 203 B |
| sram | 1bpp point x1000 |  | 485.3 us | 380.6 us | 1.27x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x | 0 B | 0 B | 151 B | 79 B |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 653.8 us | 608.2 us | 1.07x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 601.7 us | 482.8 us | 1.25x | 84 B | 0 B | 511 B | 1203 B |
| sram | text fon label | cached | 265.1 us | 298.9 us | 0.89x | 6492 B | 6985 B | 579 B | 1635 B |
| sram | text vlw label |  | 6.36 ms | 990.8 us | 6.42x | 120 B | 0 B | 575 B | 1143 B |
| sram | text vlw label | cached | 364.9 us | 384.2 us | 0.95x | 6488 B | 7731 B | 579 B | 1555 B |
| sram | text fon 3 lines |  | 4.89 ms | 3.81 ms | 1.28x | 84 B | 0 B | 575 B | 1203 B |
| sram | text fon 3 lines | cached | 2.15 ms | 2.28 ms | 0.94x | 17.5 KB | 7840 B | 579 B | 1635 B |
| sram | text vlw 3 lines |  | 62.91 ms | 8.02 ms | 7.84x | 120 B | 0 B | 575 B | 1343 B |
| sram | text vlw 3 lines | cached | 2.85 ms | 2.77 ms | 1.03x | 17.7 KB | 10010 B | 815 B | 1555 B |
| sram | text ttf label |  | 164.22 ms | 8.04 ms | 20.41x | 3584 B | 0 B | 1347 B | 3280 B |
| sram | text ttf label | cached | 410.3 us | 418.5 us | 0.98x | 9312 B | 7830 B | 1347 B | 3791 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.94 ms |  |  | 0 B |  | 1696 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 1.98 ms |  |  | 744 B |  | 1583 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 2.98 ms |  |  | 0 B |  | 3055 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.00 ms |  |  | 6528 B |  | 3135 B |
| draw | point x1000 |  | 1.16 ms | 1.03 ms | 1.13x | 0 B | 0 B | 111 B | 127 B |
| draw | line horizontal 300 |  | 3182 ns | 2207 ns | 1.44x | 0 B | 0 B | 111 B | 39 B |
| draw | line vertical 220 |  | 25.0 us | 26.8 us | 0.93x | 0 B | 0 B | 32 B | 39 B |
| draw | line diagonal 290x190 |  | 282.1 us | 146.1 us | 1.93x | 0 B | 0 B | 335 B | 255 B |
| draw | line short 20x6 |  | 12.4 us | 7365 ns | 1.69x | 0 B | 0 B | 111 B | 39 B |
| draw | line mostly offscreen |  | 327.2 us | 162.9 us | 2.01x | 0 B | 0 B | 256 B | 39 B |
| draw | rectangle 200x150 |  | 42.4 us | 38.8 us | 1.09x | 0 B | 0 B | 335 B | 255 B |
| draw | filled rectangle 200x150 |  | 4.73 ms | 4.72 ms | 1.00x | 0 B | 0 B | 143 B | 271 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1481 ns | 1578 ns | 0.94x | 0 B | 0 B | 79 B | 51 B |
| draw | filled rectangle 320x240 |  | 10.85 ms | 10.81 ms | 1.00x | 0 B | 0 B | 64 B | 271 B |
| draw | filled rectangle 200x150 alpha |  | 9.95 ms | 8.05 ms | 1.24x | 0 B | 0 B | 271 B | 287 B |
| draw | ellipse 200x150 |  | 382.0 us | 386.1 us | 0.99x | 0 B | 0 B | 160 B | 240 B |
| draw | filled ellipse 200x150 |  | 3.57 ms | 3.43 ms | 1.04x | 0 B | 0 B | 463 B | 383 B |
| draw | filled ellipse 16x16 |  | 35.6 us | 21.2 us | 1.68x | 0 B | 0 B | 239 B | 351 B |
| draw | filled ellipse 200x150 clipped |  | 304.4 us | 131.2 us | 2.32x | 0 B | 0 B | 479 B | 240 B |
| draw | filled ellipse 200x150 alpha |  | 7.68 ms | 6.03 ms | 1.27x | 0 B | 0 B | 511 B | 399 B |
| draw | rounded rectangle 200x150 r24x18 |  | 176.4 us | 109.8 us | 1.61x | 0 B | 0 B | 383 B | 319 B |
| draw | filled rounded rect 200x150 r24x18 |  | 4.84 ms | 4.74 ms | 1.02x | 0 B | 0 B | 591 B | 383 B |
| draw | arc quarter 100x75 |  | 113.8 us | 126.5 us | 0.90x | 0 B | 0 B | 131 B | 511 B |
| draw | filled arc quarter 100x75 |  | 204.1 us | 133.2 us | 1.53x | 0 B | 0 B | 495 B | 575 B |
| draw | polygon star 10pt |  | 678.6 us | 468.7 us | 1.45x | 0 B | 0 B | 335 B | 240 B |
| draw | filled polygon star 10pt evenodd |  | 2.86 ms | 2.00 ms | 1.43x | 0 B | 0 B | 319 B | 431 B |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 38.9 us | 1.28x | 0 B | 0 B | 303 B | 175 B |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 662.9 us | 608.3 us | 1.09x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 9.16 ms | 9.02 ms | 1.02x | 0 B | 0 B | 303 B | 175 B |
| text | text fon label |  | 601.7 us | 482.8 us | 1.25x | 84 B | 0 B | 383 B | 1203 B |
| text | text fon label | cached | 265.1 us | 298.9 us | 0.89x | 6492 B | 6985 B | 815 B | 1635 B |
| text | text vlw label |  | 6.36 ms | 990.9 us | 6.42x | 120 B | 0 B | 479 B | 1143 B |
| text | text vlw label | cached | 364.9 us | 384.1 us | 0.95x | 6488 B | 7731 B | 579 B | 1775 B |
| text | text fon paragraph |  | 16.82 ms | 13.55 ms | 1.24x | 84 B | 0 B | 575 B | 1231 B |
| text | text fon paragraph | cached | 8.56 ms | 9.00 ms | 0.95x | 24.8 KB | 9010 B | 703 B | 1635 B |
| text | text vlw paragraph |  | 180.49 ms | 28.97 ms | 6.23x | 168 B | 0 B | 496 B | 1343 B |
| text | text vlw paragraph | cached | 13.67 ms | 13.17 ms | 1.04x | 25.2 KB | 12.7 KB | 815 B | 1555 B |
| text | text fon paragraph alpha |  | 18.19 ms | 15.15 ms | 1.20x | 84 B | 0 B | 575 B | 1487 B |
| text | text fon paragraph alpha | cached | 9.72 ms | 19.00 ms | 0.51x | 24.8 KB | 9010 B | 639 B | 1872 B |
| text | text vlw paragraph alpha |  | 177.90 ms | 27.39 ms | 6.49x | 168 B | 0 B | 575 B | 1455 B |
| text | text vlw paragraph alpha | cached | 14.64 ms | 14.39 ms | 1.02x | 25.2 KB | 12.7 KB | 687 B | 1743 B |
| text | text vlw paragraph clipped 100x60 |  | 164.68 ms | 13.79 ms | 11.94x | 168 B | 0 B | 575 B | 1343 B |
| text | text vlw paragraph clipped 100x60 | cached | 2.33 ms | 2.63 ms | 0.89x | 25.2 KB | 9611 B | 815 B | 1555 B |
| text | text ttf label |  | 164.22 ms | 8.04 ms | 20.42x | 3584 B | 0 B | 1359 B | 3359 B |
| text | text ttf label | cached | 410.4 us | 418.4 us | 0.98x | 9312 B | 7830 B | 1347 B | 3887 B |
| text | text otf label |  | 10.23 ms | 8.84 ms | 1.16x | 3580 B | 0 B | 1347 B | 2816 B |
| text | text otf label | cached | 406.0 us | 429.7 us | 0.94x | 9344 B | 12.6 KB | 1347 B | 3327 B |
| text | text ttf paragraph |  | 4550.12 ms | 145.61 ms | 31.25x | 3836 B | 0 B | 1504 B | 3551 B |
| text | text ttf paragraph | cached | 12.62 ms | 10.87 ms | 1.16x | 28.5 KB | 13.1 KB | 1424 B | 3791 B |
| text | text otf paragraph |  | 226.89 ms | 199.82 ms | 1.14x | 4360 B | 0 B | 1583 B | 2975 B |
| text | text otf paragraph | cached | 14.07 ms | 18.32 ms | 0.77x | 28.4 KB | 18.0 KB | 1583 B | 3375 B |
| image | photo jpg 320x240 |  | 88.03 ms | 98.37 ms | 0.89x | 5868 B | 8372 B | 703 B | 1264 B |
| image | photo jpg at 1/2 |  | 70.06 ms | 43.83 ms | 1.60x | 5868 B | 7220 B | 703 B | 1343 B |
| image | photo jpg at 1/8 |  | 18.80 ms | 11.12 ms | 1.69x | 5868 B | 6860 B | 703 B | 943 B |
| image | photo jpg clipped to 100x60 |  | 60.07 ms | 15.12 ms | 3.97x | 5868 B | 8372 B | 703 B | 1295 B |
| image | photo jpg in 5 strips |  | 319.89 ms | 113.02 ms | 2.83x | 5868 B | 8372 B | 735 B | 1327 B |
| image | photo png 320x240 |  | 442.51 ms | 98.86 ms | 4.48x | 44.0 KB | 37.6 KB | 943 B | 919 B |
| image | photo png clipped to 100x60 |  | 333.55 ms | 44.12 ms | 7.56x | 44.0 KB | 37.6 KB | 943 B | 1039 B |
| image | sprite png 64x64 alpha |  | 27.31 ms | 5.59 ms | 4.89x | 43.3 KB | 36.2 KB | 943 B | 1056 B |
| image | photo jpg dimensions |  | 46.7 us | 19.8 us | 2.36x | 5868 B | 0 B | 180 B | 99 B |
| image | photo png dimensions |  | 3588 ns | 23.1 us | 0.16x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 59.29 ms |  |  | 13.1 KB |  | 1264 B |
| image | photo png at 0.4 |  |  | 103.37 ms |  |  | 39.9 KB |  | 991 B |
| image | photo jpg turned 90 |  |  | 79.43 ms |  |  | 8372 B |  | 1343 B |
| image | photo png turned 90 |  |  | 151.99 ms |  |  | 37.6 KB |  | 919 B |
| image | photo jpg fit to 200x200 |  |  | 141.95 ms |  |  | 26.7 KB |  | 2191 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 141.99 ms |  |  | 26.7 KB |  | 2191 B |
| image | photo png fit to 200x200 |  |  | 134.87 ms |  |  | 41.1 KB |  | 1823 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 44.51 ms |  |  | 7220 B |  | 2112 B |
| image | photo jpg rotated 10deg |  |  | 444.74 ms |  |  | 26.8 KB |  | 2960 B |
| image | photo jpg rotated 10deg nearest |  |  | 203.99 ms |  |  | 24.9 KB |  | 2911 B |
| image | photo jpg in an ellipse |  |  | 126.65 ms |  |  | 48.5 KB |  | 3103 B |
| image | photo jpg dithered bayer |  |  | 174.32 ms |  |  | 36.7 KB |  | 3456 B |
| image | photo jpg either kind |  |  | 98.50 ms |  |  | 8372 B |  | 1407 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 100.48 ms | 67.98 ms | 1.48x | 4084 B | 11.6 KB | 371 B | 2511 B |
| dither | photo 160x120 to ega nearest |  |  | 46.43 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 122.52 ms |  |  | 17.9 KB |  | 2495 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 28.35 ms |  |  | 9328 B |  | 2287 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 24.04 ms |  |  | 7536 B |  | 2239 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 23.07 ms |  |  | 7536 B |  | 2223 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 21.94 ms |  |  | 11.2 KB |  | 2367 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 28.43 ms |  |  | 12.2 KB |  | 2655 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 29.17 ms |  |  | 12.2 KB |  | 2655 B |
| dither | linear rrect 200x150 ega bayer |  |  | 66.56 ms |  |  | 22.2 KB |  | 2879 B |
| dither | color rrect 200x150 ega bayer |  |  | 26.70 ms |  |  | 9912 B |  | 2127 B |
| fmt | 1bpp filled rectangle 200x150 |  | 76.9 us | 77.3 us | 0.99x | 0 B | 0 B | 0 B | 0 B |
| fmt | 1bpp filled ellipse 200x150 |  | 393.4 us | 274.1 us | 1.44x | 0 B | 0 B | 463 B | 67 B |
| fmt | 1bpp text fon paragraph |  | 24.00 ms | 13.00 ms | 1.85x | 84 B | 0 B | 511 B | 1328 B |
| fmt | 1bpp line diagonal 290x190 |  | 309.5 us | 192.4 us | 1.61x | 0 B | 0 B | 123 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 15.29 ms | 6.73 ms | 2.27x | 0 B | 0 B | 159 B | 191 B |
| fmt | rgb888 filled ellipse 200x150 |  | 11.63 ms | 5.64 ms | 2.06x | 0 B | 0 B | 463 B | 351 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 278.4 us | 90.0 us | 3.09x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 747.7 us | 383.9 us | 1.95x | 0 B | 0 B | 111 B | 0 B |
| pixel | bitmap fill 320x240 |  | 10.99 ms | 10.81 ms | 1.02x | 0 B | 0 B | 111 B | 159 B |
| pixel | bitmap clear 320x240 |  | 10.86 ms | 10.83 ms | 1.00x | 0 B | 0 B | 79 B | 79 B |
| gfx3 | text ttf outlines |  |  | 180.06 ms |  |  | 0 B |  | 3375 B |
| gfx3 | text ttf outlines | cached |  | 121.72 ms |  |  | 1044 B |  | 3055 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 156.10 ms |  |  | 1184 B |  | 3135 B |
| gfx3 | text ttf text_edges | cached |  | 382.51 ms |  |  | 32.0 KB |  | 3024 B |
| gfx3 | text ttf text_edges flattened | cached |  | 141.70 ms |  |  | 32.0 KB |  | 1455 B |
| gfx3 | text fon paragraph no wrap |  |  | 11.90 ms |  |  | 0 B |  | 1247 B |
| gfx3 | text fon paragraph no wrap | cached |  | 8.33 ms |  |  | 9010 B |  | 1696 B |
| gfx3 | text vlw wrapped at words |  |  | 29.57 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped at words | cached |  | 13.25 ms |  |  | 12.7 KB |  | 1679 B |
| gfx3 | text vlw wrapped centered |  |  | 36.05 ms |  |  | 0 B |  | 1280 B |
| gfx3 | text vlw wrapped centered | cached |  | 14.19 ms |  |  | 12.7 KB |  | 1663 B |
| gfx3 | text vlw wrapped r90 |  |  | 31.33 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped r90 | cached |  | 12.67 ms |  |  | 12.7 KB |  | 1919 B |
| gfx3 | text fon resized 13 to 18 |  |  | 165.03 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 19.04 ms |  |  | 17.7 KB |  | 1715 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 71.08 ms |  |  | 0 B |  | 1330 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 9.82 ms |  |  | 11.1 KB |  | 1679 B |
| gfx3 | text vlw gradient |  |  | 60.90 ms |  |  | 0 B |  | 1935 B |
| gfx3 | text vlw gradient | cached |  | 75.05 ms |  |  | 13.2 KB |  | 2047 B |
| gfx3 | arc 270deg 200x150 |  |  | 349.3 us |  |  | 0 B |  | 495 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.08 ms |  |  | 0 B |  | 575 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 189.0 us |  |  | 0 B |  | 367 B |
| gfx3 | polyline zigzag 32pt |  |  | 5.76 ms |  |  | 0 B |  | 319 B |
| gfx3 | polygon star 10pt alpha |  |  | 711.5 us |  |  | 0 B |  | 367 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.00 ms |  |  | 0 B |  | 431 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.48 ms |  |  | 0 B |  | 287 B |
| gfx3 | math isqrt x1024 |  |  | 873.2 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 145.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 695.3 us |  |  | 0 B |  | 111 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 718.5 us |  |  | 0 B |  | 95 B |
| gfx3 | math sin_deg x1024 |  |  | 188.0 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.28 ms |  |  | 0 B |  | 415 B |
| shadow | button 120x40 r8 b16 | aa |  | 4.43 ms |  |  | 0 B |  | 1775 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 3.64 ms |  |  | 696 B |  | 1568 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 8.05 ms |  |  | 0 B |  | 3263 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 4.75 ms |  |  | 12.5 KB |  | 2528 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 3.41 ms |  |  | 0 B |  | 3007 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 2.25 ms |  |  | 6864 B |  | 3040 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 10.01 ms |  |  | 0 B |  | 3224 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.58 ms |  |  | 22.8 KB |  | 2735 B |
| shadow | card 240x160 r12 b8 | aa |  | 6.68 ms |  |  | 0 B |  | 1775 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 5.08 ms |  |  | 1120 B |  | 1632 B |
| shadow | card 240x160 r12 b24 | aa |  | 14.00 ms |  |  | 0 B |  | 1775 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 12.51 ms |  |  | 1000 B |  | 1632 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 14.25 ms |  |  | 0 B |  | 1791 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 12.91 ms |  |  | 1000 B |  | 1648 B |
| shadow | ellipse 120x120 b16 | aa |  | 12.30 ms |  |  | 0 B |  | 1791 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 13.74 ms |  |  | 528 B |  | 1712 B |
| shadow | path heart 2 cubics b16 | aa |  | 165.81 ms |  |  | 0 B |  | 3343 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 19.78 ms |  |  | 53.1 KB |  | 2815 B |
| aa | line w1 290x190 | aa | 17.62 ms | 2.26 ms | 7.80x | 308 B | 0 B | 372 B | 1759 B |
| aa | line w1 290x190 | aa+cache | 17.61 ms | 1.50 ms | 11.74x | 308 B | 13.4 KB | 372 B | 1584 B |
| aa | line w1 290x190 | canvas | 3.47 ms |  |  | 25.1 KB |  | 1343 B |  |
| aa | line w5 290x190 | aa | 18.59 ms | 2.75 ms | 6.76x | 308 B | 0 B | 451 B | 1759 B |
| aa | line w5 290x190 | aa+cache | 18.58 ms | 2.81 ms | 6.62x | 308 B | 15.1 KB | 372 B | 1584 B |
| aa | line w5 290x190 | canvas | 4.74 ms |  |  | 41.1 KB |  | 1343 B |  |
| aa | line w3 short 20x6 | aa | 166.2 us | 237.5 us | 0.70x | 28 B | 0 B | 372 B | 1647 B |
| aa | line w3 short 20x6 | aa+cache | 154.4 us | 234.2 us | 0.66x | 28 B | 512 B | 451 B | 1568 B |
| aa | line w3 short 20x6 | canvas | 563.8 us |  |  | 10.3 KB |  | 1367 B |  |
| aa | polyline 32pt w3 round | aa | 23.13 ms | 76.74 ms | 0.30x | 1396 B | 0 B | 452 B | 2047 B |
| aa | polyline 32pt w3 round | aa+cache | 23.12 ms | 17.47 ms | 1.32x | 1396 B | 117.0 KB | 531 B | 1872 B |
| aa | polyline 32pt w3 round | canvas | 119.72 ms |  |  | 267.8 KB |  | 1471 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.49 ms | 22.82 ms | 0.72x | 4980 B | 0 B | 575 B | 1903 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.46 ms | 4.24 ms | 3.89x | 4980 B | 100.4 KB | 607 B | 1648 B |
| aa | graph 101pt w4 bevel alpha | canvas | 13.90 ms |  |  | 45.8 KB |  | 1327 B |  |
| aa | graph tail 5pt clipped | aa | 298.6 us | 201.1 us | 1.48x | 3444 B | 0 B | 531 B | 1567 B |
| aa | graph tail 5pt clipped | aa+cache | 277.1 us | 197.9 us | 1.40x | 3444 B | 512 B | 531 B | 1488 B |
| aa | graph tail 5pt clipped | canvas | 619.5 us |  |  | 11.5 KB |  | 1056 B |  |
| aa | polygon star w2 miter | aa | 7.69 ms | 8.44 ms | 0.91x | 4340 B | 0 B | 499 B | 1903 B |
| aa | polygon star w2 miter | aa+cache | 7.66 ms | 3.30 ms | 2.32x | 4340 B | 33.9 KB | 499 B | 1600 B |
| aa | polygon star w2 miter | canvas | 15.00 ms |  |  | 73.4 KB |  | 1248 B |  |
| aa | filled rrect 24x24 r6 | aa | 561.2 us | 205.6 us | 2.73x | 28 B | 0 B | 403 B | 1527 B |
| aa | filled rrect 24x24 r6 | aa+cache | 555.5 us | 199.4 us | 2.79x | 28 B | 512 B | 324 B | 1448 B |
| aa | filled rrect 24x24 r6 | canvas | 465.5 us |  |  | 11.7 KB |  | 1383 B |  |
| aa | filled rrect 200x150 r24 | aa | 12.72 ms | 5.99 ms | 2.12x | 212 B | 0 B | 403 B | 1520 B |
| aa | filled rrect 200x150 r24 | aa+cache | 12.71 ms | 5.72 ms | 2.22x | 212 B | 9912 B | 403 B | 1552 B |
| aa | filled rrect 200x150 r24 | canvas | 13.64 ms |  |  | 17.7 KB |  | 1304 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.53 ms | 4.15 ms | 6.39x | 212 B | 0 B | 387 B | 1983 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.52 ms | 1.97 ms | 13.49x | 212 B | 26.8 KB | 387 B | 1724 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 5.04 ms |  |  | 26.2 KB |  | 1383 B |  |
| aa | filled circle r8 | aa | 219.8 us | 191.6 us | 1.15x | 20 B | 0 B | 435 B | 1431 B |
| aa | filled circle r8 | aa+cache | 208.0 us | 185.3 us | 1.12x | 20 B | 512 B | 435 B | 1352 B |
| aa | filled circle r8 | canvas | 372.1 us |  |  | 11.6 KB |  | 1367 B |  |
| aa | filled circle r100 | aa | 16.74 ms | 8.57 ms | 1.95x | 212 B | 0 B | 435 B | 1471 B |
| aa | filled circle r100 | aa+cache | 16.71 ms | 7.13 ms | 2.35x | 212 B | 11.7 KB | 435 B | 1552 B |
| aa | filled circle r100 | canvas | 16.95 ms |  |  | 25.4 KB |  | 1391 B |  |
| aa | filled arc 270deg r60 | aa | 9.31 ms | 2.19 ms | 4.25x | 132 B | 0 B | 435 B | 1519 B |
| aa | filled arc 270deg r60 | aa+cache | 9.30 ms | 1.29 ms | 7.19x | 132 B | 10.3 KB | 435 B | 1568 B |
| aa | filled arc 270deg r60 | canvas | 4.82 ms |  |  | 17.6 KB |  | 1503 B |  |
| aa | arc 270deg r60 w4 | aa | 6.79 ms | 6.03 ms | 1.12x | 132 B | 0 B | 483 B | 1999 B |
| aa | arc 270deg r60 w4 | aa+cache | 6.77 ms | 1.48 ms | 4.57x | 132 B | 19.7 KB | 483 B | 1692 B |
| aa | arc 270deg r60 w4 | canvas | 4.66 ms |  |  | 25.8 KB |  | 1456 B |  |
| aa | filled polygon star 10pt | canvas | 11.69 ms |  |  | 41.4 KB |  | 1295 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 11.75 ms |  |  | 41.4 KB |  | 1295 B |  |
| aa | paint rrect 200x150 linear | canvas | 22.07 ms |  |  | 18.8 KB |  | 1744 B |  |
| aa | paint rrect 200x150 radial | canvas | 35.33 ms |  |  | 18.8 KB |  | 1935 B |  |
| aa | paint rrect 200x150 texture | canvas | 25.39 ms |  |  | 17.7 KB |  | 1759 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 35.28 ms |  |  | 18.8 KB |  | 1935 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 36.71 ms |  |  | 17.7 KB |  | 1824 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 23.81 ms |  |  | 18.9 KB |  | 1823 B |  |
| aa | paint circle r100 linear alpha | canvas | 30.60 ms |  |  | 26.5 KB |  | 1823 B |  |
| aa | paint rrect 24x24 linear | canvas | 994.3 us |  |  | 12.8 KB |  | 1611 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 10.80 ms |  |  | 43.3 KB |  | 1823 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 35.85 ms |  |  | 13.7 KB |  | 1871 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1207.74 ms | 92.27 ms | 13.09x | 0 B | 0 B | 448 B | 2416 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1654.42 ms | 284.98 ms | 5.81x | 0 B | 0 B | 656 B | 2607 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.39 ms | 26.40 ms | 1.49x | 0 B | 0 B | 367 B | 2368 B |
| aa | filled path heart 2 cubics | canvas | 10.64 ms |  |  | 25.2 KB |  | 1519 B |  |
| aa | filled path circle r100 2 arcs | canvas | 17.11 ms |  |  | 25.4 KB |  | 1383 B |  |
| aa | filled path cloud 7 quads | canvas | 9.21 ms |  |  | 25.4 KB |  | 1599 B |  |
| aa | filled polygon star 10pt | aa |  | 3.80 ms |  |  | 0 B |  | 1503 B |
| aa | filled polygon star 10pt | aa+cache |  | 3.48 ms |  |  | 12.7 KB |  | 1552 B |
| aa | filled polygon star 10pt evenodd | aa |  | 3.83 ms |  |  | 0 B |  | 1503 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 6.36 ms |  |  | 12.7 KB |  | 1536 B |
| aa | paint rrect 200x150 linear | aa |  | 34.76 ms |  |  | 0 B |  | 2335 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 22.02 ms |  |  | 11.2 KB |  | 2384 B |
| aa | paint rrect 200x150 radial | aa |  | 45.86 ms |  |  | 0 B |  | 2208 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 34.85 ms |  |  | 11.2 KB |  | 2368 B |
| aa | paint rrect 200x150 texture | aa |  | 25.33 ms |  |  | 0 B |  | 1967 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.97 ms |  |  | 9912 B |  | 2016 B |
| aa | paint rrect 200x150 radial focal | aa |  | 58.49 ms |  |  | 0 B |  | 2287 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 45.49 ms |  |  | 11.2 KB |  | 2336 B |
| aa | paint rrect 200x150 conic | aa |  | 41.91 ms |  |  | 0 B |  | 2111 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 29.72 ms |  |  | 11.2 KB |  | 2160 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 104.15 ms |  |  | 0 B |  | 2128 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.91 ms |  |  | 9912 B |  | 2256 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 27.44 ms |  |  | 0 B |  | 2095 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 27.11 ms |  |  | 9912 B |  | 2144 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 36.20 ms |  |  | 0 B |  | 2335 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 22.77 ms |  |  | 11.2 KB |  | 2384 B |
| aa | paint circle r100 linear alpha | aa |  | 42.75 ms |  |  | 0 B |  | 2063 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 27.25 ms |  |  | 13.7 KB |  | 2112 B |
| aa | paint rrect 24x24 linear | aa |  | 1.06 ms |  |  | 0 B |  | 2400 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 900.0 us |  |  | 1536 B |  | 2352 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 13.29 ms |  |  | 0 B |  | 2143 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 6.93 ms |  |  | 35.2 KB |  | 2064 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.64 ms |  |  | 9336 B |  | 2496 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 285.22 ms |  |  | 9336 B |  | 2656 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 92.57 ms |  |  | 9336 B |  | 2608 B |
| aa | stroke circle r100 w3 | aa |  | 9.95 ms |  |  | 0 B |  | 1711 B |
| aa | stroke circle r100 w3 | aa+cache |  | 3.17 ms |  |  | 26.9 KB |  | 1568 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 399.56 ms |  |  | 0 B |  | 2079 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 48.61 ms |  |  | 173.5 KB |  | 1920 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 11.93 ms |  |  | 0 B |  | 2463 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.71 ms |  |  | 25.5 KB |  | 2399 B |
| aa | filled path heart 2 cubics | aa |  | 6.33 ms |  |  | 0 B |  | 1968 B |
| aa | filled path heart 2 cubics | aa+cache |  | 3.61 ms |  |  | 14.0 KB |  | 1999 B |
| aa | filled path circle r100 2 arcs | aa |  | 8.89 ms |  |  | 0 B |  | 2095 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 7.33 ms |  |  | 12.2 KB |  | 1920 B |
| aa | filled path cloud 7 quads | aa |  | 3.45 ms |  |  | 0 B |  | 2047 B |
| aa | filled path cloud 7 quads | aa+cache |  | 2.93 ms |  |  | 10.9 KB |  | 1999 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 4.94 ms |  |  | 12.7 KB |  | 1599 B |
| aa | filled circle r100 alpha | aa+cache |  | 10.37 ms |  |  | 11.7 KB |  | 1599 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 3.59 ms |  |  | 14.0 KB |  | 1855 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 7.19 ms |  |  | 12.2 KB |  | 1583 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.73 ms |  |  | 20.6 KB |  | 1167 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 4.05 ms |  |  | 12.8 KB |  | 1600 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 7.44 ms |  |  | 13.4 KB |  | 1759 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 7.36 ms |  |  | 13.5 KB |  | 1743 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.25 ms |  |  | 18.5 KB |  | 1199 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.62 ms | 17.61 ms | 3.47 ms | 2.26 ms | 1.50 ms | 7.80x | 11.74x | 2.31x |
| line w5 290x190 | 18.59 ms | 18.58 ms | 4.74 ms | 2.75 ms | 2.81 ms | 6.76x | 6.62x | 1.69x |
| line w3 short 20x6 | 166.2 us | 154.4 us | 563.8 us | 237.5 us | 234.2 us | 0.70x | 0.66x | 2.41x |
| polyline 32pt w3 round | 23.13 ms | 23.12 ms | 119.72 ms | 76.74 ms | 17.47 ms | 0.30x | 1.32x | 6.85x |
| graph 101pt w4 bevel alpha | 16.49 ms | 16.46 ms | 13.90 ms | 22.82 ms | 4.24 ms | 0.72x | 3.89x | 3.28x |
| graph tail 5pt clipped | 298.6 us | 277.1 us | 619.5 us | 201.1 us | 197.9 us | 1.48x | 1.40x | 3.13x |
| polygon star w2 miter | 7.69 ms | 7.66 ms | 15.00 ms | 8.44 ms | 3.30 ms | 0.91x | 2.32x | 4.55x |
| filled rrect 24x24 r6 | 561.2 us | 555.5 us | 465.5 us | 205.6 us | 199.4 us | 2.73x | 2.79x | 2.33x |
| filled rrect 200x150 r24 | 12.72 ms | 12.71 ms | 13.64 ms | 5.99 ms | 5.72 ms | 2.12x | 2.22x | 2.38x |
| rrect stroke 200x150 r24 w3 | 26.53 ms | 26.52 ms | 5.04 ms | 4.15 ms | 1.97 ms | 6.39x | 13.49x | 2.56x |
| filled circle r8 | 219.8 us | 208.0 us | 372.1 us | 191.6 us | 185.3 us | 1.15x | 1.12x | 2.01x |
| filled circle r100 | 16.74 ms | 16.71 ms | 16.95 ms | 8.57 ms | 7.13 ms | 1.95x | 2.35x | 2.38x |
| filled arc 270deg r60 | 9.31 ms | 9.30 ms | 4.82 ms | 2.19 ms | 1.29 ms | 4.25x | 7.19x | 3.73x |
| arc 270deg r60 w4 | 6.79 ms | 6.77 ms | 4.66 ms | 6.03 ms | 1.48 ms | 1.12x | 4.57x | 3.14x |
| filled polygon star 10pt |  |  | 11.69 ms | 3.80 ms | 3.48 ms |  |  | 3.36x |
| filled polygon star 10pt evenodd |  |  | 11.75 ms | 3.83 ms | 6.36 ms |  |  | 1.85x |
| paint rrect 200x150 linear |  |  | 22.07 ms | 34.76 ms | 22.02 ms |  |  | 1.00x |
| paint rrect 200x150 radial |  |  | 35.33 ms | 45.86 ms | 34.85 ms |  |  | 1.01x |
| paint rrect 200x150 texture |  |  | 25.39 ms | 25.33 ms | 24.97 ms |  |  | 1.02x |
| paint rrect 200x150 radial focal |  |  | 35.28 ms | 58.49 ms | 45.49 ms |  |  | 0.78x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.71 ms | 27.44 ms | 27.11 ms |  |  | 1.35x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.81 ms | 36.20 ms | 22.77 ms |  |  | 1.05x |
| paint circle r100 linear alpha |  |  | 30.60 ms | 42.75 ms | 27.25 ms |  |  | 1.12x |
| paint rrect 24x24 linear |  |  | 994.3 us | 1.06 ms | 900.0 us |  |  | 1.10x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.80 ms | 13.29 ms | 6.93 ms |  |  | 1.56x |
| paint stretch 32x32 to 200x150 nearest | 39.39 ms |  | 35.85 ms | 26.40 ms | 26.64 ms | 1.49x |  | 1.35x |
| paint stretch 32x32 to 200x150 bilinear | 1207.74 ms |  |  | 92.27 ms | 92.57 ms | 13.09x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1654.42 ms |  |  | 284.98 ms | 285.22 ms | 5.81x |  |  |
| filled path heart 2 cubics |  |  | 10.64 ms | 6.33 ms | 3.61 ms |  |  | 2.94x |
| filled path circle r100 2 arcs |  |  | 17.11 ms | 8.89 ms | 7.33 ms |  |  | 2.33x |
| filled path cloud 7 quads |  |  | 9.21 ms | 3.45 ms | 2.93 ms |  |  | 3.14x |
| paint rrect 200x150 conic |  |  |  | 41.91 ms | 29.72 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 104.15 ms | 103.91 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 9.95 ms | 3.17 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 399.56 ms | 48.61 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 11.93 ms | 3.71 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 4.94 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 10.37 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 3.59 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 7.19 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.73 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 4.05 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 7.44 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 7.36 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.25 ms |  |  |  |

