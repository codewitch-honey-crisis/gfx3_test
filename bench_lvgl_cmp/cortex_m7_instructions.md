## cortex-m7-instructions

Instructions per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 30 | 23 | 1.07x | 1.23x |
| strips | 14 | 9 | 1.04x | 1.33x |
| corner | 10 | 8 | 1.18x | 1.21x |
| middle | 12 | 10 | 1.01x | 1.49x |
| scroll | 4 | 3 | 0.33x | 0.99x |
| screen | 14 | 8 | 0.95x | 1.19x |
| scroll-screen | 4 | 2 | 0.34x | 0.98x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 4.9 k | 4.4 k | 4.4 k | 1.12x | 1.12x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rect 4x4 (per-call cost) | 1.6 k | 0.7 k | 0.7 k | 2.44x | 2.44x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rect 100x40 50% | 31.1 k | 16.8 k | 16.8 k | 1.85x | 1.85x | 176 B | 0 B | 0 B | 527 B | 91 B |
| rrect 100x40 r8 | 16.7 k | 14.5 k | 14.5 k | 1.15x | 1.15x | 276 B | 0 B | 0 B | 527 B | 1643 B |
| rrect 100x40 r8 50% | 55.6 k | 22.1 k | 22.0 k | 2.52x | 2.52x | 276 B | 0 B | 0 B | 527 B | 1651 B |
| pill 50x24 | 18.0 k | 15.5 k | 15.3 k | 1.16x | 1.18x | 228 B | 780 B | 780 B | 527 B | 1131 B |
| circle r8 | 11.6 k | 10.0 k | 9.9 k | 1.16x | 1.17x | 192 B | 0 B | 0 B | 527 B | 1595 B |
| circle r20 | 27.3 k | 24.1 k | 23.9 k | 1.13x | 1.14x | 216 B | 1848 B | 1848 B | 527 B | 1083 B |
| border 100x40 r8 w2 | 29.1 k | 17.1 k | 17.1 k | 1.70x | 1.70x | 236 B | 0 B | 0 B | 583 B | 1987 B |
| ring r20 w3 | 31.6 k | 31.1 k | 30.9 k | 1.02x | 1.02x | 176 B | 1848 B | 1848 B | 583 B | 1291 B |
| line level 200 w1 | 1.8 k | 0.6 k | 0.6 k | 3.12x | 3.12x | 164 B | 0 B | 0 B | 783 B | 23 B |
| line 100x30 w1 | 46.8 k | 34.4 k | 34.4 k | 1.36x | 1.36x | 276 B | 0 B | 0 B | 783 B | 1267 B |
| line 100x30 w3 | 52.9 k | 46.4 k | 46.4 k | 1.14x | 1.14x | 276 B | 0 B | 0 B | 783 B | 1267 B |
| line 100x30 w3 round | 56.9 k | 39.0 k | 39.0 k | 1.46x | 1.46x | 276 B | 0 B | 0 B | 1015 B | 1267 B |
| line 20x6 w3 round | 21.4 k | 11.3 k | 11.3 k | 1.89x | 1.89x | 192 B | 0 B | 0 B | 1015 B | 1267 B |
| line level 200 w2 dashed 8 4 | 6.1 k | 10.3 k | 10.3 k | 0.59x | 0.59x | 364 B | 0 B | 0 B | 783 B | 1251 B |
| polyline 21pt w2 round | 369.3 k | 164.1 k | 157.1 k | 2.25x | 2.35x | 352 B | 0 B | 3732 B | 1119 B | 1243 B |
| triangle 40x36 | 33.8 k | 31.0 k | 30.8 k | 1.09x | 1.10x | 240 B | 512 B | 512 B | 671 B | 571 B |
| arc 270deg r20 w4 | 45.1 k | 74.3 k | 64.9 k | 0.61x | 0.70x | 192 B | 1488 B | 1488 B | 919 B | 1047 B |
| arc 270deg r20 w4 round | 48.3 k | 81.4 k | 69.5 k | 0.59x | 0.70x | 208 B | 1760 B | 1760 B | 919 B | 1147 B |
| rrect 100x40 r8 vertical gradient | 27.2 k | 25.2 k | 25.2 k | 1.08x | 1.08x | 448 B | 0 B | 0 B | 567 B | 2443 B |
| rrect 100x40 r8 horizontal gradient | 90.0 k | 53.8 k | 53.8 k | 1.67x | 1.67x | 688 B | 0 B | 0 B | 571 B | 2443 B |
| shadow of 100x24 r8 width 12 | 134.5 k | 151.7 k | 151.5 k | 0.89x | 0.89x | 1076 B | 1024 B | 1024 B | 591 B | 1067 B |
| image rgb565 64x40 | 6.8 k | 4.9 k | 4.9 k | 1.40x | 1.40x | 272 B | 0 B | 0 B | 1123 B | 207 B |
| image argb8888 64x40 | 69.8 k | 81.3 k | 81.3 k | 0.86x | 0.86x | 272 B | 0 B | 0 B | 1123 B | 135 B |
| image rgb565 32x32 turned 30deg | 169.3 k | 344.8 k | 344.6 k | 0.49x | 0.49x | 2724 B | 512 B | 512 B | 1591 B | 1487 B |
| label 14 chars 8bpp | 37.0 k | 71.3 k | 37.0 k | 0.52x | 1.00x | 488 B | 0 B | 4659 B | 983 B | 1027 B |
| label 14 chars (LVGL 4bpp) | 49.8 k | 71.3 k | 37.0 k | 0.70x | 1.35x | 488 B | 0 B | 4659 B | 983 B | 1027 B |
| label 14 chars (gfx3 vector font) | 37.0 k | 421.0 k | 40.7 k | 0.09x | 0.91x | 488 B | 1536 B | 6168 B | 983 B | 2047 B |
| button: shadow gradient border label | 218.3 k | 233.7 k | 211.2 k | 0.93x | 1.03x | 1576 B | 1024 B | 5123 B | 1167 B | 2451 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 28.7 k | 25.4 k | 25.4 k | 1.13x | 1.13x | 176 B | 0 B | 0 B | 543 B | 103 B |
| rrect 200x150 r16 | 78.6 k | 59.9 k | 58.8 k | 1.31x | 1.34x | 704 B | 1292 B | 1292 B | 575 B | 1147 B |
| rrect 200x150 r16 50% | 326.1 k | 114.2 k | 113.2 k | 2.86x | 2.88x | 376 B | 1292 B | 1292 B | 543 B | 1155 B |
| border 200x150 r16 w2 | 100.3 k | 61.7 k | 60.6 k | 1.63x | 1.65x | 612 B | 1292 B | 1292 B | 631 B | 1491 B |
| rrect 200x150 r16 vertical gradient | 182.0 k | 105.9 k | 104.9 k | 1.72x | 1.74x | 992 B | 1292 B | 1292 B | 583 B | 1947 B |
| shadow of 200x150 r16 width 24 | 1449.7 k | 658.0 k | 655.9 k | 2.20x | 2.21x | 3576 B | 1344 B | 1344 B | 607 B | 1083 B |
| circle r70 | 172.9 k | 183.5 k | 173.1 k | 0.94x | 1.00x | 1788 B | 1240 B | 1240 B | 599 B | 811 B |
| arc 270deg r70 w12 round | 215.2 k | 307.5 k | 258.0 k | 0.70x | 0.83x | 1324 B | 1788 B | 1452 B | 967 B | 1163 B |
| line 200x150 w3 | 227.4 k | 153.5 k | 153.5 k | 1.48x | 1.48x | 372 B | 0 B | 0 B | 799 B | 1283 B |
| polyline 101pt w3 round | 1834.3 k | 1066.7 k | 1066.7 k | 1.72x | 1.72x | 984 B | 0 B | 0 B | 1167 B | 1291 B |
| image rgb565 64x40 at 3x | 1978.5 k | 2318.5 k | 2318.4 k | 0.85x | 0.85x | 2552 B | 0 B | 0 B | 1607 B | 1375 B |
| label 6 lines 8bpp | 442.2 k | 1019.5 k | 490.3 k | 0.43x | 0.90x | 520 B | 0 B | 8782 B | 999 B | 1043 B |
| label 6 lines (gfx3 vector font) | 442.2 k | 4573.3 k | 624.3 k | 0.10x | 0.71x | 520 B | 1536 B | 10.0 KB | 999 B | 2063 B |
| card: shadow fill border text bar | 2155.6 k | 1976.1 k | 1340.0 k | 1.09x | 1.61x | 4544 B | 1344 B | 10126 B | 1191 B | 1615 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 3.3 k | 2.8 k | 2.8 k | 1.20x | 1.20x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rrect 200x150 r16 | 14.6 k | 18.6 k | 18.4 k | 0.79x | 0.80x | 212 B | 1292 B | 1292 B | 527 B | 1131 B |
| rrect 200x150 r16 50% | 27.0 k | 21.3 k | 21.1 k | 1.27x | 1.28x | 212 B | 1292 B | 1292 B | 527 B | 1139 B |
| border 200x150 r16 w2 | 16.7 k | 23.5 k | 23.3 k | 0.71x | 0.72x | 172 B | 1292 B | 1292 B | 583 B | 1475 B |
| rrect 200x150 r16 vertical gradient | 34.1 k | 27.8 k | 27.6 k | 1.23x | 1.24x | 828 B | 1292 B | 1292 B | 567 B | 2035 B |
| shadow of 200x150 r16 width 24 | 267.3 k | 210.3 k | 209.9 k | 1.27x | 1.27x | 3576 B | 1344 B | 1344 B | 591 B | 1067 B |
| line 200x150 w3 | 38.1 k | 31.1 k | 31.1 k | 1.23x | 1.23x | 204 B | 0 B | 0 B | 783 B | 1267 B |
| polyline 101pt w3 round | 123.7 k | 47.6 k | 47.6 k | 2.60x | 2.60x | 984 B | 0 B | 0 B | 1151 B | 1275 B |
| image rgb565 64x40 at 3x | 83.0 k | 66.8 k | 66.7 k | 1.24x | 1.24x | 2192 B | 0 B | 0 B | 1591 B | 1359 B |
| card: shadow fill border text bar | 364.5 k | 365.8 k | 288.1 k | 1.00x | 1.27x | 4440 B | 1344 B | 5288 B | 1175 B | 1515 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 2.6 k | 1.8 k | 1.8 k | 1.50x | 1.50x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rrect 200x150 r16 | 3.4 k | 2.3 k | 2.3 k | 1.49x | 1.50x | 224 B | 0 B | 0 B | 527 B | 515 B |
| rrect 200x150 r16 50% | 20.4 k | 9.2 k | 9.2 k | 2.22x | 2.22x | 224 B | 0 B | 0 B | 527 B | 491 B |
| rrect 200x150 r16 vertical gradient | 31.3 k | 19.6 k | 19.6 k | 1.60x | 1.60x | 840 B | 0 B | 0 B | 567 B | 1435 B |
| circle r70 | 39.0 k | 35.6 k | 35.4 k | 1.10x | 1.10x | 224 B | 512 B | 512 B | 543 B | 795 B |
| arc 270deg r70 w12 round | 54.4 k | 80.3 k | 63.1 k | 0.68x | 0.86x | 352 B | 1024 B | 1024 B | 919 B | 1147 B |
| line 200x150 w3 | 45.6 k | 40.2 k | 40.2 k | 1.13x | 1.13x | 212 B | 0 B | 0 B | 783 B | 1267 B |
| polyline 101pt w3 round | 220.7 k | 103.0 k | 103.0 k | 2.14x | 2.14x | 984 B | 0 B | 0 B | 1151 B | 1275 B |
| image rgb565 64x40 at 3x | 200.5 k | 244.0 k | 243.9 k | 0.82x | 0.82x | 2720 B | 0 B | 0 B | 1591 B | 1359 B |
| label 6 lines 8bpp | 74.0 k | 179.1 k | 55.6 k | 0.41x | 1.33x | 520 B | 0 B | 4523 B | 983 B | 1027 B |
| label 6 lines (gfx3 vector font) | 74.0 k | 446.9 k | 43.8 k | 0.17x | 1.69x | 520 B | 1536 B | 6023 B | 983 B | 1879 B |
| card: shadow fill border text bar | 351.6 k | 251.1 k | 103.3 k | 1.40x | 3.40x | 4440 B | 1344 B | 6648 B | 1175 B | 1067 B |

