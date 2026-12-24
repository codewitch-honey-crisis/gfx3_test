## esp32@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 30 | 21 | 1.07x | 1.30x |
| strips | 14 | 9 | 0.92x | 1.29x |
| corner | 10 | 7 | 1.14x | 1.21x |
| middle | 12 | 10 | 0.98x | 1.52x |
| scroll | 4 | 3 | 0.25x | 0.98x |
| screen | 14 | 8 | 0.87x | 1.14x |
| scroll-screen | 4 | 1 | 0.47x | 0.99x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 32.4 us | 27.6 us | 27.6 us | 1.18x | 1.18x | 176 B | 0 B | 0 B | 727 B | 335 B |
| rect 4x4 (per-call cost) | 13.7 us | 3914 ns | 3914 ns | 3.50x | 3.50x | 176 B | 0 B | 0 B | 648 B | 183 B |
| rect 100x40 50% | 301.5 us | 107.3 us | 107.3 us | 2.81x | 2.81x | 176 B | 0 B | 0 B | 648 B | 367 B |
| rrect 100x40 r8 | 133.0 us | 142.1 us | 129.5 us | 0.94x | 1.03x | 276 B | 0 B | 0 B | 727 B | 1835 B |
| rrect 100x40 r8 50% | 515.7 us | 170.9 us | 170.6 us | 3.02x | 3.02x | 276 B | 0 B | 0 B | 727 B | 1835 B |
| pill 50x24 | 146.5 us | 158.3 us | 121.9 us | 0.93x | 1.20x | 228 B | 780 B | 780 B | 863 B | 1147 B |
| circle r8 | 94.9 us | 101.6 us | 89.0 us | 0.93x | 1.07x | 192 B | 0 B | 0 B | 727 B | 1811 B |
| circle r20 | 218.5 us | 230.2 us | 193.7 us | 0.95x | 1.13x | 216 B | 1848 B | 1848 B | 727 B | 1123 B |
| border 100x40 r8 w2 | 269.2 us | 226.0 us | 207.3 us | 1.19x | 1.30x | 236 B | 0 B | 0 B | 975 B | 2172 B |
| ring r20 w3 | 278.4 us | 277.2 us | 240.8 us | 1.00x | 1.16x | 176 B | 1848 B | 1848 B | 775 B | 1228 B |
| line level 200 w1 | 14.9 us | 3599 ns | 3599 ns | 4.14x | 4.14x | 164 B | 0 B | 0 B | 1111 B | 163 B |
| line 100x30 w1 | 339.4 us | 228.3 us | 228.0 us | 1.49x | 1.49x | 268 B | 0 B | 0 B | 1215 B | 1412 B |
| line 100x30 w3 | 384.5 us | 306.5 us | 306.2 us | 1.25x | 1.26x | 272 B | 0 B | 0 B | 1135 B | 1412 B |
| line 100x30 w3 round | 419.4 us | 262.1 us | 261.8 us | 1.60x | 1.60x | 272 B | 0 B | 0 B | 1351 B | 1491 B |
| line 20x6 w3 round | 179.6 us | 79.6 us | 79.4 us | 2.26x | 2.26x | 192 B | 0 B | 0 B | 1351 B | 1412 B |
| line level 200 w2 dashed 8 4 | 50.0 us | 67.2 us | 66.9 us | 0.74x | 0.75x | 364 B | 0 B | 0 B | 1111 B | 1347 B |
| polyline 21pt w2 round | 3.05 ms | 1.01 ms | 1.07 ms | 3.01x | 2.84x | 356 B | 0 B | 3732 B | 1319 B | 1507 B |
| triangle 40x36 | 258.5 us | 266.5 us | 233.1 us | 0.97x | 1.11x | 240 B | 512 B | 512 B | 807 B | 708 B |
| arc 270deg r20 w4 | 398.9 us | 717.8 us | 612.4 us | 0.56x | 0.65x | 192 B | 1488 B | 1488 B | 1048 B | 1375 B |
| arc 270deg r20 w4 round | 423.3 us | 759.5 us | 643.7 us | 0.56x | 0.66x | 208 B | 1760 B | 1760 B | 1215 B | 1343 B |
| rrect 100x40 r8 vertical gradient | 219.7 us | 288.7 us | 288.3 us | 0.76x | 0.76x | 448 B | 0 B | 0 B | 759 B | 2560 B |
| rrect 100x40 r8 horizontal gradient | 685.9 us | 516.7 us | 516.5 us | 1.33x | 1.33x | 688 B | 0 B | 0 B | 959 B | 2639 B |
| shadow of 100x24 r8 width 12 | 1.12 ms | 1.16 ms | 1.14 ms | 0.96x | 0.98x | 1064 B | 1024 B | 1024 B | 776 B | 1231 B |
| image rgb565 64x40 | 85.7 us | 40.3 us | 40.3 us | 2.13x | 2.13x | 272 B | 0 B | 0 B | 1343 B | 295 B |
| image argb8888 64x40 | 543.3 us | 615.9 us | 615.9 us | 0.88x | 0.88x | 272 B | 0 B | 0 B | 1535 B | 287 B |
| image rgb565 32x32 turned 30deg | 1.52 ms | 3.01 ms | 3.00 ms | 0.50x | 0.51x | 2724 B | 512 B | 512 B | 1967 B | 1983 B |
| label 14 chars 8bpp | 340.9 us | 630.4 us | 316.7 us | 0.54x | 1.08x | 492 B | 0 B | 4659 B | 1439 B | 1439 B |
| label 14 chars (LVGL 4bpp) | 482.7 us | 630.4 us | 316.7 us | 0.77x | 1.52x | 492 B | 0 B | 4659 B | 1407 B | 1315 B |
| label 14 chars (gfx3 vector font) | 334.8 us | 7.41 ms | 366.1 us | 0.05x | 0.91x | 492 B | 1536 B | 6168 B | 1439 B | 2547 B |
| button: shadow gradient border label | 2.11 ms | 3.11 ms | 2.62 ms | 0.68x | 0.80x | 1592 B | 1024 B | 5123 B | 1631 B | 2699 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 177.9 us | 144.9 us | 144.9 us | 1.23x | 1.23x | 176 B | 0 B | 0 B | 727 B | 147 B |
| rrect 200x150 r16 | 625.0 us | 609.5 us | 445.8 us | 1.03x | 1.40x | 696 B | 1292 B | 1292 B | 855 B | 1147 B |
| rrect 200x150 r16 50% | 2.99 ms | 859.4 us | 799.8 us | 3.48x | 3.74x | 376 B | 1292 B | 1292 B | 927 B | 1247 B |
| border 200x150 r16 w2 | 966.4 us | 1.06 ms | 860.6 us | 0.91x | 1.12x | 612 B | 1292 B | 1292 B | 1039 B | 1563 B |
| rrect 200x150 r16 vertical gradient | 1.41 ms | 1.32 ms | 1.26 ms | 1.07x | 1.12x | 992 B | 1292 B | 1292 B | 831 B | 1951 B |
| shadow of 200x150 r16 width 24 | 11.15 ms | 5.02 ms | 4.88 ms | 2.22x | 2.29x | 3576 B | 1344 B | 1344 B | 912 B | 1328 B |
| circle r70 | 1.36 ms | 1.55 ms | 1.36 ms | 0.87x | 1.00x | 1776 B | 1240 B | 1240 B | 943 B | 1071 B |
| arc 270deg r70 w12 round | 1.73 ms | 2.73 ms | 2.30 ms | 0.63x | 0.75x | 1360 B | 1788 B | 1452 B | 1255 B | 1343 B |
| line 200x150 w3 | 1.63 ms | 1.04 ms | 1.04 ms | 1.57x | 1.57x | 372 B | 0 B | 0 B | 1311 B | 1491 B |
| polyline 101pt w3 round | 15.11 ms | 6.84 ms | 6.84 ms | 2.21x | 2.21x | 984 B | 0 B | 0 B | 1471 B | 1444 B |
| image rgb565 64x40 at 3x | 16.81 ms | 20.87 ms | 20.84 ms | 0.81x | 0.81x | 2552 B | 0 B | 0 B | 1967 B | 1807 B |
| label 6 lines 8bpp | 3.98 ms | 9.09 ms | 4.28 ms | 0.44x | 0.93x | 524 B | 0 B | 8782 B | 1439 B | 1360 B |
| label 6 lines (gfx3 vector font) | 3.98 ms | 74.18 ms | 5.25 ms | 0.05x | 0.76x | 524 B | 1536 B | 10.0 KB | 1439 B | 2528 B |
| card: shadow fill border text bar | 18.65 ms | 21.00 ms | 13.92 ms | 0.89x | 1.34x | 4588 B | 1344 B | 10126 B | 1615 B | 1935 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 24.6 us | 19.2 us | 19.2 us | 1.28x | 1.28x | 176 B | 0 B | 0 B | 727 B | 183 B |
| rrect 200x150 r16 | 121.6 us | 171.1 us | 152.9 us | 0.71x | 0.79x | 212 B | 1292 B | 1292 B | 727 B | 1231 B |
| rrect 200x150 r16 50% | 269.5 us | 209.9 us | 197.9 us | 1.28x | 1.36x | 212 B | 1292 B | 1292 B | 727 B | 1219 B |
| border 200x150 r16 w2 | 180.0 us | 316.2 us | 285.7 us | 0.57x | 0.63x | 172 B | 1292 B | 1292 B | 775 B | 1563 B |
| rrect 200x150 r16 vertical gradient | 268.2 us | 305.9 us | 294.1 us | 0.88x | 0.91x | 828 B | 1292 B | 1292 B | 959 B | 2047 B |
| shadow of 200x150 r16 width 24 | 2.08 ms | 1.61 ms | 1.58 ms | 1.29x | 1.32x | 3576 B | 1344 B | 1344 B | 863 B | 1231 B |
| line 200x150 w3 | 291.7 us | 210.9 us | 210.6 us | 1.38x | 1.39x | 204 B | 0 B | 0 B | 1111 B | 1412 B |
| polyline 101pt w3 round | 1.01 ms | 302.0 us | 301.7 us | 3.33x | 3.34x | 984 B | 0 B | 0 B | 1319 B | 1523 B |
| image rgb565 64x40 at 3x | 798.7 us | 604.4 us | 597.7 us | 1.32x | 1.34x | 2192 B | 0 B | 0 B | 1807 B | 1591 B |
| card: shadow fill border text bar | 3.16 ms | 4.07 ms | 3.08 ms | 0.78x | 1.03x | 4444 B | 1344 B | 5288 B | 1336 B | 1595 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 18.0 us | 8883 ns | 8883 ns | 2.03x | 2.03x | 176 B | 0 B | 0 B | 727 B | 183 B |
| rrect 200x150 r16 | 24.4 us | 18.2 us | 17.9 us | 1.34x | 1.36x | 224 B | 0 B | 0 B | 727 B | 783 B |
| rrect 200x150 r16 50% | 221.9 us | 80.0 us | 79.6 us | 2.77x | 2.79x | 224 B | 0 B | 0 B | 727 B | 771 B |
| rrect 200x150 r16 vertical gradient | 243.4 us | 194.1 us | 193.8 us | 1.25x | 1.26x | 840 B | 0 B | 0 B | 759 B | 1599 B |
| circle r70 | 310.7 us | 301.4 us | 289.5 us | 1.03x | 1.07x | 224 B | 512 B | 512 B | 895 B | 955 B |
| arc 270deg r70 w12 round | 459.0 us | 754.5 us | 601.5 us | 0.61x | 0.76x | 344 B | 1024 B | 1024 B | 1048 B | 1535 B |
| line 200x150 w3 | 345.9 us | 272.0 us | 271.7 us | 1.27x | 1.27x | 212 B | 0 B | 0 B | 1111 B | 1412 B |
| polyline 101pt w3 round | 1.82 ms | 652.9 us | 652.7 us | 2.79x | 2.79x | 984 B | 0 B | 0 B | 1248 B | 1523 B |
| image rgb565 64x40 at 3x | 1.79 ms | 2.18 ms | 2.17 ms | 0.82x | 0.82x | 2720 B | 0 B | 0 B | 1807 B | 1727 B |
| label 6 lines 8bpp | 689.3 us | 1.71 ms | 489.9 us | 0.40x | 1.41x | 524 B | 0 B | 4523 B | 1439 B | 1315 B |
| label 6 lines (gfx3 vector font) | 689.3 us | 7.23 ms | 414.3 us | 0.10x | 1.66x | 524 B | 1536 B | 6023 B | 1239 B | 2387 B |
| card: shadow fill border text bar | 3.12 ms | 2.64 ms | 1.11 ms | 1.18x | 2.82x | 4444 B | 1344 B | 6648 B | 1415 B | 1347 B |

