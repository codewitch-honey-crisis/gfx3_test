## esp32s3@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 30 | 19 | 1.05x | 1.26x |
| strips | 14 | 9 | 0.87x | 1.24x |
| corner | 10 | 7 | 1.07x | 1.17x |
| middle | 12 | 10 | 0.95x | 1.46x |
| scroll | 4 | 1 | 0.29x | 0.97x |
| screen | 14 | 7 | 0.82x | 1.09x |
| scroll-screen | 4 | 1 | 0.40x | 0.96x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 28.4 us | 23.5 us | 23.5 us | 1.21x | 1.21x | 176 B | 0 B | 0 B | 648 B | 219 B |
| rect 4x4 (per-call cost) | 10.7 us | 2925 ns | 2925 ns | 3.66x | 3.66x | 176 B | 0 B | 0 B | 700 B | 140 B |
| rect 100x40 50% | 194.1 us | 85.0 us | 85.0 us | 2.28x | 2.28x | 176 B | 0 B | 0 B | 727 B | 399 B |
| rrect 100x40 r8 | 100.6 us | 87.6 us | 87.4 us | 1.15x | 1.15x | 276 B | 0 B | 0 B | 648 B | 1839 B |
| rrect 100x40 r8 50% | 345.0 us | 128.2 us | 119.6 us | 2.69x | 2.88x | 276 B | 0 B | 0 B | 927 B | 1748 B |
| pill 50x24 | 109.7 us | 123.1 us | 101.6 us | 0.89x | 1.08x | 228 B | 780 B | 780 B | 727 B | 1139 B |
| circle r8 | 71.4 us | 62.0 us | 61.7 us | 1.15x | 1.16x | 192 B | 0 B | 0 B | 727 B | 1811 B |
| circle r20 | 164.8 us | 155.4 us | 143.8 us | 1.06x | 1.15x | 216 B | 1848 B | 1848 B | 727 B | 1123 B |
| border 100x40 r8 w2 | 182.7 us | 116.5 us | 130.5 us | 1.57x | 1.40x | 236 B | 0 B | 0 B | 775 B | 2243 B |
| ring r20 w3 | 187.2 us | 242.4 us | 198.9 us | 0.77x | 0.94x | 176 B | 1848 B | 1848 B | 775 B | 1283 B |
| line level 200 w1 | 11.7 us | 2745 ns | 2745 ns | 4.26x | 4.26x | 164 B | 0 B | 0 B | 1111 B | 163 B |
| line 100x30 w1 | 283.8 us | 174.6 us | 174.4 us | 1.63x | 1.63x | 268 B | 0 B | 0 B | 1111 B | 1412 B |
| line 100x30 w3 | 310.3 us | 230.8 us | 230.7 us | 1.34x | 1.35x | 272 B | 0 B | 0 B | 1215 B | 1412 B |
| line 100x30 w3 round | 348.4 us | 197.4 us | 197.2 us | 1.76x | 1.77x | 272 B | 0 B | 0 B | 1351 B | 1491 B |
| line 20x6 w3 round | 137.9 us | 60.9 us | 60.6 us | 2.27x | 2.27x | 192 B | 0 B | 0 B | 1351 B | 1491 B |
| line level 200 w2 dashed 8 4 | 34.3 us | 50.6 us | 50.4 us | 0.68x | 0.68x | 364 B | 0 B | 0 B | 1111 B | 1347 B |
| polyline 21pt w2 round | 2.24 ms | 788.1 us | 873.2 us | 2.85x | 2.57x | 356 B | 0 B | 3732 B | 1319 B | 1428 B |
| triangle 40x36 | 203.4 us | 187.7 us | 173.5 us | 1.08x | 1.17x | 240 B | 512 B | 512 B | 807 B | 787 B |
| arc 270deg r20 w4 | 280.4 us | 610.7 us | 471.0 us | 0.46x | 0.60x | 192 B | 1488 B | 1488 B | 1327 B | 1128 B |
| arc 270deg r20 w4 round | 298.9 us | 739.0 us | 574.3 us | 0.40x | 0.52x | 208 B | 1760 B | 1760 B | 1048 B | 1264 B |
| rrect 100x40 r8 vertical gradient | 165.3 us | 303.6 us | 282.7 us | 0.54x | 0.58x | 448 B | 0 B | 0 B | 680 B | 2655 B |
| rrect 100x40 r8 horizontal gradient | 446.6 us | 476.0 us | 458.6 us | 0.94x | 0.97x | 688 B | 0 B | 0 B | 767 B | 2592 B |
| shadow of 100x24 r8 width 12 | 758.6 us | 873.3 us | 841.6 us | 0.87x | 0.90x | 1064 B | 1024 B | 1024 B | 863 B | 1407 B |
| image rgb565 64x40 | 52.9 us | 25.6 us | 25.6 us | 2.07x | 2.07x | 272 B | 0 B | 0 B | 1264 B | 335 B |
| image argb8888 64x40 | 375.8 us | 494.5 us | 494.5 us | 0.76x | 0.76x | 272 B | 0 B | 0 B | 1343 B | 172 B |
| image rgb565 32x32 turned 30deg | 1.21 ms | 2.35 ms | 2.33 ms | 0.52x | 0.52x | 2724 B | 512 B | 512 B | 1967 B | 1888 B |
| label 14 chars 8bpp | 277.2 us | 461.1 us | 233.0 us | 0.60x | 1.19x | 492 B | 0 B | 4659 B | 1160 B | 1252 B |
| label 14 chars (LVGL 4bpp) | 363.1 us | 461.1 us | 233.1 us | 0.79x | 1.56x | 492 B | 0 B | 4659 B | 1128 B | 1331 B |
| label 14 chars (gfx3 vector font) | 269.4 us | 5.18 ms | 295.6 us | 0.05x | 0.91x | 492 B | 1536 B | 6168 B | 1160 B | 2500 B |
| button: shadow gradient border label | 2.00 ms | 2.53 ms | 2.31 ms | 0.79x | 0.87x | 1592 B | 1024 B | 5123 B | 1431 B | 2715 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 157.9 us | 128.3 us | 128.3 us | 1.23x | 1.23x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rrect 200x150 r16 | 454.2 us | 488.8 us | 376.1 us | 0.93x | 1.21x | 696 B | 1292 B | 1292 B | 863 B | 1343 B |
| rrect 200x150 r16 50% | 2.02 ms | 714.3 us | 593.8 us | 2.83x | 3.40x | 376 B | 1292 B | 1292 B | 927 B | 1279 B |
| border 200x150 r16 w2 | 617.4 us | 537.7 us | 446.8 us | 1.15x | 1.38x | 612 B | 1292 B | 1292 B | 935 B | 1555 B |
| rrect 200x150 r16 vertical gradient | 1.08 ms | 1.48 ms | 1.22 ms | 0.73x | 0.89x | 992 B | 1292 B | 1292 B | 831 B | 1967 B |
| shadow of 200x150 r16 width 24 | 7.53 ms | 3.78 ms | 3.58 ms | 1.99x | 2.11x | 3576 B | 1344 B | 1344 B | 912 B | 1327 B |
| circle r70 | 1.01 ms | 1.15 ms | 999.9 us | 0.88x | 1.01x | 1776 B | 1240 B | 1240 B | 903 B | 1071 B |
| arc 270deg r70 w12 round | 1.26 ms | 2.66 ms | 2.05 ms | 0.47x | 0.61x | 1360 B | 1788 B | 1452 B | 1327 B | 1343 B |
| line 200x150 w3 | 1.40 ms | 787.9 us | 787.0 us | 1.77x | 1.78x | 372 B | 0 B | 0 B | 1136 B | 1491 B |
| polyline 101pt w3 round | 10.94 ms | 5.30 ms | 5.30 ms | 2.06x | 2.06x | 984 B | 0 B | 0 B | 1407 B | 1523 B |
| image rgb565 64x40 at 3x | 12.36 ms | 14.86 ms | 14.86 ms | 0.83x | 0.83x | 2552 B | 0 B | 0 B | 1888 B | 1807 B |
| label 6 lines 8bpp | 2.88 ms | 6.65 ms | 3.04 ms | 0.43x | 0.95x | 524 B | 0 B | 8782 B | 1439 B | 1455 B |
| label 6 lines (gfx3 vector font) | 2.87 ms | 49.90 ms | 4.13 ms | 0.06x | 0.69x | 524 B | 1536 B | 10.0 KB | 1439 B | 2579 B |
| card: shadow fill border text bar | 14.34 ms | 16.23 ms | 11.42 ms | 0.88x | 1.26x | 4588 B | 1344 B | 10126 B | 1615 B | 2015 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 20.8 us | 15.5 us | 15.5 us | 1.34x | 1.34x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rrect 200x150 r16 | 90.8 us | 153.2 us | 128.3 us | 0.59x | 0.71x | 212 B | 1292 B | 1292 B | 927 B | 1247 B |
| rrect 200x150 r16 50% | 167.5 us | 140.1 us | 117.5 us | 1.20x | 1.43x | 212 B | 1292 B | 1292 B | 727 B | 1235 B |
| border 200x150 r16 w2 | 105.7 us | 188.6 us | 167.7 us | 0.56x | 0.63x | 172 B | 1292 B | 1292 B | 775 B | 1555 B |
| rrect 200x150 r16 vertical gradient | 207.6 us | 395.7 us | 333.4 us | 0.52x | 0.62x | 828 B | 1292 B | 1292 B | 759 B | 2063 B |
| shadow of 200x150 r16 width 24 | 1.37 ms | 1.17 ms | 1.13 ms | 1.18x | 1.22x | 3576 B | 1344 B | 1344 B | 911 B | 1136 B |
| line 200x150 w3 | 239.8 us | 160.1 us | 160.0 us | 1.50x | 1.50x | 204 B | 0 B | 0 B | 1111 B | 1491 B |
| polyline 101pt w3 round | 753.4 us | 233.0 us | 232.7 us | 3.23x | 3.24x | 984 B | 0 B | 0 B | 1319 B | 1523 B |
| image rgb565 64x40 at 3x | 636.4 us | 429.3 us | 428.9 us | 1.48x | 1.48x | 2192 B | 0 B | 0 B | 1771 B | 1727 B |
| card: shadow fill border text bar | 2.64 ms | 3.13 ms | 2.49 ms | 0.84x | 1.06x | 4444 B | 1344 B | 5288 B | 1415 B | 1587 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 15.2 us | 8034 ns | 8034 ns | 1.89x | 1.89x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rrect 200x150 r16 | 20.1 us | 15.5 us | 15.2 us | 1.30x | 1.32x | 224 B | 0 B | 0 B | 727 B | 783 B |
| rrect 200x150 r16 50% | 125.7 us | 51.7 us | 51.4 us | 2.43x | 2.45x | 224 B | 0 B | 0 B | 927 B | 771 B |
| rrect 200x150 r16 vertical gradient | 185.7 us | 159.3 us | 159.1 us | 1.17x | 1.17x | 840 B | 0 B | 0 B | 680 B | 1599 B |
| circle r70 | 241.6 us | 210.5 us | 198.0 us | 1.15x | 1.22x | 224 B | 512 B | 512 B | 767 B | 947 B |
| arc 270deg r70 w12 round | 340.8 us | 718.0 us | 548.1 us | 0.47x | 0.62x | 344 B | 1024 B | 1024 B | 1247 B | 1264 B |
| line 200x150 w3 | 279.3 us | 205.3 us | 205.1 us | 1.36x | 1.36x | 212 B | 0 B | 0 B | 1111 B | 1491 B |
| polyline 101pt w3 round | 1.33 ms | 505.8 us | 505.5 us | 2.63x | 2.63x | 984 B | 0 B | 0 B | 1519 B | 1444 B |
| image rgb565 64x40 at 3x | 1.34 ms | 1.56 ms | 1.56 ms | 0.86x | 0.86x | 2720 B | 0 B | 0 B | 1935 B | 1728 B |
| label 6 lines 8bpp | 493.5 us | 1.20 ms | 345.0 us | 0.41x | 1.43x | 524 B | 0 B | 4523 B | 1160 B | 1331 B |
| label 6 lines (gfx3 vector font) | 493.8 us | 5.29 ms | 318.2 us | 0.09x | 1.55x | 524 B | 1536 B | 6023 B | 1239 B | 2495 B |
| card: shadow fill border text bar | 2.45 ms | 2.05 ms | 952.6 us | 1.20x | 2.57x | 4444 B | 1344 B | 6648 B | 1439 B | 1408 B |

