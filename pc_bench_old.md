## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 602 ns | 112 ns | 5.39x |
| sram | point x1000 |  | 7925 ns | 2397 ns | 3.31x |
| sram | line vertical 40 |  | 78 ns | 20 ns | 3.97x |
| sram | line diagonal 300x40 |  | 1745 ns | 666 ns | 2.62x |
| sram | rectangle 200x40 |  | 256 ns | 60 ns | 4.26x |
| sram | filled rectangle 200x40 |  | 500 ns | 443 ns | 1.13x |
| sram | filled rectangle 200x40 alpha |  | 9070 ns | 2082 ns | 4.36x |
| sram | ellipse 120x40 |  | 1902 ns | 809 ns | 2.35x |
| sram | filled ellipse 120x40 |  | 1881 ns | 670 ns | 2.81x |
| sram | filled ellipse 120x40 alpha |  | 5826 ns | 1513 ns | 3.85x |
| sram | rounded rectangle 200x40 r20x4 |  | 1088 ns | 223 ns | 4.88x |
| sram | filled rounded rect 200x40 r20x4 |  | 1456 ns | 671 ns | 2.17x |
| sram | arc quarter 60x20 |  | 650 ns | 333 ns | 1.95x |
| sram | filled arc quarter 60x20 |  | 1033 ns | 376 ns | 2.74x |
| sram | polygon star 10pt small |  | 2195 ns | 429 ns | 5.12x |
| sram | filled polygon star 10pt small evenodd |  | 3329 ns | 1260 ns | 2.64x |
| sram | aa line w1 300x40 | aa | 22.1 us | 8328 ns | 2.65x |
| sram | aa line w1 300x40 | aa+cache | 21.9 us | 7771 ns | 2.82x |
| sram | aa line w3 short 20x6 | aa | 823 ns | 2175 ns | 0.38x |
| sram | aa line w3 short 20x6 | aa+cache | 808 ns | 1339 ns | 0.60x |
| sram | aa polyline 32pt w3 round | aa | 43.3 us | 248.7 us | 0.17x |
| sram | aa polyline 32pt w3 round | aa+cache | 43.5 us | 84.2 us | 0.52x |
| sram | aa polygon star small w2 miter | aa | 11.0 us | 12.8 us | 0.86x |
| sram | aa polygon star small w2 miter | aa+cache | 11.1 us | 7346 ns | 1.52x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 21.1 us | 7080 ns | 2.98x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 20.5 us | 5197 ns | 3.94x |
| sram | aa arc 270deg r20 w4 | aa | 5072 ns | 11.3 us | 0.45x |
| sram | aa arc 270deg r20 w4 | aa+cache | 5076 ns | 5289 ns | 0.96x |
| sram | aa filled circle r8 | aa | 937 ns | 1319 ns | 0.71x |
| sram | aa filled circle r8 | aa+cache | 921 ns | 1209 ns | 0.76x |
| sram | aa filled rrect 200x40 r12 | aa | 10.7 us | 2871 ns | 3.74x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 10.8 us | 2698 ns | 3.99x |
| sram | ega 4bpp point x1000 |  | 58.2 us | 31.2 us | 1.86x |
| sram | ega 4bpp ellipse 120x40 |  | 14.7 us | 1396 ns | 10.52x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4636 ns | 1520 ns | 3.05x |
| sram | 1bpp point x1000 |  | 9342 ns | 2399 ns | 3.89x |
| sram | copy 565 to 565 64x40 |  | 194 ns | 111 ns | 1.74x |
| sram | copy 888 to 565 64x40 |  | 25.1 us | 1656 ns | 15.17x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4225 ns | 4172 ns | 1.01x |
| sram | copy scroll 300x40 within |  | 304 ns | 179 ns | 1.70x |
| draw | point x1000 |  | 9058 ns | 2546 ns | 3.56x |
| draw | line horizontal 300 |  | 49 ns | 22 ns | 2.28x |
| draw | line vertical 220 |  | 352 ns | 62 ns | 5.69x |
| draw | line diagonal 290x190 |  | 6130 ns | 1307 ns | 4.69x |
| draw | line short 20x6 |  | 278 ns | 96 ns | 2.88x |
| draw | line mostly offscreen |  | 6810 ns | 1348 ns | 5.05x |
| draw | rectangle 200x150 |  | 476 ns | 117 ns | 4.07x |
| draw | filled rectangle 200x150 |  | 1818 ns | 1637 ns | 1.11x |
| draw | filled rectangle 4x4 (per-call cost) |  | 59 ns | 44 ns | 1.34x |
| draw | filled rectangle 320x240 |  | 2969 ns | 1889 ns | 1.57x |
| draw | filled rectangle 200x150 alpha |  | 34.0 us | 7906 ns | 4.31x |
| draw | ellipse 200x150 |  | 3779 ns | 2134 ns | 1.77x |
| draw | filled ellipse 200x150 |  | 7268 ns | 2624 ns | 2.77x |
| draw | filled ellipse 16x16 |  | 736 ns | 255 ns | 2.89x |
| draw | filled ellipse 200x150 clipped |  | 5145 ns | 1240 ns | 4.15x |
| draw | filled ellipse 200x150 alpha |  | 32.2 us | 7733 ns | 4.17x |
| draw | rounded rectangle 200x150 r24x18 |  | 1558 ns | 618 ns | 2.52x |
| draw | filled rounded rect 200x150 r24x18 |  | 5432 ns | 2474 ns | 2.20x |
| draw | arc quarter 100x75 |  | 1168 ns | 874 ns | 1.34x |
| draw | filled arc quarter 100x75 |  | 3782 ns | 1288 ns | 2.94x |
| draw | polygon star 10pt |  | 9559 ns | 2001 ns | 4.78x |
| draw | filled polygon star 10pt evenodd |  | 17.2 us | 6595 ns | 2.61x |
| draw | copy 565 to 565 64x40 |  | 206 ns | 101 ns | 2.04x |
| draw | copy 888 to 565 64x40 |  | 25.6 us | 1668 ns | 15.38x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4272 ns | 4145 ns | 1.03x |
| draw | copy scroll 300x200 within |  | 1906 ns | 1579 ns | 1.21x |
| fmt | 1bpp filled rectangle 200x150 |  | 445 ns | 403 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6312 ns | 2293 ns | 2.75x |
| fmt | 1bpp line diagonal 290x190 |  | 5828 ns | 2074 ns | 2.81x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.3 us | 3484 ns | 9.84x |
| fmt | rgb888 filled ellipse 200x150 |  | 33.0 us | 4229 ns | 7.81x |
| pixel | convert rgb888 to rgb565 x1024 |  | 7351 ns | 1012 ns | 7.26x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.6 us | 4163 ns | 2.55x |
| pixel | bitmap fill 320x240 |  | 2973 ns | 1885 ns | 1.58x |
| pixel | bitmap clear 320x240 |  | 2030 ns | 1991 ns | 1.02x |
| gfx3 | arc 270deg 200x150 |  |  | 2115 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2709 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1451 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 5472 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4120 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6569 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3572 ns |  |
| gfx3 | math isqrt x1024 |  |  | 32.9 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 294 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1982 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1206 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2011 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1489 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5683 ns |  |
| aa | line w1 290x190 | aa | 88.2 us | 12.4 us | 7.11x |
| aa | line w1 290x190 | aa+cache | 89.3 us | 13.3 us | 6.70x |
| aa | line w1 290x190 | canvas | 15.8 us |  |  |
| aa | line w5 290x190 | aa | 104.8 us | 16.2 us | 6.46x |
| aa | line w5 290x190 | aa+cache | 105.7 us | 18.7 us | 5.66x |
| aa | line w5 290x190 | canvas | 20.4 us |  |  |
| aa | line w3 short 20x6 | aa | 842 ns | 2120 ns | 0.40x |
| aa | line w3 short 20x6 | aa+cache | 814 ns | 1326 ns | 0.61x |
| aa | line w3 short 20x6 | canvas | 1893 ns |  |  |
| aa | polyline 32pt w3 round | aa | 132.2 us | 615.7 us | 0.21x |
| aa | polyline 32pt w3 round | aa+cache | 132.1 us | 196.2 us | 0.67x |
| aa | polyline 32pt w3 round | canvas | 1.11 ms |  |  |
| aa | polygon star w2 miter | aa | 53.3 us | 56.6 us | 0.94x |
| aa | polygon star w2 miter | aa+cache | 52.2 us | 38.3 us | 1.36x |
| aa | polygon star w2 miter | canvas | 71.2 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1699 ns | 1465 ns | 1.16x |
| aa | filled rrect 24x24 r6 | aa+cache | 1659 ns | 1484 ns | 1.12x |
| aa | filled rrect 24x24 r6 | canvas | 1527 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 23.7 us | 11.2 us | 2.11x |
| aa | filled rrect 200x150 r24 | aa+cache | 24.0 us | 8138 ns | 2.94x |
| aa | filled rrect 200x150 r24 | canvas | 6962 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 71.3 us | 29.2 us | 2.44x |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 71.5 us | 15.6 us | 4.58x |
| aa | rrect stroke 200x150 r24 w3 | canvas | 23.6 us |  |  |
| aa | filled circle r8 | aa | 941 ns | 1310 ns | 0.72x |
| aa | filled circle r8 | aa+cache | 918 ns | 1195 ns | 0.77x |
| aa | filled circle r8 | canvas | 1635 ns |  |  |
| aa | filled circle r100 | aa | 59.9 us | 29.1 us | 2.06x |
| aa | filled circle r100 | aa+cache | 59.8 us | 17.6 us | 3.40x |
| aa | filled circle r100 | canvas | 19.5 us |  |  |
| aa | filled arc 270deg r60 | aa | 40.4 us | 17.1 us | 2.36x |
| aa | filled arc 270deg r60 | aa+cache | 40.3 us | 9628 ns | 4.18x |
| aa | filled arc 270deg r60 | canvas | 10.1 us |  |  |
| aa | arc 270deg r60 w4 | aa | 27.7 us | 45.8 us | 0.61x |
| aa | arc 270deg r60 w4 | aa+cache | 27.6 us | 14.9 us | 1.85x |
| aa | arc 270deg r60 w4 | canvas | 23.4 us |  |  |
| aa | filled polygon star 10pt | canvas | 27.1 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.1 us |  |  |
| aa | filled path heart 2 cubics | canvas | 20.8 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 19.9 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.3 us |  |  |
| aa | filled polygon star 10pt | aa |  | 18.5 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 20.8 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 18.8 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 20.7 us |  |
| aa | stroke circle r100 w3 | aa |  | 76.5 us |  |
| aa | stroke circle r100 w3 | aa+cache |  | 30.8 us |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 3.20 ms |  |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 340.0 us |  |
| aa | stroke path heart 2 cubics w3 | aa |  | 122.3 us |  |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 51.1 us |  |
| aa | filled path heart 2 cubics | aa |  | 34.1 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 14.7 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 29.3 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 20.0 us |  |
| aa | filled path cloud 7 quads | aa |  | 15.1 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 11.2 us |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 28.2 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 27.7 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 14.5 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 18.9 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 9612 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 23.3 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 20.4 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 19.9 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 10.1 us |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.2 us | 89.3 us | 15.8 us | 12.4 us | 13.3 us | 7.11x | 6.70x | 1.19x |
| line w5 290x190 | 104.8 us | 105.7 us | 20.4 us | 16.2 us | 18.7 us | 6.46x | 5.66x | 1.09x |
| line w3 short 20x6 | 842 ns | 814 ns | 1893 ns | 2120 ns | 1326 ns | 0.40x | 0.61x | 1.43x |
| polyline 32pt w3 round | 132.2 us | 132.1 us | 1.11 ms | 615.7 us | 196.2 us | 0.21x | 0.67x | 5.65x |
| polygon star w2 miter | 53.3 us | 52.2 us | 71.2 us | 56.6 us | 38.3 us | 0.94x | 1.36x | 1.86x |
| filled rrect 24x24 r6 | 1699 ns | 1659 ns | 1527 ns | 1465 ns | 1484 ns | 1.16x | 1.12x | 1.03x |
| filled rrect 200x150 r24 | 23.7 us | 24.0 us | 6962 ns | 11.2 us | 8138 ns | 2.11x | 2.94x | 0.86x |
| rrect stroke 200x150 r24 w3 | 71.3 us | 71.5 us | 23.6 us | 29.2 us | 15.6 us | 2.44x | 4.58x | 1.51x |
| filled circle r8 | 941 ns | 918 ns | 1635 ns | 1310 ns | 1195 ns | 0.72x | 0.77x | 1.37x |
| filled circle r100 | 59.9 us | 59.8 us | 19.5 us | 29.1 us | 17.6 us | 2.06x | 3.40x | 1.11x |
| filled arc 270deg r60 | 40.4 us | 40.3 us | 10.1 us | 17.1 us | 9628 ns | 2.36x | 4.18x | 1.05x |
| arc 270deg r60 w4 | 27.7 us | 27.6 us | 23.4 us | 45.8 us | 14.9 us | 0.61x | 1.85x | 1.57x |
| filled polygon star 10pt |  |  | 27.1 us | 18.5 us | 20.8 us |  |  | 1.30x |
| filled polygon star 10pt evenodd |  |  | 27.1 us | 18.8 us | 20.7 us |  |  | 1.31x |
| filled path heart 2 cubics |  |  | 20.8 us | 34.1 us | 14.7 us |  |  | 1.41x |
| filled path circle r100 2 arcs |  |  | 19.9 us | 29.3 us | 20.0 us |  |  | 0.99x |
| filled path cloud 7 quads |  |  | 11.3 us | 15.1 us | 11.2 us |  |  | 1.01x |
| stroke circle r100 w3 |  |  |  | 76.5 us | 30.8 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 3.20 ms | 340.0 us |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 122.3 us | 51.1 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 28.2 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 27.7 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 14.5 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 18.9 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 9612 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 23.3 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 20.4 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 19.9 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 10.1 us |  |  |  |
