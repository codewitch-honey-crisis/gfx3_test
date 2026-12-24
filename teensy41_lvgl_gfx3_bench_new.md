## teensy41@600MHz-ram2

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 30 | 24 | 1.30x | 1.50x |
| strips | 14 | 12 | 1.15x | 1.48x |
| corner | 10 | 9 | 1.34x | 1.39x |
| middle | 12 | 11 | 1.14x | 1.70x |
| scroll | 4 | 4 | 0.40x | 1.26x |
| screen | 14 | 12 | 1.03x | 1.30x |
| scroll-screen | 4 | 4 | 0.42x | 1.16x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 9585 ns | 8146 ns | 8144 ns | 1.18x | 1.18x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 4x4 (per-call cost) | 3743 ns | 968 ns | 967 ns | 3.87x | 3.87x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 100x40 50% | 29.5 us | 22.8 us | 22.8 us | 1.29x | 1.29x | 176 B | 0 B | 0 B | 567 B | 55 B |
| rrect 100x40 r8 | 33.7 us | 25.5 us | 25.5 us | 1.32x | 1.32x | 276 B | 0 B | 0 B | 567 B | 1739 B |
| rrect 100x40 r8 50% | 85.2 us | 33.5 us | 33.5 us | 2.54x | 2.54x | 276 B | 0 B | 0 B | 671 B | 1739 B |
| pill 50x24 | 40.9 us | 26.9 us | 26.4 us | 1.52x | 1.55x | 228 B | 780 B | 780 B | 567 B | 1075 B |
| circle r8 | 24.9 us | 16.2 us | 16.2 us | 1.53x | 1.53x | 192 B | 0 B | 0 B | 567 B | 1699 B |
| circle r20 | 62.5 us | 41.9 us | 41.2 us | 1.49x | 1.52x | 216 B | 1848 B | 1848 B | 567 B | 1035 B |
| border 100x40 r8 w2 | 65.7 us | 27.5 us | 27.5 us | 2.39x | 2.39x | 236 B | 0 B | 0 B | 639 B | 2131 B |
| ring r20 w3 | 73.4 us | 48.6 us | 48.1 us | 1.51x | 1.53x | 176 B | 1848 B | 1848 B | 607 B | 1235 B |
| line level 200 w1 | 4029 ns | 910 ns | 908 ns | 4.43x | 4.43x | 164 B | 0 B | 0 B | 807 B | 31 B |
| line 100x30 w1 | 94.1 us | 54.4 us | 54.4 us | 1.73x | 1.73x | 268 B | 0 B | 0 B | 807 B | 1267 B |
| line 100x30 w3 | 107.9 us | 69.5 us | 69.5 us | 1.55x | 1.55x | 272 B | 0 B | 0 B | 807 B | 1267 B |
| line 100x30 w3 round | 117.0 us | 60.0 us | 60.0 us | 1.95x | 1.95x | 272 B | 0 B | 0 B | 1047 B | 1267 B |
| line 20x6 w3 round | 45.9 us | 18.0 us | 18.0 us | 2.55x | 2.56x | 192 B | 0 B | 0 B | 1047 B | 1267 B |
| line level 200 w2 dashed 8 4 | 9988 ns | 15.2 us | 15.2 us | 0.66x | 0.66x | 364 B | 0 B | 0 B | 807 B | 1155 B |
| polyline 21pt w2 round | 822.7 us | 239.8 us | 238.2 us | 3.43x | 3.45x | 356 B | 0 B | 3732 B | 1151 B | 1243 B |
| triangle 40x36 | 76.6 us | 53.8 us | 53.2 us | 1.42x | 1.44x | 240 B | 512 B | 512 B | 703 B | 587 B |
| arc 270deg r20 w4 | 103.0 us | 125.9 us | 106.9 us | 0.82x | 0.96x | 192 B | 1488 B | 1488 B | 951 B | 1027 B |
| arc 270deg r20 w4 round | 109.2 us | 137.5 us | 114.1 us | 0.79x | 0.96x | 208 B | 1760 B | 1760 B | 951 B | 1131 B |
| rrect 100x40 r8 vertical gradient | 54.0 us | 48.4 us | 48.4 us | 1.12x | 1.12x | 448 B | 0 B | 0 B | 607 B | 2571 B |
| rrect 100x40 r8 horizontal gradient | 143.3 us | 91.1 us | 91.1 us | 1.57x | 1.57x | 688 B | 0 B | 0 B | 607 B | 2571 B |
| shadow of 100x24 r8 width 12 | 212.1 us | 237.3 us | 236.8 us | 0.89x | 0.90x | 1064 B | 1024 B | 1024 B | 623 B | 1051 B |
| image rgb565 64x40 | 11.7 us | 5800 ns | 5799 ns | 2.01x | 2.01x | 272 B | 0 B | 0 B | 1143 B | 223 B |
| image argb8888 64x40 | 95.8 us | 101.3 us | 101.3 us | 0.95x | 0.95x | 272 B | 0 B | 0 B | 1143 B | 159 B |
| image rgb565 32x32 turned 30deg | 246.0 us | 524.5 us | 523.9 us | 0.47x | 0.47x | 2724 B | 512 B | 512 B | 1623 B | 1559 B |
| label 14 chars 8bpp | 79.2 us | 122.1 us | 60.6 us | 0.65x | 1.31x | 488 B | 0 B | 4659 B | 1015 B | 1059 B |
| label 14 chars (LVGL 4bpp) | 97.4 us | 122.1 us | 60.6 us | 0.80x | 1.61x | 488 B | 0 B | 4659 B | 1015 B | 1059 B |
| label 14 chars (gfx3 vector font) | 79.2 us | 670.8 us | 66.4 us | 0.12x | 1.19x | 488 B | 1536 B | 6168 B | 1015 B | 2059 B |
| button: shadow gradient border label | 389.1 us | 378.8 us | 338.4 us | 1.03x | 1.15x | 1588 B | 1024 B | 5123 B | 1215 B | 2583 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 45.4 us | 35.8 us | 35.8 us | 1.27x | 1.27x | 176 B | 0 B | 0 B | 583 B | 119 B |
| rrect 200x150 r16 | 140.0 us | 98.7 us | 96.2 us | 1.42x | 1.46x | 696 B | 1292 B | 1292 B | 615 B | 1091 B |
| rrect 200x150 r16 50% | 423.6 us | 167.5 us | 164.9 us | 2.53x | 2.57x | 376 B | 1292 B | 1292 B | 583 B | 1091 B |
| border 200x150 r16 w2 | 214.4 us | 98.9 us | 96.2 us | 2.17x | 2.23x | 656 B | 1292 B | 1292 B | 671 B | 1483 B |
| rrect 200x150 r16 vertical gradient | 333.9 us | 192.1 us | 189.3 us | 1.74x | 1.76x | 992 B | 1292 B | 1292 B | 623 B | 1923 B |
| shadow of 200x150 r16 width 24 | 1.98 ms | 1.00 ms | 996.3 us | 1.98x | 1.99x | 3576 B | 1344 B | 1344 B | 743 B | 1127 B |
| circle r70 | 345.2 us | 317.7 us | 295.8 us | 1.09x | 1.17x | 1776 B | 1240 B | 1240 B | 703 B | 835 B |
| arc 270deg r70 w12 round | 456.8 us | 536.4 us | 434.0 us | 0.85x | 1.05x | 1348 B | 1788 B | 1452 B | 999 B | 1147 B |
| line 200x150 w3 | 436.4 us | 252.2 us | 252.2 us | 1.73x | 1.73x | 372 B | 0 B | 0 B | 927 B | 1283 B |
| polyline 101pt w3 round | 4.09 ms | 1.64 ms | 1.64 ms | 2.49x | 2.49x | 984 B | 0 B | 0 B | 1211 B | 1327 B |
| image rgb565 64x40 at 3x | 2.42 ms | 3.29 ms | 3.29 ms | 0.74x | 0.74x | 2552 B | 0 B | 0 B | 1727 B | 1551 B |
| label 6 lines 8bpp | 941.1 us | 1.75 ms | 792.9 us | 0.54x | 1.19x | 520 B | 0 B | 8782 B | 1031 B | 1075 B |
| label 6 lines (gfx3 vector font) | 941.1 us | 7.45 ms | 1.06 ms | 0.13x | 0.89x | 520 B | 1536 B | 10.0 KB | 1031 B | 2075 B |
| card: shadow fill border text bar | 3.47 ms | 3.26 ms | 2.11 ms | 1.06x | 1.65x | 4576 B | 1344 B | 10126 B | 1231 B | 1707 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 6072 ns | 4367 ns | 4367 ns | 1.39x | 1.39x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 32.4 us | 32.2 us | 31.7 us | 1.01x | 1.02x | 212 B | 1292 B | 1292 B | 567 B | 1103 B |
| rrect 200x150 r16 50% | 50.0 us | 35.0 us | 34.5 us | 1.43x | 1.45x | 212 B | 1292 B | 1292 B | 567 B | 1075 B |
| border 200x150 r16 w2 | 37.7 us | 39.2 us | 38.6 us | 0.96x | 0.98x | 172 B | 1292 B | 1292 B | 607 B | 1467 B |
| rrect 200x150 r16 vertical gradient | 68.9 us | 51.4 us | 50.9 us | 1.34x | 1.35x | 828 B | 1292 B | 1292 B | 607 B | 2011 B |
| shadow of 200x150 r16 width 24 | 358.1 us | 306.3 us | 305.2 us | 1.17x | 1.17x | 3576 B | 1344 B | 1344 B | 623 B | 1051 B |
| line 200x150 w3 | 83.4 us | 51.3 us | 51.3 us | 1.63x | 1.63x | 204 B | 0 B | 0 B | 911 B | 1267 B |
| polyline 101pt w3 round | 268.7 us | 77.1 us | 77.1 us | 3.49x | 3.49x | 984 B | 0 B | 0 B | 1191 B | 1283 B |
| image rgb565 64x40 at 3x | 114.7 us | 100.2 us | 100.1 us | 1.14x | 1.15x | 2192 B | 0 B | 0 B | 1623 B | 1471 B |
| card: shadow fill border text bar | 562.8 us | 577.6 us | 432.3 us | 0.97x | 1.30x | 4440 B | 1344 B | 5288 B | 1215 B | 1507 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 5062 ns | 2302 ns | 2302 ns | 2.20x | 2.20x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 6436 ns | 3275 ns | 3294 ns | 1.97x | 1.95x | 224 B | 0 B | 0 B | 567 B | 663 B |
| rrect 200x150 r16 50% | 21.4 us | 13.2 us | 13.2 us | 1.62x | 1.62x | 224 B | 0 B | 0 B | 567 B | 619 B |
| rrect 200x150 r16 vertical gradient | 59.0 us | 35.2 us | 35.2 us | 1.67x | 1.67x | 840 B | 0 B | 0 B | 607 B | 1571 B |
| circle r70 | 85.9 us | 67.7 us | 67.1 us | 1.27x | 1.28x | 224 B | 512 B | 512 B | 583 B | 819 B |
| arc 270deg r70 w12 round | 121.1 us | 149.1 us | 114.0 us | 0.81x | 1.06x | 344 B | 1024 B | 1024 B | 1055 B | 1131 B |
| line 200x150 w3 | 99.1 us | 65.4 us | 65.4 us | 1.52x | 1.52x | 212 B | 0 B | 0 B | 807 B | 1267 B |
| polyline 101pt w3 round | 489.7 us | 165.2 us | 165.2 us | 2.96x | 2.96x | 984 B | 0 B | 0 B | 1191 B | 1283 B |
| image rgb565 64x40 at 3x | 248.0 us | 357.9 us | 357.9 us | 0.69x | 0.69x | 2720 B | 0 B | 0 B | 1623 B | 1471 B |
| label 6 lines 8bpp | 153.1 us | 314.8 us | 86.5 us | 0.49x | 1.77x | 520 B | 0 B | 4523 B | 1015 B | 1059 B |
| label 6 lines (gfx3 vector font) | 153.1 us | 735.3 us | 71.6 us | 0.21x | 2.14x | 520 B | 1536 B | 6023 B | 1015 B | 1891 B |
| card: shadow fill border text bar | 539.4 us | 440.5 us | 171.2 us | 1.22x | 3.15x | 4440 B | 1344 B | 6648 B | 1215 B | 1099 B |