### scroll: A frame of a moving list, over a 320x240 screen in 5 strips of 48 rows: the drawing alone

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 5.49 ms | 9.18 ms | 4.79 ms | 0.60x | 1.15x | 2112 B | 0 B | 8101 B | 1471 B | 1535 B |
| settings list (gfx3 vector font) | 5.49 ms | 81.20 ms | 6.33 ms | 0.07x | 0.87x | 2112 B | 1536 B | 9654 B | 1471 B | 2607 B |
| cards | 10.68 ms | 13.45 ms | 10.90 ms | 0.79x | 0.98x | 2776 B | 672 B | 7897 B | 1791 B | 2339 B |
| cards (gfx3 vector font) | 10.68 ms | 47.76 ms | 11.97 ms | 0.22x | 0.89x | 2856 B | 1536 B | 9407 B | 1791 B | 2575 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 1.80 ms | 1.79 ms | 1.79 ms | 1.00x | 1.00x | 176 B | 0 B | 0 B | 927 B | 304 B |
| rrect 200x150 r16 | 1.89 ms | 1.93 ms | 1.91 ms | 0.98x | 0.99x | 376 B | 1292 B | 1292 B | 927 B | 1375 B |
| rrect 200x150 r16 50% | 2.54 ms | 1.95 ms | 1.91 ms | 1.31x | 1.33x | 376 B | 1292 B | 1292 B | 927 B | 1295 B |
| border 200x150 r16 w2 | 542.0 us | 407.5 us | 389.3 us | 1.33x | 1.39x | 336 B | 1292 B | 1292 B | 975 B | 1476 B |
| rrect 200x150 r16 vertical gradient | 2.12 ms | 2.32 ms | 2.28 ms | 0.91x | 0.93x | 992 B | 1292 B | 1292 B | 959 B | 2015 B |
| shadow of 200x150 r16 width 24 | 4.19 ms | 3.36 ms | 3.32 ms | 1.25x | 1.26x | 3576 B | 1344 B | 1344 B | 991 B | 1343 B |
| circle r70 | 956.8 us | 1.19 ms | 1.16 ms | 0.80x | 0.83x | 316 B | 2056 B | 2056 B | 943 B | 1151 B |
| arc 270deg r70 w12 round | 1.12 ms | 1.59 ms | 1.38 ms | 0.70x | 0.81x | 436 B | 3132 B | 3132 B | 1327 B | 1343 B |
| line 200x150 w3 | 1.20 ms | 746.0 us | 745.8 us | 1.61x | 1.61x | 372 B | 0 B | 0 B | 1215 B | 1491 B |
| polyline 101pt w3 round | 10.49 ms | 5.72 ms | 5.72 ms | 1.84x | 1.84x | 984 B | 0 B | 0 B | 1471 B | 1647 B |
| image rgb565 64x40 at 3x | 12.61 ms | 15.60 ms | 15.59 ms | 0.81x | 0.81x | 2552 B | 0 B | 0 B | 1967 B | 1728 B |
| label 6 lines 8bpp | 2.32 ms | 4.57 ms | 2.35 ms | 0.51x | 0.99x | 524 B | 0 B | 8782 B | 1239 B | 1376 B |
| label 6 lines (gfx3 vector font) | 2.32 ms | 39.77 ms | 2.58 ms | 0.06x | 0.90x | 524 B | 1536 B | 10.0 KB | 1439 B | 2500 B |
| card: shadow fill border text bar | 10.15 ms | 11.80 ms | 9.45 ms | 0.86x | 1.07x | 4444 B | 1344 B | 10126 B | 1615 B | 1811 B |

### scroll-screen: A frame of a moving list into a whole 320x240 bitmap

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 9.46 ms | 12.87 ms | 9.05 ms | 0.74x | 1.05x | 4928 B | 0 B | 8101 B | 1471 B | 1535 B |
| settings list (gfx3 vector font) | 9.47 ms | 74.81 ms | 10.24 ms | 0.13x | 0.92x | 4928 B | 1536 B | 9654 B | 1471 B | 2591 B |
| cards | 15.70 ms | 18.47 ms | 16.36 ms | 0.85x | 0.96x | 5408 B | 672 B | 7897 B | 1791 B | 2399 B |
| cards (gfx3 vector font) | 15.70 ms | 47.70 ms | 17.21 ms | 0.33x | 0.91x | 5408 B | 1536 B | 9407 B | 1791 B | 2575 B |

