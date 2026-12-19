## desktop-msvc

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 597 ns | 116 ns | 5.15x |
| sram | point x1000 |  | 8147 ns | 2507 ns | 3.25x |
| sram | line vertical 40 |  | 76 ns | 19 ns | 3.98x |
| sram | line diagonal 300x40 |  | 1734 ns | 713 ns | 2.43x |
| sram | rectangle 200x40 |  | 260 ns | 63 ns | 4.12x |
| sram | filled rectangle 200x40 |  | 503 ns | 462 ns | 1.09x |
| sram | filled rectangle 200x40 alpha |  | 9082 ns | 2323 ns | 3.91x |
| sram | ellipse 120x40 |  | 1903 ns | 845 ns | 2.25x |
| sram | filled ellipse 120x40 |  | 1894 ns | 669 ns | 2.83x |
| sram | filled ellipse 120x40 alpha |  | 5913 ns | 1496 ns | 3.95x |
| sram | rounded rectangle 200x40 r20x4 |  | 1077 ns | 218 ns | 4.93x |
| sram | filled rounded rect 200x40 r20x4 |  | 1455 ns | 674 ns | 2.16x |
| sram | arc quarter 60x20 |  | 650 ns | 330 ns | 1.97x |
| sram | filled arc quarter 60x20 |  | 1035 ns | 381 ns | 2.72x |
| sram | polygon star 10pt small |  | 2338 ns | 460 ns | 5.09x |
| sram | filled polygon star 10pt small evenodd |  | 3307 ns | 1370 ns | 2.41x |
| sram | ega 4bpp point x1000 |  | 58.1 us | 32.4 us | 1.80x |
| sram | ega 4bpp ellipse 120x40 |  | 14.8 us | 1429 ns | 10.33x |
| sram | ega 4bpp filled ellipse 120x40 |  | 4747 ns | 1519 ns | 3.13x |
| sram | 1bpp point x1000 |  | 9239 ns | 2518 ns | 3.67x |
| sram | copy 565 to 565 64x40 |  | 206 ns | 102 ns | 2.02x |
| sram | copy 888 to 565 64x40 |  | 25.0 us | 1736 ns | 14.43x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 4254 ns | 4239 ns | 1.00x |
| sram | copy scroll 300x40 within |  | 302 ns | 177 ns | 1.70x |
| draw | point x1000 |  | 8977 ns | 2566 ns | 3.50x |
| draw | line horizontal 300 |  | 49 ns | 21 ns | 2.34x |
| draw | line vertical 220 |  | 245 ns | 61 ns | 4.02x |
| draw | line diagonal 290x190 |  | 6060 ns | 1336 ns | 4.54x |
| draw | line short 20x6 |  | 277 ns | 100 ns | 2.78x |
| draw | line mostly offscreen |  | 7720 ns | 1395 ns | 5.53x |
| draw | rectangle 200x150 |  | 477 ns | 117 ns | 4.08x |
| draw | filled rectangle 200x150 |  | 1826 ns | 1625 ns | 1.12x |
| draw | filled rectangle 4x4 (per-call cost) |  | 60 ns | 45 ns | 1.34x |
| draw | filled rectangle 320x240 |  | 3101 ns | 1891 ns | 1.64x |
| draw | filled rectangle 200x150 alpha |  | 34.9 us | 7935 ns | 4.40x |
| draw | ellipse 200x150 |  | 3796 ns | 2125 ns | 1.79x |
| draw | filled ellipse 200x150 |  | 7261 ns | 2628 ns | 2.76x |
| draw | filled ellipse 16x16 |  | 733 ns | 254 ns | 2.88x |
| draw | filled ellipse 200x150 clipped |  | 5116 ns | 1233 ns | 4.15x |
| draw | filled ellipse 200x150 alpha |  | 32.5 us | 7918 ns | 4.10x |
| draw | rounded rectangle 200x150 r24x18 |  | 1554 ns | 633 ns | 2.45x |
| draw | filled rounded rect 200x150 r24x18 |  | 5476 ns | 2473 ns | 2.21x |
| draw | arc quarter 100x75 |  | 1170 ns | 864 ns | 1.35x |
| draw | filled arc quarter 100x75 |  | 3775 ns | 1282 ns | 2.94x |
| draw | polygon star 10pt |  | 9626 ns | 1990 ns | 4.84x |
| draw | filled polygon star 10pt evenodd |  | 17.1 us | 6706 ns | 2.55x |
| draw | copy 565 to 565 64x40 |  | 234 ns | 104 ns | 2.25x |
| draw | copy 888 to 565 64x40 |  | 25.4 us | 1660 ns | 15.30x |
| draw | copy rgba8888 to 565 64x40 alpha |  | 4236 ns | 4270 ns | 0.99x |
| draw | copy scroll 300x200 within |  | 1906 ns | 1563 ns | 1.22x |
| fmt | 1bpp filled rectangle 200x150 |  | 443 ns | 403 ns | 1.10x |
| fmt | 1bpp filled ellipse 200x150 |  | 6425 ns | 2296 ns | 2.80x |
| fmt | 1bpp line diagonal 290x190 |  | 5902 ns | 2079 ns | 2.84x |
| fmt | rgb888 filled rectangle 200x150 |  | 34.4 us | 3563 ns | 9.65x |
| fmt | rgb888 filled ellipse 200x150 |  | 32.5 us | 4257 ns | 7.63x |
| pixel | convert rgb888 to rgb565 x1024 |  | 6832 ns | 1008 ns | 6.78x |
| pixel | convert rgba8888 over rgb565 x1024 |  | 10.7 us | 4161 ns | 2.56x |
| pixel | bitmap fill 320x240 |  | 2998 ns | 1879 ns | 1.60x |
| pixel | bitmap clear 320x240 |  | 2013 ns | 1939 ns | 1.04x |
| gfx3 | arc 270deg 200x150 |  |  | 2106 ns |  |
| gfx3 | filled arc 270deg 200x150 |  |  | 2691 ns |  |
| gfx3 | filled arc 30deg 200x150 |  |  | 1456 ns |  |
| gfx3 | polyline zigzag 32pt |  |  | 4807 ns |  |
| gfx3 | polygon star 10pt alpha |  |  | 4029 ns |  |
| gfx3 | filled polygon star 10pt nonzero |  |  | 6605 ns |  |
| gfx3 | surface filled ellipse 200x150 |  |  | 3522 ns |  |
| gfx3 | math isqrt x1024 |  |  | 27.3 us |  |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 294 ns |  |
| gfx3 | math fx_div 16.16 x1024 |  |  | 1993 ns |  |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 1219 ns |  |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 2029 ns |  |
| gfx3 | math sin_deg x1024 |  |  | 1424 ns |  |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 5692 ns |  |
| aa | line w1 290x190 | aa | 88.4 us |  |  |
| aa | line w1 290x190 | aa+cache | 88.5 us |  |  |
| aa | line w1 290x190 | canvas | 15.9 us |  |  |
| aa | line w5 290x190 | aa | 99.1 us |  |  |
| aa | line w5 290x190 | aa+cache | 99.2 us |  |  |
| aa | line w5 290x190 | canvas | 20.5 us |  |  |
| aa | line w3 short 20x6 | aa | 757 ns |  |  |
| aa | line w3 short 20x6 | aa+cache | 733 ns |  |  |
| aa | line w3 short 20x6 | canvas | 1902 ns |  |  |
| aa | polyline 32pt w3 round | aa | 119.8 us |  |  |
| aa | polyline 32pt w3 round | aa+cache | 119.3 us |  |  |
| aa | polyline 32pt w3 round | canvas | 1.11 ms |  |  |
| aa | polygon star w2 miter | aa | 51.7 us |  |  |
| aa | polygon star w2 miter | aa+cache | 51.6 us |  |  |
| aa | polygon star w2 miter | canvas | 72.5 us |  |  |
| aa | filled rrect 24x24 r6 | aa | 1640 ns | 1155 ns | 1.42x |
| aa | filled rrect 24x24 r6 | aa+cache | 2195 ns | 1138 ns | 1.93x |
| aa | filled rrect 24x24 r6 | canvas | 1682 ns |  |  |
| aa | filled rrect 200x150 r24 | aa | 31.5 us | 9448 ns | 3.33x |
| aa | filled rrect 200x150 r24 | aa+cache | 21.9 us | 5993 ns | 3.66x |
| aa | filled rrect 200x150 r24 | canvas | 6915 ns |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 67.9 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 68.6 us |  |  |
| aa | rrect stroke 200x150 r24 w3 | canvas | 24.0 us |  |  |
| aa | filled circle r8 | aa | 842 ns | 1106 ns | 0.76x |
| aa | filled circle r8 | aa+cache | 810 ns | 1065 ns | 0.76x |
| aa | filled circle r8 | canvas | 1620 ns |  |  |
| aa | filled circle r100 | aa | 58.7 us | 22.5 us | 2.61x |
| aa | filled circle r100 | aa+cache | 58.7 us | 12.3 us | 4.78x |
| aa | filled circle r100 | canvas | 19.9 us |  |  |
| aa | filled arc 270deg r60 | aa | 41.7 us | 17.3 us | 2.41x |
| aa | filled arc 270deg r60 | aa+cache | 40.9 us | 6460 ns | 6.34x |
| aa | filled arc 270deg r60 | canvas | 10.0 us |  |  |
| aa | arc 270deg r60 w4 | aa | 25.7 us |  |  |
| aa | arc 270deg r60 w4 | aa+cache | 26.3 us |  |  |
| aa | arc 270deg r60 w4 | canvas | 24.0 us |  |  |
| aa | filled polygon star 10pt | canvas | 27.0 us |  |  |
| aa | filled polygon star 10pt evenodd | canvas | 27.7 us |  |  |
| aa | filled path heart 2 cubics | canvas | 21.0 us |  |  |
| aa | filled path circle r100 2 arcs | canvas | 20.0 us |  |  |
| aa | filled path cloud 7 quads | canvas | 11.4 us |  |  |
| aa | filled polygon star 10pt | aa |  | 20.8 us |  |
| aa | filled polygon star 10pt | aa+cache |  | 14.8 us |  |
| aa | filled polygon star 10pt evenodd | aa |  | 21.0 us |  |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 14.9 us |  |
| aa | filled path heart 2 cubics | aa |  | 29.7 us |  |
| aa | filled path heart 2 cubics | aa+cache |  | 10.9 us |  |
| aa | filled path circle r100 2 arcs | aa |  | 26.1 us |  |
| aa | filled path circle r100 2 arcs | aa+cache |  | 13.3 us |  |
| aa | filled path cloud 7 quads | aa |  | 13.6 us |  |
| aa | filled path cloud 7 quads | aa+cache |  | 7745 ns |  |
| aa | filled polygon star 10pt alpha | aa+cache |  | 17.6 us |  |
| aa | filled circle r100 alpha | aa+cache |  | 19.2 us |  |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 10.8 us |  |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 12.6 us |  |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 8863 ns |  |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 13.8 us |  |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 13.1 us |  |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 12.7 us |  |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 9350 ns |  |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw yet (gfx3 strokes come later; 2.x has no clip shapes or matrices on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 88.4 us | 88.5 us | 15.9 us |  |  |  |  |  |
| line w5 290x190 | 99.1 us | 99.2 us | 20.5 us |  |  |  |  |  |
| line w3 short 20x6 | 757 ns | 733 ns | 1902 ns |  |  |  |  |  |
| polyline 32pt w3 round | 119.8 us | 119.3 us | 1.11 ms |  |  |  |  |  |
| polygon star w2 miter | 51.7 us | 51.6 us | 72.5 us |  |  |  |  |  |
| filled rrect 24x24 r6 | 1640 ns | 2195 ns | 1682 ns | 1155 ns | 1138 ns | 1.42x | 1.93x | 1.48x |
| filled rrect 200x150 r24 | 31.5 us | 21.9 us | 6915 ns | 9448 ns | 5993 ns | 3.33x | 3.66x | 1.15x |
| rrect stroke 200x150 r24 w3 | 67.9 us | 68.6 us | 24.0 us |  |  |  |  |  |
| filled circle r8 | 842 ns | 810 ns | 1620 ns | 1106 ns | 1065 ns | 0.76x | 0.76x | 1.52x |
| filled circle r100 | 58.7 us | 58.7 us | 19.9 us | 22.5 us | 12.3 us | 2.61x | 4.78x | 1.62x |
| filled arc 270deg r60 | 41.7 us | 40.9 us | 10.0 us | 17.3 us | 6460 ns | 2.41x | 6.34x | 1.55x |
| arc 270deg r60 w4 | 25.7 us | 26.3 us | 24.0 us |  |  |  |  |  |
| filled polygon star 10pt |  |  | 27.0 us | 20.8 us | 14.8 us |  |  | 1.83x |
| filled polygon star 10pt evenodd |  |  | 27.7 us | 21.0 us | 14.9 us |  |  | 1.86x |
| filled path heart 2 cubics |  |  | 21.0 us | 29.7 us | 10.9 us |  |  | 1.93x |
| filled path circle r100 2 arcs |  |  | 20.0 us | 26.1 us | 13.3 us |  |  | 1.51x |
| filled path cloud 7 quads |  |  | 11.4 us | 13.6 us | 7745 ns |  |  | 1.47x |
| filled polygon star 10pt alpha |  |  |  |  | 17.6 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 19.2 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 10.8 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 12.6 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 8863 ns |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 13.8 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 13.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 12.7 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 9350 ns |  |  |  |
