## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 27.2 us | 25.8 us | 1.05x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 78.4 us | 33.4 us | 2.35x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 1185 ns | 590 ns | 2.01x | 0 B | 0 B | 107 B | 3 B |
| sram | line diagonal 300x40 |  | 20.3 us | 13.8 us | 1.47x | 0 B | 0 B | 107 B | 43 B |
| sram | rectangle 200x40 |  | 4365 ns | 2006 ns | 2.18x | 0 B | 0 B | 107 B | 11 B |
| sram | filled rectangle 200x40 |  | 14.8 us | 14.4 us | 1.03x | 0 B | 0 B | 0 B | 0 B |
| sram | filled rectangle 200x40 alpha |  | 246.1 us | 111.6 us | 2.21x | 0 B | 0 B | 27 B | 0 B |
| sram | ellipse 120x40 |  | 28.0 us | 22.6 us | 1.24x | 0 B | 0 B | 35 B | 131 B |
| sram | filled ellipse 120x40 |  | 32.1 us | 19.4 us | 1.65x | 0 B | 0 B | 235 B | 131 B |
| sram | filled ellipse 120x40 alpha |  | 146.9 us | 65.7 us | 2.24x | 0 B | 0 B | 267 B | 123 B |
| sram | rounded rectangle 200x40 r20x4 |  | 26.2 us | 6943 ns | 3.78x | 0 B | 0 B | 203 B | 155 B |
| sram | filled rounded rect 200x40 r20x4 |  | 33.0 us | 20.9 us | 1.58x | 0 B | 0 B | 331 B | 163 B |
| sram | arc quarter 60x20 |  | 17.0 us | 11.2 us | 1.53x | 0 B | 0 B | 51 B | 379 B |
| sram | filled arc quarter 60x20 |  | 17.9 us | 10.4 us | 1.71x | 0 B | 0 B | 251 B | 379 B |
| sram | polygon star 10pt small |  | 34.2 us | 16.9 us | 2.02x | 0 B | 0 B | 131 B | 83 B |
| sram | filled polygon star 10pt small evenodd |  | 76.2 us | 32.7 us | 2.33x | 0 B | 0 B | 75 B | 203 B |
| sram | aa line w1 300x40 | aa | 517.2 us | 252.2 us | 2.05x | 308 B | 0 B | 287 B | 1387 B |
| sram | aa line w1 300x40 | aa+cache | 516.6 us | 129.0 us | 4.00x | 308 B | 8192 B | 287 B | 1300 B |
| sram | aa line w3 short 20x6 | aa | 21.6 us | 32.4 us | 0.67x | 28 B | 0 B | 195 B | 1467 B |
| sram | aa line w3 short 20x6 | aa+cache | 20.9 us | 32.4 us | 0.65x | 28 B | 512 B | 195 B | 1404 B |
| sram | aa polyline 32pt w3 round | aa | 1.20 ms | 7.78 ms | 0.15x | 1324 B | 0 B | 295 B | 1627 B |
| sram | aa polyline 32pt w3 round | aa+cache | 1.20 ms | 958.9 us | 1.25x | 1324 B | 8192 B | 295 B | 1548 B |
| sram | aa polygon star small w2 miter | aa | 330.4 us | 396.3 us | 0.83x | 3588 B | 0 B | 359 B | 1579 B |
| sram | aa polygon star small w2 miter | aa+cache | 329.8 us | 148.2 us | 2.23x | 3588 B | 8192 B | 359 B | 1492 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 811.1 us | 240.6 us | 3.37x | 204 B | 0 B | 207 B | 1611 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 810.6 us | 118.4 us | 6.85x | 204 B | 8192 B | 207 B | 1524 B |
| sram | aa arc 270deg r20 w4 | aa | 183.1 us | 368.2 us | 0.50x | 44 B | 0 B | 271 B | 1699 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 182.7 us | 124.0 us | 1.47x | 44 B | 8192 B | 327 B | 1612 B |
| sram | aa filled circle r8 | aa | 27.9 us | 42.4 us | 0.66x | 20 B | 0 B | 195 B | 1263 B |
| sram | aa filled circle r8 | aa+cache | 27.3 us | 42.4 us | 0.64x | 20 B | 512 B | 195 B | 1200 B |
| sram | aa filled rrect 200x40 r12 | aa | 284.0 us | 106.9 us | 2.66x | 204 B | 0 B | 191 B | 1171 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 283.5 us | 98.0 us | 2.89x | 204 B | 6640 B | 171 B | 1208 B |
| sram | ega 4bpp point x1000 |  | 883.4 us | 843.4 us | 1.05x | 0 B | 0 B | 63 B | 39 B |
| sram | ega 4bpp ellipse 120x40 |  | 273.2 us | 34.2 us | 7.99x | 0 B | 0 B | 135 B | 112 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 76.3 us | 23.8 us | 3.21x | 0 B | 0 B | 299 B | 0 B |
| sram | 1bpp point x1000 |  | 91.7 us | 46.7 us | 1.96x | 0 B | 0 B | 7 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 6424 ns | 4643 ns | 1.38x | 0 B | 0 B | 135 B | 28 B |
| sram | copy 888 to 565 64x40 |  | 382.5 us | 61.7 us | 6.20x | 0 B | 0 B | 207 B | 27 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 131.3 us | 104.8 us | 1.25x | 0 B | 0 B | 139 B | 103 B |
| sram | copy scroll 300x40 within |  | 15.3 us | 13.5 us | 1.13x | 0 B | 0 B | 135 B | 0 B |
| sram | text fon label |  | 115.5 us | 93.9 us | 1.23x | 84 B | 0 B | 275 B | 1071 B |
| sram | text fon label | cached | 55.9 us | 60.1 us | 0.93x | 6268 B | 6985 B | 355 B | 1440 B |
| sram | text vlw label |  | 999.5 us | 226.3 us | 4.42x | 124 B | 0 B | 303 B | 1111 B |
| sram | text vlw label | cached | 78.0 us | 89.5 us | 0.87x | 6252 B | 7731 B | 355 B | 1384 B |
| sram | text fon 3 lines |  | 929.3 us | 743.2 us | 1.25x | 84 B | 0 B | 287 B | 1071 B |
| sram | text fon 3 lines | cached | 455.3 us | 472.6 us | 0.96x | 17.4 KB | 7840 B | 383 B | 1440 B |
| sram | text vlw 3 lines |  | 9.92 ms | 1.98 ms | 5.00x | 124 B | 0 B | 319 B | 1111 B |
| sram | text vlw 3 lines | cached | 608.1 us | 664.3 us | 0.92x | 17.5 KB | 10010 B | 383 B | 1384 B |
| sram | text ttf label |  | 64.94 ms | 1.08 ms | 60.39x | 3408 B | 0 B | 1083 B | 2643 B |
| sram | text ttf label | cached | 88.4 us | 94.8 us | 0.93x | 8984 B | 7830 B | 1083 B | 3012 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 530.4 us |  |  | 0 B |  | 1443 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 387.2 us |  |  | 744 B |  | 1380 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 483.6 us |  |  | 0 B |  | 2719 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 381.3 us |  |  | 6528 B |  | 2636 B |
| draw | point x1000 |  | 78.4 us | 33.4 us | 2.35x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 1158 ns | 668 ns | 1.73x | 0 B | 0 B | 107 B | 43 B |
| draw | line vertical 220 |  | 4184 ns | 2088 ns | 2.00x | 0 B | 0 B | 107 B | 3 B |
| draw | line diagonal 290x190 |  | 77.9 us | 42.2 us | 1.85x | 0 B | 0 B | 107 B | 43 B |
| draw | line short 20x6 |  | 3529 ns | 2025 ns | 1.74x | 0 B | 0 B | 107 B | 43 B |
| draw | line mostly offscreen |  | 87.5 us | 47.0 us | 1.86x | 0 B | 0 B | 107 B | 43 B |
| draw | rectangle 200x150 |  | 9373 ns | 6071 ns | 1.54x | 0 B | 0 B | 107 B | 11 B |
| draw | filled rectangle 200x150 |  | 65.5 us | 64.8 us | 1.01x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 412 ns | 337 ns | 1.22x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 320x240 |  | 210.4 us | 211.3 us | 1.00x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 200x150 alpha |  | 966.8 us | 467.1 us | 2.07x | 0 B | 0 B | 135 B | 55 B |
| draw | ellipse 200x150 |  | 55.1 us | 75.3 us | 0.73x | 0 B | 0 B | 35 B | 131 B |
| draw | filled ellipse 200x150 |  | 135.6 us | 85.8 us | 1.58x | 0 B | 0 B | 327 B | 131 B |
| draw | filled ellipse 16x16 |  | 10.2 us | 6140 ns | 1.67x | 0 B | 0 B | 235 B | 131 B |
| draw | filled ellipse 200x150 clipped |  | 89.2 us | 36.1 us | 2.47x | 0 B | 0 B | 243 B | 123 B |
| draw | filled ellipse 200x150 alpha |  | 858.8 us | 402.9 us | 2.13x | 0 B | 0 B | 375 B | 123 B |
| draw | rounded rectangle 200x150 r24x18 |  | 35.6 us | 21.0 us | 1.70x | 0 B | 0 B | 203 B | 155 B |
| draw | filled rounded rect 200x150 r24x18 |  | 116.7 us | 88.6 us | 1.32x | 0 B | 0 B | 331 B | 163 B |
| draw | arc quarter 100x75 |  | 29.2 us | 33.3 us | 0.88x | 0 B | 0 B | 51 B | 379 B |
| draw | filled arc quarter 100x75 |  | 61.7 us | 37.3 us | 1.65x | 0 B | 0 B | 251 B | 379 B |
| draw | polygon star 10pt |  | 139.8 us | 70.1 us | 1.99x | 0 B | 0 B | 131 B | 83 B |
| draw | filled polygon star 10pt evenodd |  | 396.5 us | 175.7 us | 2.26x | 0 B | 0 B | 75 B | 239 B |
| draw | copy 565 to 565 64x40 |  | 6424 ns | 4689 ns | 1.37x | 0 B | 0 B | 135 B | 19 B |
| draw | copy 888 to 565 64x40 |  | 374.0 us | 61.7 us | 6.06x | 0 B | 0 B | 207 B | 27 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 131.4 us | 104.8 us | 1.25x | 0 B | 0 B | 223 B | 91 B |
| draw | copy scroll 300x200 within |  | 222.5 us | 213.9 us | 1.04x | 0 B | 0 B | 135 B | 0 B |
| text | text fon label |  | 115.5 us | 93.9 us | 1.23x | 84 B | 0 B | 287 B | 1071 B |
| text | text fon label | cached | 55.9 us | 60.1 us | 0.93x | 6268 B | 6985 B | 355 B | 1503 B |
| text | text vlw label |  | 999.5 us | 226.4 us | 4.42x | 124 B | 0 B | 279 B | 1015 B |
| text | text vlw label | cached | 78.0 us | 89.5 us | 0.87x | 6252 B | 7731 B | 355 B | 1447 B |
| text | text fon paragraph |  | 2.84 ms | 2.30 ms | 1.23x | 84 B | 0 B | 383 B | 1135 B |
| text | text fon paragraph | cached | 1.42 ms | 1.45 ms | 0.98x | 24.7 KB | 9010 B | 383 B | 1503 B |
| text | text vlw paragraph |  | 27.83 ms | 6.27 ms | 4.44x | 172 B | 0 B | 383 B | 1119 B |
| text | text vlw paragraph | cached | 2.04 ms | 2.11 ms | 0.96x | 25.0 KB | 12.7 KB | 383 B | 1447 B |
| text | text fon paragraph alpha |  | 3.14 ms | 3.16 ms | 0.99x | 84 B | 0 B | 383 B | 1287 B |
| text | text fon paragraph alpha | cached | 1.71 ms | 2.31 ms | 0.74x | 24.7 KB | 9010 B | 383 B | 1615 B |
| text | text vlw paragraph alpha |  | 28.08 ms | 6.65 ms | 4.22x | 172 B | 0 B | 383 B | 1231 B |
| text | text vlw paragraph alpha | cached | 2.30 ms | 2.49 ms | 0.92x | 25.0 KB | 12.7 KB | 383 B | 1559 B |
| text | text vlw paragraph clipped 100x60 |  | 26.38 ms | 4.02 ms | 6.57x | 172 B | 0 B | 327 B | 1015 B |
| text | text vlw paragraph clipped 100x60 | cached | 517.4 us | 545.2 us | 0.95x | 25.0 KB | 9611 B | 355 B | 1447 B |
| text | text ttf label |  | 64.94 ms | 1.08 ms | 60.39x | 3408 B | 0 B | 1119 B | 2643 B |
| text | text ttf label | cached | 88.4 us | 94.8 us | 0.93x | 8984 B | 7830 B | 1083 B | 3075 B |
| text | text otf label |  | 2.03 ms | 1.31 ms | 1.54x | 3408 B | 0 B | 1199 B | 2415 B |
| text | text otf label | cached | 87.9 us | 97.8 us | 0.90x | 9008 B | 12.6 KB | 1151 B | 2847 B |
| text | text ttf paragraph |  | 1807.78 ms | 18.53 ms | 97.58x | 3656 B | 0 B | 1191 B | 2643 B |
| text | text ttf paragraph | cached | 1.96 ms | 1.78 ms | 1.10x | 28.2 KB | 13.1 KB | 1135 B | 3075 B |
| text | text otf paragraph |  | 44.66 ms | 28.93 ms | 1.54x | 4160 B | 0 B | 1223 B | 2447 B |
| text | text otf paragraph | cached | 2.13 ms | 3.33 ms | 0.64x | 28.1 KB | 18.0 KB | 1255 B | 2847 B |
| image | photo jpg 320x240 |  | 13.95 ms | 13.46 ms | 1.04x | 5260 B | 8372 B | 531 B | 1231 B |
| image | photo jpg at 1/2 |  | 13.74 ms | 6.91 ms | 1.99x | 5260 B | 7220 B | 623 B | 1231 B |
| image | photo jpg at 1/8 |  | 3.83 ms | 2.24 ms | 1.71x | 5260 B | 6860 B | 539 B | 783 B |
| image | photo jpg clipped to 100x60 |  | 11.52 ms | 2.38 ms | 4.83x | 5260 B | 8372 B | 555 B | 1191 B |
| image | photo jpg in 5 strips |  | 58.97 ms | 15.98 ms | 3.69x | 5260 B | 8372 B | 655 B | 1191 B |
| image | photo png 320x240 |  | 123.03 ms | 12.93 ms | 9.52x | 43.8 KB | 37.6 KB | 815 B | 859 B |
| image | photo png clipped to 100x60 |  | 79.96 ms | 7.87 ms | 10.17x | 43.8 KB | 37.6 KB | 823 B | 803 B |
| image | sprite png 64x64 alpha |  | 6.63 ms | 859.9 us | 7.71x | 43.1 KB | 36.2 KB | 815 B | 851 B |
| image | photo jpg dimensions |  | 3284 ns | 2090 ns | 1.57x | 5260 B | 0 B | 43 B | 75 B |
| image | photo png dimensions |  | 895 ns | 1661 ns | 0.54x | 0 B | 0 B | 0 B | 75 B |
| image | photo jpg at 0.4 |  |  | 10.21 ms |  |  | 13.1 KB |  | 1231 B |
| image | photo png at 0.4 |  |  | 18.07 ms |  |  | 39.9 KB |  | 859 B |
| image | photo jpg turned 90 |  |  | 10.41 ms |  |  | 8372 B |  | 1231 B |
| image | photo png turned 90 |  |  | 17.19 ms |  |  | 37.6 KB |  | 859 B |
| image | photo jpg fit to 200x200 |  |  | 22.85 ms |  |  | 26.7 KB |  | 2023 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 22.85 ms |  |  | 26.7 KB |  | 2023 B |
| image | photo png fit to 200x200 |  |  | 22.39 ms |  |  | 41.1 KB |  | 1643 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 6.89 ms |  |  | 7220 B |  | 1919 B |
| image | photo jpg rotated 10deg |  |  | 86.89 ms |  |  | 26.8 KB |  | 2815 B |
| image | photo jpg rotated 10deg nearest |  |  | 29.35 ms |  |  | 24.9 KB |  | 2719 B |
| image | photo jpg in an ellipse |  |  | 17.76 ms |  |  | 48.5 KB |  | 2983 B |
| image | photo jpg dithered bayer |  |  | 25.46 ms |  |  | 36.7 KB |  | 3303 B |
| image | photo jpg either kind |  |  | 13.46 ms |  |  | 8372 B |  | 1247 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 22.16 ms | 14.72 ms | 1.51x | 3844 B | 11.6 KB | 239 B | 2215 B |
| dither | photo 160x120 to ega nearest |  |  | 9.83 ms |  |  | 0 B |  | 64 B |
| dither | photo 160x120 to ega bayer |  |  | 27.44 ms |  |  | 17.9 KB |  | 2064 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 4.40 ms |  |  | 9328 B |  | 1944 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 4.30 ms |  |  | 7536 B |  | 1912 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 2.93 ms |  |  | 7536 B |  | 1920 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 2.25 ms |  |  | 11.2 KB |  | 2080 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 3.68 ms |  |  | 12.2 KB |  | 2336 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 5.75 ms |  |  | 12.2 KB |  | 2212 B |
| dither | linear rrect 200x150 ega bayer |  |  | 13.49 ms |  |  | 22.2 KB |  | 2468 B |
| dither | color rrect 200x150 ega bayer |  |  | 5.38 ms |  |  | 9912 B |  | 1784 B |
| fmt | 1bpp filled rectangle 200x150 |  | 22.0 us | 17.7 us | 1.25x | 0 B | 0 B | 0 B | 0 B |
| fmt | 1bpp filled ellipse 200x150 |  | 130.2 us | 68.7 us | 1.90x | 0 B | 0 B | 179 B | 0 B |
| fmt | 1bpp text fon paragraph |  | 4.48 ms | 2.92 ms | 1.53x | 84 B | 0 B | 367 B | 1247 B |
| fmt | 1bpp line diagonal 290x190 |  | 76.4 us | 43.6 us | 1.75x | 0 B | 0 B | 111 B | 0 B |
| fmt | rgb888 filled rectangle 200x150 |  | 229.0 us | 140.3 us | 1.63x | 0 B | 0 B | 0 B | 87 B |
| fmt | rgb888 filled ellipse 200x150 |  | 269.1 us | 127.8 us | 2.11x | 0 B | 0 B | 303 B | 0 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 63.2 us | 27.3 us | 2.31x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 168.3 us | 63.0 us | 2.67x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 229.8 us | 222.8 us | 1.03x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 206.7 us | 211.6 us | 0.98x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 24.32 ms |  |  | 0 B |  | 2571 B |
| gfx3 | text ttf outlines | cached |  | 16.51 ms |  |  | 1044 B |  | 2260 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 19.27 ms |  |  | 1184 B |  | 2463 B |
| gfx3 | text ttf text_edges | cached |  | 70.13 ms |  |  | 32.0 KB |  | 2339 B |
| gfx3 | text ttf text_edges flattened | cached |  | 22.35 ms |  |  | 32.0 KB |  | 1136 B |
| gfx3 | text fon paragraph no wrap |  |  | 1.84 ms |  |  | 0 B |  | 1191 B |
| gfx3 | text fon paragraph no wrap | cached |  | 1.32 ms |  |  | 9010 B |  | 1511 B |
| gfx3 | text vlw wrapped at words |  |  | 6.47 ms |  |  | 0 B |  | 1135 B |
| gfx3 | text vlw wrapped at words | cached |  | 2.13 ms |  |  | 12.7 KB |  | 1551 B |
| gfx3 | text vlw wrapped centered |  |  | 8.47 ms |  |  | 0 B |  | 1127 B |
| gfx3 | text vlw wrapped centered | cached |  | 2.27 ms |  |  | 12.7 KB |  | 1559 B |
| gfx3 | text vlw wrapped r90 |  |  | 6.76 ms |  |  | 0 B |  | 1047 B |
| gfx3 | text vlw wrapped r90 | cached |  | 1.89 ms |  |  | 12.7 KB |  | 1639 B |
| gfx3 | text fon resized 13 to 18 |  |  | 28.01 ms |  |  | 0 B |  | 1135 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 3.31 ms |  |  | 17.7 KB |  | 1559 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 12.85 ms |  |  | 0 B |  | 1183 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 1.78 ms |  |  | 11.1 KB |  | 1503 B |
| gfx3 | text vlw gradient |  |  | 13.19 ms |  |  | 0 B |  | 1655 B |
| gfx3 | text vlw gradient | cached |  | 11.40 ms |  |  | 13.2 KB |  | 1703 B |
| gfx3 | arc 270deg 200x150 |  |  | 81.7 us |  |  | 0 B |  | 379 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 85.7 us |  |  | 0 B |  | 379 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 66.7 us |  |  | 0 B |  | 371 B |
| gfx3 | polyline zigzag 32pt |  |  | 172.4 us |  |  | 0 B |  | 51 B |
| gfx3 | polygon star 10pt alpha |  |  | 103.0 us |  |  | 0 B |  | 123 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 179.4 us |  |  | 0 B |  | 295 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 102.6 us |  |  | 0 B |  | 103 B |
| gfx3 | math isqrt x1024 |  |  | 197.1 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 22.2 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 170.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 28.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 214.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 34.5 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 90.7 us |  |  | 0 B |  | 63 B |
| shadow | button 120x40 r8 b16 | aa |  | 834.7 us |  |  | 0 B |  | 1443 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 719.8 us |  |  | 696 B |  | 1443 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 1.18 ms |  |  | 0 B |  | 2943 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 913.7 us |  |  | 12.5 KB |  | 2391 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 557.8 us |  |  | 0 B |  | 2611 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 438.0 us |  |  | 6864 B |  | 2699 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 1.73 ms |  |  | 0 B |  | 3091 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 278.6 us |  |  | 22.8 KB |  | 2539 B |
| shadow | card 240x160 r12 b8 | aa |  | 1.16 ms |  |  | 0 B |  | 1443 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 929.0 us |  |  | 1120 B |  | 1503 B |
| shadow | card 240x160 r12 b24 | aa |  | 2.28 ms |  |  | 0 B |  | 1551 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 2.05 ms |  |  | 1000 B |  | 1443 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 2.32 ms |  |  | 0 B |  | 1567 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 2.12 ms |  |  | 1000 B |  | 1459 B |
| shadow | ellipse 120x120 b16 | aa |  | 2.27 ms |  |  | 0 B |  | 1591 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 2.49 ms |  |  | 528 B |  | 1567 B |
| shadow | path heart 2 cubics b16 | aa |  | 36.54 ms |  |  | 0 B |  | 3047 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 3.04 ms |  |  | 53.1 KB |  | 2735 B |
| aa | line w1 290x190 | aa | 2.16 ms | 407.6 us | 5.31x | 300 B | 0 B | 287 B | 1387 B |
| aa | line w1 290x190 | aa+cache | 2.16 ms | 312.5 us | 6.92x | 300 B | 13.4 KB | 287 B | 1363 B |
| aa | line w1 290x190 | canvas | 499.3 us |  |  | 25.0 KB |  | 987 B |  |
| aa | line w5 290x190 | aa | 2.29 ms | 569.8 us | 4.02x | 300 B | 0 B | 215 B | 1387 B |
| aa | line w5 290x190 | aa+cache | 2.29 ms | 504.9 us | 4.53x | 300 B | 15.1 KB | 287 B | 1363 B |
| aa | line w5 290x190 | canvas | 585.2 us |  |  | 41.0 KB |  | 1095 B |  |
| aa | line w3 short 20x6 | aa | 21.6 us | 32.4 us | 0.67x | 28 B | 0 B | 195 B | 1467 B |
| aa | line w3 short 20x6 | aa+cache | 20.9 us | 32.4 us | 0.65x | 28 B | 512 B | 195 B | 1467 B |
| aa | line w3 short 20x6 | canvas | 55.2 us |  |  | 10.0 KB |  | 1279 B |  |
| aa | polyline 32pt w3 round | aa | 3.61 ms | 18.67 ms | 0.19x | 1324 B | 0 B | 367 B | 1627 B |
| aa | polyline 32pt w3 round | aa+cache | 3.61 ms | 2.62 ms | 1.38x | 1324 B | 117.0 KB | 367 B | 1695 B |
| aa | polyline 32pt w3 round | canvas | 16.86 ms |  |  | 182.5 KB |  | 1279 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.90 ms | 5.91 ms | 0.49x | 4948 B | 0 B | 391 B | 1623 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.90 ms | 871.1 us | 3.33x | 4948 B | 100.4 KB | 391 B | 1523 B |
| aa | graph 101pt w4 bevel alpha | canvas | 2.15 ms |  |  | 45.3 KB |  | 987 B |  |
| aa | graph tail 5pt clipped | aa | 60.1 us | 45.2 us | 1.33x | 3380 B | 0 B | 391 B | 1523 B |
| aa | graph tail 5pt clipped | aa+cache | 59.6 us | 45.2 us | 1.32x | 3380 B | 512 B | 391 B | 1523 B |
| aa | graph tail 5pt clipped | canvas | 72.4 us |  |  | 11.1 KB |  | 987 B |  |
| aa | polygon star w2 miter | aa | 1.28 ms | 1.75 ms | 0.73x | 4260 B | 0 B | 359 B | 1579 B |
| aa | polygon star w2 miter | aa+cache | 1.28 ms | 633.8 us | 2.01x | 4260 B | 33.9 KB | 359 B | 1555 B |
| aa | polygon star w2 miter | canvas | 1.79 ms |  |  | 73.3 KB |  | 987 B |  |
| aa | filled rrect 24x24 r6 | aa | 51.5 us | 51.0 us | 1.01x | 28 B | 0 B | 171 B | 1271 B |
| aa | filled rrect 24x24 r6 | aa+cache | 51.1 us | 51.0 us | 1.00x | 28 B | 512 B | 171 B | 1287 B |
| aa | filled rrect 24x24 r6 | canvas | 47.4 us |  |  | 11.3 KB |  | 1295 B |  |
| aa | filled rrect 200x150 r24 | aa | 772.0 us | 422.4 us | 1.83x | 204 B | 0 B | 231 B | 1171 B |
| aa | filled rrect 200x150 r24 | aa+cache | 771.6 us | 318.4 us | 2.42x | 204 B | 9912 B | 171 B | 1271 B |
| aa | filled rrect 200x150 r24 | canvas | 274.2 us |  |  | 17.3 KB |  | 1295 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.86 ms | 996.2 us | 2.87x | 204 B | 0 B | 207 B | 1611 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.86 ms | 339.6 us | 8.42x | 204 B | 26.8 KB | 207 B | 1587 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 569.1 us |  |  | 26.0 KB |  | 1303 B |  |
| aa | filled circle r8 | aa | 27.9 us | 42.4 us | 0.66x | 20 B | 0 B | 195 B | 1263 B |
| aa | filled circle r8 | aa+cache | 27.3 us | 42.4 us | 0.64x | 20 B | 512 B | 195 B | 1263 B |
| aa | filled circle r8 | canvas | 53.7 us |  |  | 11.2 KB |  | 1279 B |  |
| aa | filled circle r100 | aa | 1.56 ms | 1.08 ms | 1.45x | 204 B | 0 B | 215 B | 1147 B |
| aa | filled circle r100 | aa+cache | 1.56 ms | 549.6 us | 2.84x | 204 B | 11.7 KB | 231 B | 1263 B |
| aa | filled circle r100 | canvas | 652.8 us |  |  | 25.2 KB |  | 1279 B |  |
| aa | filled arc 270deg r60 | aa | 1.08 ms | 602.4 us | 1.79x | 124 B | 0 B | 215 B | 1143 B |
| aa | filled arc 270deg r60 | aa+cache | 1.08 ms | 282.1 us | 3.82x | 124 B | 10.3 KB | 287 B | 1367 B |
| aa | filled arc 270deg r60 | canvas | 279.2 us |  |  | 17.2 KB |  | 1287 B |  |
| aa | arc 270deg r60 w4 | aa | 885.6 us | 1.50 ms | 0.59x | 124 B | 0 B | 271 B | 1699 B |
| aa | arc 270deg r60 w4 | aa+cache | 885.2 us | 320.7 us | 2.76x | 124 B | 19.7 KB | 327 B | 1675 B |
| aa | arc 270deg r60 w4 | canvas | 712.0 us |  |  | 25.6 KB |  | 1279 B |  |
| aa | filled polygon star 10pt | canvas | 755.1 us |  |  | 41.2 KB |  | 987 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 763.6 us |  |  | 41.2 KB |  | 987 B |  |
| aa | paint rrect 200x150 linear | canvas | 3.14 ms |  |  | 18.4 KB |  | 1591 B |  |
| aa | paint rrect 200x150 radial | canvas | 4.88 ms |  |  | 18.4 KB |  | 1615 B |  |
| aa | paint rrect 200x150 texture | canvas | 4.07 ms |  |  | 17.3 KB |  | 1511 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 4.88 ms |  |  | 18.4 KB |  | 1615 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 7.51 ms |  |  | 17.3 KB |  | 1671 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 3.34 ms |  |  | 18.4 KB |  | 1591 B |  |
| aa | paint circle r100 linear alpha | canvas | 4.67 ms |  |  | 26.3 KB |  | 1591 B |  |
| aa | paint rrect 24x24 linear | canvas | 161.3 us |  |  | 12.4 KB |  | 1483 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.62 ms |  |  | 43.1 KB |  | 1591 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 7.20 ms |  |  | 13.1 KB |  | 1623 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 62.70 ms | 18.14 ms | 3.46x | 0 B | 0 B | 343 B | 2535 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 165.40 ms | 62.84 ms | 2.63x | 0 B | 0 B | 647 B | 2575 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 7.26 ms | 2.97 ms | 2.44x | 0 B | 0 B | 215 B | 2423 B |
| aa | filled path heart 2 cubics | canvas | 541.8 us |  |  | 25.1 KB |  | 1311 B |  |
| aa | filled path circle r100 2 arcs | canvas | 664.2 us |  |  | 25.2 KB |  | 1303 B |  |
| aa | filled path cloud 7 quads | canvas | 404.0 us |  |  | 25.3 KB |  | 1303 B |  |
| aa | filled polygon star 10pt | aa |  | 691.9 us |  |  | 0 B |  | 1159 B |
| aa | filled polygon star 10pt | aa+cache |  | 541.7 us |  |  | 12.7 KB |  | 1239 B |
| aa | filled polygon star 10pt evenodd | aa |  | 702.3 us |  |  | 0 B |  | 1159 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 564.2 us |  |  | 12.7 KB |  | 1239 B |
| aa | paint rrect 200x150 linear | aa |  | 4.69 ms |  |  | 0 B |  | 2135 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 2.25 ms |  |  | 11.2 KB |  | 2187 B |
| aa | paint rrect 200x150 radial | aa |  | 6.42 ms |  |  | 0 B |  | 2071 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 4.14 ms |  |  | 11.2 KB |  | 2191 B |
| aa | paint rrect 200x150 texture | aa |  | 3.14 ms |  |  | 0 B |  | 1911 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 3.04 ms |  |  | 9912 B |  | 2031 B |
| aa | paint rrect 200x150 radial focal | aa |  | 9.17 ms |  |  | 0 B |  | 2071 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 6.74 ms |  |  | 11.2 KB |  | 2191 B |
| aa | paint rrect 200x150 conic | aa |  | 6.80 ms |  |  | 0 B |  | 1919 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 4.58 ms |  |  | 11.2 KB |  | 1999 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 21.83 ms |  |  | 0 B |  | 2151 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 21.74 ms |  |  | 9912 B |  | 2271 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 3.89 ms |  |  | 0 B |  | 2039 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 3.78 ms |  |  | 9912 B |  | 2159 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 5.04 ms |  |  | 0 B |  | 2183 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 2.38 ms |  |  | 11.2 KB |  | 2255 B |
| aa | paint circle r100 linear alpha | aa |  | 6.45 ms |  |  | 0 B |  | 1879 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 3.47 ms |  |  | 13.7 KB |  | 1951 B |
| aa | paint rrect 24x24 linear | aa |  | 192.1 us |  |  | 0 B |  | 2199 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 156.7 us |  |  | 1536 B |  | 2199 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 2.25 ms |  |  | 0 B |  | 1863 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 1.17 ms |  |  | 35.2 KB |  | 1915 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 3.03 ms |  |  | 9336 B |  | 2543 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 62.89 ms |  |  | 9336 B |  | 2695 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 18.19 ms |  |  | 9336 B |  | 2655 B |
| aa | stroke circle r100 w3 | aa |  | 2.57 ms |  |  | 0 B |  | 1431 B |
| aa | stroke circle r100 w3 | aa+cache |  | 596.2 us |  |  | 26.9 KB |  | 1339 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 89.35 ms |  |  | 0 B |  | 1695 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 5.75 ms |  |  | 173.5 KB |  | 1667 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 2.77 ms |  |  | 0 B |  | 2211 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 684.9 us |  |  | 25.5 KB |  | 2195 B |
| aa | filled path heart 2 cubics | aa |  | 1.19 ms |  |  | 0 B |  | 1707 B |
| aa | filled path heart 2 cubics | aa+cache |  | 428.3 us |  |  | 14.0 KB |  | 1683 B |
| aa | filled path circle r100 2 arcs | aa |  | 1.03 ms |  |  | 0 B |  | 1799 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 573.7 us |  |  | 12.2 KB |  | 1699 B |
| aa | filled path cloud 7 quads | aa |  | 547.6 us |  |  | 0 B |  | 1699 B |
| aa | filled path cloud 7 quads | aa+cache |  | 315.2 us |  |  | 10.9 KB |  | 1675 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 750.3 us |  |  | 12.7 KB |  | 1283 B |
| aa | filled circle r100 alpha | aa+cache |  | 988.6 us |  |  | 11.7 KB |  | 1283 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 430.2 us |  |  | 14.0 KB |  | 1643 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 560.9 us |  |  | 12.2 KB |  | 1323 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 453.3 us |  |  | 20.6 KB |  | 1055 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 572.4 us |  |  | 12.8 KB |  | 1287 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 604.7 us |  |  | 13.4 KB |  | 1383 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 607.4 us |  |  | 13.5 KB |  | 1343 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 422.6 us |  |  | 18.5 KB |  | 1135 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.16 ms | 2.16 ms | 499.3 us | 407.6 us | 312.5 us | 5.31x | 6.92x | 1.60x |
| line w5 290x190 | 2.29 ms | 2.29 ms | 585.2 us | 569.8 us | 504.9 us | 4.02x | 4.53x | 1.16x |
| line w3 short 20x6 | 21.6 us | 20.9 us | 55.2 us | 32.4 us | 32.4 us | 0.67x | 0.65x | 1.71x |
| polyline 32pt w3 round | 3.61 ms | 3.61 ms | 16.86 ms | 18.67 ms | 2.62 ms | 0.19x | 1.38x | 6.43x |
| graph 101pt w4 bevel alpha | 2.90 ms | 2.90 ms | 2.15 ms | 5.91 ms | 871.1 us | 0.49x | 3.33x | 2.46x |
| graph tail 5pt clipped | 60.1 us | 59.6 us | 72.4 us | 45.2 us | 45.2 us | 1.33x | 1.32x | 1.60x |
| polygon star w2 miter | 1.28 ms | 1.28 ms | 1.79 ms | 1.75 ms | 633.8 us | 0.73x | 2.01x | 2.83x |
| filled rrect 24x24 r6 | 51.5 us | 51.1 us | 47.4 us | 51.0 us | 51.0 us | 1.01x | 1.00x | 0.93x |
| filled rrect 200x150 r24 | 772.0 us | 771.6 us | 274.2 us | 422.4 us | 318.4 us | 1.83x | 2.42x | 0.86x |
| rrect stroke 200x150 r24 w3 | 2.86 ms | 2.86 ms | 569.1 us | 996.2 us | 339.6 us | 2.87x | 8.42x | 1.68x |
| filled circle r8 | 27.9 us | 27.3 us | 53.7 us | 42.4 us | 42.4 us | 0.66x | 0.64x | 1.27x |
| filled circle r100 | 1.56 ms | 1.56 ms | 652.8 us | 1.08 ms | 549.6 us | 1.45x | 2.84x | 1.19x |
| filled arc 270deg r60 | 1.08 ms | 1.08 ms | 279.2 us | 602.4 us | 282.1 us | 1.79x | 3.82x | 0.99x |
| arc 270deg r60 w4 | 885.6 us | 885.2 us | 712.0 us | 1.50 ms | 320.7 us | 0.59x | 2.76x | 2.22x |
| filled polygon star 10pt |  |  | 755.1 us | 691.9 us | 541.7 us |  |  | 1.39x |
| filled polygon star 10pt evenodd |  |  | 763.6 us | 702.3 us | 564.2 us |  |  | 1.35x |
| paint rrect 200x150 linear |  |  | 3.14 ms | 4.69 ms | 2.25 ms |  |  | 1.40x |
| paint rrect 200x150 radial |  |  | 4.88 ms | 6.42 ms | 4.14 ms |  |  | 1.18x |
| paint rrect 200x150 texture |  |  | 4.07 ms | 3.14 ms | 3.04 ms |  |  | 1.34x |
| paint rrect 200x150 radial focal |  |  | 4.88 ms | 9.17 ms | 6.74 ms |  |  | 0.72x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 7.51 ms | 3.89 ms | 3.78 ms |  |  | 1.99x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 3.34 ms | 5.04 ms | 2.38 ms |  |  | 1.40x |
| paint circle r100 linear alpha |  |  | 4.67 ms | 6.45 ms | 3.47 ms |  |  | 1.35x |
| paint rrect 24x24 linear |  |  | 161.3 us | 192.1 us | 156.7 us |  |  | 1.03x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.62 ms | 2.25 ms | 1.17 ms |  |  | 1.38x |
| paint stretch 32x32 to 200x150 nearest | 7.26 ms |  | 7.20 ms | 2.97 ms | 3.03 ms | 2.44x |  | 2.37x |
| paint stretch 32x32 to 200x150 bilinear | 62.70 ms |  |  | 18.14 ms | 18.19 ms | 3.46x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 165.40 ms |  |  | 62.84 ms | 62.89 ms | 2.63x |  |  |
| filled path heart 2 cubics |  |  | 541.8 us | 1.19 ms | 428.3 us |  |  | 1.27x |
| filled path circle r100 2 arcs |  |  | 664.2 us | 1.03 ms | 573.7 us |  |  | 1.16x |
| filled path cloud 7 quads |  |  | 404.0 us | 547.6 us | 315.2 us |  |  | 1.28x |
| paint rrect 200x150 conic |  |  |  | 6.80 ms | 4.58 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 21.83 ms | 21.74 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 2.57 ms | 596.2 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 89.35 ms | 5.75 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 2.77 ms | 684.9 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 750.3 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 988.6 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 430.2 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 560.9 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 453.3 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 572.4 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 604.7 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 607.4 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 422.6 us |  |  |  |

