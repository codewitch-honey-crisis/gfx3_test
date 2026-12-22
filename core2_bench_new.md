## esp32@240MHz-psram

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 71.0 us | 37.2 us | 1.91x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 368.3 us | 242.8 us | 1.52x | 0 B | 0 B | 111 B | 79 B |
| sram | line vertical 40 |  | 5814 ns | 5114 ns | 1.14x | 0 B | 0 B | 111 B | 79 B |
| sram | line diagonal 300x40 |  | 85.9 us | 55.4 us | 1.55x | 0 B | 0 B | 111 B | 67 B |
| sram | rectangle 200x40 |  | 17.4 us | 12.1 us | 1.44x | 0 B | 0 B | 111 B | 67 B |
| sram | filled rectangle 200x40 |  | 39.6 us | 35.1 us | 1.13x | 0 B | 0 B | 0 B | 95 B |
| sram | filled rectangle 200x40 alpha |  | 1.43 ms | 926.4 us | 1.54x | 0 B | 0 B | 271 B | 287 B |
| sram | ellipse 120x40 |  | 145.2 us | 73.8 us | 1.97x | 0 B | 0 B | 99 B | 179 B |
| sram | filled ellipse 120x40 |  | 114.5 us | 66.4 us | 1.72x | 0 B | 0 B | 239 B | 179 B |
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 491.1 us | 1.58x | 0 B | 0 B | 511 B | 447 B |
| sram | rounded rectangle 200x40 r20x4 |  | 111.3 us | 25.2 us | 4.41x | 0 B | 0 B | 243 B | 100 B |
| sram | filled rounded rect 200x40 r20x4 |  | 112.6 us | 56.5 us | 1.99x | 0 B | 0 B | 367 B | 179 B |
| sram | arc quarter 60x20 |  | 66.2 us | 36.9 us | 1.79x | 0 B | 0 B | 131 B | 371 B |
| sram | filled arc quarter 60x20 |  | 60.5 us | 35.6 us | 1.70x | 0 B | 0 B | 271 B | 371 B |
| sram | polygon star 10pt small |  | 114.0 us | 61.7 us | 1.85x | 0 B | 0 B | 111 B | 223 B |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 192.7 us | 1.87x | 0 B | 0 B | 287 B | 367 B |
| sram | aa line w1 300x40 | aa | 4.06 ms | 1.58 ms | 2.57x | 308 B | 0 B | 435 B | 1775 B |
| sram | aa line w1 300x40 | aa+cache | 4.05 ms | 563.8 us | 7.19x | 308 B | 1492 B | 435 B | 847 B |
| sram | aa line w3 short 20x6 | aa | 164.2 us | 170.5 us | 0.96x | 28 B | 0 B | 435 B | 1503 B |
| sram | aa line w3 short 20x6 | aa+cache | 152.4 us | 173.0 us | 0.88x | 28 B | 512 B | 435 B | 927 B |
| sram | aa polyline 32pt w3 round | aa | 6.62 ms | 28.42 ms | 0.23x | 1396 B | 0 B | 531 B | 2111 B |
| sram | aa polyline 32pt w3 round | aa+cache | 6.61 ms | 3.97 ms | 1.66x | 1396 B | 8192 B | 531 B | 1119 B |
| sram | aa polygon star small w2 miter | aa | 1.61 ms | 1.18 ms | 1.36x | 3828 B | 0 B | 420 B | 1887 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.59 ms | 582.7 us | 2.74x | 3828 B | 1456 B | 575 B | 1027 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.62 ms | 1.74 ms | 4.38x | 212 B | 0 B | 419 B | 1903 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.61 ms | 495.4 us | 15.36x | 212 B | 2264 B | 419 B | 1099 B |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 1.08 ms | 1.40x | 44 B | 0 B | 404 B | 1759 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 550.7 us | 2.72x | 44 B | 1496 B | 483 B | 1051 B |
| sram | aa filled circle r8 | aa | 219.8 us | 168.1 us | 1.31x | 20 B | 0 B | 356 B | 1259 B |
| sram | aa filled circle r8 | aa+cache | 208.0 us | 155.4 us | 1.34x | 20 B | 512 B | 435 B | 683 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 424.7 us | 6.73x | 212 B | 0 B | 403 B | 1415 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 285.9 us | 9.95x | 212 B | 1552 B | 403 B | 943 B |
| sram | ega 4bpp point x1000 |  | 4.76 ms | 5.38 ms | 0.88x | 0 B | 0 B | 175 B | 143 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 195.3 us | 5.50x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.2 us | 1.73x | 0 B | 0 B | 495 B | 203 B |
| sram | 1bpp point x1000 |  | 489.4 us | 380.6 us | 1.29x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x | 0 B | 0 B | 151 B | 79 B |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 654.1 us | 616.5 us | 1.06x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 620.0 us | 354.0 us | 1.75x | 84 B | 0 B | 415 B | 1211 B |
| sram | text fon label | cached | 266.0 us | 187.0 us | 1.42x | 6492 B | 6985 B | 579 B | 851 B |
| sram | text vlw label |  | 6.12 ms | 990.9 us | 6.17x | 120 B | 0 B | 575 B | 1060 B |
| sram | text vlw label | cached | 365.7 us | 606.2 us | 0.60x | 6488 B | 7731 B | 687 B | 1007 B |
| sram | text fon 3 lines |  | 5.01 ms | 2.43 ms | 2.06x | 84 B | 0 B | 591 B | 1343 B |
| sram | text fon 3 lines | cached | 2.16 ms | 1.32 ms | 1.63x | 17.5 KB | 7840 B | 815 B | 1007 B |
| sram | text vlw 3 lines |  | 61.13 ms | 7.97 ms | 7.67x | 120 B | 0 B | 496 B | 1343 B |
| sram | text vlw 3 lines | cached | 2.86 ms | 4.42 ms | 0.65x | 17.7 KB | 10010 B | 579 B | 879 B |
| sram | text ttf label |  | 164.93 ms | 6.07 ms | 27.18x | 3584 B | 1536 B | 1347 B | 2435 B |
| sram | text ttf label | cached | 411.1 us | 664.9 us | 0.62x | 9312 B | 9366 B | 1347 B | 2083 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.99 ms |  |  | 0 B |  | 1744 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.03 ms |  |  | 1024 B |  | 1119 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 3.09 ms |  |  | 0 B |  | 3151 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.82 ms |  |  | 3028 B |  | 1935 B |
| draw | point x1000 |  | 1.14 ms | 1.01 ms | 1.13x | 0 B | 0 B | 111 B | 127 B |
| draw | line horizontal 300 |  | 3186 ns | 2467 ns | 1.29x | 0 B | 0 B | 111 B | 79 B |
| draw | line vertical 220 |  | 25.6 us | 25.4 us | 1.01x | 0 B | 0 B | 32 B | 79 B |
| draw | line diagonal 290x190 |  | 283.6 us | 130.8 us | 2.17x | 0 B | 0 B | 335 B | 271 B |
| draw | line short 20x6 |  | 12.4 us | 7218 ns | 1.72x | 0 B | 0 B | 111 B | 79 B |
| draw | line mostly offscreen |  | 318.9 us | 145.5 us | 2.19x | 0 B | 0 B | 32 B | 271 B |
| draw | rectangle 200x150 |  | 42.4 us | 36.5 us | 1.16x | 0 B | 0 B | 335 B | 271 B |
| draw | filled rectangle 200x150 |  | 4.72 ms | 4.81 ms | 0.98x | 0 B | 0 B | 143 B | 319 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1485 ns | 1766 ns | 0.84x | 0 B | 0 B | 79 B | 16 B |
| draw | filled rectangle 320x240 |  | 10.84 ms | 10.93 ms | 0.99x | 0 B | 0 B | 64 B | 319 B |
| draw | filled rectangle 200x150 alpha |  | 9.94 ms | 8.11 ms | 1.23x | 0 B | 0 B | 271 B | 287 B |
| draw | ellipse 200x150 |  | 383.9 us | 342.6 us | 1.12x | 0 B | 0 B | 167 B | 383 B |
| draw | filled ellipse 200x150 |  | 3.55 ms | 3.47 ms | 1.02x | 0 B | 0 B | 463 B | 336 B |
| draw | filled ellipse 16x16 |  | 35.7 us | 20.5 us | 1.74x | 0 B | 0 B | 239 B | 100 B |
| draw | filled ellipse 200x150 clipped |  | 297.5 us | 137.1 us | 2.17x | 0 B | 0 B | 400 B | 367 B |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.08 ms | 1.26x | 0 B | 0 B | 511 B | 447 B |
| draw | rounded rectangle 200x150 r24x18 |  | 173.9 us | 99.8 us | 1.74x | 0 B | 0 B | 304 B | 415 B |
| draw | filled rounded rect 200x150 r24x18 |  | 4.82 ms | 4.80 ms | 1.00x | 0 B | 0 B | 591 B | 336 B |
| draw | arc quarter 100x75 |  | 113.8 us | 114.7 us | 0.99x | 0 B | 0 B | 131 B | 292 B |
| draw | filled arc quarter 100x75 |  | 202.1 us | 134.0 us | 1.51x | 0 B | 0 B | 495 B | 607 B |
| draw | polygon star 10pt |  | 699.8 us | 470.6 us | 1.49x | 0 B | 0 B | 335 B | 335 B |
| draw | filled polygon star 10pt evenodd |  | 2.83 ms | 2.05 ms | 1.38x | 0 B | 0 B | 319 B | 463 B |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 39.4 us | 1.26x | 0 B | 0 B | 303 B | 0 B |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 438.6 us | 4.30x | 0 B | 0 B | 271 B | 191 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 663.1 us | 627.1 us | 1.06x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 9.16 ms | 9.13 ms | 1.00x | 0 B | 0 B | 303 B | 175 B |
| text | text fon label |  | 620.0 us | 348.1 us | 1.78x | 84 B | 0 B | 415 B | 1211 B |
| text | text fon label | cached | 266.0 us | 195.3 us | 1.36x | 6492 B | 6985 B | 579 B | 851 B |
| text | text vlw label |  | 6.12 ms | 1.00 ms | 6.11x | 120 B | 0 B | 463 B | 1139 B |
| text | text vlw label | cached | 365.7 us | 617.0 us | 0.59x | 6488 B | 7731 B | 579 B | 879 B |
| text | text fon paragraph |  | 17.08 ms | 9.10 ms | 1.88x | 84 B | 0 B | 575 B | 1407 B |
| text | text fon paragraph | cached | 8.57 ms | 6.09 ms | 1.41x | 24.8 KB | 9010 B | 579 B | 1007 B |
| text | text vlw paragraph |  | 174.94 ms | 28.69 ms | 6.10x | 168 B | 0 B | 575 B | 1343 B |
| text | text vlw paragraph | cached | 13.69 ms | 18.34 ms | 0.75x | 25.2 KB | 12.7 KB | 579 B | 943 B |
| text | text fon paragraph alpha |  | 17.68 ms | 9.40 ms | 1.88x | 84 B | 0 B | 575 B | 1519 B |
| text | text fon paragraph alpha | cached | 9.73 ms | 6.69 ms | 1.46x | 24.8 KB | 9010 B | 736 B | 911 B |
| text | text vlw paragraph alpha |  | 175.93 ms | 29.98 ms | 5.87x | 168 B | 0 B | 575 B | 1439 B |
| text | text vlw paragraph alpha | cached | 14.65 ms | 11.94 ms | 1.23x | 25.2 KB | 12.7 KB | 815 B | 943 B |
| text | text vlw paragraph clipped 100x60 |  | 163.87 ms | 11.54 ms | 14.20x | 168 B | 0 B | 575 B | 1264 B |
| text | text vlw paragraph clipped 100x60 | cached | 2.37 ms | 2.81 ms | 0.84x | 25.2 KB | 9611 B | 687 B | 1007 B |
| text | text ttf label |  | 164.90 ms | 6.00 ms | 27.47x | 3584 B | 1536 B | 1347 B | 2527 B |
| text | text ttf label | cached | 411.2 us | 675.7 us | 0.61x | 9312 B | 9366 B | 1347 B | 2083 B |
| text | text otf label |  | 9.66 ms | 9.42 ms | 1.03x | 3580 B | 1536 B | 1391 B | 2463 B |
| text | text otf label | cached | 406.8 us | 950.5 us | 0.43x | 9344 B | 13.6 KB | 1347 B | 1951 B |
| text | text ttf paragraph |  | 4567.67 ms | 109.78 ms | 41.61x | 3836 B | 1536 B | 1583 B | 2435 B |
| text | text ttf paragraph | cached | 12.68 ms | 15.37 ms | 0.83x | 28.5 KB | 14.6 KB | 1268 B | 2064 B |
| text | text otf paragraph |  | 216.40 ms | 211.99 ms | 1.02x | 4360 B | 1536 B | 1583 B | 2384 B |
| text | text otf paragraph | cached | 14.10 ms | 27.56 ms | 0.51x | 28.4 KB | 19.0 KB | 1391 B | 2111 B |
| image | photo jpg 320x240 |  | 88.07 ms | 95.87 ms | 0.92x | 5868 B | 8628 B | 703 B | 959 B |
| image | photo jpg at 1/2 |  | 70.10 ms | 42.99 ms | 1.63x | 5868 B | 7476 B | 703 B | 959 B |
| image | photo jpg at 1/8 |  | 18.83 ms | 11.06 ms | 1.70x | 5868 B | 7116 B | 751 B | 832 B |
| image | photo jpg clipped to 100x60 |  | 60.09 ms | 14.63 ms | 4.11x | 5868 B | 8628 B | 624 B | 911 B |
| image | photo jpg in 5 strips |  | 319.96 ms | 110.33 ms | 2.90x | 5868 B | 8628 B | 735 B | 959 B |
| image | photo png 320x240 |  | 443.91 ms | 98.84 ms | 4.49x | 44.0 KB | 37.6 KB | 943 B | 1071 B |
| image | photo png clipped to 100x60 |  | 334.29 ms | 44.01 ms | 7.60x | 44.0 KB | 37.6 KB | 943 B | 975 B |
| image | sprite png 64x64 alpha |  | 27.62 ms | 5.56 ms | 4.97x | 43.3 KB | 36.2 KB | 959 B | 1087 B |
| image | tvg shield 24x24 |  | 877.7 us | 1.32 ms | 0.66x | 14.4 KB | 3688 B | 1800 B | 1703 B |
| image | tvg shield at 8x |  | 11.97 ms | 8.30 ms | 1.44x | 41.9 KB | 6016 B | 1999 B | 1855 B |
| image | tvg everything at 0.3 |  | 55.38 ms | 62.24 ms | 0.89x | 16.0 KB | 6152 B | 2415 B | 2303 B |
| image | svg dial 24x24 |  | 10.48 ms | 10.51 ms | 1.00x | 35.7 KB | 6780 B | 2656 B | 2415 B |
| image | svg dial at 8x |  | 24.64 ms | 18.20 ms | 1.35x | 63.4 KB | 11.0 KB | 2847 B | 2336 B |
| image | svg harbor 320x240 |  | 116.65 ms | 70.31 ms | 1.66x | 50.2 KB | 12.5 KB | 3103 B | 2479 B |
| image | photo jpg dimensions |  | 46.8 us | 25.9 us | 1.81x | 5868 B | 0 B | 259 B | 4 B |
| image | photo png dimensions |  | 3588 ns | 17.0 us | 0.21x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 64.35 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 103.42 ms |  |  | 39.9 KB |  | 1072 B |
| image | photo jpg turned 90 |  |  | 77.68 ms |  |  | 8628 B |  | 959 B |
| image | photo png turned 90 |  |  | 154.62 ms |  |  | 37.6 KB |  | 1071 B |
| image | photo jpg fit to 200x200 |  |  | 146.76 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 146.79 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 134.76 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 43.76 ms |  |  | 7476 B |  | 1279 B |
| image | photo jpg rotated 10deg |  |  | 461.70 ms |  |  | 27.3 KB |  | 2479 B |
| image | photo jpg rotated 10deg nearest |  |  | 203.78 ms |  |  | 25.4 KB |  | 2367 B |
| image | photo jpg in an ellipse |  |  | 122.65 ms |  |  | 49.0 KB |  | 2687 B |
| image | photo jpg dithered bayer |  |  | 172.49 ms |  |  | 25.1 KB |  | 2335 B |
| image | photo jpg either kind |  |  | 95.90 ms |  |  | 8628 B |  | 991 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 100.48 ms | 67.66 ms | 1.48x | 4084 B | 5376 B | 371 B | 1775 B |
| dither | photo 160x120 to ega nearest |  |  | 46.47 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 123.73 ms |  |  | 11.5 KB |  | 1775 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 28.16 ms |  |  | 2816 B |  | 1503 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 23.85 ms |  |  | 1024 B |  | 1519 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 22.91 ms |  |  | 1024 B |  | 1503 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 12.77 ms |  |  | 3280 B |  | 1615 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 24.92 ms |  |  | 4304 B |  | 1887 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 25.94 ms |  |  | 4304 B |  | 1887 B |
| dither | linear rrect 200x150 ega bayer |  |  | 62.84 ms |  |  | 14.2 KB |  | 2063 B |
| dither | color rrect 200x150 ega bayer |  |  | 26.55 ms |  |  | 1744 B |  | 1503 B |
| fmt | 1bpp filled rectangle 200x150 |  | 77.0 us | 79.2 us | 0.97x | 0 B | 0 B | 0 B | 79 B |
| fmt | 1bpp filled ellipse 200x150 |  | 414.8 us | 279.7 us | 1.48x | 0 B | 0 B | 511 B | 79 B |
| fmt | 1bpp text fon paragraph |  | 24.00 ms | 9.15 ms | 2.62x | 84 B | 0 B | 511 B | 1439 B |
| fmt | 1bpp line diagonal 290x190 |  | 336.7 us | 194.3 us | 1.73x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 14.92 ms | 6.81 ms | 2.19x | 0 B | 0 B | 159 B | 159 B |
| fmt | rgb888 filled ellipse 200x150 |  | 11.64 ms | 5.67 ms | 2.05x | 0 B | 0 B | 463 B | 287 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 278.4 us | 90.0 us | 3.09x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 747.7 us | 388.2 us | 1.93x | 0 B | 0 B | 111 B | 79 B |
| pixel | bitmap fill 320x240 |  | 10.97 ms | 10.93 ms | 1.00x | 0 B | 0 B | 111 B | 191 B |
| pixel | bitmap clear 320x240 |  | 10.84 ms | 10.95 ms | 0.99x | 0 B | 0 B | 79 B | 79 B |
| gfx3 | text ttf outlines |  |  | 127.09 ms |  |  | 2048 B |  | 2063 B |
| gfx3 | text ttf outlines | cached |  | 128.47 ms |  |  | 2048 B |  | 1907 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 136.76 ms |  |  | 2048 B |  | 2159 B |
| gfx3 | text ttf text_edges | cached |  | 486.91 ms |  |  | 32.0 KB |  | 2063 B |
| gfx3 | text ttf text_edges flattened | cached |  | 147.35 ms |  |  | 32.0 KB |  | 895 B |
| gfx3 | text fon paragraph no wrap |  |  | 7.46 ms |  |  | 0 B |  | 1423 B |
| gfx3 | text fon paragraph no wrap | cached |  | 5.56 ms |  |  | 9010 B |  | 1023 B |
| gfx3 | text vlw wrapped at words |  |  | 29.34 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped at words | cached |  | 18.48 ms |  |  | 12.7 KB |  | 943 B |
| gfx3 | text vlw wrapped centered |  |  | 36.61 ms |  |  | 0 B |  | 1359 B |
| gfx3 | text vlw wrapped centered | cached |  | 19.11 ms |  |  | 12.7 KB |  | 991 B |
| gfx3 | text vlw wrapped r90 |  |  | 32.42 ms |  |  | 0 B |  | 1536 B |
| gfx3 | text vlw wrapped r90 | cached |  | 18.62 ms |  |  | 12.9 KB |  | 1085 B |
| gfx3 | text fon resized 13 to 18 |  |  | 153.91 ms |  |  | 0 B |  | 1807 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 23.33 ms |  |  | 17.7 KB |  | 1203 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 64.39 ms |  |  | 0 B |  | 1727 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 15.58 ms |  |  | 11.1 KB |  | 1327 B |
| gfx3 | text vlw gradient |  |  | 95.66 ms |  |  | 512 B |  | 2271 B |
| gfx3 | text vlw gradient | cached |  | 73.24 ms |  |  | 13.2 KB |  | 1715 B |
| gfx3 | arc 270deg 200x150 |  |  | 309.9 us |  |  | 0 B |  | 575 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.09 ms |  |  | 0 B |  | 528 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 223.5 us |  |  | 0 B |  | 495 B |
| gfx3 | polyline zigzag 32pt |  |  | 5.78 ms |  |  | 0 B |  | 335 B |
| gfx3 | polygon star 10pt alpha |  |  | 733.4 us |  |  | 0 B |  | 336 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.05 ms |  |  | 0 B |  | 463 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.46 ms |  |  | 0 B |  | 319 B |
| gfx3 | math isqrt x1024 |  |  | 873.2 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.0 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 695.3 us |  |  | 0 B |  | 79 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 709.9 us |  |  | 0 B |  | 95 B |
| gfx3 | math sin_deg x1024 |  |  | 188.0 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.30 ms |  |  | 0 B |  | 415 B |
| shadow | button 120x40 r8 b16 | aa |  | 3.76 ms |  |  | 1024 B |  | 1343 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 3.71 ms |  |  | 1024 B |  | 1183 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 4.96 ms |  |  | 5120 B |  | 2207 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 4.89 ms |  |  | 12.8 KB |  | 2175 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 3.27 ms |  |  | 3364 B |  | 1983 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 3.09 ms |  |  | 3364 B |  | 1951 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.52 ms |  |  | 4096 B |  | 2080 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.65 ms |  |  | 22.1 KB |  | 1923 B |
| shadow | card 240x160 r12 b8 | aa |  | 5.24 ms |  |  | 1120 B |  | 1136 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 5.16 ms |  |  | 1120 B |  | 1183 B |
| shadow | card 240x160 r12 b24 | aa |  | 12.63 ms |  |  | 1024 B |  | 1200 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 12.59 ms |  |  | 1024 B |  | 1247 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 13.20 ms |  |  | 1024 B |  | 1231 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 13.16 ms |  |  | 1024 B |  | 1279 B |
| shadow | ellipse 120x120 b16 | aa |  | 13.79 ms |  |  | 1024 B |  | 1327 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 13.74 ms |  |  | 1024 B |  | 1295 B |
| shadow | path heart 2 cubics b16 | aa |  | 28.76 ms |  |  | 4096 B |  | 2319 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 20.19 ms |  |  | 41.9 KB |  | 2287 B |
| aa | line w1 290x190 | aa | 17.39 ms | 1.34 ms | 12.95x | 308 B | 1456 B | 435 B | 879 B |
| aa | line w1 290x190 | aa+cache | 17.38 ms | 1.30 ms | 13.36x | 308 B | 1456 B | 356 B | 847 B |
| aa | line w1 290x190 | canvas | 3.46 ms |  |  | 25.1 KB |  | 1343 B |  |
| aa | line w5 290x190 | aa | 18.33 ms | 1.60 ms | 11.48x | 308 B | 1516 B | 435 B | 800 B |
| aa | line w5 290x190 | aa+cache | 18.32 ms | 1.54 ms | 11.89x | 308 B | 1516 B | 356 B | 847 B |
| aa | line w5 290x190 | canvas | 4.80 ms |  |  | 41.1 KB |  | 1343 B |  |
| aa | line w3 short 20x6 | aa | 164.2 us | 188.4 us | 0.87x | 28 B | 512 B | 435 B | 959 B |
| aa | line w3 short 20x6 | aa+cache | 152.4 us | 163.8 us | 0.93x | 28 B | 512 B | 356 B | 927 B |
| aa | line w3 short 20x6 | canvas | 513.3 us |  |  | 10.3 KB |  | 1367 B |  |
| aa | polyline 32pt w3 round | aa | 23.12 ms | 22.00 ms | 1.05x | 1396 B | 4096 B | 452 B | 1583 B |
| aa | polyline 32pt w3 round | aa+cache | 23.12 ms | 16.13 ms | 1.43x | 1396 B | 8956 B | 531 B | 1119 B |
| aa | polyline 32pt w3 round | canvas | 120.04 ms |  |  | 267.8 KB |  | 1583 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.37 ms | 5.79 ms | 2.83x | 4980 B | 4096 B | 575 B | 1359 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.34 ms | 3.68 ms | 4.44x | 4980 B | 10.4 KB | 607 B | 1247 B |
| aa | graph 101pt w4 bevel alpha | canvas | 13.82 ms |  |  | 45.8 KB |  | 1327 B |  |
| aa | graph tail 5pt clipped | aa | 298.1 us | 227.7 us | 1.31x | 3444 B | 512 B | 531 B | 975 B |
| aa | graph tail 5pt clipped | aa+cache | 276.6 us | 185.8 us | 1.49x | 3444 B | 512 B | 531 B | 943 B |
| aa | graph tail 5pt clipped | canvas | 563.8 us |  |  | 11.5 KB |  | 1056 B |  |
| aa | polygon star w2 miter | aa | 7.73 ms | 2.85 ms | 2.72x | 4340 B | 2340 B | 499 B | 1059 B |
| aa | polygon star w2 miter | aa+cache | 7.70 ms | 2.73 ms | 2.82x | 4340 B | 2340 B | 420 B | 1027 B |
| aa | polygon star w2 miter | canvas | 15.00 ms |  |  | 73.4 KB |  | 1248 B |  |
| aa | filled rrect 24x24 r6 | aa | 560.8 us | 193.3 us | 2.90x | 28 B | 512 B | 324 B | 763 B |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 130.0 us | 4.22x | 28 B | 512 B | 324 B | 636 B |
| aa | filled rrect 24x24 r6 | canvas | 359.3 us |  |  | 11.7 KB |  | 1383 B |  |
| aa | filled rrect 200x150 r24 | aa | 12.70 ms | 5.50 ms | 2.31x | 212 B | 1744 B | 403 B | 975 B |
| aa | filled rrect 200x150 r24 | aa+cache | 12.69 ms | 5.41 ms | 2.34x | 212 B | 1744 B | 403 B | 943 B |
| aa | filled rrect 200x150 r24 | canvas | 13.53 ms |  |  | 17.7 KB |  | 1383 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.33 ms | 1.71 ms | 15.37x | 212 B | 2648 B | 419 B | 1131 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.31 ms | 1.59 ms | 16.53x | 212 B | 2648 B | 340 B | 1099 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.92 ms |  |  | 26.2 KB |  | 1615 B |  |
| aa | filled circle r8 | aa | 219.8 us | 248.2 us | 0.89x | 20 B | 512 B | 435 B | 715 B |
| aa | filled circle r8 | aa+cache | 208.0 us | 173.7 us | 1.20x | 20 B | 512 B | 356 B | 683 B |
| aa | filled circle r8 | canvas | 305.1 us |  |  | 11.6 KB |  | 1367 B |  |
| aa | filled circle r100 | aa | 16.74 ms | 6.55 ms | 2.56x | 212 B | 2496 B | 435 B | 879 B |
| aa | filled circle r100 | aa+cache | 16.71 ms | 6.43 ms | 2.60x | 212 B | 2496 B | 435 B | 879 B |
| aa | filled circle r100 | canvas | 16.92 ms |  |  | 25.4 KB |  | 1599 B |  |
| aa | filled arc 270deg r60 | aa | 9.31 ms | 1.04 ms | 8.94x | 132 B | 1588 B | 356 B | 816 B |
| aa | filled arc 270deg r60 | aa+cache | 9.30 ms | 957.3 us | 9.72x | 132 B | 1588 B | 435 B | 895 B |
| aa | filled arc 270deg r60 | canvas | 4.75 ms |  |  | 17.6 KB |  | 1383 B |  |
| aa | arc 270deg r60 w4 | aa | 6.79 ms | 1.46 ms | 4.64x | 132 B | 2544 B | 483 B | 1083 B |
| aa | arc 270deg r60 w4 | aa+cache | 6.78 ms | 1.30 ms | 5.23x | 132 B | 2544 B | 483 B | 1051 B |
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
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1207.74 ms | 92.04 ms | 13.12x | 0 B | 1024 B | 448 B | 1999 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1654.43 ms | 284.76 ms | 5.81x | 0 B | 1024 B | 735 B | 2047 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.39 ms | 26.21 ms | 1.50x | 0 B | 1024 B | 367 B | 1887 B |
| aa | filled path heart 2 cubics | canvas | 10.61 ms |  |  | 25.2 KB |  | 1399 B |  |
| aa | filled path circle r100 2 arcs | canvas | 17.04 ms |  |  | 25.4 KB |  | 1383 B |  |
| aa | filled path cloud 7 quads | canvas | 9.15 ms |  |  | 25.4 KB |  | 1367 B |  |
| aa | filled polygon star 10pt | aa |  | 2.71 ms |  |  | 1240 B |  | 911 B |
| aa | filled polygon star 10pt | aa+cache |  | 2.67 ms |  |  | 1240 B |  | 879 B |
| aa | filled polygon star 10pt evenodd | aa |  | 4.53 ms |  |  | 1240 B |  | 1055 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 4.49 ms |  |  | 1240 B |  | 1023 B |
| aa | paint rrect 200x150 linear | aa |  | 12.92 ms |  |  | 3280 B |  | 1743 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.78 ms |  |  | 3280 B |  | 1711 B |
| aa | paint rrect 200x150 radial | aa |  | 25.83 ms |  |  | 3280 B |  | 1695 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 25.68 ms |  |  | 3280 B |  | 1695 B |
| aa | paint rrect 200x150 texture | aa |  | 24.47 ms |  |  | 1744 B |  | 1391 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.35 ms |  |  | 1744 B |  | 1280 B |
| aa | paint rrect 200x150 radial focal | aa |  | 36.05 ms |  |  | 3280 B |  | 1695 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 35.91 ms |  |  | 3280 B |  | 1663 B |
| aa | paint rrect 200x150 conic | aa |  | 20.23 ms |  |  | 3280 B |  | 1519 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 20.08 ms |  |  | 3280 B |  | 1487 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 103.49 ms |  |  | 1744 B |  | 1631 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.36 ms |  |  | 1744 B |  | 1599 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 26.85 ms |  |  | 1744 B |  | 1440 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 26.73 ms |  |  | 1744 B |  | 1487 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 13.68 ms |  |  | 3280 B |  | 1743 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 13.54 ms |  |  | 3280 B |  | 1663 B |
| aa | paint circle r100 linear alpha | aa |  | 26.54 ms |  |  | 4544 B |  | 1471 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 26.39 ms |  |  | 4544 B |  | 1439 B |
| aa | paint rrect 24x24 linear | aa |  | 999.6 us |  |  | 1536 B |  | 1680 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 896.5 us |  |  | 1536 B |  | 1531 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 5.67 ms |  |  | 4460 B |  | 1311 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 5.52 ms |  |  | 4460 B |  | 1391 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.11 ms |  |  | 1024 B |  | 1855 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 284.63 ms |  |  | 1024 B |  | 2015 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 91.91 ms |  |  | 1024 B |  | 1888 B |
| aa | stroke circle r100 w3 | aa |  | 2.79 ms |  |  | 4052 B |  | 943 B |
| aa | stroke circle r100 w3 | aa+cache |  | 2.67 ms |  |  | 4052 B |  | 847 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 104.25 ms |  |  | 4096 B |  | 1567 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 46.89 ms |  |  | 122.9 KB |  | 1311 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 4.52 ms |  |  | 4096 B |  | 1743 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.20 ms |  |  | 8684 B |  | 1679 B |
| aa | filled path heart 2 cubics | aa |  | 3.00 ms |  |  | 2996 B |  | 1247 B |
| aa | filled path heart 2 cubics | aa+cache |  | 2.85 ms |  |  | 2996 B |  | 1215 B |
| aa | filled path circle r100 2 arcs | aa |  | 6.63 ms |  |  | 2784 B |  | 1263 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 6.50 ms |  |  | 2784 B |  | 1231 B |
| aa | filled path cloud 7 quads | aa |  | 2.47 ms |  |  | 2956 B |  | 1247 B |
| aa | filled path cloud 7 quads | aa+cache |  | 2.33 ms |  |  | 2956 B |  | 1215 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 3.60 ms |  |  | 1240 B |  | 752 B |
| aa | filled circle r100 alpha | aa+cache |  | 8.38 ms |  |  | 2496 B |  | 831 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 2.84 ms |  |  | 2996 B |  | 1167 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 6.43 ms |  |  | 2784 B |  | 847 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.78 ms |  |  | 20.6 KB |  | 1199 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 2.96 ms |  |  | 1536 B |  | 879 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 6.09 ms |  |  | 2124 B |  | 959 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 6.08 ms |  |  | 2124 B |  | 975 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.27 ms |  |  | 18.5 KB |  | 1343 B |
| strips | text ttf paragraph | whole |  | 15.11 ms |  |  | 14.6 KB |  | 2099 B |
| strips | text ttf paragraph | strips |  | 17.31 ms |  |  | 14.3 KB |  | 2115 B |
| strips | filled rrect 200x150 r24 | whole |  | 5.44 ms |  |  | 1744 B |  | 911 B |
| strips | filled rrect 200x150 r24 | strips |  | 5.46 ms |  |  | 1104 B |  | 927 B |
| strips | rrect stroke 200x150 r24 w3 | whole |  | 1.59 ms |  |  | 2648 B |  | 955 B |
| strips | rrect stroke 200x150 r24 w3 | strips |  | 1.75 ms |  |  | 2512 B |  | 971 B |
| strips | graph 101pt w4 bevel alpha | whole |  | 3.75 ms |  |  | 10.5 KB |  | 1023 B |
| strips | graph 101pt w4 bevel alpha | strips |  | 3.98 ms |  |  | 7400 B |  | 1071 B |
| strips | filled rectangle 200x150 | whole |  | 4.81 ms |  |  | 0 B |  | 287 B |
| strips | filled rectangle 200x150 | strips |  | 4.81 ms |  |  | 0 B |  | 271 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.39 ms | 17.38 ms | 3.46 ms | 1.34 ms | 1.30 ms | 12.95x | 13.36x | 2.66x |
| line w5 290x190 | 18.33 ms | 18.32 ms | 4.80 ms | 1.60 ms | 1.54 ms | 11.48x | 11.89x | 3.11x |
| line w3 short 20x6 | 164.2 us | 152.4 us | 513.3 us | 188.4 us | 163.8 us | 0.87x | 0.93x | 3.13x |
| polyline 32pt w3 round | 23.12 ms | 23.12 ms | 120.04 ms | 22.00 ms | 16.13 ms | 1.05x | 1.43x | 7.44x |
| graph 101pt w4 bevel alpha | 16.37 ms | 16.34 ms | 13.82 ms | 5.79 ms | 3.68 ms | 2.83x | 4.44x | 3.76x |
| graph tail 5pt clipped | 298.1 us | 276.6 us | 563.8 us | 227.7 us | 185.8 us | 1.31x | 1.49x | 3.03x |
| polygon star w2 miter | 7.73 ms | 7.70 ms | 15.00 ms | 2.85 ms | 2.73 ms | 2.72x | 2.82x | 5.49x |
| filled rrect 24x24 r6 | 560.8 us | 549.2 us | 359.3 us | 193.3 us | 130.0 us | 2.90x | 4.22x | 2.76x |
| filled rrect 200x150 r24 | 12.70 ms | 12.69 ms | 13.53 ms | 5.50 ms | 5.41 ms | 2.31x | 2.34x | 2.50x |
| rrect stroke 200x150 r24 w3 | 26.33 ms | 26.31 ms | 4.92 ms | 1.71 ms | 1.59 ms | 15.37x | 16.53x | 3.09x |
| filled circle r8 | 219.8 us | 208.0 us | 305.1 us | 248.2 us | 173.7 us | 0.89x | 1.20x | 1.76x |
| filled circle r100 | 16.74 ms | 16.71 ms | 16.92 ms | 6.55 ms | 6.43 ms | 2.56x | 2.60x | 2.63x |
| filled arc 270deg r60 | 9.31 ms | 9.30 ms | 4.75 ms | 1.04 ms | 957.3 us | 8.94x | 9.72x | 4.96x |
| arc 270deg r60 w4 | 6.79 ms | 6.78 ms | 4.62 ms | 1.46 ms | 1.30 ms | 4.64x | 5.23x | 3.56x |
| filled polygon star 10pt |  |  | 11.72 ms | 2.71 ms | 2.67 ms |  |  | 4.39x |
| filled polygon star 10pt evenodd |  |  | 11.76 ms | 4.53 ms | 4.49 ms |  |  | 2.62x |
| paint rrect 200x150 linear |  |  | 21.92 ms | 12.92 ms | 12.78 ms |  |  | 1.72x |
| paint rrect 200x150 radial |  |  | 35.14 ms | 25.83 ms | 25.68 ms |  |  | 1.37x |
| paint rrect 200x150 texture |  |  | 25.24 ms | 24.47 ms | 24.35 ms |  |  | 1.04x |
| paint rrect 200x150 radial focal |  |  | 35.15 ms | 36.05 ms | 35.91 ms |  |  | 0.98x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.57 ms | 26.85 ms | 26.73 ms |  |  | 1.37x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.66 ms | 13.68 ms | 13.54 ms |  |  | 1.75x |
| paint circle r100 linear alpha |  |  | 30.57 ms | 26.54 ms | 26.39 ms |  |  | 1.16x |
| paint rrect 24x24 linear |  |  | 854.0 us | 999.6 us | 896.5 us |  |  | 0.95x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.69 ms | 5.67 ms | 5.52 ms |  |  | 1.94x |
| paint stretch 32x32 to 200x150 nearest | 39.39 ms |  | 35.70 ms | 26.21 ms | 26.11 ms | 1.50x |  | 1.37x |
| paint stretch 32x32 to 200x150 bilinear | 1207.74 ms |  |  | 92.04 ms | 91.91 ms | 13.12x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1654.43 ms |  |  | 284.76 ms | 284.63 ms | 5.81x |  |  |
| filled path heart 2 cubics |  |  | 10.61 ms | 3.00 ms | 2.85 ms |  |  | 3.72x |
| filled path circle r100 2 arcs |  |  | 17.04 ms | 6.63 ms | 6.50 ms |  |  | 2.62x |
| filled path cloud 7 quads |  |  | 9.15 ms | 2.47 ms | 2.33 ms |  |  | 3.92x |
| paint rrect 200x150 conic |  |  |  | 20.23 ms | 20.08 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 103.49 ms | 103.36 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.79 ms | 2.67 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 104.25 ms | 46.89 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 4.52 ms | 3.20 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 3.60 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 8.38 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 2.84 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 6.43 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.78 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 2.96 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 6.09 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 6.08 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.27 ms |  |  |  |

