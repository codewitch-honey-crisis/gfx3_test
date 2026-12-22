## teensy41@600MHz-ram2

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 27.2 us | 9844 ns | 2.76x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 76.7 us | 33.4 us | 2.30x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 1178 ns | 595 ns | 1.98x | 0 B | 0 B | 107 B | 15 B |
| sram | line diagonal 300x40 |  | 20.1 us | 10.9 us | 1.85x | 0 B | 0 B | 107 B | 35 B |
| sram | rectangle 200x40 |  | 4340 ns | 1855 ns | 2.34x | 0 B | 0 B | 107 B | 3 B |
| sram | filled rectangle 200x40 |  | 14.8 us | 8542 ns | 1.73x | 0 B | 0 B | 0 B | 0 B |
| sram | filled rectangle 200x40 alpha |  | 246.1 us | 111.5 us | 2.21x | 0 B | 0 B | 27 B | 0 B |
| sram | ellipse 120x40 |  | 29.7 us | 19.5 us | 1.52x | 0 B | 0 B | 35 B | 163 B |
| sram | filled ellipse 120x40 |  | 33.3 us | 17.9 us | 1.87x | 0 B | 0 B | 235 B | 163 B |
| sram | filled ellipse 120x40 alpha |  | 148.6 us | 68.0 us | 2.19x | 0 B | 0 B | 267 B | 147 B |
| sram | rounded rectangle 200x40 r20x4 |  | 26.1 us | 6498 ns | 4.02x | 0 B | 0 B | 203 B | 147 B |
| sram | filled rounded rect 200x40 r20x4 |  | 33.1 us | 16.1 us | 2.06x | 0 B | 0 B | 331 B | 179 B |
| sram | arc quarter 60x20 |  | 16.9 us | 10.2 us | 1.66x | 0 B | 0 B | 51 B | 371 B |
| sram | filled arc quarter 60x20 |  | 17.9 us | 10.6 us | 1.69x | 0 B | 0 B | 251 B | 371 B |
| sram | polygon star 10pt small |  | 32.5 us | 15.0 us | 2.16x | 0 B | 0 B | 131 B | 127 B |
| sram | filled polygon star 10pt small evenodd |  | 75.8 us | 32.3 us | 2.35x | 0 B | 0 B | 75 B | 187 B |
| sram | aa line w1 300x40 | aa | 517.2 us | 252.0 us | 2.05x | 308 B | 0 B | 287 B | 1419 B |
| sram | aa line w1 300x40 | aa+cache | 516.5 us | 115.8 us | 4.46x | 308 B | 1492 B | 215 B | 659 B |
| sram | aa line w3 short 20x6 | aa | 21.6 us | 27.5 us | 0.79x | 28 B | 0 B | 195 B | 1299 B |
| sram | aa line w3 short 20x6 | aa+cache | 20.9 us | 27.5 us | 0.76x | 28 B | 512 B | 195 B | 763 B |
| sram | aa polyline 32pt w3 round | aa | 1.18 ms | 7.92 ms | 0.15x | 1324 B | 0 B | 295 B | 1743 B |
| sram | aa polyline 32pt w3 round | aa+cache | 1.18 ms | 777.8 us | 1.52x | 1324 B | 8192 B | 295 B | 915 B |
| sram | aa polygon star small w2 miter | aa | 330.4 us | 293.4 us | 1.13x | 3588 B | 0 B | 359 B | 1663 B |
| sram | aa polygon star small w2 miter | aa+cache | 329.9 us | 124.4 us | 2.65x | 3588 B | 1456 B | 359 B | 867 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 811.1 us | 240.0 us | 3.38x | 204 B | 0 B | 207 B | 1659 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 810.6 us | 101.6 us | 7.98x | 204 B | 2264 B | 207 B | 899 B |
| sram | aa arc 270deg r20 w4 | aa | 184.8 us | 252.4 us | 0.73x | 44 B | 0 B | 235 B | 1531 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 184.2 us | 108.7 us | 1.69x | 44 B | 1496 B | 235 B | 955 B |
| sram | aa filled circle r8 | aa | 28.0 us | 28.0 us | 1.00x | 20 B | 0 B | 195 B | 1139 B |
| sram | aa filled circle r8 | aa+cache | 27.5 us | 28.0 us | 0.98x | 20 B | 512 B | 195 B | 603 B |
| sram | aa filled rrect 200x40 r12 | aa | 284.0 us | 101.5 us | 2.80x | 204 B | 0 B | 171 B | 1219 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 283.5 us | 69.8 us | 4.06x | 204 B | 1552 B | 263 B | 627 B |
| sram | ega 4bpp point x1000 |  | 881.8 us | 895.1 us | 0.99x | 0 B | 0 B | 63 B | 39 B |
| sram | ega 4bpp ellipse 120x40 |  | 272.5 us | 34.3 us | 7.95x | 0 B | 0 B | 107 B | 48 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 75.8 us | 23.9 us | 3.17x | 0 B | 0 B | 299 B | 8 B |
| sram | 1bpp point x1000 |  | 111.8 us | 46.7 us | 2.39x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 6490 ns | 4780 ns | 1.36x | 0 B | 0 B | 135 B | 19 B |
| sram | copy 888 to 565 64x40 |  | 382.6 us | 61.7 us | 6.20x | 0 B | 0 B | 123 B | 27 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 131.1 us | 106.0 us | 1.24x | 0 B | 0 B | 139 B | 91 B |
| sram | copy scroll 300x40 within |  | 15.3 us | 13.7 us | 1.12x | 0 B | 0 B | 135 B | 11 B |
| sram | text fon label |  | 115.0 us | 71.0 us | 1.62x | 84 B | 0 B | 275 B | 1095 B |
| sram | text fon label | cached | 55.5 us | 37.3 us | 1.49x | 6268 B | 6985 B | 355 B | 707 B |
| sram | text vlw label |  | 989.8 us | 160.9 us | 6.15x | 124 B | 0 B | 303 B | 1023 B |
| sram | text vlw label | cached | 77.8 us | 64.0 us | 1.22x | 6252 B | 7731 B | 355 B | 707 B |
| sram | text fon 3 lines |  | 924.8 us | 554.9 us | 1.67x | 84 B | 0 B | 287 B | 1095 B |
| sram | text fon 3 lines | cached | 453.4 us | 285.7 us | 1.59x | 17.4 KB | 7840 B | 383 B | 707 B |
| sram | text vlw 3 lines |  | 9.82 ms | 1.37 ms | 7.19x | 124 B | 0 B | 383 B | 1127 B |
| sram | text vlw 3 lines | cached | 606.5 us | 482.1 us | 1.26x | 17.5 KB | 10010 B | 355 B | 707 B |
| sram | text ttf label |  | 65.28 ms | 738.8 us | 88.36x | 3408 B | 1536 B | 1083 B | 1995 B |
| sram | text ttf label | cached | 88.2 us | 69.5 us | 1.27x | 8984 B | 9366 B | 1083 B | 1699 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 532.8 us |  |  | 0 B |  | 1647 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 389.7 us |  |  | 1024 B |  | 1071 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 487.9 us |  |  | 0 B |  | 2699 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 387.7 us |  |  | 3028 B |  | 1611 B |
| draw | point x1000 |  | 76.7 us | 33.4 us | 2.30x | 0 B | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 1072 ns | 623 ns | 1.72x | 0 B | 0 B | 107 B | 35 B |
| draw | line vertical 220 |  | 4177 ns | 2095 ns | 1.99x | 0 B | 0 B | 107 B | 15 B |
| draw | line diagonal 290x190 |  | 76.2 us | 27.7 us | 2.75x | 0 B | 0 B | 107 B | 35 B |
| draw | line short 20x6 |  | 3524 ns | 1641 ns | 2.15x | 0 B | 0 B | 107 B | 35 B |
| draw | line mostly offscreen |  | 85.2 us | 30.6 us | 2.79x | 0 B | 0 B | 107 B | 35 B |
| draw | rectangle 200x150 |  | 9248 ns | 5767 ns | 1.60x | 0 B | 0 B | 107 B | 3 B |
| draw | filled rectangle 200x150 |  | 65.5 us | 60.9 us | 1.08x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 414 ns | 343 ns | 1.21x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 320x240 |  | 210.5 us | 202.9 us | 1.04x | 0 B | 0 B | 0 B | 0 B |
| draw | filled rectangle 200x150 alpha |  | 967.6 us | 466.0 us | 2.08x | 0 B | 0 B | 135 B | 55 B |
| draw | ellipse 200x150 |  | 58.6 us | 63.1 us | 0.93x | 0 B | 0 B | 35 B | 163 B |
| draw | filled ellipse 200x150 |  | 140.7 us | 78.4 us | 1.80x | 0 B | 0 B | 235 B | 163 B |
| draw | filled ellipse 16x16 |  | 10.7 us | 5515 ns | 1.94x | 0 B | 0 B | 235 B | 163 B |
| draw | filled ellipse 200x150 clipped |  | 94.3 us | 33.8 us | 2.79x | 0 B | 0 B | 243 B | 115 B |
| draw | filled ellipse 200x150 alpha |  | 864.7 us | 415.1 us | 2.08x | 0 B | 0 B | 375 B | 147 B |
| draw | rounded rectangle 200x150 r24x18 |  | 35.5 us | 18.5 us | 1.91x | 0 B | 0 B | 203 B | 147 B |
| draw | filled rounded rect 200x150 r24x18 |  | 116.8 us | 77.8 us | 1.50x | 0 B | 0 B | 331 B | 179 B |
| draw | arc quarter 100x75 |  | 29.0 us | 30.5 us | 0.95x | 0 B | 0 B | 51 B | 371 B |
| draw | filled arc quarter 100x75 |  | 61.9 us | 40.0 us | 1.55x | 0 B | 0 B | 251 B | 371 B |
| draw | polygon star 10pt |  | 130.3 us | 59.3 us | 2.20x | 0 B | 0 B | 131 B | 127 B |
| draw | filled polygon star 10pt evenodd |  | 392.4 us | 172.4 us | 2.28x | 0 B | 0 B | 143 B | 187 B |
| draw | copy 565 to 565 64x40 |  | 6490 ns | 4828 ns | 1.34x | 0 B | 0 B | 135 B | 19 B |
| draw | copy 888 to 565 64x40 |  | 374.1 us | 61.8 us | 6.05x | 0 B | 0 B | 207 B | 27 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 131.3 us | 106.0 us | 1.24x | 0 B | 0 B | 139 B | 91 B |
| draw | copy scroll 300x200 within |  | 222.5 us | 213.9 us | 1.04x | 0 B | 0 B | 191 B | 0 B |
| text | text fon label |  | 115.0 us | 71.0 us | 1.62x | 84 B | 0 B | 275 B | 1095 B |
| text | text fon label | cached | 55.5 us | 37.3 us | 1.49x | 6268 B | 6985 B | 355 B | 707 B |
| text | text vlw label |  | 989.8 us | 160.9 us | 6.15x | 124 B | 0 B | 303 B | 1023 B |
| text | text vlw label | cached | 77.8 us | 63.9 us | 1.22x | 6252 B | 7731 B | 355 B | 707 B |
| text | text fon paragraph |  | 2.85 ms | 1.74 ms | 1.64x | 84 B | 0 B | 287 B | 1199 B |
| text | text fon paragraph | cached | 1.41 ms | 875.6 us | 1.61x | 24.7 KB | 9010 B | 383 B | 707 B |
| text | text vlw paragraph |  | 27.95 ms | 4.46 ms | 6.27x | 172 B | 0 B | 327 B | 1127 B |
| text | text vlw paragraph | cached | 2.03 ms | 1.55 ms | 1.31x | 25.0 KB | 12.7 KB | 383 B | 759 B |
| text | text fon paragraph alpha |  | 3.15 ms | 1.87 ms | 1.69x | 84 B | 0 B | 287 B | 1319 B |
| text | text fon paragraph alpha | cached | 1.72 ms | 1.02 ms | 1.68x | 24.7 KB | 9010 B | 383 B | 707 B |
| text | text vlw paragraph alpha |  | 28.20 ms | 4.76 ms | 5.93x | 172 B | 0 B | 327 B | 1247 B |
| text | text vlw paragraph alpha | cached | 2.30 ms | 1.86 ms | 1.24x | 25.0 KB | 12.7 KB | 383 B | 707 B |
| text | text vlw paragraph clipped 100x60 |  | 26.12 ms | 2.02 ms | 12.92x | 172 B | 0 B | 327 B | 1023 B |
| text | text vlw paragraph clipped 100x60 | cached | 512.8 us | 317.5 us | 1.61x | 25.0 KB | 9611 B | 355 B | 707 B |
| text | text ttf label |  | 65.28 ms | 738.8 us | 88.36x | 3408 B | 1536 B | 1083 B | 1995 B |
| text | text ttf label | cached | 88.2 us | 69.5 us | 1.27x | 8984 B | 9366 B | 1083 B | 1699 B |
| text | text otf label |  | 2.03 ms | 1.10 ms | 1.84x | 3408 B | 1536 B | 1159 B | 1835 B |
| text | text otf label | cached | 87.7 us | 72.1 us | 1.22x | 9008 B | 13.6 KB | 1151 B | 1539 B |
| text | text ttf paragraph |  | 1817.96 ms | 13.36 ms | 136.07x | 3656 B | 1536 B | 1119 B | 1995 B |
| text | text ttf paragraph | cached | 1.96 ms | 1.35 ms | 1.46x | 28.2 KB | 14.6 KB | 1119 B | 1699 B |
| text | text otf paragraph |  | 44.94 ms | 25.24 ms | 1.78x | 4160 B | 1536 B | 1223 B | 1927 B |
| text | text otf paragraph | cached | 2.12 ms | 2.12 ms | 1.00x | 28.1 KB | 19.0 KB | 1223 B | 1647 B |
| image | photo jpg 320x240 |  | 14.14 ms | 13.72 ms | 1.03x | 5260 B | 8628 B | 615 B | 839 B |
| image | photo jpg at 1/2 |  | 13.83 ms | 6.95 ms | 1.99x | 5260 B | 7476 B | 647 B | 839 B |
| image | photo jpg at 1/8 |  | 3.87 ms | 2.17 ms | 1.78x | 5260 B | 7116 B | 539 B | 751 B |
| image | photo jpg clipped to 100x60 |  | 11.67 ms | 2.41 ms | 4.84x | 5260 B | 8628 B | 555 B | 847 B |
| image | photo jpg in 5 strips |  | 59.81 ms | 16.20 ms | 3.69x | 5260 B | 8628 B | 655 B | 847 B |
| image | photo png 320x240 |  | 123.94 ms | 12.90 ms | 9.61x | 43.8 KB | 37.6 KB | 815 B | 891 B |
| image | photo png clipped to 100x60 |  | 80.12 ms | 7.85 ms | 10.20x | 43.8 KB | 37.6 KB | 839 B | 891 B |
| image | sprite png 64x64 alpha |  | 6.70 ms | 876.2 us | 7.65x | 43.1 KB | 36.2 KB | 775 B | 883 B |
| image | tvg shield 24x24 |  | 130.2 us | 126.6 us | 1.03x | 13.8 KB | 3688 B | 1839 B | 1351 B |
| image | tvg shield at 8x |  | 883.1 us | 774.4 us | 1.14x | 41.8 KB | 6016 B | 1839 B | 1351 B |
| image | tvg everything at 0.3 |  | 7.72 ms | 6.46 ms | 1.19x | 15.3 KB | 6152 B | 2047 B | 2007 B |
| image | svg dial 24x24 |  | 769.8 us | 839.4 us | 0.92x | 35.0 KB | 6780 B | 2231 B | 2095 B |
| image | svg dial at 8x |  | 2.04 ms | 2.15 ms | 0.95x | 63.0 KB | 11.0 KB | 2231 B | 2091 B |
| image | svg harbor 320x240 |  | 14.27 ms | 7.69 ms | 1.86x | 49.6 KB | 12.5 KB | 2455 B | 2095 B |
| image | photo jpg dimensions |  | 3279 ns | 2160 ns | 1.52x | 5260 B | 0 B | 43 B | 75 B |
| image | photo png dimensions |  | 897 ns | 1662 ns | 0.54x | 0 B | 0 B | 0 B | 75 B |
| image | photo jpg at 0.4 |  |  | 10.28 ms |  |  | 13.3 KB |  | 839 B |
| image | photo png at 0.4 |  |  | 18.10 ms |  |  | 39.9 KB |  | 891 B |
| image | photo jpg turned 90 |  |  | 10.59 ms |  |  | 8628 B |  | 839 B |
| image | photo png turned 90 |  |  | 17.17 ms |  |  | 37.6 KB |  | 891 B |
| image | photo jpg fit to 200x200 |  |  | 23.18 ms |  |  | 26.9 KB |  | 1159 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 23.18 ms |  |  | 26.9 KB |  | 1231 B |
| image | photo png fit to 200x200 |  |  | 22.45 ms |  |  | 41.1 KB |  | 1203 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 6.94 ms |  |  | 7476 B |  | 1159 B |
| image | photo jpg rotated 10deg |  |  | 88.19 ms |  |  | 27.3 KB |  | 2279 B |
| image | photo jpg rotated 10deg nearest |  |  | 30.36 ms |  |  | 25.4 KB |  | 2183 B |
| image | photo jpg in an ellipse |  |  | 18.10 ms |  |  | 49.0 KB |  | 2543 B |
| image | photo jpg dithered bayer |  |  | 25.75 ms |  |  | 25.1 KB |  | 2175 B |
| image | photo jpg either kind |  |  | 13.70 ms |  |  | 8628 B |  | 855 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 22.16 ms | 14.69 ms | 1.51x | 3844 B | 5376 B | 239 B | 1487 B |
| dither | photo 160x120 to ega nearest |  |  | 9.91 ms |  |  | 0 B |  | 64 B |
| dither | photo 160x120 to ega bayer |  |  | 27.44 ms |  |  | 11.5 KB |  | 1456 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 4.37 ms |  |  | 2816 B |  | 1160 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 4.26 ms |  |  | 1024 B |  | 1168 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 2.92 ms |  |  | 1024 B |  | 1176 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 1.58 ms |  |  | 3280 B |  | 1384 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 3.47 ms |  |  | 4304 B |  | 1592 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 5.57 ms |  |  | 4304 B |  | 1536 B |
| dither | linear rrect 200x150 ega bayer |  |  | 13.28 ms |  |  | 14.2 KB |  | 1724 B |
| dither | color rrect 200x150 ega bayer |  |  | 5.39 ms |  |  | 1744 B |  | 1184 B |
| fmt | 1bpp filled rectangle 200x150 |  | 18.6 us | 17.7 us | 1.05x | 0 B | 0 B | 0 B | 0 B |
| fmt | 1bpp filled ellipse 200x150 |  | 125.0 us | 65.4 us | 1.91x | 0 B | 0 B | 227 B | 0 B |
| fmt | 1bpp text fon paragraph |  | 4.47 ms | 1.60 ms | 2.79x | 84 B | 0 B | 367 B | 1223 B |
| fmt | 1bpp line diagonal 290x190 |  | 91.3 us | 43.7 us | 2.09x | 0 B | 0 B | 171 B | 0 B |
| fmt | rgb888 filled rectangle 200x150 |  | 235.2 us | 140.2 us | 1.68x | 0 B | 0 B | 0 B | 0 B |
| fmt | rgb888 filled ellipse 200x150 |  | 268.5 us | 122.6 us | 2.19x | 0 B | 0 B | 335 B | 4 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 63.2 us | 27.3 us | 2.31x | 0 B | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 168.3 us | 63.0 us | 2.67x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 230.1 us | 207.6 us | 1.11x | 0 B | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 204.9 us | 211.9 us | 0.97x | 0 B | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 14.99 ms |  |  | 2048 B |  | 1595 B |
| gfx3 | text ttf outlines | cached |  | 14.95 ms |  |  | 2048 B |  | 1484 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 17.77 ms |  |  | 2048 B |  | 1711 B |
| gfx3 | text ttf text_edges | cached |  | 76.80 ms |  |  | 32.0 KB |  | 1763 B |
| gfx3 | text ttf text_edges flattened | cached |  | 23.72 ms |  |  | 32.0 KB |  | 624 B |
| gfx3 | text fon paragraph no wrap |  |  | 1.34 ms |  |  | 0 B |  | 1127 B |
| gfx3 | text fon paragraph no wrap | cached |  | 803.6 us |  |  | 9010 B |  | 715 B |
| gfx3 | text vlw wrapped at words |  |  | 4.58 ms |  |  | 0 B |  | 1143 B |
| gfx3 | text vlw wrapped at words | cached |  | 1.56 ms |  |  | 12.7 KB |  | 715 B |
| gfx3 | text vlw wrapped centered |  |  | 5.78 ms |  |  | 0 B |  | 1143 B |
| gfx3 | text vlw wrapped centered | cached |  | 1.64 ms |  |  | 12.7 KB |  | 715 B |
| gfx3 | text vlw wrapped r90 |  |  | 5.27 ms |  |  | 0 B |  | 1239 B |
| gfx3 | text vlw wrapped r90 | cached |  | 1.48 ms |  |  | 12.9 KB |  | 723 B |
| gfx3 | text fon resized 13 to 18 |  |  | 27.11 ms |  |  | 0 B |  | 1355 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 2.16 ms |  |  | 17.7 KB |  | 1051 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 11.15 ms |  |  | 0 B |  | 1383 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 1.37 ms |  |  | 11.1 KB |  | 995 B |
| gfx3 | text vlw gradient |  |  | 14.57 ms |  |  | 512 B |  | 1919 B |
| gfx3 | text vlw gradient | cached |  | 11.59 ms |  |  | 13.2 KB |  | 1423 B |
| gfx3 | arc 270deg 200x150 |  |  | 69.6 us |  |  | 0 B |  | 371 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 83.7 us |  |  | 0 B |  | 371 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 62.4 us |  |  | 0 B |  | 379 B |
| gfx3 | polyline zigzag 32pt |  |  | 168.0 us |  |  | 0 B |  | 63 B |
| gfx3 | polygon star 10pt alpha |  |  | 114.6 us |  |  | 0 B |  | 167 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 174.6 us |  |  | 0 B |  | 187 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 76.0 us |  |  | 0 B |  | 107 B |
| gfx3 | math isqrt x1024 |  |  | 197.1 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 22.2 us |  |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 170.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 28.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 214.9 us |  |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 34.5 us |  |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 91.0 us |  |  | 0 B |  | 71 B |
| shadow | button 120x40 r8 b16 | aa |  | 724.9 us |  |  | 1024 B |  | 1035 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 724.5 us |  |  | 1024 B |  | 987 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 940.1 us |  |  | 5120 B |  | 1939 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 929.2 us |  |  | 12.8 KB |  | 1891 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 451.0 us |  |  | 3364 B |  | 1651 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 444.7 us |  |  | 3364 B |  | 1603 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 336.9 us |  |  | 4096 B |  | 1763 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 280.0 us |  |  | 22.1 KB |  | 1715 B |
| shadow | card 240x160 r12 b8 | aa |  | 947.2 us |  |  | 1120 B |  | 1095 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 946.7 us |  |  | 1120 B |  | 987 B |
| shadow | card 240x160 r12 b24 | aa |  | 2.07 ms |  |  | 1024 B |  | 1095 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 2.07 ms |  |  | 1024 B |  | 1047 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 2.13 ms |  |  | 1024 B |  | 1111 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 2.13 ms |  |  | 1024 B |  | 1003 B |
| shadow | ellipse 120x120 b16 | aa |  | 2.50 ms |  |  | 1024 B |  | 1151 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 2.50 ms |  |  | 1024 B |  | 995 B |
| shadow | path heart 2 cubics b16 | aa |  | 4.87 ms |  |  | 4096 B |  | 2047 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 3.01 ms |  |  | 41.9 KB |  | 1999 B |
| aa | line w1 290x190 | aa | 2.16 ms | 295.3 us | 7.32x | 300 B | 1456 B | 287 B | 735 B |
| aa | line w1 290x190 | aa+cache | 2.16 ms | 292.2 us | 7.40x | 300 B | 1456 B | 215 B | 659 B |
| aa | line w1 290x190 | canvas | 499.7 us |  |  | 25.0 KB |  | 1095 B |  |
| aa | line w5 290x190 | aa | 2.29 ms | 347.1 us | 6.59x | 300 B | 1516 B | 287 B | 707 B |
| aa | line w5 290x190 | aa+cache | 2.29 ms | 344.0 us | 6.65x | 300 B | 1516 B | 287 B | 659 B |
| aa | line w5 290x190 | canvas | 585.8 us |  |  | 41.0 KB |  | 1095 B |  |
| aa | line w3 short 20x6 | aa | 21.6 us | 28.1 us | 0.77x | 28 B | 512 B | 195 B | 811 B |
| aa | line w3 short 20x6 | aa+cache | 20.9 us | 27.5 us | 0.76x | 28 B | 512 B | 195 B | 763 B |
| aa | line w3 short 20x6 | canvas | 55.3 us |  |  | 10.0 KB |  | 1279 B |  |
| aa | polyline 32pt w3 round | aa | 3.55 ms | 3.83 ms | 0.93x | 1324 B | 4096 B | 295 B | 1167 B |
| aa | polyline 32pt w3 round | aa+cache | 3.55 ms | 2.05 ms | 1.73x | 1324 B | 8956 B | 295 B | 915 B |
| aa | polyline 32pt w3 round | canvas | 16.86 ms |  |  | 182.5 KB |  | 1279 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.90 ms | 1.39 ms | 2.09x | 4948 B | 4096 B | 391 B | 1191 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.90 ms | 732.5 us | 3.96x | 4948 B | 10.4 KB | 391 B | 827 B |
| aa | graph 101pt w4 bevel alpha | canvas | 2.15 ms |  |  | 45.3 KB |  | 1055 B |  |
| aa | graph tail 5pt clipped | aa | 60.1 us | 39.5 us | 1.52x | 3380 B | 512 B | 391 B | 875 B |
| aa | graph tail 5pt clipped | aa+cache | 59.6 us | 38.9 us | 1.53x | 3380 B | 512 B | 391 B | 827 B |
| aa | graph tail 5pt clipped | canvas | 72.5 us |  |  | 11.1 KB |  | 987 B |  |
| aa | polygon star w2 miter | aa | 1.28 ms | 530.3 us | 2.41x | 4260 B | 2340 B | 359 B | 915 B |
| aa | polygon star w2 miter | aa+cache | 1.28 ms | 512.1 us | 2.49x | 4260 B | 2340 B | 359 B | 867 B |
| aa | polygon star w2 miter | canvas | 1.79 ms |  |  | 73.3 KB |  | 987 B |  |
| aa | filled rrect 24x24 r6 | aa | 51.5 us | 31.8 us | 1.62x | 28 B | 512 B | 171 B | 675 B |
| aa | filled rrect 24x24 r6 | aa+cache | 51.0 us | 31.3 us | 1.63x | 28 B | 512 B | 171 B | 627 B |
| aa | filled rrect 24x24 r6 | canvas | 47.5 us |  |  | 11.3 KB |  | 1295 B |  |
| aa | filled rrect 200x150 r24 | aa | 772.1 us | 236.4 us | 3.27x | 204 B | 1744 B | 191 B | 675 B |
| aa | filled rrect 200x150 r24 | aa+cache | 771.6 us | 234.7 us | 3.29x | 204 B | 1744 B | 191 B | 627 B |
| aa | filled rrect 200x150 r24 | canvas | 274.4 us |  |  | 17.3 KB |  | 1295 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.86 ms | 303.2 us | 9.43x | 204 B | 2648 B | 279 B | 947 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.86 ms | 293.6 us | 9.74x | 204 B | 2648 B | 207 B | 899 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 569.3 us |  |  | 26.0 KB |  | 1295 B |  |
| aa | filled circle r8 | aa | 28.0 us | 28.6 us | 0.98x | 20 B | 512 B | 195 B | 651 B |
| aa | filled circle r8 | aa+cache | 27.5 us | 28.0 us | 0.98x | 20 B | 512 B | 195 B | 603 B |
| aa | filled circle r8 | canvas | 53.8 us |  |  | 11.2 KB |  | 1279 B |  |
| aa | filled circle r100 | aa | 1.57 ms | 423.6 us | 3.70x | 204 B | 2496 B | 231 B | 651 B |
| aa | filled circle r100 | aa+cache | 1.57 ms | 415.2 us | 3.77x | 204 B | 2496 B | 215 B | 603 B |
| aa | filled circle r100 | canvas | 653.2 us |  |  | 25.2 KB |  | 1279 B |  |
| aa | filled arc 270deg r60 | aa | 1.08 ms | 221.5 us | 4.89x | 124 B | 1588 B | 215 B | 691 B |
| aa | filled arc 270deg r60 | aa+cache | 1.08 ms | 208.5 us | 5.19x | 124 B | 1588 B | 215 B | 643 B |
| aa | filled arc 270deg r60 | canvas | 279.4 us |  |  | 17.2 KB |  | 1287 B |  |
| aa | arc 270deg r60 w4 | aa | 890.6 us | 306.4 us | 2.91x | 124 B | 2544 B | 327 B | 1003 B |
| aa | arc 270deg r60 w4 | aa+cache | 890.1 us | 277.5 us | 3.21x | 124 B | 2544 B | 255 B | 955 B |
| aa | arc 270deg r60 w4 | canvas | 712.5 us |  |  | 25.6 KB |  | 1279 B |  |
| aa | filled polygon star 10pt | canvas | 755.8 us |  |  | 41.2 KB |  | 987 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 763.8 us |  |  | 41.2 KB |  | 987 B |  |
| aa | paint rrect 200x150 linear | canvas | 3.14 ms |  |  | 18.4 KB |  | 1591 B |  |
| aa | paint rrect 200x150 radial | canvas | 4.88 ms |  |  | 18.4 KB |  | 1615 B |  |
| aa | paint rrect 200x150 texture | canvas | 4.06 ms |  |  | 17.3 KB |  | 1511 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 4.88 ms |  |  | 18.4 KB |  | 1615 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 7.51 ms |  |  | 17.3 KB |  | 1671 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 3.34 ms |  |  | 18.4 KB |  | 1591 B |  |
| aa | paint circle r100 linear alpha | canvas | 4.67 ms |  |  | 26.3 KB |  | 1583 B |  |
| aa | paint rrect 24x24 linear | canvas | 161.2 us |  |  | 12.4 KB |  | 1483 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.62 ms |  |  | 43.1 KB |  | 1575 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 7.12 ms |  |  | 13.1 KB |  | 1623 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 62.70 ms | 18.61 ms | 3.37x | 0 B | 1024 B | 343 B | 1831 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 165.63 ms | 62.97 ms | 2.63x | 0 B | 1024 B | 647 B | 1871 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 7.26 ms | 3.03 ms | 2.39x | 0 B | 1024 B | 215 B | 1719 B |
| aa | filled path heart 2 cubics | canvas | 542.2 us |  |  | 25.1 KB |  | 1311 B |  |
| aa | filled path circle r100 2 arcs | canvas | 664.8 us |  |  | 25.2 KB |  | 1311 B |  |
| aa | filled path cloud 7 quads | canvas | 404.2 us |  |  | 25.3 KB |  | 1303 B |  |
| aa | filled polygon star 10pt | aa |  | 367.5 us |  |  | 1240 B |  | 667 B |
| aa | filled polygon star 10pt | aa+cache |  | 365.3 us |  |  | 1240 B |  | 619 B |
| aa | filled polygon star 10pt evenodd | aa |  | 549.6 us |  |  | 1240 B |  | 775 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 547.4 us |  |  | 1240 B |  | 639 B |
| aa | paint rrect 200x150 linear | aa |  | 1.59 ms |  |  | 3280 B |  | 1527 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 1.58 ms |  |  | 3280 B |  | 1519 B |
| aa | paint rrect 200x150 radial | aa |  | 3.73 ms |  |  | 3280 B |  | 1487 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 3.72 ms |  |  | 3280 B |  | 1439 B |
| aa | paint rrect 200x150 texture | aa |  | 3.15 ms |  |  | 1744 B |  | 1191 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 3.14 ms |  |  | 1744 B |  | 1143 B |
| aa | paint rrect 200x150 radial focal | aa |  | 6.12 ms |  |  | 3280 B |  | 1487 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 6.11 ms |  |  | 3280 B |  | 1439 B |
| aa | paint rrect 200x150 conic | aa |  | 3.85 ms |  |  | 3280 B |  | 1335 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 3.85 ms |  |  | 3280 B |  | 1287 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 22.16 ms |  |  | 1744 B |  | 1431 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 22.15 ms |  |  | 1744 B |  | 1383 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 3.80 ms |  |  | 1744 B |  | 1319 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 3.79 ms |  |  | 1744 B |  | 1271 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 1.73 ms |  |  | 3280 B |  | 1519 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 1.72 ms |  |  | 3280 B |  | 1471 B |
| aa | paint circle r100 linear alpha | aa |  | 3.52 ms |  |  | 4544 B |  | 1155 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 3.51 ms |  |  | 4544 B |  | 1107 B |
| aa | paint rrect 24x24 linear | aa |  | 155.0 us |  |  | 1536 B |  | 1463 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 153.3 us |  |  | 1536 B |  | 1479 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 1.22 ms |  |  | 4460 B |  | 1219 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 1.21 ms |  |  | 4460 B |  | 1171 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 3.03 ms |  |  | 1024 B |  | 1671 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 62.97 ms |  |  | 1024 B |  | 1823 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 18.61 ms |  |  | 1024 B |  | 1783 B |
| aa | stroke circle r100 w3 | aa |  | 522.6 us |  |  | 4052 B |  | 775 B |
| aa | stroke circle r100 w3 | aa+cache |  | 506.8 us |  |  | 4052 B |  | 711 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 24.80 ms |  |  | 4096 B |  | 1275 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 5.13 ms |  |  | 122.9 KB |  | 1011 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 889.9 us |  |  | 4096 B |  | 1579 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 565.9 us |  |  | 8684 B |  | 1491 B |
| aa | filled path heart 2 cubics | aa |  | 321.5 us |  |  | 2996 B |  | 1027 B |
| aa | filled path heart 2 cubics | aa+cache |  | 305.7 us |  |  | 2996 B |  | 979 B |
| aa | filled path circle r100 2 arcs | aa |  | 453.1 us |  |  | 2784 B |  | 1127 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 437.0 us |  |  | 2784 B |  | 1087 B |
| aa | filled path cloud 7 quads | aa |  | 244.6 us |  |  | 2956 B |  | 1019 B |
| aa | filled path cloud 7 quads | aa+cache |  | 229.4 us |  |  | 2956 B |  | 971 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 481.2 us |  |  | 1240 B |  | 619 B |
| aa | filled circle r100 alpha | aa+cache |  | 665.7 us |  |  | 2496 B |  | 619 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 306.1 us |  |  | 2996 B |  | 931 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 424.7 us |  |  | 2784 B |  | 611 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 431.4 us |  |  | 20.6 KB |  | 1031 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 385.3 us |  |  | 1536 B |  | 659 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 451.0 us |  |  | 2124 B |  | 767 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 453.4 us |  |  | 2124 B |  | 715 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 407.8 us |  |  | 18.5 KB |  | 1087 B |
| strips | text ttf paragraph | whole |  | 1.33 ms |  |  | 14.6 KB |  | 1707 B |
| strips | text ttf paragraph | strips |  | 1.60 ms |  |  | 14.3 KB |  | 1731 B |
| strips | filled rrect 200x150 r24 | whole |  | 244.8 us |  |  | 1744 B |  | 643 B |
| strips | filled rrect 200x150 r24 | strips |  | 262.9 us |  |  | 1104 B |  | 604 B |
| strips | rrect stroke 200x150 r24 w3 | whole |  | 293.6 us |  |  | 2648 B |  | 835 B |
| strips | rrect stroke 200x150 r24 w3 | strips |  | 330.9 us |  |  | 2512 B |  | 788 B |
| strips | graph 101pt w4 bevel alpha | whole |  | 738.9 us |  |  | 10.5 KB |  | 827 B |
| strips | graph 101pt w4 bevel alpha | strips |  | 820.8 us |  |  | 7400 B |  | 788 B |
| strips | filled rectangle 200x150 | whole |  | 61.0 us |  |  | 0 B |  | 31 B |
| strips | filled rectangle 200x150 | strips |  | 61.9 us |  |  | 0 B |  | 0 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.16 ms | 2.16 ms | 499.7 us | 295.3 us | 292.2 us | 7.32x | 7.40x | 1.71x |
| line w5 290x190 | 2.29 ms | 2.29 ms | 585.8 us | 347.1 us | 344.0 us | 6.59x | 6.65x | 1.70x |
| line w3 short 20x6 | 21.6 us | 20.9 us | 55.3 us | 28.1 us | 27.5 us | 0.77x | 0.76x | 2.01x |
| polyline 32pt w3 round | 3.55 ms | 3.55 ms | 16.86 ms | 3.83 ms | 2.05 ms | 0.93x | 1.73x | 8.22x |
| graph 101pt w4 bevel alpha | 2.90 ms | 2.90 ms | 2.15 ms | 1.39 ms | 732.5 us | 2.09x | 3.96x | 2.93x |
| graph tail 5pt clipped | 60.1 us | 59.6 us | 72.5 us | 39.5 us | 38.9 us | 1.52x | 1.53x | 1.86x |
| polygon star w2 miter | 1.28 ms | 1.28 ms | 1.79 ms | 530.3 us | 512.1 us | 2.41x | 2.49x | 3.51x |
| filled rrect 24x24 r6 | 51.5 us | 51.0 us | 47.5 us | 31.8 us | 31.3 us | 1.62x | 1.63x | 1.52x |
| filled rrect 200x150 r24 | 772.1 us | 771.6 us | 274.4 us | 236.4 us | 234.7 us | 3.27x | 3.29x | 1.17x |
| rrect stroke 200x150 r24 w3 | 2.86 ms | 2.86 ms | 569.3 us | 303.2 us | 293.6 us | 9.43x | 9.74x | 1.94x |
| filled circle r8 | 28.0 us | 27.5 us | 53.8 us | 28.6 us | 28.0 us | 0.98x | 0.98x | 1.92x |
| filled circle r100 | 1.57 ms | 1.57 ms | 653.2 us | 423.6 us | 415.2 us | 3.70x | 3.77x | 1.57x |
| filled arc 270deg r60 | 1.08 ms | 1.08 ms | 279.4 us | 221.5 us | 208.5 us | 4.89x | 5.19x | 1.34x |
| arc 270deg r60 w4 | 890.6 us | 890.1 us | 712.5 us | 306.4 us | 277.5 us | 2.91x | 3.21x | 2.57x |
| filled polygon star 10pt |  |  | 755.8 us | 367.5 us | 365.3 us |  |  | 2.07x |
| filled polygon star 10pt evenodd |  |  | 763.8 us | 549.6 us | 547.4 us |  |  | 1.40x |
| paint rrect 200x150 linear |  |  | 3.14 ms | 1.59 ms | 1.58 ms |  |  | 1.99x |
| paint rrect 200x150 radial |  |  | 4.88 ms | 3.73 ms | 3.72 ms |  |  | 1.31x |
| paint rrect 200x150 texture |  |  | 4.06 ms | 3.15 ms | 3.14 ms |  |  | 1.29x |
| paint rrect 200x150 radial focal |  |  | 4.88 ms | 6.12 ms | 6.11 ms |  |  | 0.80x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 7.51 ms | 3.80 ms | 3.79 ms |  |  | 1.98x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 3.34 ms | 1.73 ms | 1.72 ms |  |  | 1.94x |
| paint circle r100 linear alpha |  |  | 4.67 ms | 3.52 ms | 3.51 ms |  |  | 1.33x |
| paint rrect 24x24 linear |  |  | 161.2 us | 155.0 us | 153.3 us |  |  | 1.05x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.62 ms | 1.22 ms | 1.21 ms |  |  | 1.34x |
| paint stretch 32x32 to 200x150 nearest | 7.26 ms |  | 7.12 ms | 3.03 ms | 3.03 ms | 2.39x |  | 2.35x |
| paint stretch 32x32 to 200x150 bilinear | 62.70 ms |  |  | 18.61 ms | 18.61 ms | 3.37x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 165.63 ms |  |  | 62.97 ms | 62.97 ms | 2.63x |  |  |
| filled path heart 2 cubics |  |  | 542.2 us | 321.5 us | 305.7 us |  |  | 1.77x |
| filled path circle r100 2 arcs |  |  | 664.8 us | 453.1 us | 437.0 us |  |  | 1.52x |
| filled path cloud 7 quads |  |  | 404.2 us | 244.6 us | 229.4 us |  |  | 1.76x |
| paint rrect 200x150 conic |  |  |  | 3.85 ms | 3.85 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 22.16 ms | 22.15 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 522.6 us | 506.8 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 24.80 ms | 5.13 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 889.9 us | 565.9 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 481.2 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 665.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 306.1 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 424.7 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 431.4 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 385.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 451.0 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 453.4 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 407.8 us |  |  |  |

