## esp32s3@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 15 | 0.91x | 1.02x |
| strips | 13 | 7 | 0.88x | 1.08x |
| corner | 10 | 5 | 0.87x | 0.93x |
| middle | 11 | 9 | 1.22x | 1.53x |
| screen | 13 | 6 | 0.93x | 1.03x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 28.3 us | 23.3 us | 23.3 us | 1.22x | 1.22x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rect 4x4 (per-call cost) | 10.7 us | 2770 ns | 2770 ns | 3.85x | 3.85x | 176 B | 0 B | 0 B | 648 B | 199 B |
| rect 100x40 50% | 194.1 us | 76.2 us | 76.2 us | 2.55x | 2.55x | 176 B | 0 B | 0 B | 727 B | 415 B |
| rrect 100x40 r8 | 101.3 us | 335.4 us | 282.2 us | 0.30x | 0.36x | 276 B | 1044 B | 1044 B | 648 B | 1199 B |
| rrect 100x40 r8 50% | 347.3 us | 383.2 us | 336.8 us | 0.91x | 1.03x | 276 B | 1044 B | 1044 B | 927 B | 1092 B |
| pill 50x24 | 110.1 us | 226.4 us | 181.9 us | 0.49x | 0.61x | 228 B | 1024 B | 1024 B | 927 B | 867 B |
| circle r8 | 71.9 us | 113.2 us | 99.4 us | 0.64x | 0.72x | 192 B | 512 B | 512 B | 727 B | 835 B |
| circle r20 | 165.9 us | 297.3 us | 253.9 us | 0.56x | 0.65x | 216 B | 1068 B | 1068 B | 727 B | 835 B |
| border 100x40 r8 w2 | 182.6 us | 411.6 us | 312.1 us | 0.44x | 0.59x | 236 B | 1640 B | 1640 B | 775 B | 1387 B |
| ring r20 w3 | 187.2 us | 454.8 us | 391.0 us | 0.41x | 0.48x | 176 B | 1848 B | 1848 B | 975 B | 843 B |
| line level 200 w1 | 11.7 us | 2464 ns | 2464 ns | 4.74x | 4.74x | 164 B | 0 B | 0 B | 1111 B | 147 B |
| line 100x30 w1 | 259.5 us | 167.7 us | 167.5 us | 1.55x | 1.55x | 268 B | 0 B | 0 B | 1111 B | 1380 B |
| line 100x30 w3 | 294.1 us | 223.5 us | 223.3 us | 1.32x | 1.32x | 272 B | 0 B | 0 B | 1167 B | 1380 B |
| line 100x30 w3 round | 327.4 us | 190.1 us | 189.9 us | 1.72x | 1.72x | 272 B | 0 B | 0 B | 1351 B | 1459 B |
| line 20x6 w3 round | 137.8 us | 58.8 us | 58.6 us | 2.34x | 2.35x | 192 B | 0 B | 0 B | 1351 B | 1459 B |
| line level 200 w2 dashed 8 4 | 34.3 us | 50.9 us | 50.6 us | 0.67x | 0.68x | 364 B | 0 B | 0 B | 1111 B | 1315 B |
| polyline 21pt w2 round | 2.24 ms | 781.7 us | 861.5 us | 2.86x | 2.60x | 356 B | 0 B | 3732 B | 1319 B | 1396 B |
| triangle 40x36 | 208.1 us | 178.4 us | 165.6 us | 1.17x | 1.26x | 240 B | 512 B | 512 B | 807 B | 771 B |
| arc 270deg r20 w4 | 266.0 us | 583.5 us | 469.4 us | 0.46x | 0.57x | 192 B | 1488 B | 1488 B | 1279 B | 1144 B |
| arc 270deg r20 w4 round | 284.8 us | 713.1 us | 583.3 us | 0.40x | 0.49x | 208 B | 1760 B | 1760 B | 1048 B | 1280 B |
| rrect 100x40 r8 vertical gradient | 165.1 us | 692.2 us | 631.1 us | 0.24x | 0.26x | 448 B | 1044 B | 1044 B | 680 B | 2015 B |
| rrect 100x40 r8 horizontal gradient | 449.9 us | 749.9 us | 700.7 us | 0.60x | 0.64x | 688 B | 1044 B | 1044 B | 767 B | 1999 B |
| shadow of 100x24 r8 width 12 | 765.0 us | 848.1 us | 813.5 us | 0.90x | 0.94x | 1064 B | 1024 B | 1024 B | 855 B | 1327 B |
| image rgb565 64x40 | 50.9 us | 24.8 us | 24.8 us | 2.06x | 2.06x | 272 B | 0 B | 0 B | 1264 B | 319 B |
| image argb8888 64x40 | 382.4 us | 375.4 us | 375.4 us | 1.02x | 1.02x | 272 B | 0 B | 0 B | 1343 B | 232 B |
| image rgb565 32x32 turned 30deg | 1.19 ms | 2.33 ms | 2.32 ms | 0.51x | 0.51x | 2724 B | 512 B | 512 B | 1967 B | 1872 B |
| label 14 chars 8bpp | 255.8 us | 447.1 us | 222.9 us | 0.57x | 1.15x | 492 B | 0 B | 4659 B | 1128 B | 1264 B |
| label 14 chars (LVGL 4bpp) | 340.0 us | 447.2 us | 222.9 us | 0.76x | 1.53x | 492 B | 0 B | 4659 B | 1128 B | 1315 B |
| button: shadow gradient border label | 2.01 ms | 3.05 ms | 2.67 ms | 0.66x | 0.75x | 1592 B | 1628 B | 6147 B | 1431 B | 2075 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 157.9 us | 127.4 us | 127.4 us | 1.24x | 1.24x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 456.5 us | 999.8 us | 750.0 us | 0.46x | 0.61x | 696 B | 1216 B | 1104 B | 991 B | 1199 B |
| rrect 200x150 r16 50% | 2.03 ms | 1.33 ms | 1.10 ms | 1.52x | 1.85x | 376 B | 1216 B | 1104 B | 927 B | 1171 B |
| border 200x150 r16 w2 | 617.6 us | 1.15 ms | 771.3 us | 0.54x | 0.80x | 612 B | 1620 B | 2472 B | 935 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 1.08 ms | 2.49 ms | 2.19 ms | 0.43x | 0.49x | 992 B | 1216 B | 1104 B | 879 B | 2015 B |
| shadow of 200x150 r16 width 24 | 7.58 ms | 3.63 ms | 3.49 ms | 2.09x | 2.17x | 3576 B | 1344 B | 1344 B | 912 B | 1391 B |
| circle r70 | 1.02 ms | 1.05 ms | 922.0 us | 0.97x | 1.10x | 1776 B | 1240 B | 1240 B | 903 B | 835 B |
| arc 270deg r70 w12 round | 1.25 ms | 2.55 ms | 2.03 ms | 0.49x | 0.62x | 1360 B | 1788 B | 1452 B | 1255 B | 1359 B |
| line 200x150 w3 | 1.26 ms | 754.3 us | 753.1 us | 1.67x | 1.67x | 372 B | 0 B | 0 B | 1232 B | 1392 B |
| polyline 101pt w3 round | 10.92 ms | 5.27 ms | 5.27 ms | 2.07x | 2.07x | 984 B | 0 B | 0 B | 1387 B | 1503 B |
| image rgb565 64x40 at 3x | 12.38 ms | 14.81 ms | 14.81 ms | 0.84x | 0.84x | 2552 B | 0 B | 0 B | 1888 B | 1823 B |
| label 6 lines 8bpp | 2.85 ms | 6.59 ms | 2.99 ms | 0.43x | 0.95x | 524 B | 0 B | 8782 B | 1407 B | 1359 B |
| card: shadow fill border text bar | 14.36 ms | 17.47 ms | 12.25 ms | 0.82x | 1.17x | 4588 B | 1620 B | 11.2 KB | 1536 B | 1455 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 20.8 us | 15.4 us | 15.4 us | 1.35x | 1.35x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 91.5 us | 254.5 us | 233.7 us | 0.36x | 0.39x | 212 B | 512 B | 512 B | 927 B | 1199 B |
| rrect 200x150 r16 50% | 168.8 us | 289.2 us | 269.6 us | 0.58x | 0.63x | 212 B | 512 B | 512 B | 727 B | 1171 B |
| border 200x150 r16 w2 | 106.3 us | 301.5 us | 241.4 us | 0.35x | 0.44x | 172 B | 512 B | 512 B | 775 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 209.2 us | 515.3 us | 491.9 us | 0.41x | 0.43x | 828 B | 512 B | 512 B | 759 B | 2015 B |
| shadow of 200x150 r16 width 24 | 1.40 ms | 1.15 ms | 1.11 ms | 1.22x | 1.26x | 3576 B | 1344 B | 1344 B | 863 B | 1248 B |
| line 200x150 w3 | 220.9 us | 153.3 us | 153.1 us | 1.44x | 1.44x | 204 B | 0 B | 0 B | 1111 B | 1459 B |
| polyline 101pt w3 round | 741.4 us | 229.6 us | 229.4 us | 3.23x | 3.23x | 984 B | 0 B | 0 B | 1319 B | 1503 B |
| image rgb565 64x40 at 3x | 623.4 us | 459.6 us | 459.4 us | 1.36x | 1.36x | 2192 B | 0 B | 0 B | 1771 B | 1791 B |
| card: shadow fill border text bar | 2.61 ms | 3.28 ms | 2.65 ms | 0.80x | 0.99x | 4444 B | 1344 B | 5288 B | 1336 B | 1423 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 15.2 us | 7905 ns | 7906 ns | 1.92x | 1.92x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 20.1 us | 15.1 us | 14.8 us | 1.34x | 1.36x | 224 B | 0 B | 0 B | 727 B | 607 B |
| rrect 200x150 r16 50% | 125.7 us | 50.9 us | 50.7 us | 2.47x | 2.48x | 224 B | 0 B | 0 B | 927 B | 751 B |
| rrect 200x150 r16 vertical gradient | 185.7 us | 110.2 us | 112.0 us | 1.68x | 1.66x | 840 B | 0 B | 0 B | 680 B | 1423 B |
| circle r70 | 243.2 us | 199.3 us | 183.5 us | 1.22x | 1.33x | 224 B | 512 B | 512 B | 767 B | 835 B |
| arc 270deg r70 w12 round | 338.4 us | 712.8 us | 524.0 us | 0.47x | 0.65x | 344 B | 1024 B | 1024 B | 1263 B | 1280 B |
| line 200x150 w3 | 262.6 us | 196.3 us | 196.0 us | 1.34x | 1.34x | 212 B | 0 B | 0 B | 1111 B | 1459 B |
| polyline 101pt w3 round | 1.32 ms | 496.3 us | 496.1 us | 2.66x | 2.66x | 984 B | 0 B | 0 B | 1327 B | 1412 B |
| image rgb565 64x40 at 3x | 1.36 ms | 1.58 ms | 1.58 ms | 0.86x | 0.86x | 2720 B | 0 B | 0 B | 1807 B | 1744 B |
| label 6 lines 8bpp | 474.9 us | 1.20 ms | 341.5 us | 0.39x | 1.39x | 524 B | 0 B | 4523 B | 1128 B | 1315 B |
| card: shadow fill border text bar | 2.40 ms | 1.97 ms | 900.2 us | 1.22x | 2.67x | 4444 B | 1344 B | 6648 B | 1415 B | 1268 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 1.80 ms | 1.79 ms | 1.79 ms | 1.00x | 1.01x | 176 B | 0 B | 0 B | 927 B | 304 B |
| rrect 200x150 r16 | 1.90 ms | 2.22 ms | 2.16 ms | 0.86x | 0.88x | 376 B | 1648 B | 1648 B | 927 B | 1407 B |
| rrect 200x150 r16 50% | 2.55 ms | 2.26 ms | 2.21 ms | 1.13x | 1.16x | 376 B | 1648 B | 1648 B | 927 B | 1327 B |
| border 200x150 r16 w2 | 545.4 us | 750.0 us | 651.0 us | 0.73x | 0.84x | 336 B | 2436 B | 2436 B | 696 B | 1376 B |
| rrect 200x150 r16 vertical gradient | 2.13 ms | 2.87 ms | 2.80 ms | 0.74x | 0.76x | 992 B | 1648 B | 1648 B | 880 B | 2047 B |
| shadow of 200x150 r16 width 24 | 4.20 ms | 3.27 ms | 3.23 ms | 1.28x | 1.30x | 3576 B | 1344 B | 1344 B | 991 B | 1311 B |
| circle r70 | 959.1 us | 1.16 ms | 1.11 ms | 0.82x | 0.86x | 316 B | 2056 B | 2056 B | 943 B | 991 B |
| arc 270deg r70 w12 round | 1.12 ms | 1.54 ms | 1.39 ms | 0.72x | 0.81x | 436 B | 3132 B | 3132 B | 1327 B | 1359 B |
| line 200x150 w3 | 1.18 ms | 712.8 us | 712.5 us | 1.66x | 1.66x | 372 B | 0 B | 0 B | 1032 B | 1459 B |
| polyline 101pt w3 round | 10.59 ms | 5.69 ms | 5.69 ms | 1.86x | 1.86x | 984 B | 0 B | 0 B | 1519 B | 1503 B |
| image rgb565 64x40 at 3x | 12.61 ms | 15.45 ms | 15.45 ms | 0.82x | 0.82x | 2552 B | 0 B | 0 B | 1967 B | 1744 B |
| label 6 lines 8bpp | 2.28 ms | 4.52 ms | 2.30 ms | 0.50x | 0.99x | 524 B | 0 B | 8782 B | 1407 B | 1376 B |
| card: shadow fill border text bar | 10.16 ms | 12.52 ms | 10.00 ms | 0.81x | 1.02x | 4444 B | 2436 B | 11.2 KB | 1615 B | 1487 B |