### scroll: A frame of a moving list, over a 320x240 screen in 5 strips of 48 rows: the drawing alone

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 6.54 ms | 12.57 ms | 6.46 ms | 0.52x | 1.01x | 2112 B | 0 B | 8101 B | 1392 B | 1599 B |
| settings list (gfx3 vector font) | 6.58 ms | 119.98 ms | 7.66 ms | 0.05x | 0.86x | 2112 B | 1536 B | 9654 B | 1423 B | 2575 B |
| cards | 12.55 ms | 16.21 ms | 11.92 ms | 0.77x | 1.05x | 2776 B | 672 B | 7897 B | 1791 B | 2415 B |
| cards (gfx3 vector font) | 12.61 ms | 67.81 ms | 12.47 ms | 0.19x | 1.01x | 2856 B | 1536 B | 9407 B | 1791 B | 2575 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4.75 ms | 4.78 ms | 4.78 ms | 0.99x | 0.99x | 176 B | 0 B | 0 B | 927 B | 288 B |
| rrect 200x150 r16 | 4.99 ms | 4.92 ms | 4.88 ms | 1.01x | 1.02x | 376 B | 1292 B | 1292 B | 927 B | 1359 B |
| rrect 200x150 r16 50% | 7.23 ms | 5.13 ms | 5.12 ms | 1.41x | 1.41x | 376 B | 1292 B | 1292 B | 848 B | 1279 B |
| border 200x150 r16 w2 | 610.8 us | 473.5 us | 423.1 us | 1.29x | 1.44x | 336 B | 1292 B | 1292 B | 975 B | 1563 B |
| rrect 200x150 r16 vertical gradient | 5.35 ms | 5.28 ms | 5.27 ms | 1.01x | 1.02x | 992 B | 1292 B | 1292 B | 959 B | 1999 B |
| shadow of 200x150 r16 width 24 | 7.96 ms | 4.58 ms | 4.54 ms | 1.74x | 1.75x | 3576 B | 1344 B | 1344 B | 912 B | 1391 B |
| circle r70 | 2.07 ms | 2.26 ms | 2.20 ms | 0.92x | 0.94x | 316 B | 2056 B | 2056 B | 943 B | 1103 B |
| arc 270deg r70 w12 round | 1.67 ms | 2.03 ms | 1.87 ms | 0.82x | 0.89x | 436 B | 3132 B | 3132 B | 1327 B | 1343 B |
| line 200x150 w3 | 1.79 ms | 1.27 ms | 1.28 ms | 1.41x | 1.41x | 372 B | 0 B | 0 B | 1311 B | 1491 B |
| polyline 101pt w3 round | 14.67 ms | 7.62 ms | 7.62 ms | 1.92x | 1.92x | 984 B | 0 B | 0 B | 1519 B | 1523 B |
| image rgb565 64x40 at 3x | 18.83 ms | 23.76 ms | 23.75 ms | 0.79x | 0.79x | 2552 B | 0 B | 0 B | 1967 B | 1807 B |
| label 6 lines 8bpp | 3.22 ms | 6.04 ms | 3.40 ms | 0.53x | 0.95x | 524 B | 0 B | 8782 B | 1439 B | 1439 B |
| label 6 lines (gfx3 vector font) | 3.22 ms | 60.16 ms | 3.60 ms | 0.05x | 0.90x | 524 B | 1536 B | 10.0 KB | 1360 B | 2547 B |
| card: shadow fill border text bar | 18.86 ms | 19.66 ms | 16.43 ms | 0.96x | 1.15x | 4444 B | 1344 B | 10126 B | 1615 B | 1811 B |

### scroll-screen: A frame of a moving list into a whole 320x240 bitmap

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 19.48 ms | 24.63 ms | 19.57 ms | 0.79x | 1.00x | 4928 B | 0 B | 8101 B | 1392 B | 1519 B |
| settings list (gfx3 vector font) | 19.49 ms | 115.97 ms | 20.37 ms | 0.17x | 0.96x | 4928 B | 1536 B | 9654 B | 1471 B | 2559 B |
| cards | 30.05 ms | 33.42 ms | 29.98 ms | 0.90x | 1.00x | 5408 B | 672 B | 7897 B | 1791 B | 2284 B |
| cards (gfx3 vector font) | 30.06 ms | 76.64 ms | 30.25 ms | 0.39x | 0.99x | 5408 B | 1536 B | 9407 B | 1791 B | 2544 B |

