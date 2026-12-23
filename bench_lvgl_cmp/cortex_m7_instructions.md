## cortex-m7-instructions

Instructions per call, lower is better. The ratios are LVGL over gfx3: **above 1 gfx3 is faster, below 1 LVGL is.**
ram is the most heap a call takes, with any cache it keeps.

| group | cases | gfx3 faster | geometric mean, no cache | with caches |
|---|---:|---:|---:|---:|
| strip | 29 | 15 | 0.95x | 1.02x |
| strips | 13 | 9 | 1.08x | 1.24x |
| corner | 10 | 7 | 1.15x | 1.18x |
| middle | 11 | 9 | 1.21x | 1.50x |
| screen | 13 | 5 | 0.95x | 1.04x |

### strip: Small shapes, whole, in a 320x48 strip

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 100x40 | 4.9 k | 4.3 k | 4.3 k | 1.13x | 1.13x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rect 4x4 (per-call cost) | 1.6 k | 0.6 k | 0.6 k | 2.57x | 2.57x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rect 100x40 50% | 31.1 k | 16.2 k | 16.2 k | 1.92x | 1.92x | 176 B | 0 B | 0 B | 527 B | 91 B |
| rrect 100x40 r8 | 16.7 k | 28.7 k | 26.5 k | 0.58x | 0.63x | 276 B | 1044 B | 1044 B | 527 B | 1003 B |
| rrect 100x40 r8 50% | 55.6 k | 37.4 k | 35.2 k | 1.48x | 1.58x | 276 B | 1044 B | 1044 B | 527 B | 987 B |
| pill 50x24 | 18.0 k | 31.3 k | 29.2 k | 0.57x | 0.62x | 228 B | 1024 B | 1024 B | 527 B | 747 B |
| circle r8 | 11.6 k | 18.2 k | 18.0 k | 0.64x | 0.64x | 192 B | 512 B | 512 B | 527 B | 691 B |
| circle r20 | 27.3 k | 49.2 k | 46.7 k | 0.55x | 0.58x | 216 B | 1068 B | 1068 B | 527 B | 691 B |
| border 100x40 r8 w2 | 29.1 k | 39.2 k | 34.9 k | 0.74x | 0.83x | 236 B | 1640 B | 1640 B | 583 B | 1119 B |
| ring r20 w3 | 31.6 k | 77.7 k | 72.9 k | 0.41x | 0.43x | 176 B | 1848 B | 1848 B | 583 B | 719 B |
| line level 200 w1 | 1.8 k | 0.5 k | 0.5 k | 3.29x | 3.29x | 164 B | 0 B | 0 B | 783 B | 35 B |
| line 100x30 w1 | 46.8 k | 33.9 k | 33.9 k | 1.38x | 1.38x | 276 B | 0 B | 0 B | 783 B | 1259 B |
| line 100x30 w3 | 52.9 k | 45.9 k | 45.9 k | 1.15x | 1.15x | 276 B | 0 B | 0 B | 783 B | 1259 B |
| line 100x30 w3 round | 56.9 k | 38.4 k | 38.4 k | 1.48x | 1.48x | 276 B | 0 B | 0 B | 1015 B | 1259 B |
| line 20x6 w3 round | 21.4 k | 11.2 k | 11.2 k | 1.92x | 1.92x | 192 B | 0 B | 0 B | 1015 B | 1259 B |
| line level 200 w2 dashed 8 4 | 6.1 k | 10.3 k | 10.3 k | 0.59x | 0.59x | 364 B | 0 B | 0 B | 783 B | 1259 B |
| polyline 21pt w2 round | 369.3 k | 163.6 k | 156.6 k | 2.26x | 2.36x | 352 B | 0 B | 3732 B | 1119 B | 1235 B |
| triangle 40x36 | 33.8 k | 30.5 k | 30.3 k | 1.11x | 1.12x | 240 B | 512 B | 512 B | 671 B | 563 B |
| arc 270deg r20 w4 | 45.1 k | 73.6 k | 64.2 k | 0.61x | 0.70x | 192 B | 1488 B | 1488 B | 919 B | 1015 B |
| arc 270deg r20 w4 round | 48.3 k | 80.7 k | 68.8 k | 0.60x | 0.70x | 208 B | 1760 B | 1760 B | 919 B | 1115 B |
| rrect 100x40 r8 vertical gradient | 27.2 k | 57.6 k | 55.3 k | 0.47x | 0.49x | 448 B | 1044 B | 1044 B | 567 B | 1931 B |
| rrect 100x40 r8 horizontal gradient | 90.0 k | 79.6 k | 77.3 k | 1.13x | 1.16x | 688 B | 1044 B | 1044 B | 571 B | 1907 B |
| shadow of 100x24 r8 width 12 | 134.5 k | 150.7 k | 150.4 k | 0.89x | 0.89x | 1076 B | 1024 B | 1024 B | 591 B | 1051 B |
| image rgb565 64x40 | 6.8 k | 4.8 k | 4.8 k | 1.42x | 1.42x | 272 B | 0 B | 0 B | 1123 B | 207 B |
| image argb8888 64x40 | 69.8 k | 77.7 k | 77.7 k | 0.90x | 0.90x | 272 B | 0 B | 0 B | 1123 B | 191 B |
| image rgb565 32x32 turned 30deg | 169.3 k | 343.7 k | 343.4 k | 0.49x | 0.49x | 2724 B | 512 B | 512 B | 1591 B | 1471 B |
| label 14 chars 8bpp | 37.0 k | 70.6 k | 36.3 k | 0.52x | 1.02x | 488 B | 0 B | 4659 B | 983 B | 1019 B |
| label 14 chars (LVGL 4bpp) | 49.8 k | 70.6 k | 36.3 k | 0.71x | 1.37x | 488 B | 0 B | 4659 B | 983 B | 1019 B |
| button: shadow gradient border label | 218.3 k | 286.1 k | 257.1 k | 0.76x | 0.85x | 1576 B | 1628 B | 6147 B | 1167 B | 1939 B |

