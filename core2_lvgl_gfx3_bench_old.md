## esp32@240MHz-psram

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 15 | 0.97x | 1.07x |
| strips | 13 | 8 | 0.98x | 1.18x |
| corner | 10 | 6 | 1.02x | 1.08x |
| middle | 11 | 8 | 1.09x | 1.39x |
| screen | 13 | 6 | 1.01x | 1.10x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 32.4 us | 27.4 us | 27.4 us | 1.18x | 1.18x | 176 B | 0 B | 0 B | 727 B | 335 B |
| rect 4x4 (per-call cost) | 13.7 us | 3721 ns | 3721 ns | 3.67x | 3.67x | 176 B | 0 B | 0 B | 648 B | 183 B |
| rect 100x40 50% | 283.1 us | 102.0 us | 102.0 us | 2.78x | 2.78x | 176 B | 0 B | 0 B | 648 B | 243 B |
| rrect 100x40 r8 | 145.2 us | 414.0 us | 338.1 us | 0.35x | 0.43x | 276 B | 1044 B | 1044 B | 727 B | 1215 B |
| rrect 100x40 r8 50% | 505.5 us | 393.9 us | 324.0 us | 1.28x | 1.56x | 276 B | 1044 B | 1044 B | 648 B | 1359 B |
| pill 50x24 | 158.7 us | 370.8 us | 300.0 us | 0.43x | 0.53x | 228 B | 1024 B | 1024 B | 727 B | 875 B |
| circle r8 | 101.0 us | 167.7 us | 161.8 us | 0.60x | 0.62x | 192 B | 512 B | 512 B | 927 B | 827 B |
| circle r20 | 230.7 us | 412.1 us | 374.9 us | 0.56x | 0.62x | 216 B | 1068 B | 1068 B | 727 B | 827 B |
| border 100x40 r8 w2 | 276.3 us | 480.1 us | 409.2 us | 0.58x | 0.68x | 236 B | 1640 B | 1640 B | 775 B | 1471 B |
| ring r20 w3 | 293.7 us | 676.0 us | 634.3 us | 0.43x | 0.46x | 176 B | 1848 B | 1848 B | 696 B | 911 B |
| line level 200 w1 | 17.9 us | 3361 ns | 3361 ns | 5.33x | 5.33x | 164 B | 0 B | 0 B | 1111 B | 163 B |
| line 100x30 w1 | 336.2 us | 230.3 us | 230.0 us | 1.46x | 1.46x | 268 B | 0 B | 0 B | 1167 B | 1396 B |
| line 100x30 w3 | 381.4 us | 308.2 us | 307.9 us | 1.24x | 1.24x | 272 B | 0 B | 0 B | 1111 B | 1396 B |
| line 100x30 w3 round | 440.7 us | 263.8 us | 263.5 us | 1.67x | 1.67x | 272 B | 0 B | 0 B | 1316 B | 1475 B |
| line 20x6 w3 round | 194.8 us | 84.4 us | 84.1 us | 2.31x | 2.32x | 192 B | 0 B | 0 B | 1351 B | 1475 B |
| line level 200 w2 dashed 8 4 | 53.0 us | 66.8 us | 66.7 us | 0.79x | 0.79x | 364 B | 0 B | 0 B | 1111 B | 1331 B |
| polyline 21pt w2 round | 2.84 ms | 1.02 ms | 1.18 ms | 2.79x | 2.41x | 356 B | 0 B | 3732 B | 1240 B | 1491 B |
| triangle 40x36 | 264.5 us | 247.5 us | 235.3 us | 1.07x | 1.12x | 240 B | 512 B | 512 B | 863 B | 787 B |
| arc 270deg r20 w4 | 347.1 us | 683.1 us | 569.2 us | 0.51x | 0.61x | 192 B | 1488 B | 1488 B | 1127 B | 1280 B |
| arc 270deg r20 w4 round | 371.4 us | 832.4 us | 667.6 us | 0.45x | 0.56x | 208 B | 1760 B | 1760 B | 1127 B | 1312 B |
| rrect 100x40 r8 vertical gradient | 250.0 us | 575.7 us | 537.4 us | 0.43x | 0.47x | 448 B | 1044 B | 1044 B | 759 B | 2079 B |
| rrect 100x40 r8 horizontal gradient | 707.2 us | 811.6 us | 779.2 us | 0.87x | 0.91x | 688 B | 1044 B | 1044 B | 959 B | 2015 B |
| shadow of 100x24 r8 width 12 | 1.15 ms | 1.17 ms | 1.16 ms | 0.98x | 0.99x | 1064 B | 1024 B | 1024 B | 863 B | 1343 B |
| image rgb565 64x40 | 64.4 us | 39.7 us | 39.7 us | 1.62x | 1.62x | 272 B | 0 B | 0 B | 1343 B | 295 B |
| image argb8888 64x40 | 509.7 us | 464.7 us | 464.7 us | 1.10x | 1.10x | 272 B | 0 B | 0 B | 1535 B | 311 B |
| image rgb565 32x32 turned 30deg | 1.69 ms | 2.91 ms | 2.90 ms | 0.58x | 0.58x | 2724 B | 512 B | 512 B | 1967 B | 1967 B |
| label 14 chars 8bpp | 456.7 us | 707.6 us | 369.2 us | 0.65x | 1.24x | 492 B | 0 B | 4659 B | 1407 B | 1315 B |
| label 14 chars (LVGL 4bpp) | 470.5 us | 707.6 us | 369.2 us | 0.67x | 1.27x | 492 B | 0 B | 4659 B | 1207 B | 1439 B |
| button: shadow gradient border label | 2.30 ms | 3.80 ms | 3.22 ms | 0.61x | 0.71x | 1592 B | 1628 B | 6147 B | 1631 B | 2012 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 177.9 us | 143.8 us | 143.8 us | 1.24x | 1.24x | 176 B | 0 B | 0 B | 727 B | 104 B |
| rrect 200x150 r16 | 688.0 us | 1.34 ms | 1.02 ms | 0.51x | 0.68x | 696 B | 1216 B | 1104 B | 855 B | 1215 B |
| rrect 200x150 r16 50% | 3.01 ms | 1.58 ms | 1.25 ms | 1.91x | 2.41x | 376 B | 1216 B | 1104 B | 927 B | 1343 B |
| border 200x150 r16 w2 | 1.03 ms | 1.43 ms | 1.09 ms | 0.72x | 0.95x | 612 B | 1620 B | 2472 B | 856 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 1.62 ms | 2.17 ms | 1.97 ms | 0.75x | 0.82x | 992 B | 1216 B | 1104 B | 768 B | 2271 B |
| shadow of 200x150 r16 width 24 | 11.31 ms | 5.06 ms | 4.99 ms | 2.23x | 2.27x | 3576 B | 1344 B | 1344 B | 991 B | 1296 B |
| circle r70 | 1.39 ms | 1.49 ms | 1.33 ms | 0.94x | 1.05x | 1776 B | 1240 B | 1240 B | 903 B | 959 B |
| arc 270deg r70 w12 round | 1.60 ms | 3.03 ms | 2.39 ms | 0.53x | 0.67x | 1360 B | 1788 B | 1452 B | 1327 B | 1359 B |
| line 200x150 w3 | 1.68 ms | 1.08 ms | 1.08 ms | 1.55x | 1.55x | 372 B | 0 B | 0 B | 1167 B | 1475 B |
| polyline 101pt w3 round | 13.95 ms | 6.87 ms | 6.87 ms | 2.03x | 2.03x | 984 B | 0 B | 0 B | 1387 B | 1631 B |
| image rgb565 64x40 at 3x | 17.34 ms | 20.91 ms | 20.87 ms | 0.83x | 0.83x | 2552 B | 0 B | 0 B | 1967 B | 1744 B |
| label 6 lines 8bpp | 4.43 ms | 9.27 ms | 4.25 ms | 0.48x | 1.04x | 524 B | 0 B | 8782 B | 1407 B | 1519 B |
| card: shadow fill border text bar | 18.87 ms | 22.65 ms | 15.56 ms | 0.83x | 1.21x | 4588 B | 1620 B | 11.2 KB | 1615 B | 1392 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 24.6 us | 19.0 us | 19.0 us | 1.29x | 1.29x | 176 B | 0 B | 0 B | 727 B | 183 B |
| rrect 200x150 r16 | 133.8 us | 285.1 us | 254.8 us | 0.47x | 0.52x | 212 B | 512 B | 512 B | 727 B | 1215 B |
| rrect 200x150 r16 50% | 265.4 us | 273.4 us | 233.9 us | 0.97x | 1.13x | 212 B | 512 B | 512 B | 727 B | 1203 B |
| border 200x150 r16 w2 | 186.0 us | 329.8 us | 308.5 us | 0.56x | 0.60x | 172 B | 512 B | 512 B | 775 B | 1387 B |
| rrect 200x150 r16 vertical gradient | 310.8 us | 430.3 us | 418.2 us | 0.72x | 0.74x | 828 B | 512 B | 512 B | 783 B | 2031 B |
| shadow of 200x150 r16 width 24 | 2.10 ms | 1.61 ms | 1.59 ms | 1.30x | 1.32x | 3576 B | 1344 B | 1344 B | 991 B | 1263 B |
| line 200x150 w3 | 288.7 us | 219.0 us | 218.7 us | 1.32x | 1.32x | 204 B | 0 B | 0 B | 1111 B | 1475 B |
| polyline 101pt w3 round | 952.2 us | 312.8 us | 312.5 us | 3.04x | 3.05x | 984 B | 0 B | 0 B | 1240 B | 1507 B |
| image rgb565 64x40 at 3x | 802.1 us | 633.1 us | 629.5 us | 1.27x | 1.27x | 2192 B | 0 B | 0 B | 1807 B | 1607 B |
| card: shadow fill border text bar | 3.19 ms | 4.23 ms | 3.38 ms | 0.75x | 0.94x | 4444 B | 1344 B | 5288 B | 1455 B | 1340 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 18.0 us | 8702 ns | 8703 ns | 2.07x | 2.07x | 176 B | 0 B | 0 B | 727 B | 183 B |
| rrect 200x150 r16 | 24.4 us | 34.9 us | 29.5 us | 0.70x | 0.83x | 224 B | 0 B | 0 B | 727 B | 607 B |
| rrect 200x150 r16 50% | 205.6 us | 104.5 us | 78.8 us | 1.97x | 2.61x | 224 B | 0 B | 0 B | 727 B | 595 B |
| rrect 200x150 r16 vertical gradient | 252.5 us | 230.7 us | 224.2 us | 1.09x | 1.13x | 840 B | 0 B | 0 B | 759 B | 1423 B |
| circle r70 | 319.9 us | 274.4 us | 268.4 us | 1.17x | 1.19x | 224 B | 512 B | 512 B | 767 B | 827 B |
| arc 270deg r70 w12 round | 419.3 us | 805.0 us | 597.7 us | 0.52x | 0.70x | 344 B | 1024 B | 1024 B | 1127 B | 1472 B |
| line 200x150 w3 | 342.8 us | 278.7 us | 278.5 us | 1.23x | 1.23x | 212 B | 0 B | 0 B | 1032 B | 1475 B |
| polyline 101pt w3 round | 1.69 ms | 660.1 us | 659.8 us | 2.56x | 2.56x | 984 B | 0 B | 0 B | 1319 B | 1507 B |
| image rgb565 64x40 at 3x | 1.83 ms | 2.20 ms | 2.20 ms | 0.83x | 0.83x | 2720 B | 0 B | 0 B | 1807 B | 1743 B |
| label 6 lines 8bpp | 761.6 us | 1.71 ms | 550.6 us | 0.44x | 1.38x | 524 B | 0 B | 4523 B | 1407 B | 1315 B |
| card: shadow fill border text bar | 3.15 ms | 2.73 ms | 1.28 ms | 1.15x | 2.47x | 4444 B | 1344 B | 6648 B | 1415 B | 1268 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4.75 ms | 4.78 ms | 4.78 ms | 0.99x | 0.99x | 176 B | 0 B | 0 B | 927 B | 288 B |
| rrect 200x150 r16 | 5.00 ms | 5.26 ms | 5.17 ms | 0.95x | 0.97x | 376 B | 1648 B | 1648 B | 927 B | 1344 B |
| rrect 200x150 r16 50% | 7.22 ms | 5.44 ms | 5.37 ms | 1.33x | 1.34x | 376 B | 1648 B | 1648 B | 927 B | 1359 B |
| border 200x150 r16 w2 | 633.3 us | 823.5 us | 743.4 us | 0.77x | 0.85x | 336 B | 2436 B | 2436 B | 975 B | 1471 B |
| rrect 200x150 r16 vertical gradient | 5.40 ms | 5.93 ms | 5.89 ms | 0.91x | 0.92x | 992 B | 1648 B | 1648 B | 959 B | 2063 B |
| shadow of 200x150 r16 width 24 | 8.00 ms | 4.56 ms | 4.53 ms | 1.75x | 1.76x | 3576 B | 1344 B | 1344 B | 1023 B | 1343 B |
| circle r70 | 2.09 ms | 2.20 ms | 2.16 ms | 0.95x | 0.96x | 316 B | 2056 B | 2056 B | 943 B | 975 B |
| arc 270deg r70 w12 round | 1.61 ms | 2.08 ms | 1.86 ms | 0.78x | 0.87x | 436 B | 3132 B | 3132 B | 1327 B | 1359 B |
| line 200x150 w3 | 1.79 ms | 1.28 ms | 1.28 ms | 1.40x | 1.40x | 372 B | 0 B | 0 B | 1232 B | 1475 B |
| polyline 101pt w3 round | 13.62 ms | 7.62 ms | 7.61 ms | 1.79x | 1.79x | 984 B | 0 B | 0 B | 1471 B | 1631 B |
| image rgb565 64x40 at 3x | 19.50 ms | 23.73 ms | 23.72 ms | 0.82x | 0.82x | 2552 B | 0 B | 0 B | 1935 B | 1823 B |
| label 6 lines 8bpp | 3.49 ms | 6.22 ms | 3.28 ms | 0.56x | 1.06x | 524 B | 0 B | 8782 B | 1328 B | 1439 B |
| card: shadow fill border text bar | 19.00 ms | 20.54 ms | 17.11 ms | 0.93x | 1.11x | 4444 B | 2436 B | 11.2 KB | 1615 B | 1392 B |

