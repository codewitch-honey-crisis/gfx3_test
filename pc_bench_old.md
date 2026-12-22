## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 605 ns | 113 ns | 5.34x |
| sram | point x1000 |  | 7976 ns | 2363 ns | 3.38x |
| sram | line vertical 40 |  | 76 ns | 17 ns | 4.48x |
| sram | line diagonal 300x40 |  | 1711 ns | 677 ns | 2.53x |
| sram | rectangle 200x40 |  | 252 ns | 58 ns | 4.32x |
| sram | filled rectangle 200x40 |  | 505 ns | 440 ns | 1.15x |
| sram | filled rectangle 200x40 alpha |  | 9107 ns | 2050 ns | 4.44x |
| sram | ellipse 120x40 |  | 1902 ns | 796 ns | 2.39x |
| sram | filled ellipse 120x40 |  | 1877 ns | 666 ns | 2.82x |
| sram | filled ellipse 120x40 alpha |  | 5830 ns | 1454 ns | 4.01x |
| sram | rounded rectangle 200x40 r20x4 |  | 1078 ns | 218 ns | 4.95x |
| sram | filled rounded rect 200x40 r20x4 |  | 1458 ns | 665 ns | 2.19x |
| sram | arc quarter 60x20 |  | 650 ns | 331 ns | 1.96x |
| sram | filled arc quarter 60x20 |  | 1032 ns | 370 ns | 2.79x |
| sram | polygon star 10pt small |  | 2212 ns | 420 ns | 5.26x |
| sram | filled polygon star 10pt small evenodd |  | 3356 ns | 1256 ns | 2.67x |
| sram | aa line w1 300x40 | aa | 21.0 us | 8183 ns | 2.57x |
| sram | aa line w1 300x40 | aa+cache | 20.9 us | 3994 ns | 5.24x |
| sram | aa line w3 short 20x6 | aa | 747 ns | 1027 ns | 0.73x |
| sram | aa line w3 short 20x6 | aa+cache | 734 ns | 1024 ns | 0.72x |
| sram | aa polyline 32pt w3 round | aa | 44.1 us | 254.2 us | 0.17x |
| sram | aa polyline 32pt w3 round | aa+cache | 44.0 us | 52.3 us | 0.84x |
| sram | aa polygon star small w2 miter | aa | 11.1 us | 12.4 us | 0.89x |
| sram | aa polygon star small w2 miter | aa+cache | 11.0 us | 4885 ns | 2.26x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 19.8 us | 6982 ns | 2.83x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 19.7 us | 4102 ns | 4.81x |
| sram | aa arc 270deg r20 w4 | aa | 5044 ns | 11.1 us | 0.46x |
| sram | aa arc 270deg r20 w4 | aa+cache | 4944 ns | 3966 ns | 1.25x |
| sram | aa filled circle r8 | aa | 934 ns | 1197 ns | 0.78x |
| sram | aa filled circle r8 | aa+cache | 914 ns | 1198 ns | 0.76x |
| sram | aa filled rrect 200x40 r12 | aa | 9525 ns | 2777 ns | 3.43x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 9502 ns | 2489 ns | 3.82x |
| sram | ega 4bpp point x1000 |  | 58.0 us | 31.4 us | 1.85x |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1394 ns | 10.52x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4426 ns | 1509 ns | 2.93x |
| sram | 1bpp point x1000 |  | 9238 ns | 3014 ns | 3.06x |
| sram | copy 565 to 565 64x40 |  | 188 ns | 111 ns | 1.70x |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1656 ns | 15.18x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4100 ns | 4114 ns | 1.00x |
| sram | copy scroll 300x40 within |  | 305 ns | 178 ns | 1.71x |
| sram | text fon label |  | 4743 ns | 2482 ns | 1.91x |
| sram | text fon label | cached | 2856 ns | 1860 ns | 1.54x |
| sram | text vlw label |  | 43.5 us | 5044 ns | 8.63x |
| sram | text vlw label | cached | 3555 ns | 2675 ns | 1.33x |
| sram | text fon 3 lines |  | 39.4 us | 20.3 us | 1.94x |
| sram | text fon 3 lines | cached | 24.1 us | 15.7 us | 1.54x |
| sram | text vlw 3 lines |  | 433.6 us | 42.6 us | 10.17x |
| sram | text vlw 3 lines | cached | 28.3 us | 20.7 us | 1.37x |
| sram | text ttf label |  | 1.17 ms | 32.4 us | 36.00x |
| sram | text ttf label | cached | 3820 ns | 2902 ns | 1.32x |
| draw | point x1000 |  | 8842 ns | 2522 ns | 3.51x |
| draw | line horizontal 300 |  | 49 ns | 18 ns | 2.64x |
| draw | line vertical 220 |  | 241 ns | 59 ns | 4.08x |
| draw | line diagonal 290x190 |  | 6103 ns | 1306 ns | 4.67x |
| draw | line short 20x6 |  | 276 ns | 96 ns | 2.89x |
| draw | line mostly offscreen |  | 6750 ns | 1349 ns | 5.00x |
| draw | rectangle 200x150 |  | 478 ns | 115 ns | 4.16x |
| draw | filled rectangle 200x150 |  | 1819 ns | 1626 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 44 ns | 1.35x |
| draw | filled rectangle 320x240 |  | 2972 ns | 1890 ns | 1.57x |
| draw | filled rectangle 200x150 alpha |  | 34.1 us | 7700 ns | 4.43x |
| draw | ellipse 200x150 |  | 3778 ns | 2130 ns | 1.77x |
| draw | filled ellipse 200x150 |  | 7330 ns | 2608 ns | 2.81x |
| draw | filled ellipse 16x16 |  | 731 ns | 253 ns | 2.89x |
| draw | filled ellipse 200x150 clipped |  | 5104 ns | 1236 ns | 4.13x |
| draw | filled ellipse 200x150 alpha |  | 32.4 us | 7835 ns | 4.13x |
| draw | rounded rectangle 200x150 r24x18 |  | 1544 ns | 618 ns | 2.50x |
| draw | filled rounded rect 200x150 r24x18 |  | 5488 ns | 2447 ns | 2.24x |
| draw | arc quarter 100x75 |  | 1172 ns | 861 ns | 1.36x |
| draw | filled arc quarter 100x75 |  | 3730 ns | 1276 ns | 2.92x |
| draw | polygon star 10pt |  | 9629 ns | 1971 ns | 4.89x |
| draw | filled polygon star 10pt evenodd |  | 17.3 us | 6593 ns | 2.62x |
| draw | copy 565 to 565 64x40 |  | 189 ns | 99 ns | 1.91x |
| draw | copy 888 to 565 64x40 |  | 25.2 us | 1658 ns | 15.23x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4094 ns | 4148 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1914 ns | 1561 ns | 1.23x |
| text | text fon label |  | 4743 ns | 2474 ns | 1.92x |
| text | text fon label | cached | 2842 ns | 1859 ns | 1.53x |
| text | text vlw label |  | 43.4 us | 4968 ns | 8.74x |
| text | text vlw label | cached | 3552 ns | 2703 ns | 1.31x |
| text | text fon paragraph |  | 122.3 us | 62.4 us | 1.96x |
| text | text fon paragraph | cached | 75.2 us | 49.0 us | 1.53x |
| text | text vlw paragraph |  | 1.22 ms | 132.6 us | 9.17x |
| text | text vlw paragraph | cached | 92.6 us | 64.6 us | 1.43x |
| text | text fon paragraph alpha |  | 108.7 us | 92.3 us | 1.18x |
| text | text fon paragraph alpha | cached | 63.8 us | 79.1 us | 0.81x |
| text | text vlw paragraph alpha |  | 1.20 ms | 146.6 us | 8.17x |
| text | text vlw paragraph alpha | cached | 81.9 us | 78.7 us | 1.04x |
| text | text vlw paragraph clipped 100x60 |  | 1.15 ms | 74.4 us | 15.42x |
| text | text vlw paragraph clipped 100x60 | cached | 20.3 us | 18.1 us | 1.12x |
| text | text ttf label |  | 1.17 ms | 33.3 us | 35.05x |
| text | text ttf label | cached | 3822 ns | 2884 ns | 1.33x |
| text | text otf label |  | 62.0 us | 39.6 us | 1.56x |
| text | text otf label | cached | 3875 ns | 2923 ns | 1.33x |
| text | text ttf paragraph |  | 32.81 ms | 675.2 us | 48.59x |
| text | text ttf paragraph | cached | 82.8 us | 54.9 us | 1.51x |
| text | text otf paragraph |  | 1.65 ms | 1.13 ms | 1.46x |
| text | text otf paragraph | cached | 90.1 us | 95.1 us | 0.95x |
| fmt | 1bpp filled rectangle 200x150 |  | 443 ns | 401 ns | 1.11x |
| fmt | 1bpp filled ellipse 200x150 |  | 6292 ns | 2317 ns | 2.72x |
| fmt | 1bpp text fon paragraph |  | 225.3 us | 101.9 us | 2.21x |
| fmt | 1bpp line diagonal 290x190 |  | 5889 ns | 2071 ns | 2.84x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.0 us | 3508 ns | 9.69x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.8 us | 4140 ns | 7.93x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6998 ns | 1011 ns | 6.92x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4148 ns | 2.57x |
| pixel | bitmap fill 320x240 |  | 2955 ns | 1881 ns | 1.57x |
| pixel | bitmap clear 320x240 |  | 2090 ns | 1962 ns | 1.07x |
| gfx3 | text ttf outlines |  |  | 947.9 us |  |
| gfx3 | text ttf outlines | cached |  | 711.0 us |  |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 876.2 us |  |
| gfx3 | text ttf text_edges | cached |  | 2.87 ms |  |
| gfx3 | text ttf text_edges flattened | cached |  | 1.57 ms |  |
| gfx3 | text fon paragraph no wrap |  |  | 54.0 us |  |
| gfx3 | text fon paragraph no wrap | cached |  | 44.6 us |  |
| gfx3 | text vlw wrapped at words |  |  | 135.7 us |  |
| gfx3 | text vlw wrapped at words | cached |  | 64.7 us |  |
| gfx3 | text vlw wrapped centered |  |  | 171.1 us |  |
| gfx3 | text vlw wrapped centered | cached |  | 70.1 us |  |
| gfx3 | text vlw wrapped r90 |  |  | 138.0 us |  |
| gfx3 | text vlw wrapped r90 | cached |  | 60.2 us |  |
| gfx3 | text fon resized 13 to 18 |  |  | 913.9 us |  |
| gfx3 | text fon resized 13 to 18 | cached |  | 108.9 us |  |
| gfx3 | text vlw resized 16 to 12 |  |  | 350.5 us |  |
| gfx3 | text vlw resized 16 to 12 | cached |  | 58.2 us |  |
| gfx3 | text vlw gradient |  |  | 465.7 us |  |
| gfx3 | text vlw gradient | cached |  | 489.0 us |  |
| gfx3 | arc 270deg 200x150 |  |  | 2116 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2700 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1443 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5495 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4058 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6587 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3527 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.6 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 291 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1988 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1207 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2026 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1468 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5724 ns |  |
| aa | line w1 290x190 | aa | 87.8 us | 12.3 us | 7.13x |
| aa | line w1 290x190 | aa+cache | 87.2 us | 9240 ns | 9.44x |
| aa | line w1 290x190 | canvas | 15.7 us |  |  |
| aa | line w5 290x190 | aa | 96.1 us | 16.7 us | 5.75x |
| aa | line w5 290x190 | aa+cache | 96.1 us | 15.7 us | 6.10x |
| aa | line w5 290x190 | canvas | 20.1 us |  |  |
| aa | line w3 short 20x6 | aa | 738 ns | 1022 ns | 0.72x |
| aa | line w3 short 20x6 | aa+cache | 725 ns | 1024 ns | 0.71x |
| aa | line w3 short 20x6 | canvas | 1903 ns |  |  |
| aa | polyline 32pt w3 round | aa | 134.2 us | 627.5 us | 0.21x |
| aa | polyline 32pt w3 round | aa+cache | 133.6 us | 140.7 us | 0.95x |
| aa | polyline 32pt w3 round | canvas | 1.03 ms |  |  |
| aa | graph 101pt w4 bevel alpha | aa | 128.9 us | 308.1 us | 0.42x |
| aa | graph 101pt w4 bevel alpha | aa+cache | 128.5 us | 39.9 us | 3.22x |
| aa | graph 101pt w4 bevel alpha | canvas | 92.4 us |  |  |
| aa | graph tail 5pt clipped | aa | 1742 ns | 1263 ns | 1.38x |
| aa | graph tail 5pt clipped | aa+cache | 1712 ns | 1260 ns | 1.36x |
| aa | graph tail 5pt clipped | canvas | 2620 ns |  |  |
| aa | polygon star w2 miter | aa | 51.8 us | 56.3 us | 0.92x |
| aa | polygon star w2 miter | aa+cache | 51.6 us | 21.1 us | 2.44x |
| aa | polygon star w2 miter | canvas | 67.1 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1610 ns | 1479 ns | 1.09x |
| aa | filled rrect 24x24 r6 | aa+cache | 1564 ns | 1478 ns | 1.06x |
| aa | filled rrect 24x24 r6 | canvas | 1506 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 22.7 us | 11.1 us | 2.04x |
| aa | filled rrect 200x150 r24 | aa+cache | 22.6 us | 7605 ns | 2.98x |
| aa | filled rrect 200x150 r24 | canvas | 6831 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.9 us | 29.0 us | 2.41x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 69.8 us | 12.1 us | 5.75x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.5 us |  |  |
| aa | filled circle r8 | aa | 937 ns | 1196 ns | 0.78x |
| aa | filled circle r8 | aa+cache | 916 ns | 1204 ns | 0.76x |
| aa | filled circle r8 | canvas | 1632 ns |  |  |
| aa | filled circle r100 | aa | 59.3 us | 29.5 us | 2.01x |
| aa | filled circle r100 | aa+cache | 59.3 us | 14.5 us | 4.10x |
| aa | filled circle r100 | canvas | 19.2 us |  |  |
| aa | filled arc 270deg r60 | aa | 39.5 us | 16.8 us | 2.35x |
| aa | filled arc 270deg r60 | aa+cache | 39.8 us | 8435 ns | 4.72x |
| aa | filled arc 270deg r60 | canvas | 9865 ns |  |  |
| aa | arc 270deg r60 w4 | aa | 27.1 us | 45.9 us | 0.59x |
| aa | arc 270deg r60 w4 | aa+cache | 27.2 us | 10.9 us | 2.51x |
| aa | arc 270deg r60 w4 | canvas | 23.2 us |  |  |
| aa | filled polygon star 10pt | canvas | 26.3 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 26.2 us |  |  |
| aa | paint rrect 200x150 linear | canvas | 296.6 us |  |  |
| aa | paint rrect 200x150 radial | canvas | 307.7 us |  |  |
| aa | paint rrect 200x150 texture | canvas | 353.6 us |  |  |
| aa | paint rrect 200x150 radial focal | canvas | 307.4 us |  |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 439.0 us |  |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 292.9 us |  |  |
| aa | paint circle r100 linear alpha | canvas | 365.5 us |  |  |
| aa | paint rrect 24x24 linear | canvas | 8856 ns |  |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 96.9 us |  |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 402.0 us |  |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 2.31 ms | 358.7 us | 6.43x |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 7.65 ms | 1.11 ms | 6.91x |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 453.0 us | 105.7 us | 4.28x |
| aa | filled path heart 2 cubics | canvas | 20.7 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.6 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.3 us |  |  |
| aa | filled polygon star 10pt | aa |  | 18.1 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 16.3 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 18.1 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 17.2 us |  |
| aa | paint rrect 200x150 linear | aa |  | 156.2 us |  |
| aa | paint rrect 200x150 linear | aa+cache |  | 81.7 us |  |
| aa | paint rrect 200x150 radial | aa |  | 295.2 us |  |
| aa | paint rrect 200x150 radial | aa+cache |  | 207.1 us |  |
| aa | paint rrect 200x150 texture | aa |  | 91.4 us |  |
| aa | paint rrect 200x150 texture | aa+cache |  | 87.5 us |  |
| aa | paint rrect 200x150 radial focal | aa |  | 623.9 us |  |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 533.7 us |  |
| aa | paint rrect 200x150 conic | aa |  | 246.3 us |  |
| aa | paint rrect 200x150 conic | aa+cache |  | 161.9 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 481.1 us |  |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 477.7 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 140.4 us |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 138.8 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 189.4 us |  |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 94.5 us |  |
| aa | paint circle r100 linear alpha | aa |  | 203.6 us |  |
| aa | paint circle r100 linear alpha | aa+cache |  | 115.8 us |  |
| aa | paint rrect 24x24 linear | aa |  | 15.1 us |  |
| aa | paint rrect 24x24 linear | aa+cache |  | 14.6 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 67.1 us |  |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 40.7 us |  |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 107.7 us |  |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 1.10 ms |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 361.8 us |  |
| aa | stroke circle r100 w3 | aa |  | 78.0 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 20.9 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.17 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 346.5 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 117.5 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 24.5 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.1 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 12.3 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 29.4 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 16.1 us |  |
| aa | filled path cloud 7 quads | aa |  | 14.8 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 8807 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 21.4 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 23.1 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 12.2 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 14.8 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9283 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 17.2 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 16.3 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 16.5 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9713 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 87.8 us | 87.2 us | 15.7 us | 12.3 us | 9240 ns | 7.13x | 9.44x | 1.70x |
| line w5 290x190 | 96.1 us | 96.1 us | 20.1 us | 16.7 us | 15.7 us | 5.75x | 6.10x | 1.28x |
| line w3 short 20x6 | 738 ns | 725 ns | 1903 ns | 1022 ns | 1024 ns | 0.72x | 0.71x | 1.86x |
| polyline 32pt w3 round | 134.2 us | 133.6 us | 1.03 ms | 627.5 us | 140.7 us | 0.21x | 0.95x | 7.35x |
| graph 101pt w4 bevel alpha | 128.9 us | 128.5 us | 92.4 us | 308.1 us | 39.9 us | 0.42x | 3.22x | 2.31x |
| graph tail 5pt clipped | 1742 ns | 1712 ns | 2620 ns | 1263 ns | 1260 ns | 1.38x | 1.36x | 2.08x |
| polygon star w2 miter | 51.8 us | 51.6 us | 67.1 us | 56.3 us | 21.1 us | 0.92x | 2.44x | 3.17x |
| filled rrect 24x24 r6 | 1610 ns | 1564 ns | 1506 ns | 1479 ns | 1478 ns | 1.09x | 1.06x | 1.02x |
| filled rrect 200x150 r24 | 22.7 us | 22.6 us | 6831 ns | 11.1 us | 7605 ns | 2.04x | 2.98x | 0.90x |
| rrect stroke 200x150 r24 w3 | 69.9 us | 69.8 us | 23.5 us | 29.0 us | 12.1 us | 2.41x | 5.75x | 1.94x |
| filled circle r8 | 937 ns | 916 ns | 1632 ns | 1196 ns | 1204 ns | 0.78x | 0.76x | 1.36x |
| filled circle r100 | 59.3 us | 59.3 us | 19.2 us | 29.5 us | 14.5 us | 2.01x | 4.10x | 1.33x |
| filled arc 270deg r60 | 39.5 us | 39.8 us | 9865 ns | 16.8 us | 8435 ns | 2.35x | 4.72x | 1.17x |
| arc 270deg r60 w4 | 27.1 us | 27.2 us | 23.2 us | 45.9 us | 10.9 us | 0.59x | 2.51x | 2.14x |
| filled polygon star 10pt |  |  | 26.3 us | 18.1 us | 16.3 us |  |  | 1.62x |
| filled polygon star 10pt evenodd |  |  | 26.2 us | 18.1 us | 17.2 us |  |  | 1.53x |
| paint rrect 200x150 linear |  |  | 296.6 us | 156.2 us | 81.7 us |  |  | 3.63x |
| paint rrect 200x150 radial |  |  | 307.7 us | 295.2 us | 207.1 us |  |  | 1.49x |
| paint rrect 200x150 texture |  |  | 353.6 us | 91.4 us | 87.5 us |  |  | 4.04x |
| paint rrect 200x150 radial focal |  |  | 307.4 us | 623.9 us | 533.7 us |  |  | 0.58x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 439.0 us | 140.4 us | 138.8 us |  |  | 3.16x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 292.9 us | 189.4 us | 94.5 us |  |  | 3.10x |
| paint circle r100 linear alpha |  |  | 365.5 us | 203.6 us | 115.8 us |  |  | 3.16x |
| paint rrect 24x24 linear |  |  | 8856 ns | 15.1 us | 14.6 us |  |  | 0.61x |
| paint stroke rrect 200x150 w8 linear |  |  | 96.9 us | 67.1 us | 40.7 us |  |  | 2.38x |
| paint stretch 32x32 to 200x150 nearest | 453.0 us |  | 402.0 us | 105.7 us | 107.7 us | 4.28x |  | 3.73x |
| paint stretch 32x32 to 200x150 bilinear | 2.31 ms |  |  | 358.7 us | 361.8 us | 6.43x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 7.65 ms |  |  | 1.11 ms | 1.10 ms | 6.91x |  |  |
| filled path heart 2 cubics |  |  | 20.7 us | 34.1 us | 12.3 us |  |  | 1.68x |
| filled path circle r100 2 arcs |  |  | 19.6 us | 29.4 us | 16.1 us |  |  | 1.22x |
| filled path cloud 7 quads |  |  | 11.3 us | 14.8 us | 8807 ns |  |  | 1.29x |
| paint rrect 200x150 conic |  |  |  | 246.3 us | 161.9 us |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 481.1 us | 477.7 us |  |  |  |
| stroke circle r100 w3 |  |  |  | 78.0 us | 20.9 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.17 ms | 346.5 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 117.5 us | 24.5 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 21.4 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 23.1 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 12.2 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 14.8 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9283 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 17.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 16.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 16.5 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9713 ns |  |  |  |
