## teensy41@600MHz-ram2

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 22 | 1.39x | 1.48x |
| strips | 13 | 12 | 1.34x | 1.52x |
| corner | 10 | 7 | 1.24x | 1.28x |
| middle | 11 | 10 | 1.31x | 1.65x |
| screen | 13 | 10 | 1.20x | 1.30x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 9594 ns | 8091 ns | 8091 ns | 1.19x | 1.19x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 4x4 (per-call cost) | 3752 ns | 948 ns | 948 ns | 3.96x | 3.96x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 100x40 50% | 29.5 us | 22.7 us | 22.7 us | 1.30x | 1.30x | 176 B | 0 B | 0 B | 567 B | 55 B |
| rrect 100x40 r8 | 33.5 us | 25.0 us | 25.0 us | 1.34x | 1.34x | 276 B | 0 B | 0 B | 567 B | 1667 B |
| rrect 100x40 r8 50% | 85.0 us | 33.0 us | 33.1 us | 2.57x | 2.57x | 276 B | 0 B | 0 B | 567 B | 1667 B |
| pill 50x24 | 40.7 us | 26.2 us | 25.7 us | 1.55x | 1.58x | 228 B | 780 B | 780 B | 567 B | 1019 B |
| circle r8 | 24.8 us | 16.0 us | 16.0 us | 1.55x | 1.55x | 192 B | 0 B | 0 B | 567 B | 1603 B |
| circle r20 | 62.3 us | 41.2 us | 40.5 us | 1.51x | 1.54x | 216 B | 1848 B | 1848 B | 567 B | 955 B |
| border 100x40 r8 w2 | 65.5 us | 26.9 us | 26.9 us | 2.44x | 2.44x | 236 B | 0 B | 0 B | 607 B | 2059 B |
| ring r20 w3 | 73.2 us | 47.4 us | 46.9 us | 1.54x | 1.56x | 176 B | 1848 B | 1848 B | 607 B | 1179 B |
| line level 200 w1 | 4039 ns | 878 ns | 876 ns | 4.60x | 4.61x | 164 B | 0 B | 0 B | 807 B | 31 B |
| line 100x30 w1 | 95.1 us | 56.8 us | 56.8 us | 1.67x | 1.67x | 268 B | 0 B | 0 B | 807 B | 1267 B |
| line 100x30 w3 | 109.0 us | 72.2 us | 72.2 us | 1.51x | 1.51x | 272 B | 0 B | 0 B | 807 B | 1267 B |
| line 100x30 w3 round | 118.1 us | 63.1 us | 63.1 us | 1.87x | 1.87x | 272 B | 0 B | 0 B | 1047 B | 1267 B |
| line 20x6 w3 round | 45.9 us | 18.9 us | 18.9 us | 2.42x | 2.43x | 192 B | 0 B | 0 B | 1047 B | 1267 B |
| line level 200 w2 dashed 8 4 | 10.0 us | 15.7 us | 15.7 us | 0.64x | 0.64x | 364 B | 0 B | 0 B | 807 B | 1155 B |
| polyline 21pt w2 round | 821.0 us | 242.9 us | 241.0 us | 3.38x | 3.41x | 356 B | 0 B | 3732 B | 1183 B | 1243 B |
| triangle 40x36 | 76.9 us | 55.1 us | 54.5 us | 1.40x | 1.41x | 240 B | 512 B | 512 B | 703 B | 587 B |
| arc 270deg r20 w4 | 102.8 us | 129.6 us | 110.7 us | 0.79x | 0.93x | 192 B | 1488 B | 1488 B | 951 B | 1027 B |
| arc 270deg r20 w4 round | 109.3 us | 141.3 us | 118.0 us | 0.77x | 0.93x | 208 B | 1760 B | 1760 B | 951 B | 1131 B |
| rrect 100x40 r8 vertical gradient | 53.7 us | 69.8 us | 69.8 us | 0.77x | 0.77x | 448 B | 0 B | 0 B | 607 B | 2483 B |
| rrect 100x40 r8 horizontal gradient | 143.1 us | 95.2 us | 95.2 us | 1.50x | 1.50x | 688 B | 0 B | 0 B | 607 B | 2483 B |
| shadow of 100x24 r8 width 12 | 212.0 us | 239.2 us | 238.6 us | 0.89x | 0.89x | 1064 B | 1024 B | 1024 B | 727 B | 1043 B |
| image rgb565 64x40 | 11.7 us | 5849 ns | 5847 ns | 2.01x | 2.01x | 272 B | 0 B | 0 B | 1143 B | 223 B |
| image argb8888 64x40 | 95.9 us | 100.0 us | 99.9 us | 0.96x | 0.96x | 272 B | 0 B | 0 B | 1143 B | 215 B |
| image rgb565 32x32 turned 30deg | 245.0 us | 526.5 us | 525.9 us | 0.47x | 0.47x | 2724 B | 512 B | 512 B | 1623 B | 1551 B |
| label 14 chars 8bpp | 79.1 us | 121.9 us | 60.9 us | 0.65x | 1.30x | 488 B | 0 B | 4659 B | 1015 B | 1051 B |
| label 14 chars (LVGL 4bpp) | 97.2 us | 121.9 us | 60.9 us | 0.80x | 1.60x | 488 B | 0 B | 4659 B | 1015 B | 1063 B |
| button: shadow gradient border label | 388.7 us | 405.6 us | 365.4 us | 0.96x | 1.06x | 1588 B | 1024 B | 5123 B | 1215 B | 2495 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 45.6 us | 35.8 us | 35.8 us | 1.27x | 1.27x | 176 B | 0 B | 0 B | 583 B | 119 B |
| rrect 200x150 r16 | 142.4 us | 97.9 us | 95.3 us | 1.45x | 1.49x | 696 B | 1292 B | 1292 B | 615 B | 1035 B |
| rrect 200x150 r16 50% | 426.0 us | 166.9 us | 164.2 us | 2.55x | 2.59x | 376 B | 1292 B | 1292 B | 687 B | 1035 B |
| border 200x150 r16 w2 | 214.8 us | 95.9 us | 93.4 us | 2.24x | 2.30x | 656 B | 1292 B | 1292 B | 671 B | 1427 B |
| rrect 200x150 r16 vertical gradient | 336.2 us | 235.8 us | 233.0 us | 1.43x | 1.44x | 992 B | 1292 B | 1292 B | 727 B | 1851 B |
| shadow of 200x150 r16 width 24 | 1.98 ms | 1.01 ms | 1.00 ms | 1.97x | 1.98x | 3576 B | 1344 B | 1344 B | 639 B | 1135 B |
| circle r70 | 349.8 us | 324.5 us | 302.3 us | 1.08x | 1.16x | 1776 B | 1240 B | 1240 B | 647 B | 803 B |
| arc 270deg r70 w12 round | 451.8 us | 544.8 us | 442.9 us | 0.83x | 1.02x | 1348 B | 1788 B | 1452 B | 999 B | 1147 B |
| line 200x150 w3 | 446.7 us | 265.7 us | 265.7 us | 1.68x | 1.68x | 372 B | 0 B | 0 B | 823 B | 1351 B |
| polyline 101pt w3 round | 4.08 ms | 1.63 ms | 1.63 ms | 2.50x | 2.50x | 984 B | 0 B | 0 B | 1211 B | 1327 B |
| image rgb565 64x40 at 3x | 2.42 ms | 3.28 ms | 3.27 ms | 0.74x | 0.74x | 2552 B | 0 B | 0 B | 1727 B | 1527 B |
| label 6 lines 8bpp | 940.4 us | 1.75 ms | 796.3 us | 0.54x | 1.18x | 520 B | 0 B | 8782 B | 1031 B | 1067 B |
| card: shadow fill border text bar | 3.47 ms | 3.26 ms | 2.12 ms | 1.06x | 1.64x | 4576 B | 1344 B | 10126 B | 1231 B | 1627 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 6002 ns | 4327 ns | 4327 ns | 1.39x | 1.39x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 32.5 us | 35.3 us | 34.7 us | 0.92x | 0.93x | 212 B | 512 B | 512 B | 567 B | 1063 B |
| rrect 200x150 r16 50% | 50.1 us | 39.2 us | 38.7 us | 1.28x | 1.30x | 212 B | 512 B | 512 B | 567 B | 1027 B |
| border 200x150 r16 w2 | 37.6 us | 42.3 us | 41.8 us | 0.89x | 0.90x | 172 B | 512 B | 512 B | 607 B | 1203 B |
| rrect 200x150 r16 vertical gradient | 68.8 us | 78.8 us | 78.3 us | 0.87x | 0.88x | 828 B | 512 B | 512 B | 607 B | 1963 B |
| shadow of 200x150 r16 width 24 | 358.0 us | 308.7 us | 307.5 us | 1.16x | 1.16x | 3576 B | 1344 B | 1344 B | 623 B | 1103 B |
| line 200x150 w3 | 83.8 us | 54.1 us | 54.1 us | 1.55x | 1.55x | 204 B | 0 B | 0 B | 807 B | 1267 B |
| polyline 101pt w3 round | 268.1 us | 77.0 us | 77.0 us | 3.48x | 3.48x | 984 B | 0 B | 0 B | 1191 B | 1283 B |
| image rgb565 64x40 at 3x | 113.6 us | 99.3 us | 99.2 us | 1.14x | 1.15x | 2192 B | 0 B | 0 B | 1623 B | 1447 B |
| card: shadow fill border text bar | 562.1 us | 585.5 us | 440.3 us | 0.96x | 1.28x | 4440 B | 1344 B | 5288 B | 1215 B | 1235 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4990 ns | 2282 ns | 2282 ns | 2.19x | 2.19x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 6374 ns | 3282 ns | 3240 ns | 1.94x | 1.97x | 224 B | 0 B | 0 B | 567 B | 527 B |
| rrect 200x150 r16 50% | 21.4 us | 13.0 us | 13.1 us | 1.64x | 1.64x | 224 B | 0 B | 0 B | 567 B | 483 B |
| rrect 200x150 r16 vertical gradient | 58.8 us | 36.4 us | 36.3 us | 1.62x | 1.62x | 840 B | 0 B | 0 B | 607 B | 1419 B |
| circle r70 | 86.5 us | 69.1 us | 68.5 us | 1.25x | 1.26x | 224 B | 512 B | 512 B | 583 B | 787 B |
| arc 270deg r70 w12 round | 120.5 us | 151.1 us | 116.2 us | 0.80x | 1.04x | 344 B | 1024 B | 1024 B | 1055 B | 1131 B |
| line 200x150 w3 | 99.7 us | 69.7 us | 69.7 us | 1.43x | 1.43x | 212 B | 0 B | 0 B | 807 B | 1267 B |
| polyline 101pt w3 round | 488.7 us | 167.9 us | 167.9 us | 2.91x | 2.91x | 984 B | 0 B | 0 B | 1191 B | 1283 B |
| image rgb565 64x40 at 3x | 247.3 us | 356.4 us | 356.3 us | 0.69x | 0.69x | 2720 B | 0 B | 0 B | 1623 B | 1447 B |
| label 6 lines 8bpp | 153.0 us | 314.7 us | 86.7 us | 0.49x | 1.76x | 520 B | 0 B | 4523 B | 1015 B | 1051 B |
| card: shadow fill border text bar | 538.4 us | 440.2 us | 171.6 us | 1.22x | 3.14x | 4440 B | 1344 B | 6648 B | 1215 B | 1083 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 64.4 us | 61.5 us | 61.5 us | 1.05x | 1.05x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 114.4 us | 96.4 us | 95.8 us | 1.19x | 1.19x | 376 B | 1292 B | 1292 B | 567 B | 1019 B |
| rrect 200x150 r16 50% | 418.5 us | 186.3 us | 185.6 us | 2.25x | 2.26x | 376 B | 1292 B | 1292 B | 567 B | 1019 B |
| border 200x150 r16 w2 | 139.1 us | 49.4 us | 48.9 us | 2.82x | 2.85x | 336 B | 1292 B | 1292 B | 639 B | 1411 B |
| rrect 200x150 r16 vertical gradient | 207.1 us | 226.5 us | 226.0 us | 0.91x | 0.92x | 992 B | 1292 B | 1292 B | 607 B | 1835 B |
| shadow of 200x150 r16 width 24 | 1.06 ms | 918.9 us | 917.7 us | 1.16x | 1.16x | 3576 B | 1344 B | 1344 B | 727 B | 1043 B |
| circle r70 | 255.6 us | 294.5 us | 286.9 us | 0.87x | 0.89x | 316 B | 2056 B | 2056 B | 687 B | 895 B |
| arc 270deg r70 w12 round | 420.8 us | 399.3 us | 363.1 us | 1.05x | 1.16x | 436 B | 3132 B | 3132 B | 951 B | 1131 B |
| line 200x150 w3 | 421.4 us | 257.3 us | 257.3 us | 1.64x | 1.64x | 372 B | 0 B | 0 B | 807 B | 1295 B |
| polyline 101pt w3 round | 3.98 ms | 1.76 ms | 1.76 ms | 2.26x | 2.26x | 984 B | 0 B | 0 B | 1191 B | 1283 B |
| image rgb565 64x40 at 3x | 2.39 ms | 3.27 ms | 3.27 ms | 0.73x | 0.73x | 2552 B | 0 B | 0 B | 1711 B | 1511 B |
| label 6 lines 8bpp | 693.8 us | 1.22 ms | 626.1 us | 0.57x | 1.11x | 520 B | 0 B | 8782 B | 1119 B | 1063 B |
| card: shadow fill border text bar | 2.16 ms | 2.44 ms | 1.79 ms | 0.88x | 1.21x | 4440 B | 1344 B | 10126 B | 1215 B | 1611 B |

