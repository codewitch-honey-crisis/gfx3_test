## esp32@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 22 | 1.55x | 1.72x |
| strips | 13 | 10 | 1.30x | 1.55x |
| corner | 10 | 9 | 1.32x | 1.41x |
| middle | 11 | 10 | 1.49x | 1.94x |
| screen | 13 | 10 | 1.39x | 1.51x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 32.4 us | 27.4 us | 27.4 us | 1.18x | 1.18x | 176 B | 0 B | 0 B | 727 B | 351 B |
| rect 4x4 (per-call cost) | 13.6 us | 3717 ns | 3717 ns | 3.67x | 3.67x | 176 B | 0 B | 0 B | 648 B | 199 B |
| rect 100x40 50% | 283.1 us | 92.6 us | 92.6 us | 3.06x | 3.06x | 176 B | 0 B | 0 B | 648 B | 211 B |
| rrect 100x40 r8 | 194.0 us | 407.0 us | 364.7 us | 0.48x | 0.53x | 276 B | 1044 B | 1044 B | 727 B | 1391 B |
| rrect 100x40 r8 50% | 682.7 us | 543.4 us | 474.8 us | 1.26x | 1.44x | 276 B | 1044 B | 1044 B | 927 B | 1187 B |
| pill 50x24 | 427.3 us | 299.9 us | 265.6 us | 1.42x | 1.61x | 228 B | 1024 B | 1024 B | 879 B | 796 B |
| circle r8 | 290.2 us | 184.3 us | 166.5 us | 1.58x | 1.74x | 192 B | 512 B | 512 B | 648 B | 827 B |
| circle r20 | 511.6 us | 410.8 us | 367.6 us | 1.25x | 1.39x | 216 B | 1068 B | 1068 B | 727 B | 959 B |
| border 100x40 r8 w2 | 563.2 us | 492.5 us | 430.6 us | 1.14x | 1.31x | 236 B | 1640 B | 1640 B | 696 B | 1387 B |
| ring r20 w3 | 647.9 us | 656.5 us | 578.1 us | 0.99x | 1.12x | 176 B | 1848 B | 1848 B | 975 B | 927 B |
| line level 200 w1 | 33.2 us | 3135 ns | 3135 ns | 10.59x | 10.59x | 164 B | 0 B | 0 B | 1111 B | 147 B |
| line 100x30 w1 | 754.5 us | 235.2 us | 222.5 us | 3.21x | 3.39x | 268 B | 0 B | 0 B | 1111 B | 1663 B |
| line 100x30 w3 | 811.9 us | 309.4 us | 299.9 us | 2.62x | 2.71x | 272 B | 0 B | 0 B | 1184 B | 1599 B |
| line 100x30 w3 round | 904.7 us | 268.0 us | 255.5 us | 3.38x | 3.54x | 272 B | 0 B | 0 B | 1351 B | 1599 B |
| line 20x6 w3 round | 420.8 us | 91.4 us | 82.0 us | 4.60x | 5.13x | 192 B | 0 B | 0 B | 1272 B | 1459 B |
| line level 200 w2 dashed 8 4 | 74.4 us | 75.2 us | 87.1 us | 0.99x | 0.85x | 364 B | 0 B | 0 B | 1111 B | 1315 B |
| polyline 21pt w2 round | 7.26 ms | 1.02 ms | 1.06 ms | 7.12x | 6.83x | 356 B | 0 B | 3732 B | 1471 B | 1536 B |
| triangle 40x36 | 545.6 us | 236.8 us | 224.8 us | 2.30x | 2.43x | 240 B | 512 B | 512 B | 728 B | 771 B |
| arc 270deg r20 w4 | 637.1 us | 727.7 us | 607.6 us | 0.88x | 1.05x | 192 B | 1488 B | 1488 B | 1311 B | 1359 B |
| arc 270deg r20 w4 round | 680.0 us | 857.7 us | 687.7 us | 0.79x | 0.99x | 208 B | 1760 B | 1760 B | 1135 B | 1391 B |
| rrect 100x40 r8 vertical gradient | 445.6 us | 652.6 us | 592.0 us | 0.68x | 0.75x | 448 B | 1044 B | 1044 B | 847 B | 1952 B |
| rrect 100x40 r8 horizontal gradient | 862.9 us | 823.5 us | 762.8 us | 1.05x | 1.13x | 688 B | 1044 B | 1044 B | 767 B | 2063 B |
| shadow of 100x24 r8 width 12 | 1.13 ms | 1.19 ms | 1.16 ms | 0.95x | 0.97x | 1064 B | 1024 B | 1024 B | 855 B | 1215 B |
| image rgb565 64x40 | 73.5 us | 38.8 us | 38.8 us | 1.90x | 1.90x | 272 B | 0 B | 0 B | 1343 B | 295 B |
| image argb8888 64x40 | 537.1 us | 455.0 us | 455.0 us | 1.18x | 1.18x | 272 B | 0 B | 0 B | 1535 B | 311 B |
| image rgb565 32x32 turned 30deg | 1.65 ms | 2.95 ms | 2.94 ms | 0.56x | 0.56x | 2724 B | 512 B | 512 B | 1967 B | 1967 B |
| label 14 chars 8bpp | 723.7 us | 701.4 us | 364.9 us | 1.03x | 1.98x | 492 B | 0 B | 4659 B | 1247 B | 1343 B |
| label 14 chars (LVGL 4bpp) | 795.1 us | 698.4 us | 364.9 us | 1.14x | 2.18x | 492 B | 0 B | 4659 B | 1280 B | 1299 B |
| button: shadow gradient border label | 3.03 ms | 3.70 ms | 3.20 ms | 0.82x | 0.94x | 1592 B | 1628 B | 6147 B | 1431 B | 2091 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 177.9 us | 143.8 us | 143.8 us | 1.24x | 1.24x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 820.4 us | 1.27 ms | 1.07 ms | 0.65x | 0.77x | 696 B | 1216 B | 1104 B | 927 B | 1215 B |
| rrect 200x150 r16 50% | 3.28 ms | 1.88 ms | 1.61 ms | 1.74x | 2.04x | 376 B | 1216 B | 1104 B | 848 B | 1108 B |
| border 200x150 r16 w2 | 1.54 ms | 1.52 ms | 1.22 ms | 1.01x | 1.26x | 612 B | 1620 B | 2472 B | 935 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 1.85 ms | 2.37 ms | 2.06 ms | 0.78x | 0.90x | 992 B | 1216 B | 1104 B | 768 B | 2031 B |
| shadow of 200x150 r16 width 24 | 11.13 ms | 5.10 ms | 4.92 ms | 2.18x | 2.26x | 3576 B | 1344 B | 1344 B | 864 B | 1136 B |
| circle r70 | 2.38 ms | 1.47 ms | 1.39 ms | 1.62x | 1.71x | 1776 B | 1240 B | 1240 B | 903 B | 959 B |
| arc 270deg r70 w12 round | 2.78 ms | 3.16 ms | 2.49 ms | 0.88x | 1.12x | 1360 B | 1788 B | 1452 B | 1279 B | 1359 B |
| line 200x150 w3 | 2.98 ms | 1.03 ms | 1.01 ms | 2.89x | 2.94x | 372 B | 0 B | 0 B | 1263 B | 1471 B |
| polyline 101pt w3 round | 35.40 ms | 6.84 ms | 6.82 ms | 5.17x | 5.19x | 984 B | 0 B | 0 B | 1519 B | 1503 B |
| image rgb565 64x40 at 3x | 17.57 ms | 20.66 ms | 20.60 ms | 0.85x | 0.85x | 2552 B | 0 B | 0 B | 1967 B | 1823 B |
| label 6 lines 8bpp | 6.68 ms | 9.23 ms | 4.14 ms | 0.72x | 1.61x | 524 B | 0 B | 8782 B | 1407 B | 1439 B |
| card: shadow fill border text bar | 22.96 ms | 22.64 ms | 15.39 ms | 1.01x | 1.49x | 4588 B | 1620 B | 11.2 KB | 1615 B | 1471 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 24.6 us | 19.0 us | 19.0 us | 1.29x | 1.29x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 164.3 us | 343.5 us | 325.3 us | 0.48x | 0.50x | 212 B | 512 B | 512 B | 648 B | 1215 B |
| rrect 200x150 r16 50% | 430.2 us | 427.3 us | 373.6 us | 1.01x | 1.15x | 212 B | 512 B | 512 B | 927 B | 1108 B |
| border 200x150 r16 w2 | 363.1 us | 377.9 us | 353.6 us | 0.96x | 1.03x | 172 B | 512 B | 512 B | 863 B | 1308 B |
| rrect 200x150 r16 vertical gradient | 518.5 us | 505.3 us | 478.2 us | 1.03x | 1.08x | 828 B | 512 B | 512 B | 759 B | 2031 B |
| shadow of 200x150 r16 width 24 | 2.07 ms | 1.64 ms | 1.60 ms | 1.27x | 1.29x | 3576 B | 1344 B | 1344 B | 911 B | 1203 B |
| line 200x150 w3 | 548.2 us | 211.5 us | 205.1 us | 2.59x | 2.67x | 204 B | 0 B | 0 B | 1311 B | 1459 B |
| polyline 101pt w3 round | 2.23 ms | 306.6 us | 303.3 us | 7.27x | 7.35x | 984 B | 0 B | 0 B | 1319 B | 1491 B |
| image rgb565 64x40 at 3x | 827.5 us | 624.3 us | 609.4 us | 1.33x | 1.36x | 2192 B | 0 B | 0 B | 1807 B | 1607 B |
| card: shadow fill border text bar | 3.56 ms | 4.27 ms | 3.38 ms | 0.83x | 1.05x | 4444 B | 1344 B | 5288 B | 1336 B | 1419 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 18.0 us | 8697 ns | 8697 ns | 2.07x | 2.07x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 24.4 us | 29.8 us | 23.4 us | 0.82x | 1.04x | 224 B | 0 B | 0 B | 727 B | 607 B |
| rrect 200x150 r16 50% | 193.4 us | 81.4 us | 78.1 us | 2.38x | 2.48x | 224 B | 0 B | 0 B | 727 B | 579 B |
| rrect 200x150 r16 vertical gradient | 249.5 us | 181.0 us | 160.3 us | 1.38x | 1.56x | 840 B | 0 B | 0 B | 759 B | 1423 B |
| circle r70 | 420.6 us | 283.4 us | 271.4 us | 1.48x | 1.55x | 224 B | 512 B | 512 B | 743 B | 748 B |
| arc 270deg r70 w12 round | 739.9 us | 862.0 us | 615.1 us | 0.86x | 1.20x | 344 B | 1024 B | 1024 B | 1279 B | 1359 B |
| line 200x150 w3 | 657.2 us | 268.8 us | 262.4 us | 2.45x | 2.50x | 212 B | 0 B | 0 B | 1167 B | 1471 B |
| polyline 101pt w3 round | 4.27 ms | 647.1 us | 643.7 us | 6.60x | 6.64x | 984 B | 0 B | 0 B | 1471 B | 1412 B |
| image rgb565 64x40 at 3x | 1.82 ms | 2.17 ms | 2.15 ms | 0.84x | 0.85x | 2720 B | 0 B | 0 B | 1807 B | 1743 B |
| label 6 lines 8bpp | 1.04 ms | 1.72 ms | 507.4 us | 0.60x | 2.04x | 524 B | 0 B | 4523 B | 1407 B | 1439 B |
| card: shadow fill border text bar | 3.54 ms | 2.64 ms | 1.10 ms | 1.34x | 3.21x | 4444 B | 1344 B | 6648 B | 1415 B | 1471 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4.73 ms | 4.77 ms | 4.76 ms | 0.99x | 0.99x | 176 B | 0 B | 0 B | 927 B | 383 B |
| rrect 200x150 r16 | 5.19 ms | 5.23 ms | 5.19 ms | 0.99x | 1.00x | 376 B | 1648 B | 1648 B | 927 B | 1423 B |
| rrect 200x150 r16 50% | 7.58 ms | 5.69 ms | 5.62 ms | 1.33x | 1.35x | 376 B | 1648 B | 1648 B | 927 B | 1343 B |
| border 200x150 r16 w2 | 1.38 ms | 811.7 us | 747.3 us | 1.70x | 1.85x | 336 B | 2436 B | 2436 B | 975 B | 1308 B |
| rrect 200x150 r16 vertical gradient | 5.76 ms | 5.95 ms | 5.89 ms | 0.97x | 0.98x | 992 B | 1648 B | 1648 B | 959 B | 2223 B |
| shadow of 200x150 r16 width 24 | 7.99 ms | 4.50 ms | 4.46 ms | 1.78x | 1.79x | 3576 B | 1344 B | 1344 B | 991 B | 1343 B |
| circle r70 | 3.11 ms | 2.20 ms | 2.15 ms | 1.42x | 1.45x | 316 B | 2056 B | 2056 B | 943 B | 975 B |
| arc 270deg r70 w12 round | 2.79 ms | 2.08 ms | 1.85 ms | 1.34x | 1.51x | 436 B | 3132 B | 3132 B | 1327 B | 1359 B |
| line 200x150 w3 | 3.04 ms | 1.23 ms | 1.22 ms | 2.47x | 2.49x | 372 B | 0 B | 0 B | 1311 B | 1599 B |
| polyline 101pt w3 round | 35.30 ms | 7.57 ms | 7.57 ms | 4.66x | 4.66x | 984 B | 0 B | 0 B | 1519 B | 1631 B |
| image rgb565 64x40 at 3x | 19.66 ms | 23.49 ms | 23.47 ms | 0.84x | 0.84x | 2552 B | 0 B | 0 B | 1967 B | 1823 B |
| label 6 lines 8bpp | 5.60 ms | 6.17 ms | 3.24 ms | 0.91x | 1.73x | 524 B | 0 B | 8782 B | 1407 B | 1439 B |
| card: shadow fill border text bar | 22.46 ms | 20.37 ms | 16.93 ms | 1.10x | 1.33x | 4444 B | 2436 B | 11.2 KB | 1615 B | 1503 B |

