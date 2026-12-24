## esp32s3@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 21 | 1.18x | 1.27x |
| strips | 13 | 10 | 1.14x | 1.33x |
| corner | 10 | 6 | 1.01x | 1.08x |
| middle | 11 | 9 | 1.18x | 1.46x |
| screen | 13 | 7 | 1.01x | 1.10x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 28.3 us | 23.4 us | 23.4 us | 1.21x | 1.21x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rect 4x4 (per-call cost) | 10.7 us | 2896 ns | 2896 ns | 3.69x | 3.69x | 176 B | 0 B | 0 B | 648 B | 219 B |
| rect 100x40 50% | 194.1 us | 84.9 us | 84.9 us | 2.29x | 2.29x | 176 B | 0 B | 0 B | 727 B | 271 B |
| rrect 100x40 r8 | 100.6 us | 85.4 us | 85.2 us | 1.18x | 1.18x | 276 B | 0 B | 0 B | 648 B | 1775 B |
| rrect 100x40 r8 50% | 345.0 us | 117.7 us | 117.4 us | 2.93x | 2.94x | 276 B | 0 B | 0 B | 927 B | 1684 B |
| pill 50x24 | 109.7 us | 105.1 us | 91.3 us | 1.04x | 1.20x | 228 B | 780 B | 780 B | 727 B | 1091 B |
| circle r8 | 71.4 us | 60.9 us | 60.7 us | 1.17x | 1.18x | 192 B | 0 B | 0 B | 727 B | 1715 B |
| circle r20 | 164.8 us | 153.8 us | 141.0 us | 1.07x | 1.17x | 216 B | 1848 B | 1848 B | 727 B | 1043 B |
| border 100x40 r8 w2 | 182.6 us | 100.6 us | 108.9 us | 1.82x | 1.68x | 236 B | 0 B | 0 B | 775 B | 2179 B |
| ring r20 w3 | 187.2 us | 192.3 us | 179.5 us | 0.97x | 1.04x | 176 B | 1848 B | 1848 B | 775 B | 1235 B |
| line level 200 w1 | 11.7 us | 2715 ns | 2715 ns | 4.30x | 4.30x | 164 B | 0 B | 0 B | 1111 B | 163 B |
| line 100x30 w1 | 257.3 us | 174.6 us | 174.3 us | 1.47x | 1.48x | 268 B | 0 B | 0 B | 1111 B | 1412 B |
| line 100x30 w3 | 291.4 us | 230.7 us | 230.6 us | 1.26x | 1.26x | 272 B | 0 B | 0 B | 1263 B | 1412 B |
| line 100x30 w3 round | 319.0 us | 197.4 us | 197.1 us | 1.62x | 1.62x | 272 B | 0 B | 0 B | 1351 B | 1491 B |
| line 20x6 w3 round | 127.8 us | 60.9 us | 60.6 us | 2.10x | 2.11x | 192 B | 0 B | 0 B | 1351 B | 1412 B |
| line level 200 w2 dashed 8 4 | 34.2 us | 50.6 us | 50.3 us | 0.68x | 0.68x | 364 B | 0 B | 0 B | 1111 B | 1423 B |
| polyline 21pt w2 round | 2.22 ms | 788.0 us | 919.4 us | 2.81x | 2.41x | 356 B | 0 B | 3732 B | 1319 B | 1552 B |
| triangle 40x36 | 209.1 us | 186.3 us | 173.5 us | 1.12x | 1.21x | 240 B | 512 B | 512 B | 807 B | 787 B |
| arc 270deg r20 w4 | 263.0 us | 611.1 us | 555.5 us | 0.43x | 0.47x | 192 B | 1488 B | 1488 B | 1327 B | 1128 B |
| arc 270deg r20 w4 round | 282.7 us | 733.4 us | 622.7 us | 0.39x | 0.45x | 208 B | 1760 B | 1760 B | 1048 B | 1264 B |
| rrect 100x40 r8 vertical gradient | 181.3 us | 312.7 us | 309.6 us | 0.58x | 0.59x | 448 B | 0 B | 0 B | 680 B | 2591 B |
| rrect 100x40 r8 horizontal gradient | 446.6 us | 439.6 us | 410.3 us | 1.02x | 1.09x | 688 B | 0 B | 0 B | 767 B | 2512 B |
| shadow of 100x24 r8 width 12 | 747.3 us | 879.6 us | 863.8 us | 0.85x | 0.87x | 1064 B | 1024 B | 1024 B | 863 B | 1343 B |
| image rgb565 64x40 | 51.6 us | 25.5 us | 25.5 us | 2.02x | 2.02x | 272 B | 0 B | 0 B | 1264 B | 315 B |
| image argb8888 64x40 | 381.3 us | 384.2 us | 384.2 us | 0.99x | 0.99x | 272 B | 0 B | 0 B | 1343 B | 252 B |
| image rgb565 32x32 turned 30deg | 1.20 ms | 2.37 ms | 2.29 ms | 0.51x | 0.52x | 2724 B | 512 B | 512 B | 1771 B | 1808 B |
| label 14 chars 8bpp | 254.2 us | 449.5 us | 228.3 us | 0.57x | 1.11x | 492 B | 0 B | 4659 B | 1112 B | 1376 B |
| label 14 chars (LVGL 4bpp) | 334.6 us | 449.5 us | 228.3 us | 0.74x | 1.47x | 492 B | 0 B | 4659 B | 1128 B | 1331 B |
| button: shadow gradient border label | 2.00 ms | 2.57 ms | 2.35 ms | 0.78x | 0.85x | 1592 B | 1024 B | 5123 B | 1431 B | 2651 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 157.9 us | 128.2 us | 128.2 us | 1.23x | 1.23x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rrect 200x150 r16 | 454.2 us | 397.5 us | 333.3 us | 1.14x | 1.36x | 696 B | 1292 B | 1292 B | 991 B | 1103 B |
| rrect 200x150 r16 50% | 2.02 ms | 626.4 us | 553.0 us | 3.22x | 3.65x | 376 B | 1292 B | 1292 B | 927 B | 1091 B |
| border 200x150 r16 w2 | 617.4 us | 416.7 us | 361.3 us | 1.48x | 1.71x | 612 B | 1292 B | 1292 B | 935 B | 1507 B |
| rrect 200x150 r16 vertical gradient | 1.13 ms | 1.29 ms | 1.13 ms | 0.88x | 1.01x | 992 B | 1292 B | 1292 B | 831 B | 2111 B |
| shadow of 200x150 r16 width 24 | 7.57 ms | 3.83 ms | 3.63 ms | 1.97x | 2.08x | 3576 B | 1344 B | 1344 B | 912 B | 1407 B |
| circle r70 | 1.01 ms | 1.15 ms | 1.00 ms | 0.88x | 1.01x | 1776 B | 1240 B | 1240 B | 943 B | 915 B |
| arc 270deg r70 w12 round | 1.23 ms | 2.55 ms | 2.14 ms | 0.48x | 0.57x | 1360 B | 1788 B | 1452 B | 1255 B | 1343 B |
| line 200x150 w3 | 1.27 ms | 787.8 us | 786.9 us | 1.61x | 1.61x | 372 B | 0 B | 0 B | 1136 B | 1412 B |
| polyline 101pt w3 round | 10.86 ms | 5.30 ms | 5.30 ms | 2.05x | 2.05x | 984 B | 0 B | 0 B | 1567 B | 1647 B |
| image rgb565 64x40 at 3x | 12.48 ms | 14.91 ms | 14.90 ms | 0.84x | 0.84x | 2552 B | 0 B | 0 B | 1888 B | 1791 B |
| label 6 lines 8bpp | 2.83 ms | 6.58 ms | 3.04 ms | 0.43x | 0.93x | 524 B | 0 B | 8782 B | 1407 B | 1455 B |
| card: shadow fill border text bar | 14.24 ms | 16.08 ms | 11.39 ms | 0.89x | 1.25x | 4588 B | 1344 B | 10126 B | 1536 B | 1668 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 20.8 us | 15.5 us | 15.5 us | 1.34x | 1.34x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rrect 200x150 r16 | 90.8 us | 159.1 us | 145.2 us | 0.57x | 0.63x | 212 B | 512 B | 512 B | 927 B | 1263 B |
| rrect 200x150 r16 50% | 167.5 us | 160.5 us | 140.9 us | 1.04x | 1.19x | 212 B | 512 B | 512 B | 727 B | 1251 B |
| border 200x150 r16 w2 | 105.7 us | 192.3 us | 193.5 us | 0.55x | 0.55x | 172 B | 512 B | 512 B | 775 B | 1399 B |
| rrect 200x150 r16 vertical gradient | 223.7 us | 512.4 us | 446.2 us | 0.44x | 0.50x | 828 B | 512 B | 512 B | 759 B | 2079 B |
| shadow of 200x150 r16 width 24 | 1.37 ms | 1.19 ms | 1.14 ms | 1.15x | 1.20x | 3576 B | 1344 B | 1344 B | 863 B | 1264 B |
| line 200x150 w3 | 221.0 us | 160.1 us | 160.0 us | 1.38x | 1.38x | 204 B | 0 B | 0 B | 1111 B | 1491 B |
| polyline 101pt w3 round | 739.5 us | 233.0 us | 232.7 us | 3.17x | 3.18x | 984 B | 0 B | 0 B | 1319 B | 1523 B |
| image rgb565 64x40 at 3x | 649.8 us | 439.7 us | 436.3 us | 1.48x | 1.49x | 2192 B | 0 B | 0 B | 1771 B | 1791 B |
| card: shadow fill border text bar | 2.61 ms | 3.25 ms | 2.66 ms | 0.80x | 0.98x | 4444 B | 1344 B | 5288 B | 1336 B | 1352 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 15.2 us | 8031 ns | 8031 ns | 1.89x | 1.89x | 176 B | 0 B | 0 B | 727 B | 219 B |
| rrect 200x150 r16 | 20.1 us | 15.5 us | 15.2 us | 1.30x | 1.32x | 224 B | 0 B | 0 B | 727 B | 671 B |
| rrect 200x150 r16 50% | 125.7 us | 51.7 us | 51.4 us | 2.43x | 2.44x | 224 B | 0 B | 0 B | 927 B | 659 B |
| rrect 200x150 r16 vertical gradient | 185.7 us | 121.4 us | 121.2 us | 1.53x | 1.53x | 840 B | 0 B | 0 B | 680 B | 1487 B |
| circle r70 | 241.6 us | 220.1 us | 204.6 us | 1.10x | 1.18x | 224 B | 512 B | 512 B | 863 B | 915 B |
| arc 270deg r70 w12 round | 328.1 us | 708.4 us | 589.2 us | 0.46x | 0.56x | 344 B | 1024 B | 1024 B | 1327 B | 1264 B |
| line 200x150 w3 | 262.8 us | 205.3 us | 205.1 us | 1.28x | 1.28x | 212 B | 0 B | 0 B | 1111 B | 1491 B |
| polyline 101pt w3 round | 1.32 ms | 505.8 us | 505.5 us | 2.60x | 2.60x | 984 B | 0 B | 0 B | 1319 B | 1444 B |
| image rgb565 64x40 at 3x | 1.37 ms | 1.58 ms | 1.57 ms | 0.87x | 0.87x | 2720 B | 0 B | 0 B | 1807 B | 1712 B |
| label 6 lines 8bpp | 476.4 us | 1.19 ms | 344.9 us | 0.40x | 1.38x | 524 B | 0 B | 4523 B | 1128 B | 1331 B |
| card: shadow fill border text bar | 2.41 ms | 2.03 ms | 940.2 us | 1.19x | 2.56x | 4444 B | 1344 B | 6648 B | 1415 B | 1487 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 1.80 ms | 1.79 ms | 1.79 ms | 1.00x | 1.00x | 176 B | 0 B | 0 B | 927 B | 304 B |
| rrect 200x150 r16 | 1.89 ms | 1.91 ms | 1.89 ms | 0.99x | 1.00x | 376 B | 1292 B | 1292 B | 927 B | 1327 B |
| rrect 200x150 r16 50% | 2.54 ms | 1.93 ms | 1.90 ms | 1.32x | 1.34x | 376 B | 1292 B | 1292 B | 927 B | 1247 B |
| border 200x150 r16 w2 | 542.2 us | 371.1 us | 364.3 us | 1.46x | 1.49x | 336 B | 1292 B | 1292 B | 975 B | 1428 B |
| rrect 200x150 r16 vertical gradient | 2.14 ms | 2.43 ms | 2.39 ms | 0.88x | 0.90x | 992 B | 1292 B | 1292 B | 959 B | 1967 B |
| shadow of 200x150 r16 width 24 | 4.19 ms | 3.39 ms | 3.34 ms | 1.24x | 1.25x | 3576 B | 1344 B | 1344 B | 912 B | 1343 B |
| circle r70 | 954.5 us | 1.21 ms | 1.17 ms | 0.79x | 0.82x | 316 B | 2056 B | 2056 B | 863 B | 1071 B |
| arc 270deg r70 w12 round | 1.11 ms | 1.59 ms | 1.45 ms | 0.70x | 0.77x | 436 B | 3132 B | 3132 B | 1327 B | 1343 B |
| line 200x150 w3 | 1.18 ms | 746.0 us | 745.8 us | 1.58x | 1.58x | 372 B | 0 B | 0 B | 1167 B | 1615 B |
| polyline 101pt w3 round | 10.52 ms | 5.72 ms | 5.72 ms | 1.84x | 1.84x | 984 B | 0 B | 0 B | 1519 B | 1647 B |
| image rgb565 64x40 at 3x | 12.63 ms | 15.63 ms | 15.62 ms | 0.81x | 0.81x | 2552 B | 0 B | 0 B | 1967 B | 1712 B |
| label 6 lines 8bpp | 2.26 ms | 4.54 ms | 2.34 ms | 0.50x | 0.97x | 524 B | 0 B | 8782 B | 1407 B | 1456 B |
| card: shadow fill border text bar | 10.12 ms | 11.70 ms | 9.42 ms | 0.86x | 1.07x | 4444 B | 1344 B | 10126 B | 1615 B | 1935 B |