### strips: Big shapes over a 320x240 screen, in 5 strips of 48 rows

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 28.7 k | 25.2 k | 25.2 k | 1.14x | 1.14x | 176 B | 0 B | 0 B | 543 B | 103 B |
| rrect 200x150 r16 | 78.6 k | 92.2 k | 80.4 k | 0.85x | 0.98x | 704 B | 1216 B | 1104 B | 575 B | 1019 B |
| rrect 200x150 r16 50% | 326.1 k | 151.2 k | 139.5 k | 2.16x | 2.34x | 376 B | 1216 B | 1104 B | 543 B | 1003 B |
| border 200x150 r16 w2 | 100.3 k | 114.9 k | 92.4 k | 0.87x | 1.09x | 612 B | 1620 B | 2472 B | 631 B | 1135 B |
| rrect 200x150 r16 vertical gradient | 182.0 k | 191.9 k | 180.1 k | 0.95x | 1.01x | 992 B | 1216 B | 1104 B | 583 B | 1947 B |
| shadow of 200x150 r16 width 24 | 1449.7 k | 652.9 k | 650.8 k | 2.22x | 2.23x | 3576 B | 1344 B | 1344 B | 607 B | 1067 B |
| circle r70 | 172.9 k | 179.9 k | 169.8 k | 0.96x | 1.02x | 1788 B | 1240 B | 1240 B | 599 B | 707 B |
| arc 270deg r70 w12 round | 215.2 k | 305.2 k | 255.7 k | 0.71x | 0.84x | 1324 B | 1788 B | 1452 B | 967 B | 1131 B |
| line 200x150 w3 | 227.4 k | 151.0 k | 150.9 k | 1.51x | 1.51x | 372 B | 0 B | 0 B | 799 B | 1275 B |
| polyline 101pt w3 round | 1834.3 k | 1064.6 k | 1064.5 k | 1.72x | 1.72x | 984 B | 0 B | 0 B | 1167 B | 1283 B |
| image rgb565 64x40 at 3x | 1978.5 k | 2310.5 k | 2310.3 k | 0.86x | 0.86x | 2552 B | 0 B | 0 B | 1607 B | 1343 B |
| label 6 lines 8bpp | 442.2 k | 1013.3 k | 484.4 k | 0.44x | 0.91x | 520 B | 0 B | 8782 B | 999 B | 1035 B |
| card: shadow fill border text bar | 2155.6 k | 2068.0 k | 1397.0 k | 1.04x | 1.54x | 4544 B | 1620 B | 11.2 KB | 1191 B | 1175 B |

### corner: Big shapes through a 48x48 window at their corner

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 3.3 k | 2.7 k | 2.7 k | 1.21x | 1.21x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rrect 200x150 r16 | 14.6 k | 18.3 k | 18.1 k | 0.80x | 0.81x | 212 B | 512 B | 512 B | 527 B | 1003 B |
| rrect 200x150 r16 50% | 27.0 k | 21.7 k | 21.5 k | 1.24x | 1.25x | 212 B | 512 B | 512 B | 527 B | 987 B |
| border 200x150 r16 w2 | 16.7 k | 22.8 k | 22.6 k | 0.73x | 0.74x | 172 B | 512 B | 512 B | 583 B | 1119 B |
| rrect 200x150 r16 vertical gradient | 34.1 k | 38.4 k | 38.2 k | 0.89x | 0.89x | 828 B | 512 B | 512 B | 567 B | 1931 B |
| shadow of 200x150 r16 width 24 | 267.3 k | 209.7 k | 209.3 k | 1.27x | 1.28x | 3576 B | 1344 B | 1344 B | 591 B | 1051 B |
| line 200x150 w3 | 38.1 k | 30.6 k | 30.6 k | 1.25x | 1.25x | 204 B | 0 B | 0 B | 783 B | 1259 B |
| polyline 101pt w3 round | 123.6 k | 47.4 k | 47.4 k | 2.61x | 2.61x | 984 B | 0 B | 0 B | 1151 B | 1267 B |
| image rgb565 64x40 at 3x | 83.0 k | 66.5 k | 66.5 k | 1.25x | 1.25x | 2192 B | 0 B | 0 B | 1591 B | 1327 B |
| card: shadow fill border text bar | 364.5 k | 363.8 k | 286.1 k | 1.00x | 1.27x | 4440 B | 1344 B | 5288 B | 1175 B | 1159 B |

