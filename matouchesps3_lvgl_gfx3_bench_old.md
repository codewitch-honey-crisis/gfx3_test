## esp32s3@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 14 | 0.88x | 0.99x |
| strips | 13 | 7 | 0.87x | 1.06x |
| corner | 10 | 5 | 0.86x | 0.92x |
| middle | 11 | 9 | 1.18x | 1.50x |
| screen | 13 | 6 | 0.92x | 1.02x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 28.3 us | 23.3 us | 23.3 us | 1.22x | 1.22x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rect 4x4 (per-call cost) | 10.7 us | 2778 ns | 2778 ns | 3.84x | 3.84x | 176 B | 0 B | 0 B | 648 B | 199 B |
| rect 100x40 50% | 194.1 us | 80.2 us | 80.2 us | 2.42x | 2.42x | 176 B | 0 B | 0 B | 727 B | 447 B |
| rrect 100x40 r8 | 100.6 us | 359.7 us | 302.5 us | 0.28x | 0.33x | 276 B | 1044 B | 1044 B | 648 B | 1199 B |
| rrect 100x40 r8 50% | 345.0 us | 365.6 us | 322.6 us | 0.94x | 1.07x | 276 B | 1044 B | 1044 B | 927 B | 1108 B |
| pill 50x24 | 109.7 us | 250.4 us | 214.4 us | 0.44x | 0.51x | 228 B | 1024 B | 1024 B | 927 B | 867 B |
| circle r8 | 71.5 us | 113.9 us | 101.2 us | 0.63x | 0.71x | 192 B | 512 B | 512 B | 727 B | 835 B |
| circle r20 | 164.8 us | 292.7 us | 258.0 us | 0.56x | 0.64x | 216 B | 1068 B | 1068 B | 727 B | 835 B |
| border 100x40 r8 w2 | 182.6 us | 444.8 us | 341.0 us | 0.41x | 0.54x | 236 B | 1640 B | 1640 B | 775 B | 1387 B |
| ring r20 w3 | 187.2 us | 461.3 us | 394.9 us | 0.41x | 0.47x | 176 B | 1848 B | 1848 B | 959 B | 927 B |
| line level 200 w1 | 11.7 us | 2539 ns | 2539 ns | 4.60x | 4.60x | 164 B | 0 B | 0 B | 1111 B | 163 B |
| line 100x30 w1 | 255.2 us | 170.8 us | 170.6 us | 1.49x | 1.50x | 268 B | 0 B | 0 B | 1111 B | 1396 B |
| line 100x30 w3 | 289.1 us | 226.8 us | 226.6 us | 1.27x | 1.28x | 272 B | 0 B | 0 B | 1167 B | 1396 B |
| line 100x30 w3 round | 326.2 us | 193.5 us | 193.2 us | 1.69x | 1.69x | 272 B | 0 B | 0 B | 1351 B | 1380 B |
| line 20x6 w3 round | 129.4 us | 59.7 us | 59.5 us | 2.17x | 2.18x | 192 B | 0 B | 0 B | 1351 B | 1475 B |
| line level 200 w2 dashed 8 4 | 34.0 us | 50.3 us | 50.0 us | 0.68x | 0.68x | 364 B | 0 B | 0 B | 1111 B | 1331 B |
| polyline 21pt w2 round | 2.22 ms | 784.8 us | 837.4 us | 2.83x | 2.66x | 356 B | 0 B | 3732 B | 1319 B | 1412 B |
| triangle 40x36 | 209.0 us | 182.0 us | 169.2 us | 1.15x | 1.24x | 240 B | 512 B | 512 B | 807 B | 787 B |
| arc 270deg r20 w4 | 265.6 us | 572.7 us | 415.2 us | 0.46x | 0.64x | 192 B | 1488 B | 1488 B | 1247 B | 1144 B |
| arc 270deg r20 w4 round | 284.5 us | 732.2 us | 545.1 us | 0.39x | 0.52x | 208 B | 1760 B | 1760 B | 1048 B | 1280 B |
| rrect 100x40 r8 vertical gradient | 164.0 us | 680.8 us | 600.0 us | 0.24x | 0.27x | 448 B | 1044 B | 1044 B | 680 B | 2015 B |
| rrect 100x40 r8 horizontal gradient | 446.7 us | 797.9 us | 723.3 us | 0.56x | 0.62x | 688 B | 1044 B | 1044 B | 767 B | 1920 B |
| shadow of 100x24 r8 width 12 | 759.5 us | 846.8 us | 846.7 us | 0.90x | 0.90x | 1064 B | 1024 B | 1024 B | 855 B | 1391 B |
| image rgb565 64x40 | 42.7 us | 25.1 us | 25.1 us | 1.70x | 1.70x | 272 B | 0 B | 0 B | 1264 B | 295 B |
| image argb8888 64x40 | 375.3 us | 379.4 us | 379.4 us | 0.99x | 0.99x | 272 B | 0 B | 0 B | 1343 B | 232 B |
| image rgb565 32x32 turned 30deg | 1.20 ms | 2.37 ms | 2.35 ms | 0.50x | 0.51x | 2724 B | 512 B | 512 B | 1935 B | 1932 B |
| label 14 chars 8bpp | 245.3 us | 458.0 us | 235.6 us | 0.54x | 1.04x | 492 B | 0 B | 4659 B | 1128 B | 1252 B |
| label 14 chars (LVGL 4bpp) | 330.5 us | 458.2 us | 235.6 us | 0.72x | 1.40x | 492 B | 0 B | 4659 B | 1128 B | 1331 B |
| button: shadow gradient border label | 2.00 ms | 3.03 ms | 2.70 ms | 0.66x | 0.74x | 1592 B | 1628 B | 6147 B | 1431 B | 2075 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 157.9 us | 127.5 us | 127.5 us | 1.24x | 1.24x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 454.2 us | 1.02 ms | 777.9 us | 0.45x | 0.58x | 696 B | 1216 B | 1104 B | 975 B | 1199 B |
| rrect 200x150 r16 50% | 2.02 ms | 1.37 ms | 1.15 ms | 1.48x | 1.75x | 376 B | 1216 B | 1104 B | 927 B | 1327 B |
| border 200x150 r16 w2 | 617.4 us | 1.25 ms | 878.4 us | 0.50x | 0.70x | 612 B | 1620 B | 2472 B | 856 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 1.07 ms | 2.38 ms | 2.00 ms | 0.45x | 0.54x | 992 B | 1216 B | 1104 B | 879 B | 2015 B |
| shadow of 200x150 r16 width 24 | 7.50 ms | 3.71 ms | 3.54 ms | 2.02x | 2.12x | 3576 B | 1344 B | 1344 B | 832 B | 1391 B |
| circle r70 | 1.01 ms | 1.07 ms | 941.1 us | 0.94x | 1.07x | 1776 B | 1240 B | 1240 B | 903 B | 835 B |
| arc 270deg r70 w12 round | 1.23 ms | 2.60 ms | 1.87 ms | 0.47x | 0.66x | 1360 B | 1788 B | 1452 B | 1375 B | 1359 B |
| line 200x150 w3 | 1.25 ms | 769.7 us | 768.5 us | 1.62x | 1.62x | 372 B | 0 B | 0 B | 1311 B | 1396 B |
| polyline 101pt w3 round | 10.90 ms | 5.28 ms | 5.28 ms | 2.06x | 2.06x | 984 B | 0 B | 0 B | 1439 B | 1507 B |
| image rgb565 64x40 at 3x | 12.34 ms | 14.78 ms | 14.78 ms | 0.84x | 0.84x | 2552 B | 0 B | 0 B | 1888 B | 1823 B |
| label 6 lines 8bpp | 2.82 ms | 6.59 ms | 3.04 ms | 0.43x | 0.93x | 524 B | 0 B | 8782 B | 1407 B | 1375 B |
| card: shadow fill border text bar | 14.16 ms | 17.40 ms | 12.17 ms | 0.81x | 1.16x | 4588 B | 1620 B | 11.2 KB | 1536 B | 1488 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 20.8 us | 15.4 us | 15.4 us | 1.35x | 1.35x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 90.8 us | 284.0 us | 250.0 us | 0.32x | 0.36x | 212 B | 512 B | 512 B | 751 B | 1199 B |
| rrect 200x150 r16 50% | 168.8 us | 272.9 us | 245.0 us | 0.62x | 0.69x | 212 B | 512 B | 512 B | 727 B | 1187 B |
| border 200x150 r16 w2 | 105.7 us | 335.9 us | 285.5 us | 0.31x | 0.37x | 172 B | 512 B | 512 B | 775 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 207.6 us | 499.8 us | 454.5 us | 0.42x | 0.46x | 828 B | 512 B | 512 B | 759 B | 2015 B |
| shadow of 200x150 r16 width 24 | 1.39 ms | 1.15 ms | 1.12 ms | 1.20x | 1.24x | 3576 B | 1344 B | 1344 B | 863 B | 1248 B |
| line 200x150 w3 | 219.3 us | 156.4 us | 156.2 us | 1.40x | 1.40x | 204 B | 0 B | 0 B | 1111 B | 1475 B |
| polyline 101pt w3 round | 755.7 us | 230.9 us | 230.8 us | 3.27x | 3.27x | 984 B | 0 B | 0 B | 1319 B | 1631 B |
| image rgb565 64x40 at 3x | 611.2 us | 435.1 us | 434.8 us | 1.40x | 1.41x | 2192 B | 0 B | 0 B | 1771 B | 1743 B |
| card: shadow fill border text bar | 2.60 ms | 3.28 ms | 2.64 ms | 0.79x | 0.99x | 4444 B | 1344 B | 5288 B | 1336 B | 1340 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 15.2 us | 7913 ns | 7912 ns | 1.92x | 1.92x | 176 B | 0 B | 0 B | 727 B | 199 B |
| rrect 200x150 r16 | 20.1 us | 15.1 us | 14.9 us | 1.33x | 1.36x | 224 B | 0 B | 0 B | 727 B | 607 B |
| rrect 200x150 r16 50% | 125.7 us | 51.1 us | 50.9 us | 2.46x | 2.47x | 224 B | 0 B | 0 B | 927 B | 595 B |
| rrect 200x150 r16 vertical gradient | 185.7 us | 147.0 us | 126.4 us | 1.26x | 1.47x | 840 B | 0 B | 0 B | 680 B | 1423 B |
| circle r70 | 241.6 us | 211.6 us | 189.4 us | 1.14x | 1.28x | 224 B | 512 B | 512 B | 943 B | 835 B |
| arc 270deg r70 w12 round | 333.4 us | 729.9 us | 512.7 us | 0.46x | 0.65x | 344 B | 1024 B | 1024 B | 1215 B | 1280 B |
| line 200x150 w3 | 260.8 us | 200.4 us | 200.1 us | 1.30x | 1.30x | 212 B | 0 B | 0 B | 1111 B | 1475 B |
| polyline 101pt w3 round | 1.33 ms | 500.5 us | 500.1 us | 2.65x | 2.66x | 984 B | 0 B | 0 B | 1319 B | 1428 B |
| image rgb565 64x40 at 3x | 1.32 ms | 1.55 ms | 1.55 ms | 0.85x | 0.85x | 2720 B | 0 B | 0 B | 1807 B | 1744 B |
| label 6 lines 8bpp | 477.0 us | 1.20 ms | 347.1 us | 0.40x | 1.37x | 524 B | 0 B | 4523 B | 1128 B | 1331 B |
| card: shadow fill border text bar | 2.37 ms | 1.93 ms | 898.1 us | 1.23x | 2.64x | 4444 B | 1344 B | 6648 B | 1615 B | 1363 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 1.80 ms | 1.79 ms | 1.79 ms | 1.00x | 1.00x | 176 B | 0 B | 0 B | 927 B | 304 B |
| rrect 200x150 r16 | 1.89 ms | 2.24 ms | 2.17 ms | 0.84x | 0.87x | 376 B | 1648 B | 1648 B | 927 B | 1407 B |
| rrect 200x150 r16 50% | 2.55 ms | 2.25 ms | 2.20 ms | 1.13x | 1.16x | 376 B | 1648 B | 1648 B | 927 B | 1327 B |
| border 200x150 r16 w2 | 542.2 us | 779.1 us | 680.8 us | 0.70x | 0.80x | 336 B | 2436 B | 2436 B | 696 B | 1376 B |
| rrect 200x150 r16 vertical gradient | 2.12 ms | 2.89 ms | 2.81 ms | 0.73x | 0.75x | 992 B | 1648 B | 1648 B | 880 B | 2047 B |
| shadow of 200x150 r16 width 24 | 4.21 ms | 3.31 ms | 3.27 ms | 1.27x | 1.29x | 3576 B | 1344 B | 1344 B | 991 B | 1327 B |
| circle r70 | 954.5 us | 1.17 ms | 1.12 ms | 0.82x | 0.85x | 316 B | 2056 B | 2056 B | 943 B | 975 B |
| arc 270deg r70 w12 round | 1.13 ms | 1.59 ms | 1.37 ms | 0.71x | 0.83x | 436 B | 3132 B | 3132 B | 1327 B | 1359 B |
| line 200x150 w3 | 1.17 ms | 728.1 us | 727.8 us | 1.61x | 1.61x | 372 B | 0 B | 0 B | 1311 B | 1475 B |
| polyline 101pt w3 round | 10.55 ms | 5.70 ms | 5.70 ms | 1.85x | 1.85x | 984 B | 0 B | 0 B | 1519 B | 1507 B |
| image rgb565 64x40 at 3x | 12.60 ms | 15.51 ms | 15.51 ms | 0.81x | 0.81x | 2552 B | 0 B | 0 B | 1967 B | 1744 B |
| label 6 lines 8bpp | 2.29 ms | 4.53 ms | 2.33 ms | 0.51x | 0.98x | 524 B | 0 B | 8782 B | 1407 B | 1376 B |
| card: shadow fill border text bar | 10.10 ms | 12.54 ms | 10.04 ms | 0.81x | 1.01x | 4444 B | 2436 B | 11.2 KB | 1535 B | 1487 B |

