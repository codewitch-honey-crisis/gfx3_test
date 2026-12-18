## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 600 ns | 125 ns | 4.78x |
| sram | point x1000 |  | 8103 ns | 2639 ns | 3.07x |
| sram | line vertical 40 |  | 76 ns | 20 ns | 3.87x |
| sram | line diagonal 300x40 |  | 1733 ns | 677 ns | 2.56x |
| sram | rectangle 200x40 |  | 255 ns | 61 ns | 4.15x |
| sram | filled rectangle 200x40 |  | 504 ns | 445 ns | 1.13x |
| sram | filled rectangle 200x40 alpha |  | 9089 ns | 7484 ns | 1.21x |
| sram | ellipse 120x40 |  | 1913 ns | 763 ns | 2.51x |
| sram | filled ellipse 120x40 |  | 1873 ns | 677 ns | 2.77x |
| sram | filled ellipse 120x40 alpha |  | 5814 ns | 4044 ns | 1.44x |
| sram | rounded rectangle 200x40 r20x4 |  | 1129 ns | 212 ns | 5.32x |
| sram | filled rounded rect 200x40 r20x4 |  | 1453 ns | 674 ns | 2.16x |
| sram | arc quarter 60x20 |  | 654 ns | 437 ns | 1.50x |
| sram | filled arc quarter 60x20 |  | 1035 ns | 481 ns | 2.15x |
| sram | polygon star 10pt small |  | 2224 ns | 439 ns | 5.06x |
| sram | filled polygon star 10pt small evenodd |  | 3325 ns | 1173 ns | 2.83x |
| sram | ega 4bpp point x1000 |  | 60.5 us | 31.5 us | 1.92x |
| sram | ega 4bpp ellipse 120x40 |  | 15.0 us | 1385 ns | 10.82x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4652 ns | 1546 ns | 3.01x |
| sram | 1bpp point x1000 |  | 9484 ns | 2434 ns | 3.90x |
| sram | copy 565 to 565 64x40 |  | 189 ns | 92 ns | 2.04x |
| sram | copy 888 to 565 64x40 |  | 25.7 us | 1643 ns | 15.62x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4292 ns | 4200 ns | 1.02x |
| sram | copy scroll 300x40 within |  | 314 ns | 151 ns | 2.08x |
| draw | point x1000 |  | 9226 ns | 2629 ns | 3.51x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.31x |
| draw | line vertical 220 |  | 239 ns | 62 ns | 3.88x |
| draw | line diagonal 290x190 |  | 6210 ns | 1321 ns | 4.70x |
| draw | line short 20x6 |  | 277 ns | 99 ns | 2.79x |
| draw | line mostly offscreen |  | 6764 ns | 1354 ns | 5.00x |
| draw | rectangle 200x150 |  | 478 ns | 117 ns | 4.10x |
| draw | filled rectangle 200x150 |  | 1829 ns | 1624 ns | 1.13x |
| draw | filled rectangle 4x4 (per-call cost) |  | 61 ns | 44 ns | 1.38x |
| draw | filled rectangle 320x240 |  | 2973 ns | 1890 ns | 1.57x |
| draw | filled rectangle 200x150 alpha |  | 35.6 us | 28.3 us | 1.26x |
| draw | ellipse 200x150 |  | 3859 ns | 1963 ns | 1.97x |
| draw | filled ellipse 200x150 |  | 7421 ns | 2610 ns | 2.84x |
| draw | filled ellipse 16x16 |  | 733 ns | 257 ns | 2.85x |
| draw | filled ellipse 200x150 clipped |  | 5122 ns | 1249 ns | 4.10x |
| draw | filled ellipse 200x150 alpha |  | 32.3 us | 23.6 us | 1.37x |
| draw | rounded rectangle 200x150 r24x18 |  | 1562 ns | 790 ns | 1.98x |
| draw | filled rounded rect 200x150 r24x18 |  | 5480 ns | 2510 ns | 2.18x |
| draw | arc quarter 100x75 |  | 1187 ns | 1266 ns | 0.94x |
| draw | filled arc quarter 100x75 |  | 3730 ns | 1595 ns | 2.34x |
| draw | polygon star 10pt |  | 9662 ns | 2115 ns | 4.57x |
| draw | filled polygon star 10pt evenodd |  | 17.4 us | 6445 ns | 2.71x |
| draw | copy 565 to 565 64x40 |  | 195 ns | 95 ns | 2.06x |
| draw | copy 888 to 565 64x40 |  | 26.1 us | 1644 ns | 15.87x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4259 ns | 4198 ns | 1.01x |
| draw | copy scroll 300x200 within |  | 1932 ns | 1555 ns | 1.24x |
| fmt | 1bpp filled rectangle 200x150 |  | 569 ns | 405 ns | 1.40x |
| fmt | 1bpp filled ellipse 200x150 |  | 6372 ns | 2405 ns | 2.65x |
| fmt | 1bpp line diagonal 290x190 |  | 5896 ns | 2110 ns | 2.80x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.2 us | 3608 ns | 9.49x |
| fmt | rgb888 filled ellipse 200x150 |  | 35.0 us | 4303 ns | 8.13x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7460 ns | 1019 ns | 7.32x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4323 ns | 2.47x |
| pixel | bitmap fill 320x240 |  | 2986 ns | 1888 ns | 1.58x |
| pixel | bitmap clear 320x240 |  | 2054 ns | 2033 ns | 1.01x |
| gfx3 | arc 270deg 200x150 |  |  | 3249 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 3253 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1455 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 6945 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 3459 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6197 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3758 ns |  |
| gfx3 | math isqrt x1024 |  |  | 28.0 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 293 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1982 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1216 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2019 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1267 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5853 ns |  |
| aa | line w1 290x190 | aa | 88.1 us |  |  |
| aa | line w1 290x190 | aa+cache | 87.9 us |  |  |
| aa | line w1 290x190 | canvas | 15.5 us |  |  |
| aa | line w5 290x190 | aa | 106.2 us |  |  |
| aa | line w5 290x190 | aa+cache | 98.8 us |  |  |
| aa | line w5 290x190 | canvas | 20.1 us |  |  |
| aa | line w3 short 20x6 | aa | 767 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 750 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1950 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.9 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 119.1 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.09 ms |  |  |
| aa | polygon star w2 miter | aa | 53.1 us |  |  |
| aa | polygon star w2 miter | aa+cache | 52.4 us |  |  |
| aa | polygon star w2 miter | canvas | 68.9 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1610 ns |  |  |
| aa | filled rrect 24x24 r6 | aa+cache | 1568 ns |  |  |
| aa | filled rrect 24x24 r6 | canvas | 1521 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 21.9 us |  |  |
| aa | filled rrect 200x150 r24 | aa+cache | 21.7 us |  |  |
| aa | filled rrect 200x150 r24 | canvas | 6904 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 69.6 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 68.9 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.7 us |  |  |
| aa | filled circle r8 | aa | 866 ns |  |  |
| aa | filled circle r8 | aa+cache | 826 ns |  |  |
| aa | filled circle r8 | canvas | 1636 ns |  |  |
| aa | filled circle r100 | aa | 59.7 us |  |  |
| aa | filled circle r100 | aa+cache | 59.0 us |  |  |
| aa | filled circle r100 | canvas | 19.3 us |  |  |
| aa | arc 270deg r60 w4 | aa | 27.1 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 26.7 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 23.4 us |  |  |
