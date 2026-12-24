## esp32@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 19 | 1.11x | 1.25x |
| strips | 13 | 9 | 1.09x | 1.28x |
| corner | 10 | 5 | 0.93x | 0.99x |
| middle | 11 | 8 | 1.07x | 1.36x |
| screen | 13 | 9 | 1.08x | 1.17x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 38.5 us | 33.6 us | 30.6 us | 1.14x | 1.26x | 176 B | 0 B | 0 B | 727 B | 367 B |
| rect 4x4 (per-call cost) | 19.7 us | 9990 ns | 6944 ns | 1.98x | 2.84x | 176 B | 0 B | 0 B | 648 B | 183 B |
| rect 100x40 50% | 283.1 us | 113.4 us | 110.3 us | 2.50x | 2.57x | 176 B | 0 B | 0 B | 648 B | 243 B |
| rrect 100x40 r8 | 145.2 us | 200.0 us | 197.0 us | 0.73x | 0.74x | 276 B | 0 B | 0 B | 727 B | 1771 B |
| rrect 100x40 r8 50% | 499.4 us | 220.5 us | 200.8 us | 2.27x | 2.49x | 276 B | 0 B | 0 B | 727 B | 1771 B |
| pill 50x24 | 158.7 us | 211.3 us | 184.2 us | 0.75x | 0.86x | 228 B | 780 B | 780 B | 911 B | 1099 B |
| circle r8 | 107.1 us | 108.8 us | 111.6 us | 0.98x | 0.96x | 192 B | 0 B | 0 B | 727 B | 1715 B |
| circle r20 | 230.7 us | 233.2 us | 224.3 us | 0.99x | 1.03x | 216 B | 1848 B | 1848 B | 727 B | 1043 B |
| border 100x40 r8 w2 | 285.5 us | 197.7 us | 194.4 us | 1.44x | 1.47x | 236 B | 0 B | 0 B | 863 B | 2187 B |
| ring r20 w3 | 290.6 us | 277.2 us | 262.1 us | 1.05x | 1.11x | 176 B | 1848 B | 1848 B | 775 B | 1259 B |
| line level 200 w1 | 14.9 us | 9686 ns | 6623 ns | 1.54x | 2.25x | 164 B | 0 B | 0 B | 1111 B | 163 B |
| line 100x30 w1 | 345.4 us | 240.5 us | 237.2 us | 1.44x | 1.46x | 268 B | 0 B | 0 B | 1295 B | 1412 B |
| line 100x30 w3 | 396.7 us | 318.7 us | 315.3 us | 1.24x | 1.26x | 272 B | 0 B | 0 B | 1111 B | 1412 B |
| line 100x30 w3 round | 459.0 us | 274.3 us | 270.9 us | 1.67x | 1.69x | 272 B | 0 B | 0 B | 1272 B | 1491 B |
| line 20x6 w3 round | 213.2 us | 91.8 us | 88.4 us | 2.32x | 2.41x | 192 B | 0 B | 0 B | 1351 B | 1412 B |
| line level 200 w2 dashed 8 4 | 59.1 us | 73.3 us | 69.9 us | 0.81x | 0.85x | 364 B | 0 B | 0 B | 1111 B | 1347 B |
| polyline 21pt w2 round | 3.10 ms | 1.04 ms | 1.06 ms | 2.98x | 2.93x | 356 B | 0 B | 3732 B | 1407 B | 1631 B |
| triangle 40x36 | 264.5 us | 260.2 us | 245.2 us | 1.02x | 1.08x | 240 B | 512 B | 512 B | 807 B | 708 B |
| arc 270deg r20 w4 | 337.9 us | 760.3 us | 664.3 us | 0.44x | 0.51x | 192 B | 1488 B | 1488 B | 1127 B | 1112 B |
| arc 270deg r20 w4 round | 362.2 us | 808.0 us | 695.8 us | 0.45x | 0.52x | 208 B | 1760 B | 1760 B | 1327 B | 1296 B |
| rrect 100x40 r8 vertical gradient | 286.8 us | 376.6 us | 355.4 us | 0.76x | 0.81x | 448 B | 0 B | 0 B | 759 B | 2496 B |
| rrect 100x40 r8 horizontal gradient | 736.9 us | 504.9 us | 483.7 us | 1.46x | 1.52x | 688 B | 0 B | 0 B | 880 B | 2575 B |
| shadow of 100x24 r8 width 12 | 1.11 ms | 1.22 ms | 1.19 ms | 0.91x | 0.93x | 1064 B | 1024 B | 1024 B | 832 B | 1231 B |
| image rgb565 64x40 | 97.9 us | 66.7 us | 66.7 us | 1.47x | 1.47x | 272 B | 0 B | 0 B | 1343 B | 295 B |
| image argb8888 64x40 | 565.7 us | 476.2 us | 473.1 us | 1.19x | 1.20x | 272 B | 0 B | 0 B | 1535 B | 311 B |
| image rgb565 32x32 turned 30deg | 1.72 ms | 3.77 ms | 3.75 ms | 0.46x | 0.46x | 2724 B | 512 B | 512 B | 1935 B | 1903 B |
| label 14 chars 8bpp | 472.0 us | 728.5 us | 334.0 us | 0.65x | 1.41x | 492 B | 0 B | 4659 B | 1407 B | 1315 B |
| label 14 chars (LVGL 4bpp) | 672.2 us | 728.5 us | 334.0 us | 0.92x | 2.01x | 492 B | 0 B | 4659 B | 1207 B | 1315 B |
| button: shadow gradient border label | 2.43 ms | 3.19 ms | 2.71 ms | 0.76x | 0.90x | 1592 B | 1024 B | 5123 B | 1431 B | 2635 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 177.9 us | 175.3 us | 175.3 us | 1.02x | 1.02x | 176 B | 0 B | 0 B | 727 B | 104 B |
| rrect 200x150 r16 | 624.9 us | 803.0 us | 688.1 us | 0.78x | 0.91x | 696 B | 1292 B | 1292 B | 927 B | 1099 B |
| rrect 200x150 r16 50% | 2.94 ms | 1.18 ms | 1.01 ms | 2.50x | 2.93x | 376 B | 1292 B | 1292 B | 927 B | 1231 B |
| border 200x150 r16 w2 | 1.03 ms | 754.1 us | 663.6 us | 1.36x | 1.54x | 612 B | 1292 B | 1292 B | 975 B | 1515 B |
| rrect 200x150 r16 vertical gradient | 1.60 ms | 1.60 ms | 1.39 ms | 1.00x | 1.14x | 992 B | 1292 B | 1292 B | 959 B | 1951 B |
| shadow of 200x150 r16 width 24 | 11.11 ms | 5.27 ms | 5.09 ms | 2.11x | 2.18x | 3576 B | 1344 B | 1344 B | 991 B | 1344 B |
| circle r70 | 1.39 ms | 1.67 ms | 1.56 ms | 0.83x | 0.89x | 1776 B | 1240 B | 1240 B | 943 B | 1119 B |
| arc 270deg r70 w12 round | 1.63 ms | 3.04 ms | 2.54 ms | 0.54x | 0.64x | 1360 B | 1788 B | 1452 B | 1327 B | 1343 B |
| line 200x150 w3 | 1.74 ms | 1.10 ms | 1.10 ms | 1.58x | 1.58x | 372 B | 0 B | 0 B | 1295 B | 1615 B |
| polyline 101pt w3 round | 15.29 ms | 6.97 ms | 6.93 ms | 2.19x | 2.21x | 984 B | 0 B | 0 B | 1567 B | 1647 B |
| image rgb565 64x40 at 3x | 17.67 ms | 20.93 ms | 20.94 ms | 0.84x | 0.84x | 2552 B | 0 B | 0 B | 1967 B | 1791 B |
| label 6 lines 8bpp | 4.25 ms | 9.56 ms | 4.22 ms | 0.44x | 1.01x | 524 B | 0 B | 8782 B | 1407 B | 1519 B |
| card: shadow fill border text bar | 18.80 ms | 21.02 ms | 13.56 ms | 0.89x | 1.39x | 4588 B | 1344 B | 10126 B | 1615 B | 1668 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 24.6 us | 25.3 us | 22.2 us | 0.97x | 1.11x | 176 B | 0 B | 0 B | 727 B | 183 B |
| rrect 200x150 r16 | 121.6 us | 327.9 us | 315.8 us | 0.37x | 0.38x | 212 B | 512 B | 512 B | 727 B | 1279 B |
| rrect 200x150 r16 50% | 247.0 us | 298.1 us | 252.5 us | 0.83x | 0.98x | 212 B | 512 B | 512 B | 847 B | 1267 B |
| border 200x150 r16 w2 | 183.0 us | 430.2 us | 437.5 us | 0.43x | 0.42x | 172 B | 512 B | 512 B | 775 B | 1439 B |
| rrect 200x150 r16 vertical gradient | 292.6 us | 485.7 us | 452.8 us | 0.60x | 0.65x | 828 B | 512 B | 512 B | 759 B | 2175 B |
| shadow of 200x150 r16 width 24 | 2.07 ms | 1.64 ms | 1.60 ms | 1.26x | 1.29x | 3576 B | 1344 B | 1344 B | 991 B | 1263 B |
| line 200x150 w3 | 310.1 us | 223.1 us | 219.7 us | 1.39x | 1.41x | 204 B | 0 B | 0 B | 1111 B | 1412 B |
| polyline 101pt w3 round | 1.06 ms | 337.2 us | 331.8 us | 3.14x | 3.19x | 984 B | 0 B | 0 B | 1319 B | 1523 B |
| image rgb565 64x40 at 3x | 930.4 us | 619.6 us | 619.0 us | 1.50x | 1.50x | 2192 B | 0 B | 0 B | 1807 B | 1575 B |
| card: shadow fill border text bar | 3.30 ms | 4.30 ms | 3.51 ms | 0.77x | 0.94x | 4444 B | 1344 B | 5288 B | 1415 B | 1431 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 18.0 us | 15.0 us | 11.9 us | 1.20x | 1.51x | 176 B | 0 B | 0 B | 727 B | 183 B |
| rrect 200x150 r16 | 24.4 us | 27.2 us | 23.9 us | 0.90x | 1.02x | 224 B | 0 B | 0 B | 727 B | 671 B |
| rrect 200x150 r16 50% | 199.5 us | 88.9 us | 88.6 us | 2.24x | 2.25x | 224 B | 0 B | 0 B | 727 B | 659 B |
| rrect 200x150 r16 vertical gradient | 261.7 us | 240.7 us | 222.5 us | 1.09x | 1.18x | 840 B | 0 B | 0 B | 759 B | 1487 B |
| circle r70 | 322.9 us | 351.3 us | 342.4 us | 0.92x | 0.94x | 224 B | 512 B | 512 B | 743 B | 923 B |
| arc 270deg r70 w12 round | 430.5 us | 816.3 us | 663.3 us | 0.53x | 0.65x | 344 B | 1024 B | 1024 B | 1048 B | 1423 B |
| line 200x150 w3 | 364.2 us | 284.2 us | 280.8 us | 1.28x | 1.30x | 212 B | 0 B | 0 B | 1111 B | 1412 B |
| polyline 101pt w3 round | 1.85 ms | 685.1 us | 682.7 us | 2.70x | 2.71x | 984 B | 0 B | 0 B | 1360 B | 1523 B |
| image rgb565 64x40 at 3x | 1.89 ms | 2.20 ms | 2.20 ms | 0.86x | 0.86x | 2720 B | 0 B | 0 B | 1807 B | 1711 B |
| label 6 lines 8bpp | 780.0 us | 1.71 ms | 517.5 us | 0.46x | 1.51x | 524 B | 0 B | 4523 B | 1207 B | 1315 B |
| card: shadow fill border text bar | 3.21 ms | 2.74 ms | 1.29 ms | 1.17x | 2.49x | 4444 B | 1344 B | 6648 B | 1519 B | 1439 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4.74 ms | 4.78 ms | 4.78 ms | 0.99x | 0.99x | 176 B | 0 B | 0 B | 927 B | 367 B |
| rrect 200x150 r16 | 4.98 ms | 4.98 ms | 4.95 ms | 1.00x | 1.01x | 376 B | 1292 B | 1292 B | 927 B | 1232 B |
| rrect 200x150 r16 50% | 7.20 ms | 5.21 ms | 5.17 ms | 1.38x | 1.39x | 376 B | 1292 B | 1292 B | 848 B | 1231 B |
| border 200x150 r16 w2 | 625.0 us | 406.2 us | 384.6 us | 1.54x | 1.62x | 336 B | 1292 B | 1292 B | 975 B | 1515 B |
| rrect 200x150 r16 vertical gradient | 5.47 ms | 5.47 ms | 5.43 ms | 1.00x | 1.01x | 992 B | 1292 B | 1292 B | 959 B | 1951 B |
| shadow of 200x150 r16 width 24 | 7.95 ms | 4.61 ms | 4.57 ms | 1.72x | 1.74x | 3576 B | 1344 B | 1344 B | 991 B | 1359 B |
| circle r70 | 2.08 ms | 2.29 ms | 2.25 ms | 0.91x | 0.93x | 316 B | 2056 B | 2056 B | 943 B | 1071 B |
| arc 270deg r70 w12 round | 1.61 ms | 2.08 ms | 1.92 ms | 0.77x | 0.84x | 436 B | 3132 B | 3132 B | 1327 B | 1343 B |
| line 200x150 w3 | 1.81 ms | 1.29 ms | 1.29 ms | 1.40x | 1.41x | 372 B | 0 B | 0 B | 1232 B | 1615 B |
| polyline 101pt w3 round | 14.88 ms | 7.67 ms | 7.66 ms | 1.94x | 1.94x | 984 B | 0 B | 0 B | 1519 B | 1444 B |
| image rgb565 64x40 at 3x | 19.52 ms | 23.80 ms | 23.79 ms | 0.82x | 0.82x | 2552 B | 0 B | 0 B | 1967 B | 1791 B |
| label 6 lines 8bpp | 3.35 ms | 6.45 ms | 3.33 ms | 0.52x | 1.01x | 524 B | 0 B | 8782 B | 1328 B | 1439 B |
| card: shadow fill border text bar | 18.90 ms | 20.00 ms | 16.36 ms | 0.95x | 1.15x | 4444 B | 1344 B | 10126 B | 1615 B | 1903 B |