### scroll: A frame of a moving list, over a 320x240 screen in 5 strips of 48 rows: the drawing alone

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 1.54 ms | 2.43 ms | 1.18 ms | 0.63x | 1.31x | 2092 B | 0 B | 8101 B | 1087 B | 1207 B |
| settings list (gfx3 vector font) | 1.54 ms | 11.48 ms | 1.32 ms | 0.13x | 1.16x | 2092 B | 1536 B | 9654 B | 1191 B | 2063 B |
| cards | 2.02 ms | 2.14 ms | 1.53 ms | 0.94x | 1.32x | 2760 B | 672 B | 7897 B | 1431 B | 2243 B |
| cards (gfx3 vector font) | 2.02 ms | 6.43 ms | 1.59 ms | 0.31x | 1.27x | 2840 B | 1536 B | 9407 B | 1535 B | 2243 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 64.3 us | 64.0 us | 64.0 us | 1.00x | 1.00x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 115.0 us | 98.8 us | 98.2 us | 1.16x | 1.17x | 376 B | 1292 B | 1292 B | 567 B | 1075 B |
| rrect 200x150 r16 50% | 419.1 us | 187.4 us | 186.7 us | 2.24x | 2.24x | 376 B | 1292 B | 1292 B | 671 B | 1075 B |
| border 200x150 r16 w2 | 139.5 us | 50.6 us | 50.0 us | 2.76x | 2.79x | 336 B | 1292 B | 1292 B | 607 B | 1467 B |
| rrect 200x150 r16 vertical gradient | 207.0 us | 184.6 us | 183.7 us | 1.12x | 1.13x | 992 B | 1292 B | 1292 B | 607 B | 1907 B |
| shadow of 200x150 r16 width 24 | 1.06 ms | 916.8 us | 915.8 us | 1.16x | 1.16x | 3576 B | 1344 B | 1344 B | 727 B | 1051 B |
| circle r70 | 257.6 us | 287.7 us | 280.1 us | 0.90x | 0.92x | 316 B | 2056 B | 2056 B | 687 B | 819 B |
| arc 270deg r70 w12 round | 426.0 us | 390.1 us | 353.9 us | 1.09x | 1.20x | 436 B | 3132 B | 3132 B | 951 B | 1131 B |
| line 200x150 w3 | 411.3 us | 243.4 us | 243.4 us | 1.69x | 1.69x | 372 B | 0 B | 0 B | 911 B | 1267 B |
| polyline 101pt w3 round | 3.99 ms | 1.77 ms | 1.77 ms | 2.25x | 2.25x | 984 B | 0 B | 0 B | 1295 B | 1311 B |
| image rgb565 64x40 at 3x | 2.39 ms | 3.28 ms | 3.28 ms | 0.73x | 0.73x | 2552 B | 0 B | 0 B | 1623 B | 1535 B |
| label 6 lines 8bpp | 694.6 us | 1.22 ms | 629.3 us | 0.57x | 1.10x | 520 B | 0 B | 8782 B | 1119 B | 1127 B |
| label 6 lines (gfx3 vector font) | 694.6 us | 5.68 ms | 678.4 us | 0.12x | 1.02x | 520 B | 1536 B | 10.0 KB | 1015 B | 2059 B |
| card: shadow fill border text bar | 2.16 ms | 2.43 ms | 1.78 ms | 0.89x | 1.21x | 4440 B | 1344 B | 10126 B | 1215 B | 1691 B |

### scroll-screen: A frame of a moving list into a whole 320x240 bitmap

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| settings list | 1.52 ms | 2.43 ms | 1.31 ms | 0.63x | 1.16x | 4876 B | 0 B | 8101 B | 1071 B | 1191 B |
| settings list (gfx3 vector font) | 1.52 ms | 10.02 ms | 1.40 ms | 0.15x | 1.08x | 4876 B | 1536 B | 9654 B | 1175 B | 2031 B |
| cards | 2.08 ms | 2.34 ms | 1.72 ms | 0.89x | 1.21x | 5376 B | 672 B | 7897 B | 1519 B | 2227 B |
| cards (gfx3 vector font) | 2.08 ms | 5.90 ms | 1.78 ms | 0.35x | 1.17x | 5376 B | 1536 B | 9407 B | 1519 B | 2227 B |