### scroll: A frame of a moving list, over a 320x240 screen in 5 strips of 48 rows: the drawing alone

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 698.8 k | 1349.9 k | 694.2 k | 0.52x | 1.01x | 2092 B | 0 B | 8101 B | 1055 B | 1107 B |
| settings list (gfx3 vector font) | 698.8 k | 6883.6 k | 791.7 k | 0.10x | 0.88x | 2092 B | 1536 B | 9654 B | 1055 B | 1959 B |
| cards | 1056.8 k | 1303.1 k | 990.2 k | 0.81x | 1.07x | 2764 B | 672 B | 7897 B | 1427 B | 2099 B |
| cards (gfx3 vector font) | 1056.8 k | 3898.6 k | 1044.4 k | 0.27x | 1.01x | 2844 B | 1536 B | 9407 B | 1427 B | 2099 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 22.3 k | 22.9 k | 22.9 k | 0.97x | 0.97x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rrect 200x150 r16 | 53.7 k | 41.2 k | 41.0 k | 1.30x | 1.31x | 376 B | 1292 B | 1292 B | 527 B | 1131 B |
| rrect 200x150 r16 50% | 300.6 k | 95.6 k | 95.4 k | 3.14x | 3.15x | 376 B | 1292 B | 1292 B | 527 B | 1139 B |
| border 200x150 r16 w2 | 64.2 k | 32.8 k | 32.6 k | 1.96x | 1.97x | 336 B | 1292 B | 1292 B | 583 B | 1475 B |
| rrect 200x150 r16 vertical gradient | 99.8 k | 82.0 k | 81.8 k | 1.22x | 1.22x | 992 B | 1292 B | 1292 B | 567 B | 1931 B |
| shadow of 200x150 r16 width 24 | 654.2 k | 595.5 k | 595.1 k | 1.10x | 1.10x | 3576 B | 1344 B | 1344 B | 591 B | 1067 B |
| circle r70 | 129.8 k | 166.6 k | 162.5 k | 0.78x | 0.80x | 316 B | 2056 B | 2056 B | 543 B | 795 B |
| arc 270deg r70 w12 round | 200.4 k | 234.0 k | 215.7 k | 0.86x | 0.93x | 436 B | 3132 B | 3132 B | 919 B | 1147 B |
| line 200x150 w3 | 216.3 k | 148.7 k | 148.7 k | 1.45x | 1.45x | 372 B | 0 B | 0 B | 783 B | 1267 B |
| polyline 101pt w3 round | 1762.4 k | 1149.9 k | 1149.9 k | 1.53x | 1.53x | 984 B | 0 B | 0 B | 1151 B | 1275 B |
| image rgb565 64x40 at 3x | 1964.6 k | 2312.6 k | 2312.5 k | 0.85x | 0.85x | 2552 B | 0 B | 0 B | 1591 B | 1359 B |
| label 6 lines 8bpp | 325.3 k | 680.7 k | 366.7 k | 0.48x | 0.89x | 520 B | 0 B | 8782 B | 983 B | 1027 B |
| label 6 lines (gfx3 vector font) | 325.3 k | 3546.7 k | 398.2 k | 0.09x | 0.82x | 520 B | 1536 B | 10.0 KB | 983 B | 2047 B |
| card: shadow fill border text bar | 1148.5 k | 1379.7 k | 1064.9 k | 0.83x | 1.08x | 4484 B | 1344 B | 10126 B | 1175 B | 1599 B |

### scroll-screen: A frame of a moving list into a whole 320x240 bitmap

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 622.3 k | 1199.0 k | 638.4 k | 0.52x | 0.97x | 4864 B | 0 B | 8101 B | 1039 B | 1091 B |
| settings list (gfx3 vector font) | 622.3 k | 5897.5 k | 704.1 k | 0.11x | 0.88x | 4864 B | 1536 B | 9654 B | 1039 B | 1943 B |
| cards | 950.2 k | 1146.4 k | 890.2 k | 0.83x | 1.07x | 5376 B | 672 B | 7897 B | 1411 B | 2083 B |
| cards (gfx3 vector font) | 950.2 k | 3338.3 k | 933.3 k | 0.28x | 1.02x | 5376 B | 1536 B | 9407 B | 1411 B | 2083 B |
