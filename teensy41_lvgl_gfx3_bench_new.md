## teensy41@600MHz-ram2

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 16 | 1.14x | 1.25x |
| strips | 13 | 10 | 1.16x | 1.37x |
| corner | 10 | 7 | 1.28x | 1.32x |
| middle | 11 | 10 | 1.35x | 1.69x |
| screen | 13 | 9 | 1.05x | 1.16x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 9517 ns | 8246 ns | 8244 ns | 1.15x | 1.15x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 4x4 (per-call cost) | 3675 ns | 950 ns | 949 ns | 3.87x | 3.87x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 100x40 50% | 29.4 us | 21.2 us | 21.2 us | 1.39x | 1.39x | 176 B | 0 B | 0 B | 567 B | 55 B |
| rrect 100x40 r8 | 33.3 us | 48.9 us | 44.0 us | 0.68x | 0.76x | 276 B | 1044 B | 1044 B | 567 B | 1023 B |
| rrect 100x40 r8 50% | 84.9 us | 60.8 us | 56.0 us | 1.40x | 1.52x | 276 B | 1044 B | 1044 B | 567 B | 979 B |
| pill 50x24 | 40.6 us | 53.2 us | 48.9 us | 0.76x | 0.83x | 228 B | 1024 B | 1024 B | 567 B | 755 B |
| circle r8 | 24.8 us | 30.1 us | 29.5 us | 0.82x | 0.84x | 192 B | 512 B | 512 B | 567 B | 699 B |
| circle r20 | 62.1 us | 83.3 us | 78.3 us | 0.75x | 0.79x | 216 B | 1068 B | 1068 B | 567 B | 699 B |
| border 100x40 r8 w2 | 65.4 us | 63.7 us | 55.1 us | 1.03x | 1.19x | 236 B | 1640 B | 1640 B | 607 B | 1139 B |
| ring r20 w3 | 72.9 us | 122.0 us | 113.0 us | 0.60x | 0.64x | 176 B | 1848 B | 1848 B | 607 B | 691 B |
| line level 200 w1 | 3990 ns | 873 ns | 872 ns | 4.57x | 4.58x | 164 B | 0 B | 0 B | 807 B | 31 B |
| line 100x30 w1 | 95.2 us | 53.2 us | 53.2 us | 1.79x | 1.79x | 268 B | 0 B | 0 B | 807 B | 1251 B |
| line 100x30 w3 | 109.1 us | 68.3 us | 68.3 us | 1.60x | 1.60x | 272 B | 0 B | 0 B | 807 B | 1251 B |
| line 100x30 w3 round | 118.2 us | 59.1 us | 59.0 us | 2.00x | 2.00x | 272 B | 0 B | 0 B | 1047 B | 1251 B |
| line 20x6 w3 round | 45.9 us | 17.7 us | 17.7 us | 2.60x | 2.60x | 192 B | 0 B | 0 B | 1047 B | 1327 B |
| line level 200 w2 dashed 8 4 | 9966 ns | 15.2 us | 15.2 us | 0.66x | 0.66x | 364 B | 0 B | 0 B | 807 B | 1139 B |
| polyline 21pt w2 round | 820.7 us | 237.4 us | 235.2 us | 3.46x | 3.49x | 356 B | 0 B | 3732 B | 1151 B | 1227 B |
| triangle 40x36 | 76.6 us | 51.3 us | 50.7 us | 1.49x | 1.51x | 240 B | 512 B | 512 B | 703 B | 703 B |
| arc 270deg r20 w4 | 102.1 us | 123.4 us | 104.5 us | 0.83x | 0.98x | 192 B | 1488 B | 1488 B | 967 B | 987 B |
| arc 270deg r20 w4 round | 108.6 us | 134.8 us | 111.6 us | 0.81x | 0.97x | 208 B | 1760 B | 1760 B | 951 B | 1091 B |
| rrect 100x40 r8 vertical gradient | 53.5 us | 109.2 us | 104.3 us | 0.49x | 0.51x | 448 B | 1044 B | 1044 B | 607 B | 1939 B |
| rrect 100x40 r8 horizontal gradient | 142.9 us | 138.4 us | 133.5 us | 1.03x | 1.07x | 688 B | 1044 B | 1044 B | 607 B | 1923 B |
| shadow of 100x24 r8 width 12 | 211.5 us | 237.1 us | 236.5 us | 0.89x | 0.89x | 1064 B | 1024 B | 1024 B | 623 B | 1035 B |
| image rgb565 64x40 | 11.4 us | 5464 ns | 5462 ns | 2.09x | 2.09x | 272 B | 0 B | 0 B | 1143 B | 223 B |
| image argb8888 64x40 | 95.7 us | 98.7 us | 98.7 us | 0.97x | 0.97x | 272 B | 0 B | 0 B | 1143 B | 215 B |
| image rgb565 32x32 turned 30deg | 243.9 us | 527.4 us | 526.8 us | 0.46x | 0.46x | 2724 B | 512 B | 512 B | 1623 B | 1607 B |
| label 14 chars 8bpp | 78.7 us | 119.7 us | 59.9 us | 0.66x | 1.31x | 488 B | 0 B | 4659 B | 1015 B | 1043 B |
| label 14 chars (LVGL 4bpp) | 96.8 us | 119.7 us | 59.9 us | 0.81x | 1.61x | 488 B | 0 B | 4659 B | 1047 B | 1043 B |
| button: shadow gradient border label | 387.7 us | 473.7 us | 420.9 us | 0.82x | 0.92x | 1588 B | 1628 B | 6147 B | 1215 B | 1951 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 45.4 us | 36.2 us | 36.1 us | 1.26x | 1.26x | 176 B | 0 B | 0 B | 583 B | 119 B |
| rrect 200x150 r16 | 141.5 us | 168.9 us | 142.1 us | 0.84x | 1.00x | 696 B | 1216 B | 1104 B | 615 B | 1039 B |
| rrect 200x150 r16 50% | 425.4 us | 225.6 us | 198.9 us | 1.89x | 2.14x | 376 B | 1216 B | 1104 B | 687 B | 995 B |
| border 200x150 r16 w2 | 212.9 us | 199.3 us | 150.9 us | 1.07x | 1.41x | 656 B | 1620 B | 2472 B | 671 B | 1155 B |
| rrect 200x150 r16 vertical gradient | 335.0 us | 366.4 us | 339.5 us | 0.91x | 0.99x | 992 B | 1216 B | 1104 B | 727 B | 1955 B |
| shadow of 200x150 r16 width 24 | 1.98 ms | 998.1 us | 992.5 us | 1.99x | 2.00x | 3576 B | 1344 B | 1344 B | 743 B | 1051 B |
| circle r70 | 347.7 us | 306.0 us | 284.5 us | 1.14x | 1.22x | 1776 B | 1240 B | 1240 B | 647 B | 715 B |
| arc 270deg r70 w12 round | 446.8 us | 525.6 us | 423.7 us | 0.85x | 1.05x | 1348 B | 1788 B | 1452 B | 1071 B | 1107 B |
| line 200x150 w3 | 446.9 us | 247.9 us | 247.8 us | 1.80x | 1.80x | 372 B | 0 B | 0 B | 823 B | 1267 B |
| polyline 101pt w3 round | 4.07 ms | 1.60 ms | 1.60 ms | 2.54x | 2.54x | 984 B | 0 B | 0 B | 1211 B | 1283 B |
| image rgb565 64x40 at 3x | 2.42 ms | 3.28 ms | 3.28 ms | 0.74x | 0.74x | 2552 B | 0 B | 0 B | 1727 B | 1575 B |
| label 6 lines 8bpp | 935.2 us | 1.72 ms | 784.3 us | 0.54x | 1.19x | 520 B | 0 B | 8782 B | 1031 B | 1059 B |
| card: shadow fill border text bar | 3.46 ms | 3.42 ms | 2.22 ms | 1.01x | 1.56x | 4576 B | 1620 B | 11.2 KB | 1335 B | 1187 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 5925 ns | 4475 ns | 4473 ns | 1.32x | 1.32x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 32.2 us | 33.2 us | 32.7 us | 0.97x | 0.99x | 212 B | 512 B | 512 B | 567 B | 1023 B |
| rrect 200x150 r16 50% | 49.9 us | 37.7 us | 37.2 us | 1.32x | 1.34x | 212 B | 512 B | 512 B | 567 B | 979 B |
| border 200x150 r16 w2 | 37.6 us | 39.2 us | 38.7 us | 0.96x | 0.97x | 172 B | 512 B | 512 B | 607 B | 1139 B |
| rrect 200x150 r16 vertical gradient | 68.5 us | 75.7 us | 75.1 us | 0.91x | 0.91x | 828 B | 512 B | 512 B | 607 B | 1939 B |
| shadow of 200x150 r16 width 24 | 357.4 us | 306.3 us | 305.2 us | 1.17x | 1.17x | 3576 B | 1344 B | 1344 B | 727 B | 1095 B |
| line 200x150 w3 | 83.7 us | 50.4 us | 50.4 us | 1.66x | 1.66x | 204 B | 0 B | 0 B | 807 B | 1251 B |
| polyline 101pt w3 round | 267.8 us | 74.7 us | 74.7 us | 3.59x | 3.59x | 984 B | 0 B | 0 B | 1191 B | 1267 B |
| image rgb565 64x40 at 3x | 113.2 us | 99.1 us | 99.1 us | 1.14x | 1.14x | 2192 B | 0 B | 0 B | 1623 B | 1455 B |
| card: shadow fill border text bar | 559.8 us | 574.4 us | 432.4 us | 0.97x | 1.29x | 4440 B | 1344 B | 5288 B | 1215 B | 1171 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4914 ns | 2333 ns | 2331 ns | 2.11x | 2.11x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 6253 ns | 3117 ns | 3124 ns | 2.01x | 2.00x | 224 B | 0 B | 0 B | 567 B | 487 B |
| rrect 200x150 r16 50% | 21.2 us | 12.9 us | 12.9 us | 1.65x | 1.65x | 224 B | 0 B | 0 B | 567 B | 435 B |
| rrect 200x150 r16 vertical gradient | 58.7 us | 33.4 us | 33.4 us | 1.76x | 1.76x | 840 B | 0 B | 0 B | 607 B | 1395 B |
| circle r70 | 86.4 us | 64.1 us | 63.5 us | 1.35x | 1.36x | 224 B | 512 B | 512 B | 583 B | 699 B |
| arc 270deg r70 w12 round | 120.1 us | 145.8 us | 110.8 us | 0.82x | 1.08x | 344 B | 1024 B | 1024 B | 951 B | 1091 B |
| line 200x150 w3 | 99.6 us | 64.7 us | 64.6 us | 1.54x | 1.54x | 212 B | 0 B | 0 B | 807 B | 1251 B |
| polyline 101pt w3 round | 488.5 us | 161.7 us | 161.7 us | 3.02x | 3.02x | 984 B | 0 B | 0 B | 1223 B | 1267 B |
| image rgb565 64x40 at 3x | 247.8 us | 354.8 us | 354.8 us | 0.70x | 0.70x | 2720 B | 0 B | 0 B | 1623 B | 1519 B |
| label 6 lines 8bpp | 151.3 us | 308.2 us | 85.6 us | 0.49x | 1.77x | 520 B | 0 B | 4523 B | 1015 B | 1043 B |
| card: shadow fill border text bar | 534.6 us | 431.1 us | 168.7 us | 1.24x | 3.17x | 4440 B | 1344 B | 6648 B | 1215 B | 1075 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 64.3 us | 61.5 us | 61.5 us | 1.04x | 1.04x | 176 B | 0 B | 0 B | 671 B | 103 B |
| rrect 200x150 r16 | 114.1 us | 142.1 us | 135.9 us | 0.80x | 0.84x | 376 B | 1648 B | 1648 B | 567 B | 1023 B |
| rrect 200x150 r16 50% | 418.5 us | 229.5 us | 223.4 us | 1.82x | 1.87x | 376 B | 1648 B | 1648 B | 567 B | 979 B |
| border 200x150 r16 w2 | 138.9 us | 114.2 us | 103.0 us | 1.22x | 1.35x | 336 B | 2436 B | 2436 B | 607 B | 1139 B |
| rrect 200x150 r16 vertical gradient | 207.0 us | 330.3 us | 324.4 us | 0.63x | 0.64x | 992 B | 1648 B | 1648 B | 607 B | 1939 B |
| shadow of 200x150 r16 width 24 | 1.06 ms | 907.4 us | 906.1 us | 1.17x | 1.17x | 3576 B | 1344 B | 1344 B | 655 B | 1035 B |
| circle r70 | 255.2 us | 277.7 us | 270.3 us | 0.92x | 0.94x | 316 B | 2056 B | 2056 B | 583 B | 699 B |
| arc 270deg r70 w12 round | 416.2 us | 379.8 us | 343.6 us | 1.10x | 1.21x | 436 B | 3132 B | 3132 B | 951 B | 1091 B |
| line 200x150 w3 | 421.8 us | 239.4 us | 239.3 us | 1.76x | 1.76x | 372 B | 0 B | 0 B | 807 B | 1251 B |
| polyline 101pt w3 round | 3.98 ms | 1.73 ms | 1.73 ms | 2.30x | 2.30x | 984 B | 0 B | 0 B | 1191 B | 1267 B |
| image rgb565 64x40 at 3x | 2.39 ms | 3.27 ms | 3.27 ms | 0.73x | 0.73x | 2552 B | 0 B | 0 B | 1623 B | 1519 B |
| label 6 lines 8bpp | 691.6 us | 1.19 ms | 616.9 us | 0.58x | 1.12x | 520 B | 0 B | 8782 B | 1015 B | 1119 B |
| card: shadow fill border text bar | 2.16 ms | 2.55 ms | 1.89 ms | 0.84x | 1.14x | 4440 B | 2436 B | 11.2 KB | 1215 B | 1171 B |

