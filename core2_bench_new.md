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
| sram | filled ellipse 120x40 alpha |  | 776.7 us | 491.3 us | 1.58x | 0 B | 0 B | 511 B | 447 B |
| sram | rounded rectangle 200x40 r20x4 |  | 111.3 us | 31.3 us | 3.55x | 0 B | 0 B | 243 B | 163 B |
| sram | filled rounded rect 200x40 r20x4 |  | 112.6 us | 62.5 us | 1.80x | 0 B | 0 B | 367 B | 179 B |
| sram | arc quarter 60x20 |  | 66.2 us | 46.1 us | 1.44x | 0 B | 0 B | 131 B | 371 B |
| sram | filled arc quarter 60x20 |  | 60.5 us | 41.7 us | 1.45x | 0 B | 0 B | 271 B | 371 B |
| sram | polygon star 10pt small |  | 114.0 us | 61.7 us | 1.85x | 0 B | 0 B | 111 B | 223 B |
| sram | filled polygon star 10pt small evenodd |  | 360.9 us | 192.7 us | 1.87x | 0 B | 0 B | 287 B | 367 B |
| sram | aa line w1 300x40 | aa | 4.06 ms | 387.1 us | 10.50x | 308 B | 0 B | 435 B | 1111 B |
| sram | aa line w1 300x40 | aa+cache | 4.05 ms | 387.1 us | 10.47x | 308 B | 0 B | 435 B | 1111 B |
| sram | aa line w3 short 20x6 | aa | 164.2 us | 62.9 us | 2.61x | 28 B | 0 B | 435 B | 1111 B |
| sram | aa line w3 short 20x6 | aa+cache | 152.4 us | 62.9 us | 2.42x | 28 B | 0 B | 435 B | 1111 B |
| sram | aa polyline 32pt w3 round | aa | 6.62 ms | 3.74 ms | 1.77x | 1396 B | 0 B | 531 B | 1311 B |
| sram | aa polyline 32pt w3 round | aa+cache | 6.61 ms | 3.93 ms | 1.68x | 1396 B | 8192 B | 531 B | 1135 B |
| sram | aa polygon star small w2 miter | aa | 1.61 ms | 1.40 ms | 1.15x | 3828 B | 0 B | 420 B | 1851 B |
| sram | aa polygon star small w2 miter | aa+cache | 1.59 ms | 697.7 us | 2.29x | 3828 B | 1456 B | 575 B | 979 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 7.62 ms | 1.44 ms | 5.29x | 212 B | 0 B | 419 B | 2048 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 7.61 ms | 465.1 us | 16.37x | 212 B | 2264 B | 419 B | 1099 B |
| sram | aa arc 270deg r20 w4 | aa | 1.51 ms | 1.51 ms | 1.00x | 44 B | 0 B | 404 B | 1659 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 1.50 ms | 590.1 us | 2.54x | 44 B | 1496 B | 483 B | 1051 B |
| sram | aa filled circle r8 | aa | 219.8 us | 119.2 us | 1.84x | 20 B | 0 B | 356 B | 1259 B |
| sram | aa filled circle r8 | aa+cache | 208.0 us | 118.7 us | 1.75x | 20 B | 512 B | 435 B | 683 B |
| sram | aa filled rrect 200x40 r12 | aa | 2.86 ms | 388.1 us | 7.36x | 212 B | 0 B | 403 B | 1415 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 2.85 ms | 285.9 us | 9.95x | 212 B | 1552 B | 403 B | 863 B |
| sram | ega 4bpp point x1000 |  | 4.76 ms | 5.44 ms | 0.88x | 0 B | 0 B | 175 B | 64 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.07 ms | 189.1 us | 5.68x | 0 B | 0 B | 287 B | 203 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 425.9 us | 246.2 us | 1.73x | 0 B | 0 B | 495 B | 203 B |
| sram | 1bpp point x1000 |  | 489.4 us | 380.6 us | 1.29x | 0 B | 0 B | 79 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 47.1 us | 36.4 us | 1.29x | 0 B | 0 B | 151 B | 79 B |
| sram | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 654.1 us | 616.5 us | 1.06x | 0 B | 0 B | 303 B | 223 B |
| sram | copy scroll 300x40 within |  | 144.6 us | 134.0 us | 1.08x | 0 B | 0 B | 151 B | 0 B |
| sram | text fon label |  | 620.0 us | 482.5 us | 1.28x | 84 B | 0 B | 415 B | 1155 B |
| sram | text fon label | cached | 266.0 us | 139.4 us | 1.91x | 6492 B | 6985 B | 579 B | 863 B |
| sram | text vlw label |  | 6.12 ms | 982.9 us | 6.23x | 120 B | 0 B | 575 B | 1295 B |
| sram | text vlw label | cached | 365.7 us | 250.0 us | 1.46x | 6488 B | 7731 B | 687 B | 895 B |
| sram | text fon 3 lines |  | 5.01 ms | 3.42 ms | 1.47x | 84 B | 0 B | 591 B | 1199 B |
| sram | text fon 3 lines | cached | 2.16 ms | 1.07 ms | 2.01x | 17.5 KB | 7840 B | 815 B | 927 B |
| sram | text vlw 3 lines |  | 61.13 ms | 7.81 ms | 7.82x | 120 B | 0 B | 496 B | 1295 B |
| sram | text vlw 3 lines | cached | 2.86 ms | 1.92 ms | 1.49x | 17.7 KB | 10010 B | 579 B | 911 B |
| sram | text ttf label |  | 164.93 ms | 6.02 ms | 27.39x | 3584 B | 1536 B | 1347 B | 2403 B |
| sram | text ttf label | cached | 411.1 us | 303.0 us | 1.36x | 9312 B | 9366 B | 1347 B | 2051 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 2.97 ms |  |  | 0 B |  | 1808 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.01 ms |  |  | 1024 B |  | 1247 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 2.87 ms |  |  | 0 B |  | 3087 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.31 ms |  |  | 3028 B |  | 1999 B |
| draw | point x1000 |  | 1.14 ms | 1.04 ms | 1.10x | 0 B | 0 B | 111 B | 127 B |
| draw | line horizontal 300 |  | 3186 ns | 2485 ns | 1.28x | 0 B | 0 B | 111 B | 79 B |
| draw | line vertical 220 |  | 25.6 us | 25.2 us | 1.02x | 0 B | 0 B | 32 B | 79 B |
| draw | line diagonal 290x190 |  | 283.6 us | 131.5 us | 2.16x | 0 B | 0 B | 335 B | 271 B |
| draw | line short 20x6 |  | 12.4 us | 7218 ns | 1.72x | 0 B | 0 B | 111 B | 67 B |
| draw | line mostly offscreen |  | 318.9 us | 145.5 us | 2.19x | 0 B | 0 B | 32 B | 271 B |
| draw | rectangle 200x150 |  | 42.4 us | 37.3 us | 1.14x | 0 B | 0 B | 335 B | 271 B |
| draw | filled rectangle 200x150 |  | 4.72 ms | 4.80 ms | 0.98x | 0 B | 0 B | 143 B | 319 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 1485 ns | 1766 ns | 0.84x | 0 B | 0 B | 79 B | 16 B |
| draw | filled rectangle 320x240 |  | 10.84 ms | 10.94 ms | 0.99x | 0 B | 0 B | 64 B | 319 B |
| draw | filled rectangle 200x150 alpha |  | 9.94 ms | 8.11 ms | 1.23x | 0 B | 0 B | 271 B | 287 B |
| draw | ellipse 200x150 |  | 383.9 us | 339.0 us | 1.13x | 0 B | 0 B | 167 B | 383 B |
| draw | filled ellipse 200x150 |  | 3.55 ms | 3.47 ms | 1.02x | 0 B | 0 B | 463 B | 336 B |
| draw | filled ellipse 16x16 |  | 35.7 us | 20.5 us | 1.74x | 0 B | 0 B | 239 B | 100 B |
| draw | filled ellipse 200x150 clipped |  | 297.5 us | 136.7 us | 2.18x | 0 B | 0 B | 400 B | 367 B |
| draw | filled ellipse 200x150 alpha |  | 7.66 ms | 6.09 ms | 1.26x | 0 B | 0 B | 511 B | 447 B |
| draw | rounded rectangle 200x150 r24x18 |  | 173.9 us | 100.6 us | 1.73x | 0 B | 0 B | 304 B | 383 B |
| draw | filled rounded rect 200x150 r24x18 |  | 4.82 ms | 4.79 ms | 1.00x | 0 B | 0 B | 591 B | 336 B |
| draw | arc quarter 100x75 |  | 113.8 us | 117.7 us | 0.97x | 0 B | 0 B | 131 B | 292 B |
| draw | filled arc quarter 100x75 |  | 202.1 us | 135.1 us | 1.50x | 0 B | 0 B | 495 B | 543 B |
| draw | polygon star 10pt |  | 699.8 us | 478.3 us | 1.46x | 0 B | 0 B | 335 B | 335 B |
| draw | filled polygon star 10pt evenodd |  | 2.83 ms | 2.02 ms | 1.40x | 0 B | 0 B | 319 B | 463 B |
| draw | copy 565 to 565 64x40 |  | 49.8 us | 38.9 us | 1.28x | 0 B | 0 B | 303 B | 0 B |
| draw | copy 888 to 565 64x40 |  | 1.89 ms | 433.4 us | 4.35x | 0 B | 0 B | 271 B | 191 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 663.1 us | 619.6 us | 1.07x | 0 B | 0 B | 303 B | 223 B |
| draw | copy scroll 300x200 within |  | 9.16 ms | 9.15 ms | 1.00x | 0 B | 0 B | 303 B | 175 B |
| text | text fon label |  | 620.0 us | 482.5 us | 1.28x | 84 B | 0 B | 415 B | 1155 B |
| text | text fon label | cached | 266.0 us | 139.3 us | 1.91x | 6492 B | 6985 B | 579 B | 851 B |
| text | text vlw label |  | 6.12 ms | 982.7 us | 6.23x | 120 B | 0 B | 463 B | 1184 B |
| text | text vlw label | cached | 365.7 us | 249.8 us | 1.46x | 6488 B | 7731 B | 579 B | 895 B |
| text | text fon paragraph |  | 17.08 ms | 12.25 ms | 1.39x | 84 B | 0 B | 575 B | 1359 B |
| text | text fon paragraph | cached | 8.57 ms | 5.40 ms | 1.59x | 24.8 KB | 9010 B | 579 B | 851 B |
| text | text vlw paragraph |  | 174.94 ms | 28.17 ms | 6.21x | 168 B | 0 B | 575 B | 1263 B |
| text | text vlw paragraph | cached | 13.69 ms | 10.71 ms | 1.28x | 25.2 KB | 12.7 KB | 579 B | 895 B |
| text | text fon paragraph alpha |  | 17.68 ms | 12.97 ms | 1.36x | 84 B | 0 B | 575 B | 1359 B |
| text | text fon paragraph alpha | cached | 9.73 ms | 6.11 ms | 1.59x | 24.8 KB | 9010 B | 736 B | 851 B |
| text | text vlw paragraph alpha |  | 175.93 ms | 28.76 ms | 6.12x | 168 B | 0 B | 575 B | 1279 B |
| text | text vlw paragraph alpha | cached | 14.65 ms | 11.50 ms | 1.27x | 25.2 KB | 12.7 KB | 815 B | 975 B |
| text | text vlw paragraph clipped 100x60 |  | 163.87 ms | 12.67 ms | 12.94x | 168 B | 0 B | 575 B | 1184 B |
| text | text vlw paragraph clipped 100x60 | cached | 2.37 ms | 1.56 ms | 1.52x | 25.2 KB | 9611 B | 687 B | 911 B |
| text | text ttf label |  | 164.90 ms | 6.00 ms | 27.48x | 3584 B | 1536 B | 1347 B | 2352 B |
| text | text ttf label | cached | 411.2 us | 302.7 us | 1.36x | 9312 B | 9366 B | 1347 B | 2051 B |
| text | text otf label |  | 9.66 ms | 11.38 ms | 0.85x | 3580 B | 1536 B | 1391 B | 2319 B |
| text | text otf label | cached | 406.8 us | 309.4 us | 1.31x | 9344 B | 13.6 KB | 1347 B | 2079 B |
| text | text ttf paragraph |  | 4567.67 ms | 110.51 ms | 41.33x | 3836 B | 1536 B | 1583 B | 2447 B |
| text | text ttf paragraph | cached | 12.68 ms | 9.05 ms | 1.40x | 28.5 KB | 14.6 KB | 1268 B | 1972 B |
| text | text otf paragraph |  | 216.40 ms | 252.24 ms | 0.86x | 4360 B | 1536 B | 1583 B | 2431 B |
| text | text otf paragraph | cached | 14.10 ms | 13.06 ms | 1.08x | 28.4 KB | 19.0 KB | 1391 B | 2079 B |
| image | photo jpg 320x240 |  | 88.07 ms | 96.86 ms | 0.91x | 5868 B | 8628 B | 703 B | 927 B |
| image | photo jpg at 1/2 |  | 70.10 ms | 43.46 ms | 1.61x | 5868 B | 7476 B | 703 B | 927 B |
| image | photo jpg at 1/8 |  | 18.83 ms | 11.15 ms | 1.69x | 5868 B | 7116 B | 751 B | 911 B |
| image | photo jpg clipped to 100x60 |  | 60.09 ms | 14.96 ms | 4.02x | 5868 B | 8628 B | 624 B | 911 B |
| image | photo jpg in 5 strips |  | 319.96 ms | 111.74 ms | 2.86x | 5868 B | 8628 B | 735 B | 943 B |
| image | photo png 320x240 |  | 443.91 ms | 98.66 ms | 4.50x | 44.0 KB | 37.6 KB | 943 B | 951 B |
| image | photo png clipped to 100x60 |  | 334.29 ms | 43.99 ms | 7.60x | 44.0 KB | 37.6 KB | 943 B | 951 B |
| image | sprite png 64x64 alpha |  | 27.62 ms | 5.73 ms | 4.82x | 43.3 KB | 36.2 KB | 959 B | 959 B |
| image | tvg shield 24x24 |  | 877.7 us | 1.21 ms | 0.72x | 14.4 KB | 3688 B | 1800 B | 1871 B |
| image | tvg shield at 8x |  | 11.97 ms | 5.10 ms | 2.35x | 41.9 KB | 6016 B | 1999 B | 1903 B |
| image | tvg everything at 0.3 |  | 55.38 ms | 59.19 ms | 0.94x | 16.0 KB | 6152 B | 2415 B | 2303 B |
| image | svg dial 24x24 |  | 10.48 ms | 10.65 ms | 0.98x | 35.7 KB | 6780 B | 2656 B | 2415 B |
| image | svg dial at 8x |  | 24.64 ms | 20.46 ms | 1.20x | 63.4 KB | 11.0 KB | 2847 B | 2415 B |
| image | svg harbor 320x240 |  | 116.65 ms | 73.98 ms | 1.58x | 50.2 KB | 12.5 KB | 3103 B | 2400 B |
| image | photo jpg dimensions |  | 46.8 us | 19.8 us | 2.37x | 5868 B | 0 B | 259 B | 99 B |
| image | photo png dimensions |  | 3588 ns | 23.1 us | 0.16x | 0 B | 0 B | 35 B | 115 B |
| image | photo jpg at 0.4 |  |  | 62.48 ms |  |  | 13.3 KB |  | 1023 B |
| image | photo png at 0.4 |  |  | 101.71 ms |  |  | 39.9 KB |  | 1151 B |
| image | photo jpg turned 90 |  |  | 78.49 ms |  |  | 8628 B |  | 959 B |
| image | photo png turned 90 |  |  | 155.23 ms |  |  | 37.6 KB |  | 975 B |
| image | photo jpg fit to 200x200 |  |  | 146.80 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 146.81 ms |  |  | 26.9 KB |  | 1391 B |
| image | photo png fit to 200x200 |  |  | 132.99 ms |  |  | 41.1 KB |  | 1375 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 44.24 ms |  |  | 7476 B |  | 1295 B |
| image | photo jpg rotated 10deg |  |  | 441.69 ms |  |  | 27.3 KB |  | 2416 B |
| image | photo jpg rotated 10deg nearest |  |  | 201.85 ms |  |  | 25.4 KB |  | 2367 B |
| image | photo jpg in an ellipse |  |  | 123.16 ms |  |  | 49.0 KB |  | 2687 B |
| image | photo jpg dithered bayer |  |  | 171.95 ms |  |  | 25.1 KB |  | 2335 B |
| image | photo jpg either kind |  |  | 96.92 ms |  |  | 8628 B |  | 975 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 100.48 ms | 67.70 ms | 1.48x | 4084 B | 5376 B | 371 B | 1775 B |
| dither | photo 160x120 to ega nearest |  |  | 46.47 ms |  |  | 0 B |  | 223 B |
| dither | photo 160x120 to ega bayer |  |  | 125.78 ms |  |  | 11.5 KB |  | 1775 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 28.16 ms |  |  | 2816 B |  | 1503 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 23.85 ms |  |  | 1024 B |  | 1519 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 22.95 ms |  |  | 1024 B |  | 1503 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 12.63 ms |  |  | 3280 B |  | 1615 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 25.23 ms |  |  | 4304 B |  | 1887 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 25.91 ms |  |  | 4304 B |  | 1887 B |
| dither | linear rrect 200x150 ega bayer |  |  | 63.76 ms |  |  | 14.2 KB |  | 2063 B |
| dither | color rrect 200x150 ega bayer |  |  | 26.44 ms |  |  | 1744 B |  | 1503 B |
| fmt | 1bpp filled rectangle 200x150 |  | 77.0 us | 77.3 us | 1.00x | 0 B | 0 B | 0 B | 79 B |
| fmt | 1bpp filled ellipse 200x150 |  | 414.8 us | 274.1 us | 1.51x | 0 B | 0 B | 511 B | 79 B |
| fmt | 1bpp text fon paragraph |  | 24.00 ms | 8.13 ms | 2.95x | 84 B | 0 B | 511 B | 1136 B |
| fmt | 1bpp line diagonal 290x190 |  | 336.7 us | 192.4 us | 1.75x | 0 B | 0 B | 159 B | 39 B |
| fmt | rgb888 filled rectangle 200x150 |  | 14.92 ms | 6.81 ms | 2.19x | 0 B | 0 B | 159 B | 159 B |
| fmt | rgb888 filled ellipse 200x150 |  | 11.64 ms | 5.67 ms | 2.05x | 0 B | 0 B | 463 B | 287 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 278.4 us | 90.0 us | 3.09x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 747.7 us | 388.2 us | 1.93x | 0 B | 0 B | 111 B | 79 B |
| pixel | bitmap fill 320x240 |  | 10.97 ms | 10.94 ms | 1.00x | 0 B | 0 B | 111 B | 191 B |
| pixel | bitmap clear 320x240 |  | 10.84 ms | 10.96 ms | 0.99x | 0 B | 0 B | 79 B | 79 B |
| gfx3 | text ttf outlines |  |  | 95.47 ms |  |  | 2048 B |  | 2003 B |
| gfx3 | text ttf outlines | cached |  | 96.21 ms |  |  | 2048 B |  | 1935 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 145.71 ms |  |  | 2048 B |  | 2159 B |
| gfx3 | text ttf text_edges | cached |  | 380.87 ms |  |  | 32.0 KB |  | 2063 B |
| gfx3 | text ttf text_edges flattened | cached |  | 149.15 ms |  |  | 32.0 KB |  | 895 B |
| gfx3 | text fon paragraph no wrap |  |  | 8.73 ms |  |  | 0 B |  | 1311 B |
| gfx3 | text fon paragraph no wrap | cached |  | 5.00 ms |  |  | 9010 B |  | 867 B |
| gfx3 | text vlw wrapped at words |  |  | 29.24 ms |  |  | 0 B |  | 1295 B |
| gfx3 | text vlw wrapped at words | cached |  | 10.83 ms |  |  | 12.7 KB |  | 927 B |
| gfx3 | text vlw wrapped centered |  |  | 38.00 ms |  |  | 0 B |  | 1311 B |
| gfx3 | text vlw wrapped centered | cached |  | 11.48 ms |  |  | 12.7 KB |  | 848 B |
| gfx3 | text vlw wrapped r90 |  |  | 40.86 ms |  |  | 0 B |  | 1583 B |
| gfx3 | text vlw wrapped r90 | cached |  | 10.91 ms |  |  | 12.9 KB |  | 944 B |
| gfx3 | text fon resized 13 to 18 |  |  | 154.75 ms |  |  | 0 B |  | 1743 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 14.29 ms |  |  | 17.7 KB |  | 1375 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 64.76 ms |  |  | 0 B |  | 1695 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 7.99 ms |  |  | 11.1 KB |  | 1247 B |
| gfx3 | text vlw gradient |  |  | 88.81 ms |  |  | 512 B |  | 2192 B |
| gfx3 | text vlw gradient | cached |  | 75.93 ms |  |  | 13.2 KB |  | 1715 B |
| gfx3 | arc 270deg 200x150 |  |  | 319.2 us |  |  | 0 B |  | 575 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 2.10 ms |  |  | 0 B |  | 528 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 190.5 us |  |  | 0 B |  | 495 B |
| gfx3 | polyline zigzag 32pt |  |  | 5.79 ms |  |  | 0 B |  | 335 B |
| gfx3 | polygon star 10pt alpha |  |  | 745.1 us |  |  | 0 B |  | 272 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 2.02 ms |  |  | 0 B |  | 463 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 3.47 ms |  |  | 0 B |  | 319 B |
| gfx3 | math isqrt x1024 |  |  | 873.2 us |  |  | 0 B |  | 63 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 150.0 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 695.3 us |  |  | 0 B |  | 79 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 85.7 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 718.5 us |  |  | 0 B |  | 63 B |
| gfx3 | math sin_deg x1024 |  |  | 188.0 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 1.31 ms |  |  | 0 B |  | 399 B |
| shadow | button 120x40 r8 b16 | aa |  | 3.77 ms |  |  | 1024 B |  | 1343 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 3.69 ms |  |  | 1024 B |  | 1183 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 4.74 ms |  |  | 5120 B |  | 2160 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 4.82 ms |  |  | 12.8 KB |  | 2175 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 2.72 ms |  |  | 3364 B |  | 1903 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 2.59 ms |  |  | 3364 B |  | 1999 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 2.21 ms |  |  | 4096 B |  | 1955 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 1.56 ms |  |  | 22.1 KB |  | 1923 B |
| shadow | card 240x160 r12 b8 | aa |  | 5.23 ms |  |  | 1120 B |  | 1200 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 5.13 ms |  |  | 1120 B |  | 1279 B |
| shadow | card 240x160 r12 b24 | aa |  | 12.63 ms |  |  | 1024 B |  | 1200 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 12.56 ms |  |  | 1024 B |  | 1263 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 13.00 ms |  |  | 1024 B |  | 1295 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 12.88 ms |  |  | 1024 B |  | 1263 B |
| shadow | ellipse 120x120 b16 | aa |  | 13.79 ms |  |  | 1024 B |  | 1327 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 13.75 ms |  |  | 1024 B |  | 1295 B |
| shadow | path heart 2 cubics b16 | aa |  | 27.41 ms |  |  | 4096 B |  | 2319 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 19.78 ms |  |  | 41.9 KB |  | 2287 B |
| aa | line w1 290x190 | aa | 17.39 ms | 895.1 us | 19.43x | 308 B | 0 B | 435 B | 1264 B |
| aa | line w1 290x190 | aa+cache | 17.38 ms | 888.7 us | 19.56x | 308 B | 0 B | 356 B | 1119 B |
| aa | line w1 290x190 | canvas | 3.46 ms |  |  | 25.1 KB |  | 1343 B |  |
| aa | line w5 290x190 | aa | 18.33 ms | 1.73 ms | 10.60x | 308 B | 1516 B | 435 B | 975 B |
| aa | line w5 290x190 | aa+cache | 18.32 ms | 1.59 ms | 11.55x | 308 B | 1516 B | 356 B | 943 B |
| aa | line w5 290x190 | canvas | 4.80 ms |  |  | 41.1 KB |  | 1343 B |  |
| aa | line w3 short 20x6 | aa | 164.2 us | 68.6 us | 2.39x | 28 B | 0 B | 435 B | 1143 B |
| aa | line w3 short 20x6 | aa+cache | 152.4 us | 62.9 us | 2.42x | 28 B | 0 B | 356 B | 1111 B |
| aa | line w3 short 20x6 | canvas | 513.3 us |  |  | 10.3 KB |  | 1367 B |  |
| aa | polyline 32pt w3 round | aa | 23.12 ms | 16.46 ms | 1.40x | 1396 B | 0 B | 452 B | 1343 B |
| aa | polyline 32pt w3 round | aa+cache | 23.12 ms | 16.21 ms | 1.43x | 1396 B | 8956 B | 531 B | 1135 B |
| aa | polyline 32pt w3 round | canvas | 120.04 ms |  |  | 267.8 KB |  | 1583 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 16.37 ms | 6.67 ms | 2.45x | 4980 B | 4096 B | 575 B | 1519 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 16.34 ms | 3.88 ms | 4.21x | 4980 B | 10.4 KB | 607 B | 1151 B |
| aa | graph 101pt w4 bevel alpha | canvas | 13.82 ms |  |  | 45.8 KB |  | 1327 B |  |
| aa | graph tail 5pt clipped | aa | 298.1 us | 350.3 us | 0.85x | 3444 B | 512 B | 531 B | 912 B |
| aa | graph tail 5pt clipped | aa+cache | 276.6 us | 308.3 us | 0.90x | 3444 B | 512 B | 531 B | 959 B |
| aa | graph tail 5pt clipped | canvas | 563.8 us |  |  | 11.5 KB |  | 1056 B |  |
| aa | polygon star w2 miter | aa | 7.73 ms | 3.01 ms | 2.57x | 4340 B | 2340 B | 499 B | 1011 B |
| aa | polygon star w2 miter | aa+cache | 7.70 ms | 2.84 ms | 2.71x | 4340 B | 2340 B | 420 B | 979 B |
| aa | polygon star w2 miter | canvas | 15.00 ms |  |  | 73.4 KB |  | 1248 B |  |
| aa | filled rrect 24x24 r6 | aa | 560.8 us | 208.7 us | 2.69x | 28 B | 512 B | 324 B | 763 B |
| aa | filled rrect 24x24 r6 | aa+cache | 549.2 us | 130.0 us | 4.22x | 28 B | 512 B | 324 B | 731 B |
| aa | filled rrect 24x24 r6 | canvas | 359.3 us |  |  | 11.7 KB |  | 1383 B |  |
| aa | filled rrect 200x150 r24 | aa | 12.70 ms | 5.50 ms | 2.31x | 212 B | 1744 B | 403 B | 975 B |
| aa | filled rrect 200x150 r24 | aa+cache | 12.69 ms | 5.41 ms | 2.35x | 212 B | 1744 B | 403 B | 943 B |
| aa | filled rrect 200x150 r24 | canvas | 13.53 ms |  |  | 17.7 KB |  | 1383 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 26.33 ms | 1.74 ms | 15.14x | 212 B | 2648 B | 419 B | 1131 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 26.31 ms | 1.57 ms | 16.77x | 212 B | 2648 B | 340 B | 1099 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 4.92 ms |  |  | 26.2 KB |  | 1615 B |  |
| aa | filled circle r8 | aa | 219.8 us | 191.4 us | 1.15x | 20 B | 512 B | 435 B | 636 B |
| aa | filled circle r8 | aa+cache | 208.0 us | 118.7 us | 1.75x | 20 B | 512 B | 356 B | 683 B |
| aa | filled circle r8 | canvas | 305.1 us |  |  | 11.6 KB |  | 1367 B |  |
| aa | filled circle r100 | aa | 16.74 ms | 6.50 ms | 2.58x | 212 B | 2496 B | 435 B | 879 B |
| aa | filled circle r100 | aa+cache | 16.71 ms | 6.37 ms | 2.62x | 212 B | 2496 B | 435 B | 847 B |
| aa | filled circle r100 | canvas | 16.92 ms |  |  | 25.4 KB |  | 1599 B |  |
| aa | filled arc 270deg r60 | aa | 9.31 ms | 1.11 ms | 8.41x | 132 B | 1588 B | 356 B | 816 B |
| aa | filled arc 270deg r60 | aa+cache | 9.30 ms | 971.0 us | 9.58x | 132 B | 1588 B | 435 B | 863 B |
| aa | filled arc 270deg r60 | canvas | 4.75 ms |  |  | 17.6 KB |  | 1383 B |  |
| aa | arc 270deg r60 w4 | aa | 6.79 ms | 1.56 ms | 4.35x | 132 B | 2544 B | 483 B | 1083 B |
| aa | arc 270deg r60 w4 | aa+cache | 6.78 ms | 1.37 ms | 4.95x | 132 B | 2544 B | 483 B | 1051 B |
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
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 1207.74 ms | 91.94 ms | 13.14x | 0 B | 1024 B | 448 B | 1920 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 1654.43 ms | 284.65 ms | 5.81x | 0 B | 1024 B | 735 B | 2047 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 39.39 ms | 26.10 ms | 1.51x | 0 B | 1024 B | 367 B | 1887 B |
| aa | filled path heart 2 cubics | canvas | 10.61 ms |  |  | 25.2 KB |  | 1399 B |  |
| aa | filled path circle r100 2 arcs | canvas | 17.04 ms |  |  | 25.4 KB |  | 1383 B |  |
| aa | filled path cloud 7 quads | canvas | 9.15 ms |  |  | 25.4 KB |  | 1367 B |  |
| aa | filled polygon star 10pt | aa |  | 2.75 ms |  |  | 1240 B |  | 832 B |
| aa | filled polygon star 10pt | aa+cache |  | 2.65 ms |  |  | 1240 B |  | 879 B |
| aa | filled polygon star 10pt evenodd | aa |  | 3.20 ms |  |  | 1240 B |  | 1055 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 3.16 ms |  |  | 1240 B |  | 944 B |
| aa | paint rrect 200x150 linear | aa |  | 12.78 ms |  |  | 3280 B |  | 1743 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 12.66 ms |  |  | 3280 B |  | 1663 B |
| aa | paint rrect 200x150 radial | aa |  | 25.86 ms |  |  | 3280 B |  | 1695 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 25.68 ms |  |  | 3280 B |  | 1663 B |
| aa | paint rrect 200x150 texture | aa |  | 24.34 ms |  |  | 1744 B |  | 1391 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 24.26 ms |  |  | 1744 B |  | 1359 B |
| aa | paint rrect 200x150 radial focal | aa |  | 36.08 ms |  |  | 3280 B |  | 1695 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 35.93 ms |  |  | 3280 B |  | 1663 B |
| aa | paint rrect 200x150 conic | aa |  | 20.19 ms |  |  | 3280 B |  | 1519 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 20.04 ms |  |  | 3280 B |  | 1487 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 103.39 ms |  |  | 1744 B |  | 1631 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 103.30 ms |  |  | 1744 B |  | 1599 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 26.74 ms |  |  | 1744 B |  | 1519 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 26.66 ms |  |  | 1744 B |  | 1487 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 13.54 ms |  |  | 3280 B |  | 1743 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 13.41 ms |  |  | 3280 B |  | 1711 B |
| aa | paint circle r100 linear alpha | aa |  | 26.40 ms |  |  | 4544 B |  | 1328 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 26.25 ms |  |  | 4544 B |  | 1439 B |
| aa | paint rrect 24x24 linear | aa |  | 837.1 us |  |  | 1536 B |  | 1711 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 762.0 us |  |  | 1536 B |  | 1531 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 5.60 ms |  |  | 4460 B |  | 1423 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 5.43 ms |  |  | 4460 B |  | 1391 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 26.06 ms |  |  | 1024 B |  | 1855 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 284.58 ms |  |  | 1024 B |  | 2015 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 91.88 ms |  |  | 1024 B |  | 1967 B |
| aa | stroke circle r100 w3 | aa |  | 2.85 ms |  |  | 4052 B |  | 943 B |
| aa | stroke circle r100 w3 | aa+cache |  | 2.69 ms |  |  | 4052 B |  | 911 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 104.32 ms |  |  | 4096 B |  | 1583 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 47.06 ms |  |  | 122.9 KB |  | 1327 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 4.17 ms |  |  | 4096 B |  | 1743 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 3.18 ms |  |  | 8684 B |  | 1679 B |
| aa | filled path heart 2 cubics | aa |  | 3.09 ms |  |  | 2996 B |  | 1247 B |
| aa | filled path heart 2 cubics | aa+cache |  | 2.93 ms |  |  | 2996 B |  | 1247 B |
| aa | filled path circle r100 2 arcs | aa |  | 6.77 ms |  |  | 2784 B |  | 1263 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 6.62 ms |  |  | 2784 B |  | 1311 B |
| aa | filled path cloud 7 quads | aa |  | 2.50 ms |  |  | 2956 B |  | 1247 B |
| aa | filled path cloud 7 quads | aa+cache |  | 2.33 ms |  |  | 2956 B |  | 1215 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 3.58 ms |  |  | 1240 B |  | 847 B |
| aa | filled circle r100 alpha | aa+cache |  | 8.40 ms |  |  | 2496 B |  | 831 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 2.87 ms |  |  | 2996 B |  | 1167 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 6.50 ms |  |  | 2784 B |  | 799 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 5.85 ms |  |  | 20.6 KB |  | 1263 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 3.12 ms |  |  | 1536 B |  | 879 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 6.10 ms |  |  | 2124 B |  | 991 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 6.22 ms |  |  | 2124 B |  | 911 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 2.26 ms |  |  | 18.5 KB |  | 1359 B |
| strips | text ttf paragraph | whole |  | 8.98 ms |  |  | 14.6 KB |  | 2067 B |
| strips | text ttf paragraph | strips |  | 10.79 ms |  |  | 14.3 KB |  | 2083 B |
| strips | filled rrect 200x150 r24 | whole |  | 5.41 ms |  |  | 1744 B |  | 911 B |
| strips | filled rrect 200x150 r24 | strips |  | 5.46 ms |  |  | 1104 B |  | 927 B |
| strips | rrect stroke 200x150 r24 w3 | whole |  | 1.59 ms |  |  | 2648 B |  | 955 B |
| strips | rrect stroke 200x150 r24 w3 | strips |  | 1.77 ms |  |  | 2512 B |  | 971 B |
| strips | graph 101pt w4 bevel alpha | whole |  | 3.90 ms |  |  | 10.5 KB |  | 1151 B |
| strips | graph 101pt w4 bevel alpha | strips |  | 4.41 ms |  |  | 7400 B |  | 943 B |
| strips | filled rectangle 200x150 | whole |  | 4.80 ms |  |  | 0 B |  | 287 B |
| strips | filled rectangle 200x150 | strips |  | 4.81 ms |  |  | 0 B |  | 271 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 17.39 ms | 17.38 ms | 3.46 ms | 895.1 us | 888.7 us | 19.43x | 19.56x | 3.89x |
| line w5 290x190 | 18.33 ms | 18.32 ms | 4.80 ms | 1.73 ms | 1.59 ms | 10.60x | 11.55x | 3.02x |
| line w3 short 20x6 | 164.2 us | 152.4 us | 513.3 us | 68.6 us | 62.9 us | 2.39x | 2.42x | 8.16x |
| polyline 32pt w3 round | 23.12 ms | 23.12 ms | 120.04 ms | 16.46 ms | 16.21 ms | 1.40x | 1.43x | 7.41x |
| graph 101pt w4 bevel alpha | 16.37 ms | 16.34 ms | 13.82 ms | 6.67 ms | 3.88 ms | 2.45x | 4.21x | 3.56x |
| graph tail 5pt clipped | 298.1 us | 276.6 us | 563.8 us | 350.3 us | 308.3 us | 0.85x | 0.90x | 1.83x |
| polygon star w2 miter | 7.73 ms | 7.70 ms | 15.00 ms | 3.01 ms | 2.84 ms | 2.57x | 2.71x | 5.27x |
| filled rrect 24x24 r6 | 560.8 us | 549.2 us | 359.3 us | 208.7 us | 130.0 us | 2.69x | 4.22x | 2.76x |
| filled rrect 200x150 r24 | 12.70 ms | 12.69 ms | 13.53 ms | 5.50 ms | 5.41 ms | 2.31x | 2.35x | 2.50x |
| rrect stroke 200x150 r24 w3 | 26.33 ms | 26.31 ms | 4.92 ms | 1.74 ms | 1.57 ms | 15.14x | 16.77x | 3.14x |
| filled circle r8 | 219.8 us | 208.0 us | 305.1 us | 191.4 us | 118.7 us | 1.15x | 1.75x | 2.57x |
| filled circle r100 | 16.74 ms | 16.71 ms | 16.92 ms | 6.50 ms | 6.37 ms | 2.58x | 2.62x | 2.66x |
| filled arc 270deg r60 | 9.31 ms | 9.30 ms | 4.75 ms | 1.11 ms | 971.0 us | 8.41x | 9.58x | 4.89x |
| arc 270deg r60 w4 | 6.79 ms | 6.78 ms | 4.62 ms | 1.56 ms | 1.37 ms | 4.35x | 4.95x | 3.37x |
| filled polygon star 10pt |  |  | 11.72 ms | 2.75 ms | 2.65 ms |  |  | 4.42x |
| filled polygon star 10pt evenodd |  |  | 11.76 ms | 3.20 ms | 3.16 ms |  |  | 3.72x |
| paint rrect 200x150 linear |  |  | 21.92 ms | 12.78 ms | 12.66 ms |  |  | 1.73x |
| paint rrect 200x150 radial |  |  | 35.14 ms | 25.86 ms | 25.68 ms |  |  | 1.37x |
| paint rrect 200x150 texture |  |  | 25.24 ms | 24.34 ms | 24.26 ms |  |  | 1.04x |
| paint rrect 200x150 radial focal |  |  | 35.15 ms | 36.08 ms | 35.93 ms |  |  | 0.98x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 36.57 ms | 26.74 ms | 26.66 ms |  |  | 1.37x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 23.66 ms | 13.54 ms | 13.41 ms |  |  | 1.76x |
| paint circle r100 linear alpha |  |  | 30.57 ms | 26.40 ms | 26.25 ms |  |  | 1.16x |
| paint rrect 24x24 linear |  |  | 854.0 us | 837.1 us | 762.0 us |  |  | 1.12x |
| paint stroke rrect 200x150 w8 linear |  |  | 10.69 ms | 5.60 ms | 5.43 ms |  |  | 1.97x |
| paint stretch 32x32 to 200x150 nearest | 39.39 ms |  | 35.70 ms | 26.10 ms | 26.06 ms | 1.51x |  | 1.37x |
| paint stretch 32x32 to 200x150 bilinear | 1207.74 ms |  |  | 91.94 ms | 91.88 ms | 13.14x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 1654.43 ms |  |  | 284.65 ms | 284.58 ms | 5.81x |  |  |
| filled path heart 2 cubics |  |  | 10.61 ms | 3.09 ms | 2.93 ms |  |  | 3.63x |
| filled path circle r100 2 arcs |  |  | 17.04 ms | 6.77 ms | 6.62 ms |  |  | 2.57x |
| filled path cloud 7 quads |  |  | 9.15 ms | 2.50 ms | 2.33 ms |  |  | 3.92x |
| paint rrect 200x150 conic |  |  |  | 20.19 ms | 20.04 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 103.39 ms | 103.30 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.85 ms | 2.69 ms |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 104.32 ms | 47.06 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 4.17 ms | 3.18 ms |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 3.58 ms |  |  |  |
| filled circle r100 alpha |  |  |  |  | 8.40 ms |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 2.87 ms |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 6.50 ms |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 5.85 ms |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 3.12 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 6.10 ms |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 6.22 ms |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 2.26 ms |  |  |  |