### middle: Big shapes through a 48x48 window inside them

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 2.6 k | 1.7 k | 1.7 k | 1.53x | 1.53x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rrect 200x150 r16 | 3.4 k | 2.2 k | 2.2 k | 1.56x | 1.57x | 224 B | 0 B | 0 B | 527 B | 451 B |
| rrect 200x150 r16 50% | 20.4 k | 9.1 k | 9.1 k | 2.24x | 2.25x | 224 B | 0 B | 0 B | 527 B | 427 B |
| rrect 200x150 r16 vertical gradient | 31.3 k | 18.6 k | 18.6 k | 1.68x | 1.68x | 840 B | 0 B | 0 B | 567 B | 1371 B |
| circle r70 | 39.0 k | 34.5 k | 34.3 k | 1.13x | 1.14x | 224 B | 512 B | 512 B | 543 B | 691 B |
| arc 270deg r70 w12 round | 54.4 k | 79.6 k | 62.3 k | 0.68x | 0.87x | 352 B | 1024 B | 1024 B | 919 B | 1115 B |
| line 200x150 w3 | 45.6 k | 39.5 k | 39.5 k | 1.15x | 1.15x | 212 B | 0 B | 0 B | 783 B | 1259 B |
| polyline 101pt w3 round | 220.7 k | 102.4 k | 102.3 k | 2.16x | 2.16x | 984 B | 0 B | 0 B | 1151 B | 1267 B |
| image rgb565 64x40 at 3x | 200.5 k | 242.9 k | 242.9 k | 0.83x | 0.83x | 2720 B | 0 B | 0 B | 1591 B | 1327 B |
| label 6 lines 8bpp | 74.0 k | 178.4 k | 54.9 k | 0.42x | 1.35x | 520 B | 0 B | 4523 B | 983 B | 1019 B |
| card: shadow fill border text bar | 351.6 k | 249.9 k | 102.1 k | 1.41x | 3.44x | 4440 B | 1344 B | 6648 B | 1175 B | 1059 B |

### screen: Big shapes into a whole 320x240 bitmap (PSRAM on an ESP32, RAM2 on a Teensy)

| case | LVGL | gfx3 | gfx3+cache | LVGL / gfx3 | LVGL / gfx3+cache | LVGL ram | gfx3 ram | gfx3+cache ram | LVGL stack | gfx3 stack |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| rect 200x150 | 22.3 k | 22.9 k | 22.9 k | 0.98x | 0.98x | 176 B | 0 B | 0 B | 527 B | 87 B |
| rrect 200x150 r16 | 53.8 k | 68.2 k | 65.3 k | 0.79x | 0.82x | 376 B | 1648 B | 1648 B | 527 B | 1003 B |
| rrect 200x150 r16 50% | 300.7 k | 127.4 k | 124.5 k | 2.36x | 2.42x | 376 B | 1648 B | 1648 B | 527 B | 987 B |
| border 200x150 r16 w2 | 64.2 k | 73.2 k | 67.6 k | 0.88x | 0.95x | 336 B | 2436 B | 2436 B | 583 B | 1119 B |
| rrect 200x150 r16 vertical gradient | 99.9 k | 163.5 k | 160.6 k | 0.61x | 0.62x | 992 B | 1648 B | 1648 B | 567 B | 1931 B |
| shadow of 200x150 r16 width 24 | 654.2 k | 590.5 k | 590.1 k | 1.11x | 1.11x | 3576 B | 1344 B | 1344 B | 591 B | 1051 B |
| circle r70 | 129.9 k | 164.0 k | 160.1 k | 0.79x | 0.81x | 316 B | 2056 B | 2056 B | 543 B | 691 B |
| arc 270deg r70 w12 round | 200.4 k | 231.8 k | 213.6 k | 0.86x | 0.94x | 436 B | 3132 B | 3132 B | 919 B | 1115 B |
| line 200x150 w3 | 216.3 k | 146.3 k | 146.3 k | 1.48x | 1.48x | 372 B | 0 B | 0 B | 783 B | 1259 B |
| polyline 101pt w3 round | 1762.4 k | 1147.9 k | 1147.9 k | 1.54x | 1.54x | 984 B | 0 B | 0 B | 1151 B | 1267 B |
| image rgb565 64x40 at 3x | 1964.6 k | 2304.6 k | 2304.6 k | 0.85x | 0.85x | 2552 B | 0 B | 0 B | 1591 B | 1327 B |
| label 6 lines 8bpp | 325.3 k | 674.7 k | 361.0 k | 0.48x | 0.90x | 520 B | 0 B | 8782 B | 983 B | 1019 B |
| card: shadow fill border text bar | 1148.5 k | 1454.7 k | 1129.0 k | 0.79x | 1.02x | 4484 B | 2436 B | 11.2 KB | 1175 B | 1159 B |
