## teensy41@600MHz-ram2

Time per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 16 | 1.16x | 1.27x |
| strips | 13 | 10 | 1.16x | 1.37x |
| corner | 10 | 7 | 1.29x | 1.33x |
| middle | 11 | 10 | 1.36x | 1.71x |
| screen | 13 | 9 | 1.06x | 1.17x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 9521 ns | 8146 ns | 8144 ns | 1.17x | 1.17x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 4x4 (per-call cost) | 3679 ns | 840 ns | 839 ns | 4.38x | 4.38x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rect 100x40 50% | 29.4 us | 20.7 us | 20.7 us | 1.42x | 1.42x | 176 B | 0 B | 0 B | 567 B | 55 B |
| rrect 100x40 r8 | 33.4 us | 48.8 us | 43.8 us | 0.68x | 0.76x | 276 B | 1044 B | 1044 B | 567 B | 1023 B |
| rrect 100x40 r8 50% | 84.9 us | 60.4 us | 55.6 us | 1.41x | 1.53x | 276 B | 1044 B | 1044 B | 567 B | 975 B |
| pill 50x24 | 40.7 us | 53.1 us | 48.8 us | 0.77x | 0.83x | 228 B | 1024 B | 1024 B | 567 B | 755 B |
| circle r8 | 24.8 us | 29.8 us | 29.3 us | 0.83x | 0.85x | 192 B | 512 B | 512 B | 567 B | 699 B |
| circle r20 | 62.1 us | 83.3 us | 78.2 us | 0.75x | 0.80x | 216 B | 1068 B | 1068 B | 567 B | 699 B |
| border 100x40 r8 w2 | 65.4 us | 63.4 us | 54.8 us | 1.03x | 1.19x | 236 B | 1640 B | 1640 B | 607 B | 1139 B |
| ring r20 w3 | 73.0 us | 122.0 us | 112.9 us | 0.60x | 0.65x | 176 B | 1848 B | 1848 B | 607 B | 691 B |
| line level 200 w1 | 3994 ns | 848 ns | 847 ns | 4.71x | 4.72x | 164 B | 0 B | 0 B | 807 B | 31 B |
| line 100x30 w1 | 95.2 us | 52.5 us | 52.5 us | 1.81x | 1.81x | 268 B | 0 B | 0 B | 807 B | 1243 B |
| line 100x30 w3 | 109.2 us | 67.9 us | 67.9 us | 1.61x | 1.61x | 272 B | 0 B | 0 B | 807 B | 1243 B |
| line 100x30 w3 round | 118.3 us | 58.0 us | 58.0 us | 2.04x | 2.04x | 272 B | 0 B | 0 B | 1047 B | 1243 B |
| line 20x6 w3 round | 46.0 us | 17.5 us | 17.5 us | 2.62x | 2.63x | 192 B | 0 B | 0 B | 1047 B | 1243 B |
| line level 200 w2 dashed 8 4 | 9972 ns | 15.3 us | 15.3 us | 0.65x | 0.65x | 364 B | 0 B | 0 B | 807 B | 1131 B |
| polyline 21pt w2 round | 821.1 us | 237.2 us | 234.7 us | 3.46x | 3.50x | 356 B | 0 B | 3732 B | 1151 B | 1219 B |
| triangle 40x36 | 76.6 us | 50.7 us | 50.1 us | 1.51x | 1.53x | 240 B | 512 B | 512 B | 703 B | 571 B |
| arc 270deg r20 w4 | 102.1 us | 123.1 us | 104.2 us | 0.83x | 0.98x | 192 B | 1488 B | 1488 B | 951 B | 987 B |
| arc 270deg r20 w4 round | 108.7 us | 134.7 us | 111.4 us | 0.81x | 0.98x | 208 B | 1760 B | 1760 B | 951 B | 1091 B |
| rrect 100x40 r8 vertical gradient | 53.6 us | 107.8 us | 102.9 us | 0.50x | 0.52x | 448 B | 1044 B | 1044 B | 607 B | 1939 B |
| rrect 100x40 r8 horizontal gradient | 142.9 us | 136.5 us | 131.7 us | 1.05x | 1.09x | 688 B | 1044 B | 1044 B | 607 B | 1923 B |
| shadow of 100x24 r8 width 12 | 211.7 us | 234.3 us | 233.7 us | 0.90x | 0.91x | 1064 B | 1024 B | 1024 B | 663 B | 1035 B |
| image rgb565 64x40 | 11.5 us | 5407 ns | 5405 ns | 2.13x | 2.13x | 272 B | 0 B | 0 B | 1143 B | 223 B |
| image argb8888 64x40 | 95.9 us | 97.2 us | 97.2 us | 0.99x | 0.99x | 272 B | 0 B | 0 B | 1143 B | 223 B |
| image rgb565 32x32 turned 30deg | 244.2 us | 516.8 us | 516.2 us | 0.47x | 0.47x | 2724 B | 512 B | 512 B | 1623 B | 1539 B |
| label 14 chars 8bpp | 78.8 us | 119.8 us | 59.7 us | 0.66x | 1.32x | 488 B | 0 B | 4659 B | 1015 B | 1035 B |
| label 14 chars (LVGL 4bpp) | 96.8 us | 119.8 us | 59.7 us | 0.81x | 1.62x | 488 B | 0 B | 4659 B | 1015 B | 1035 B |
| button: shadow gradient border label | 387.9 us | 468.8 us | 415.8 us | 0.83x | 0.93x | 1588 B | 1628 B | 6147 B | 1215 B | 1951 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 45.4 us | 35.7 us | 35.6 us | 1.27x | 1.27x | 176 B | 0 B | 0 B | 583 B | 175 B |
| rrect 200x150 r16 | 141.6 us | 168.4 us | 141.6 us | 0.84x | 1.00x | 696 B | 1216 B | 1104 B | 615 B | 1039 B |
| rrect 200x150 r16 50% | 425.4 us | 225.3 us | 198.8 us | 1.89x | 2.14x | 376 B | 1216 B | 1104 B | 687 B | 991 B |
| border 200x150 r16 w2 | 212.9 us | 198.3 us | 150.1 us | 1.07x | 1.42x | 656 B | 1620 B | 2472 B | 727 B | 1155 B |
| rrect 200x150 r16 vertical gradient | 335.1 us | 367.6 us | 340.8 us | 0.91x | 0.98x | 992 B | 1216 B | 1104 B | 623 B | 1955 B |
| shadow of 200x150 r16 width 24 | 1.98 ms | 989.6 us | 983.8 us | 2.00x | 2.01x | 3576 B | 1344 B | 1344 B | 639 B | 1111 B |
| circle r70 | 347.9 us | 305.8 us | 284.2 us | 1.14x | 1.22x | 1776 B | 1240 B | 1240 B | 647 B | 715 B |
| arc 270deg r70 w12 round | 447.1 us | 524.0 us | 421.9 us | 0.85x | 1.06x | 1348 B | 1788 B | 1452 B | 999 B | 1107 B |
| line 200x150 w3 | 447.2 us | 245.5 us | 245.5 us | 1.82x | 1.82x | 372 B | 0 B | 0 B | 895 B | 1259 B |
| polyline 101pt w3 round | 4.08 ms | 1.63 ms | 1.63 ms | 2.50x | 2.50x | 984 B | 0 B | 0 B | 1211 B | 1319 B |
| image rgb565 64x40 at 3x | 2.42 ms | 3.29 ms | 3.29 ms | 0.74x | 0.74x | 2552 B | 0 B | 0 B | 1639 B | 1535 B |
| label 6 lines 8bpp | 935.3 us | 1.72 ms | 781.6 us | 0.54x | 1.20x | 520 B | 0 B | 8782 B | 1031 B | 1051 B |
| card: shadow fill border text bar | 3.46 ms | 3.41 ms | 2.21 ms | 1.01x | 1.57x | 4576 B | 1620 B | 11.2 KB | 1231 B | 1187 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 5928 ns | 4388 ns | 4387 ns | 1.35x | 1.35x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 32.3 us | 33.0 us | 32.5 us | 0.98x | 0.99x | 212 B | 512 B | 512 B | 567 B | 1023 B |
| rrect 200x150 r16 50% | 49.9 us | 37.7 us | 37.2 us | 1.33x | 1.34x | 212 B | 512 B | 512 B | 567 B | 975 B |
| border 200x150 r16 w2 | 37.7 us | 39.2 us | 38.7 us | 0.96x | 0.97x | 172 B | 512 B | 512 B | 607 B | 1139 B |
| rrect 200x150 r16 vertical gradient | 68.6 us | 74.9 us | 74.4 us | 0.91x | 0.92x | 828 B | 512 B | 512 B | 607 B | 1939 B |
| shadow of 200x150 r16 width 24 | 357.5 us | 304.5 us | 303.3 us | 1.17x | 1.18x | 3576 B | 1344 B | 1344 B | 623 B | 1035 B |
| line 200x150 w3 | 83.8 us | 49.9 us | 49.9 us | 1.68x | 1.68x | 204 B | 0 B | 0 B | 807 B | 1243 B |
| polyline 101pt w3 round | 268.0 us | 74.7 us | 74.7 us | 3.59x | 3.59x | 984 B | 0 B | 0 B | 1191 B | 1259 B |
| image rgb565 64x40 at 3x | 113.4 us | 97.5 us | 97.5 us | 1.16x | 1.16x | 2192 B | 0 B | 0 B | 1623 B | 1451 B |
| card: shadow fill border text bar | 560.0 us | 572.4 us | 430.2 us | 0.98x | 1.30x | 4440 B | 1344 B | 5288 B | 1215 B | 1171 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 4917 ns | 2328 ns | 2326 ns | 2.11x | 2.11x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 6255 ns | 3122 ns | 3084 ns | 2.00x | 2.03x | 224 B | 0 B | 0 B | 567 B | 487 B |
| rrect 200x150 r16 50% | 21.2 us | 12.8 us | 12.8 us | 1.66x | 1.65x | 224 B | 0 B | 0 B | 567 B | 431 B |
| rrect 200x150 r16 vertical gradient | 58.8 us | 32.3 us | 32.3 us | 1.82x | 1.82x | 840 B | 0 B | 0 B | 607 B | 1395 B |
| circle r70 | 86.5 us | 63.9 us | 63.4 us | 1.35x | 1.36x | 224 B | 512 B | 512 B | 583 B | 699 B |
| arc 270deg r70 w12 round | 120.2 us | 145.4 us | 110.4 us | 0.83x | 1.09x | 344 B | 1024 B | 1024 B | 951 B | 1091 B |
| line 200x150 w3 | 99.7 us | 62.8 us | 62.8 us | 1.59x | 1.59x | 212 B | 0 B | 0 B | 807 B | 1287 B |
| polyline 101pt w3 round | 489.1 us | 161.8 us | 161.8 us | 3.02x | 3.02x | 984 B | 0 B | 0 B | 1191 B | 1259 B |
| image rgb565 64x40 at 3x | 248.1 us | 354.3 us | 354.3 us | 0.70x | 0.70x | 2720 B | 0 B | 0 B | 1623 B | 1451 B |
| label 6 lines 8bpp | 151.3 us | 308.4 us | 85.3 us | 0.49x | 1.77x | 520 B | 0 B | 4523 B | 1015 B | 1035 B |
| card: shadow fill border text bar | 534.7 us | 431.5 us | 168.3 us | 1.24x | 3.18x | 4440 B | 1344 B | 6648 B | 1215 B | 1151 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 64.3 us | 61.5 us | 61.5 us | 1.05x | 1.05x | 176 B | 0 B | 0 B | 567 B | 103 B |
| rrect 200x150 r16 | 114.2 us | 141.6 us | 135.4 us | 0.81x | 0.84x | 376 B | 1648 B | 1648 B | 567 B | 1023 B |
| rrect 200x150 r16 50% | 418.3 us | 229.3 us | 223.2 us | 1.82x | 1.87x | 376 B | 1648 B | 1648 B | 567 B | 1063 B |
| border 200x150 r16 w2 | 139.0 us | 113.5 us | 102.3 us | 1.22x | 1.36x | 336 B | 2436 B | 2436 B | 607 B | 1139 B |
| rrect 200x150 r16 vertical gradient | 206.5 us | 329.6 us | 321.0 us | 0.63x | 0.64x | 992 B | 1648 B | 1648 B | 607 B | 1939 B |
| shadow of 200x150 r16 width 24 | 1.06 ms | 904.0 us | 902.9 us | 1.18x | 1.18x | 3576 B | 1344 B | 1344 B | 727 B | 1035 B |
| circle r70 | 255.3 us | 277.5 us | 270.0 us | 0.92x | 0.95x | 316 B | 2056 B | 2056 B | 583 B | 699 B |
| arc 270deg r70 w12 round | 416.5 us | 378.2 us | 342.1 us | 1.10x | 1.22x | 436 B | 3132 B | 3132 B | 1055 B | 1091 B |
| line 200x150 w3 | 422.0 us | 236.9 us | 236.9 us | 1.78x | 1.78x | 372 B | 0 B | 0 B | 807 B | 1327 B |
| polyline 101pt w3 round | 3.98 ms | 1.77 ms | 1.77 ms | 2.25x | 2.25x | 984 B | 0 B | 0 B | 1231 B | 1259 B |
| image rgb565 64x40 at 3x | 2.39 ms | 3.28 ms | 3.28 ms | 0.73x | 0.73x | 2552 B | 0 B | 0 B | 1711 B | 1519 B |
| label 6 lines 8bpp | 691.7 us | 1.20 ms | 614.2 us | 0.58x | 1.13x | 520 B | 0 B | 8782 B | 1047 B | 1035 B |
| card: shadow fill border text bar | 2.15 ms | 2.55 ms | 1.88 ms | 0.84x | 1.15x | 4440 B | 2436 B | 11.2 KB | 1215 B | 1171 B |

