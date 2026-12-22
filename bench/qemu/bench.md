## cortex-m7-instructions

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 24.1 us | 7832 ns | 3.08x | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 58.0 us | 34.0 us | 1.71x | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 770 ns | 521 ns | 1.48x | 0 B | 39 B | 35 B |
| sram | line diagonal 300x40 |  | 14.0 us | 8156 ns | 1.72x | 0 B | 39 B | 35 B |
| sram | rectangle 200x40 |  | 2991 ns | 1398 ns | 2.14x | 0 B | 47 B | 3 B |
| sram | filled rectangle 200x40 |  | 13.0 us | 6129 ns | 2.12x | 0 B | 0 B | 27 B |
| sram | filled rectangle 200x40 alpha |  | 259.4 us | 91.3 us | 2.84x | 0 B | 3 B | 27 B |
| sram | ellipse 120x40 |  | 17.5 us | 12.4 us | 1.41x | 0 B | 0 B | 147 B |
| sram | filled ellipse 120x40 |  | 22.4 us | 11.5 us | 1.94x | 0 B | 167 B | 147 B |
| sram | filled ellipse 120x40 alpha |  | 139.5 us | 52.6 us | 2.65x | 0 B | 219 B | 155 B |
| sram | rounded rectangle 200x40 r20x4 |  | 12.5 us | 3722 ns | 3.36x | 0 B | 139 B | 147 B |
| sram | filled rounded rect 200x40 r20x4 |  | 22.1 us | 10.3 us | 2.13x | 0 B | 271 B | 155 B |
| sram | arc quarter 60x20 |  | 7646 ns | 6284 ns | 1.22x | 0 B | 51 B | 371 B |
| sram | filled arc quarter 60x20 |  | 10.3 us | 6276 ns | 1.64x | 0 B | 191 B | 371 B |
| sram | polygon star 10pt small |  | 19.0 us | 9184 ns | 2.07x | 0 B | 63 B | 123 B |
| sram | filled polygon star 10pt small evenodd |  | 50.4 us | 22.3 us | 2.26x | 0 B | 23 B | 171 B |
| sram | aa line w1 300x40 | aa | 554.0 us | 170.1 us | 3.26x | 0 B | 187 B | 1591 B |
| sram | aa line w1 300x40 | aa+cache | 553.9 us | 82.3 us | 6.73x | 1492 B | 187 B | 743 B |
| sram | aa line w3 short 20x6 | aa | 16.9 us | 16.6 us | 1.02x | 0 B | 187 B | 1379 B |
| sram | aa line w3 short 20x6 | aa+cache | 16.8 us | 16.6 us | 1.01x | 512 B | 187 B | 843 B |
| sram | aa polyline 32pt w3 round | aa | 894.2 us | 4.39 ms | 0.20x | 0 B | 267 B | 1731 B |
| sram | aa polyline 32pt w3 round | aa+cache | 894.1 us | 579.7 us | 1.54x | 8192 B | 267 B | 995 B |
| sram | aa polygon star small w2 miter | aa | 218.5 us | 172.2 us | 1.27x | 0 B | 367 B | 1743 B |
| sram | aa polygon star small w2 miter | aa+cache | 218.3 us | 80.7 us | 2.70x | 1456 B | 367 B | 943 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 580.3 us | 136.1 us | 4.26x | 0 B | 147 B | 1759 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 580.1 us | 64.7 us | 8.97x | 2264 B | 147 B | 895 B |
| sram | aa arc 270deg r20 w4 | aa | 114.2 us | 135.1 us | 0.85x | 0 B | 235 B | 1567 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 114.1 us | 65.7 us | 1.74x | 1496 B | 235 B | 1007 B |
| sram | aa filled circle r8 | aa | 17.0 us | 16.8 us | 1.02x | 0 B | 171 B | 1131 B |
| sram | aa filled circle r8 | aa+cache | 16.9 us | 16.7 us | 1.01x | 512 B | 171 B | 595 B |
| sram | aa filled rrect 200x40 r12 | aa | 202.5 us | 56.3 us | 3.60x | 0 B | 147 B | 1383 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 202.3 us | 41.6 us | 4.86x | 1552 B | 147 B | 651 B |
| sram | ega 4bpp point x1000 |  | 712.0 us | 642.0 us | 1.11x | 0 B | 0 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 189.3 us | 29.2 us | 6.48x | 0 B | 91 B | 139 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 48.9 us | 19.3 us | 2.54x | 0 B | 199 B | 139 B |
| sram | 1bpp point x1000 |  | 64.0 us | 35.0 us | 1.83x | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 5633 ns | 4243 ns | 1.33x | 0 B | 128 B | 16 B |
| sram | copy 888 to 565 64x40 |  | 275.9 us | 45.2 us | 6.11x | 0 B | 59 B | 35 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 105.0 us | 89.3 us | 1.18x | 0 B | 91 B | 67 B |
| sram | copy scroll 300x40 within |  | 15.9 us | 14.5 us | 1.10x | 0 B | 115 B | 0 B |
| sram | text fon label |  | 87.2 us | 35.8 us | 2.44x | 0 B | 251 B | 1087 B |
| sram | text fon label | cached | 39.0 us | 22.5 us | 1.74x | 6985 B | 431 B | 687 B |
| sram | text vlw label |  | 797.3 us | 89.3 us | 8.92x | 0 B | 251 B | 1003 B |
| sram | text vlw label | cached | 53.9 us | 36.8 us | 1.47x | 7731 B | 403 B | 687 B |
| sram | text fon 3 lines |  | 707.6 us | 280.0 us | 2.53x | 0 B | 251 B | 1087 B |
| sram | text fon 3 lines | cached | 317.7 us | 174.6 us | 1.82x | 7840 B | 431 B | 687 B |
| sram | text vlw 3 lines |  | 7.96 ms | 765.5 us | 10.40x | 0 B | 251 B | 1003 B |
| sram | text vlw 3 lines | cached | 421.1 us | 279.8 us | 1.50x | 10010 B | 403 B | 687 B |
| sram | text ttf label |  | 20.63 ms | 453.5 us | 45.50x | 1536 B | 1035 B | 1999 B |
| sram | text ttf label | cached | 62.1 us | 40.1 us | 1.55x | 9366 B | 1035 B | 1695 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 364.2 us |  | 0 B |  | 1531 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 266.7 us |  | 1024 B |  | 979 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 319.1 us |  | 0 B |  | 2723 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 251.1 us |  | 3028 B |  | 1611 B |
| draw | point x1000 |  | 58.0 us | 34.0 us | 1.71x | 0 B | 0 B | 0 B |
| draw | line horizontal 300 |  | 804 ns | 350 ns | 2.29x | 0 B | 39 B | 35 B |
| draw | line vertical 220 |  | 2751 ns | 2142 ns | 1.28x | 0 B | 39 B | 35 B |
| draw | line diagonal 290x190 |  | 48.9 us | 19.9 us | 2.46x | 0 B | 39 B | 43 B |
| draw | line short 20x6 |  | 2124 ns | 1059 ns | 2.01x | 0 B | 39 B | 43 B |
| draw | line mostly offscreen |  | 54.7 us | 22.1 us | 2.47x | 0 B | 39 B | 35 B |
| draw | rectangle 200x150 |  | 5962 ns | 3378 ns | 1.76x | 0 B | 47 B | 3 B |
| draw | filled rectangle 200x150 |  | 48.2 us | 22.5 us | 2.14x | 0 B | 0 B | 27 B |
| draw | filled rectangle 4x4 (per-call cost) |  | 284 ns | 262 ns | 1.08x | 0 B | 0 B | 19 B |
| draw | filled rectangle 320x240 |  | 120.2 us | 38.6 us | 3.11x | 0 B | 0 B | 27 B |
| draw | filled rectangle 200x150 alpha |  | 972.2 us | 342.2 us | 2.84x | 0 B | 3 B | 27 B |
| draw | ellipse 200x150 |  | 34.6 us | 42.0 us | 0.82x | 0 B | 0 B | 147 B |
| draw | filled ellipse 200x150 |  | 93.4 us | 45.3 us | 2.06x | 0 B | 167 B | 147 B |
| draw | filled ellipse 16x16 |  | 6502 ns | 3377 ns | 1.93x | 0 B | 167 B | 147 B |
| draw | filled ellipse 200x150 clipped |  | 55.8 us | 20.8 us | 2.69x | 0 B | 183 B | 123 B |
| draw | filled ellipse 200x150 alpha |  | 819.2 us | 298.3 us | 2.75x | 0 B | 219 B | 155 B |
| draw | rounded rectangle 200x150 r24x18 |  | 17.5 us | 12.3 us | 1.43x | 0 B | 139 B | 147 B |
| draw | filled rounded rect 200x150 r24x18 |  | 77.7 us | 38.4 us | 2.02x | 0 B | 271 B | 155 B |
| draw | arc quarter 100x75 |  | 13.0 us | 19.7 us | 0.66x | 0 B | 51 B | 371 B |
| draw | filled arc quarter 100x75 |  | 38.8 us | 22.0 us | 1.76x | 0 B | 191 B | 371 B |
| draw | polygon star 10pt |  | 82.6 us | 41.6 us | 1.99x | 0 B | 63 B | 123 B |
| draw | filled polygon star 10pt evenodd |  | 266.7 us | 117.3 us | 2.27x | 0 B | 23 B | 171 B |
| draw | copy 565 to 565 64x40 |  | 5633 ns | 4243 ns | 1.33x | 0 B | 123 B | 11 B |
| draw | copy 888 to 565 64x40 |  | 275.9 us | 45.2 us | 6.11x | 0 B | 59 B | 35 B |
| draw | copy rgba8888 to 565 64x40 alpha |  | 105.0 us | 89.3 us | 1.18x | 0 B | 91 B | 67 B |
| draw | copy scroll 300x200 within |  | 78.4 us | 71.0 us | 1.11x | 0 B | 115 B | 0 B |
| text | text fon label |  | 87.2 us | 35.8 us | 2.44x | 0 B | 251 B | 1087 B |
| text | text fon label | cached | 39.0 us | 22.5 us | 1.73x | 6985 B | 403 B | 687 B |
| text | text vlw label |  | 797.3 us | 89.3 us | 8.92x | 0 B | 251 B | 1003 B |
| text | text vlw label | cached | 53.9 us | 36.8 us | 1.47x | 7731 B | 403 B | 687 B |
| text | text fon paragraph |  | 2.16 ms | 853.5 us | 2.53x | 0 B | 251 B | 1087 B |
| text | text fon paragraph | cached | 979.1 us | 532.0 us | 1.84x | 9010 B | 431 B | 687 B |
| text | text vlw paragraph |  | 22.25 ms | 2.33 ms | 9.55x | 0 B | 251 B | 1003 B |
| text | text vlw paragraph | cached | 1.35 ms | 856.5 us | 1.58x | 12.7 KB | 403 B | 687 B |
| text | text fon paragraph alpha |  | 2.32 ms | 910.7 us | 2.55x | 0 B | 251 B | 1215 B |
| text | text fon paragraph alpha | cached | 1.14 ms | 589.2 us | 1.94x | 9010 B | 403 B | 695 B |
| text | text vlw paragraph alpha |  | 22.40 ms | 2.49 ms | 9.01x | 0 B | 251 B | 1131 B |
| text | text vlw paragraph alpha | cached | 1.50 ms | 1.01 ms | 1.49x | 12.7 KB | 403 B | 695 B |
| text | text vlw paragraph clipped 100x60 |  | 21.22 ms | 1.12 ms | 18.99x | 0 B | 251 B | 1003 B |
| text | text vlw paragraph clipped 100x60 | cached | 323.1 us | 199.6 us | 1.62x | 9611 B | 403 B | 687 B |
| text | text ttf label |  | 20.63 ms | 453.5 us | 45.50x | 1536 B | 1035 B | 1999 B |
| text | text ttf label | cached | 62.1 us | 40.1 us | 1.55x | 9366 B | 1035 B | 1695 B |
| text | text otf label |  | 866.8 us | 667.6 us | 1.30x | 1536 B | 1143 B | 1879 B |
| text | text otf label | cached | 61.4 us | 41.5 us | 1.48x | 13.6 KB | 1143 B | 1575 B |
| text | text ttf paragraph |  | 573.68 ms | 8.09 ms | 70.93x | 1536 B | 1035 B | 1999 B |
| text | text ttf paragraph | cached | 1.31 ms | 741.1 us | 1.76x | 14.6 KB | 1063 B | 1695 B |
| text | text otf paragraph |  | 19.05 ms | 14.99 ms | 1.27x | 1536 B | 1143 B | 1879 B |
| text | text otf paragraph | cached | 1.41 ms | 1.09 ms | 1.29x | 19.0 KB | 1143 B | 1575 B |
| image | photo jpg 320x240 |  | 11.19 ms | 10.60 ms | 1.06x | 8628 B | 475 B | 739 B |
| image | photo jpg at 1/2 |  | 10.25 ms | 5.09 ms | 2.01x | 7476 B | 483 B | 739 B |
| image | photo jpg at 1/8 |  | 2.37 ms | 1.30 ms | 1.82x | 7116 B | 483 B | 739 B |
| image | photo jpg clipped to 100x60 |  | 8.85 ms | 1.79 ms | 4.95x | 8628 B | 499 B | 747 B |
| image | photo jpg in 5 strips |  | 45.56 ms | 12.18 ms | 3.74x | 8628 B | 515 B | 747 B |
| image | photo png 320x240 |  | 64.44 ms | 9.85 ms | 6.54x | 37.6 KB | 671 B | 875 B |
| image | photo png clipped to 100x60 |  | 48.92 ms | 6.09 ms | 8.03x | 37.6 KB | 695 B | 883 B |
| image | sprite png 64x64 alpha |  | 3.58 ms | 628.1 us | 5.69x | 36.2 KB | 715 B | 875 B |
| image | tvg shield 24x24 |  | 78.4 us | 78.4 us | 1.00x | 3688 B | 1783 B | 1335 B |
| image | tvg shield at 8x |  | 575.8 us | 434.9 us | 1.32x | 6016 B | 1783 B | 1335 B |
| image | tvg everything at 0.3 |  | 4.68 ms | 4.24 ms | 1.10x | 6152 B | 1979 B | 2019 B |
| image | svg dial 24x24 |  | 458.7 us | 485.1 us | 0.95x | 6780 B | 2191 B | 2163 B |
| image | svg dial at 8x |  | 1.26 ms | 1.24 ms | 1.02x | 11.0 KB | 2191 B | 2163 B |
| image | svg harbor 320x240 |  | 10.24 ms | 4.58 ms | 2.23x | 12.5 KB | 2339 B | 2191 B |
| image | photo jpg dimensions |  | 1327 ns | 1143 ns | 1.16x | 0 B | 3 B | 119 B |
| image | photo png dimensions |  | 448 ns | 730 ns | 0.61x | 0 B | 0 B | 55 B |
| image | photo jpg at 0.4 |  |  | 7.33 ms |  | 13.3 KB |  | 775 B |
| image | photo png at 0.4 |  |  | 13.01 ms |  | 39.9 KB |  | 875 B |
| image | photo jpg turned 90 |  |  | 8.16 ms |  | 8628 B |  | 739 B |
| image | photo png turned 90 |  |  | 13.33 ms |  | 37.6 KB |  | 875 B |
| image | photo jpg fit to 200x200 |  |  | 17.01 ms |  | 26.9 KB |  | 1095 B |
| image | photo jpg fit to 200x200 bilinear |  |  | 17.01 ms |  | 26.9 KB |  | 1095 B |
| image | photo png fit to 200x200 |  |  | 16.29 ms |  | 41.1 KB |  | 1195 B |
| image | photo jpg matrix 1/2 turned 90 |  |  | 5.09 ms |  | 7476 B |  | 1059 B |
| image | photo jpg rotated 10deg |  |  | 57.36 ms |  | 27.3 KB |  | 2183 B |
| image | photo jpg rotated 10deg nearest |  |  | 21.61 ms |  | 25.4 KB |  | 2067 B |
| image | photo jpg in an ellipse |  |  | 13.42 ms |  | 49.0 KB |  | 2459 B |
| image | photo jpg dithered bayer |  |  | 19.62 ms |  | 25.1 KB |  | 1931 B |
| image | photo jpg either kind |  |  | 10.60 ms |  | 8628 B |  | 747 B |
| dither | photo 160x120 to ega floyd-steinberg |  | 16.91 ms | 9.92 ms | 1.70x | 5376 B | 83 B | 1331 B |
| dither | photo 160x120 to ega nearest |  |  | 7.71 ms |  | 0 B |  | 11 B |
| dither | photo 160x120 to ega bayer |  |  | 19.42 ms |  | 11.5 KB |  | 1319 B |
| dither | photo 160x120 to 1bpp floyd-steinberg |  |  | 3.27 ms |  | 2816 B |  | 1039 B |
| dither | photo 160x120 to 1bpp bayer |  |  | 2.85 ms |  | 1024 B |  | 1039 B |
| dither | photo 160x120 to rgb565 bayer |  |  | 2.32 ms |  | 1024 B |  | 1031 B |
| dither | linear rrect 200x150 rgb565 plain |  |  | 1.14 ms |  | 3280 B |  | 1331 B |
| dither | linear rrect 200x150 rgb565 bayer |  |  | 2.85 ms |  | 4304 B |  | 1499 B |
| dither | linear rrect 200x150 1bpp bayer |  |  | 3.66 ms |  | 4304 B |  | 1507 B |
| dither | linear rrect 200x150 ega bayer |  |  | 9.66 ms |  | 14.2 KB |  | 1731 B |
| dither | color rrect 200x150 ega bayer |  |  | 3.86 ms |  | 1744 B |  | 1127 B |
| fmt | 1bpp filled rectangle 200x150 |  | 13.4 us | 13.3 us | 1.00x | 0 B | 0 B | 0 B |
| fmt | 1bpp filled ellipse 200x150 |  | 67.9 us | 47.0 us | 1.44x | 0 B | 115 B | 43 B |
| fmt | 1bpp text fon paragraph |  | 3.28 ms | 826.7 us | 3.96x | 0 B | 235 B | 1151 B |
| fmt | 1bpp line diagonal 290x190 |  | 52.1 us | 33.3 us | 1.57x | 0 B | 55 B | 15 B |
| fmt | rgb888 filled rectangle 200x150 |  | 242.0 us | 45.9 us | 5.27x | 0 B | 0 B | 35 B |
| fmt | rgb888 filled ellipse 200x150 |  | 244.7 us | 67.2 us | 3.64x | 0 B | 155 B | 67 B |
| pixel | convert rgb888 to rgb565 x1024 |  | 38.9 us | 17.4 us | 2.23x | 0 B | 0 B | 0 B |
| pixel | convert rgba8888 over rgb565 x1024 |  | 138.8 us | 58.1 us | 2.39x | 0 B | 0 B | 0 B |
| pixel | bitmap fill 320x240 |  | 119.3 us | 38.5 us | 3.09x | 0 B | 0 B | 0 B |
| pixel | bitmap clear 320x240 |  | 57.6 us | 57.9 us | 1.00x | 0 B | 0 B | 0 B |
| gfx3 | text ttf outlines |  |  | 9.21 ms |  | 2048 B |  | 1607 B |
| gfx3 | text ttf outlines | cached |  | 9.21 ms |  | 2048 B |  | 1551 B |
| gfx3 | text ttf outlines rotated 10deg | cached |  | 10.96 ms |  | 2048 B |  | 1683 B |
| gfx3 | text ttf text_edges | cached |  | 42.67 ms |  | 32.0 KB |  | 1779 B |
| gfx3 | text ttf text_edges flattened | cached |  | 14.37 ms |  | 32.0 KB |  | 647 B |
| gfx3 | text fon paragraph no wrap |  |  | 685.3 us |  | 0 B |  | 1095 B |
| gfx3 | text fon paragraph no wrap | cached |  | 478.7 us |  | 9010 B |  | 703 B |
| gfx3 | text vlw wrapped at words |  |  | 2.40 ms |  | 0 B |  | 1011 B |
| gfx3 | text vlw wrapped at words | cached |  | 862.3 us |  | 12.7 KB |  | 703 B |
| gfx3 | text vlw wrapped centered |  |  | 3.06 ms |  | 0 B |  | 1011 B |
| gfx3 | text vlw wrapped centered | cached |  | 924.2 us |  | 12.7 KB |  | 703 B |
| gfx3 | text vlw wrapped r90 |  |  | 2.94 ms |  | 0 B |  | 1183 B |
| gfx3 | text vlw wrapped r90 | cached |  | 830.3 us |  | 12.9 KB |  | 711 B |
| gfx3 | text fon resized 13 to 18 |  |  | 18.76 ms |  | 0 B |  | 1335 B |
| gfx3 | text fon resized 13 to 18 | cached |  | 1.26 ms |  | 17.7 KB |  | 1039 B |
| gfx3 | text vlw resized 16 to 12 |  |  | 6.95 ms |  | 0 B |  | 1287 B |
| gfx3 | text vlw resized 16 to 12 | cached |  | 799.0 us |  | 11.1 KB |  | 991 B |
| gfx3 | text vlw gradient |  |  | 9.38 ms |  | 512 B |  | 1835 B |
| gfx3 | text vlw gradient | cached |  | 7.84 ms |  | 13.2 KB |  | 1387 B |
| gfx3 | arc 270deg 200x150 |  |  | 45.4 us |  | 0 B |  | 371 B |
| gfx3 | filled arc 270deg 200x150 |  |  | 47.3 us |  | 0 B |  | 371 B |
| gfx3 | filled arc 30deg 200x150 |  |  | 26.5 us |  | 0 B |  | 339 B |
| gfx3 | polyline zigzag 32pt |  |  | 122.9 us |  | 0 B |  | 59 B |
| gfx3 | polygon star 10pt alpha |  |  | 78.1 us |  | 0 B |  | 171 B |
| gfx3 | filled polygon star 10pt nonzero |  |  | 118.3 us |  | 0 B |  | 171 B |
| gfx3 | surface filled ellipse 200x150 |  |  | 45.0 us |  | 0 B |  | 123 B |
| gfx3 | math isqrt x1024 |  |  | 127.0 us |  | 0 B |  | 0 B |
| gfx3 | math fx_mul 16.16 x1024 |  |  | 18.5 us |  | 0 B |  | 0 B |
| gfx3 | math fx_div 16.16 x1024 |  |  | 101.5 us |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 fits32 x1024 |  |  | 7181 ns |  | 0 B |  | 0 B |
| gfx3 | math trunc_div int64 wide x1024 |  |  | 94.2 us |  | 0 B |  | 0 B |
| gfx3 | math sin_deg x1024 |  |  | 22.0 us |  | 0 B |  | 0 B |
| gfx3 | ega 4bpp filled ellipse 200x150 |  |  | 72.4 us |  | 0 B |  | 139 B |
| shadow | button 120x40 r8 b16 | aa |  | 474.1 us |  | 1024 B |  | 1027 B |
| shadow | button 120x40 r8 b16 | aa+cache |  | 473.9 us |  | 1024 B |  | 979 B |
| shadow | button 120x40 r8 b16 cutout | aa |  | 575.8 us |  | 5120 B |  | 1939 B |
| shadow | button 120x40 r8 b16 cutout | aa+cache |  | 570.3 us |  | 12.8 KB |  | 1891 B |
| shadow | button 120x40 r8 b8 inset | aa |  | 290.6 us |  | 3364 B |  | 1659 B |
| shadow | button 120x40 r8 b8 inset | aa+cache |  | 287.3 us |  | 3364 B |  | 1611 B |
| shadow | button 120x40 r8 b0 (hard) | aa |  | 179.3 us |  | 4096 B |  | 1787 B |
| shadow | button 120x40 r8 b0 (hard) | aa+cache |  | 148.4 us |  | 22.1 KB |  | 1739 B |
| shadow | card 240x160 r12 b8 | aa |  | 609.1 us |  | 1120 B |  | 1027 B |
| shadow | card 240x160 r12 b8 | aa+cache |  | 608.7 us |  | 1120 B |  | 979 B |
| shadow | card 240x160 r12 b24 | aa |  | 1.37 ms |  | 1024 B |  | 1027 B |
| shadow | card 240x160 r12 b24 | aa+cache |  | 1.37 ms |  | 1024 B |  | 979 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa |  | 1.41 ms |  | 1024 B |  | 1075 B |
| shadow | card 240x160 r12 b24 in 5 strips | aa+cache |  | 1.41 ms |  | 1024 B |  | 1027 B |
| shadow | ellipse 120x120 b16 | aa |  | 1.66 ms |  | 1024 B |  | 1043 B |
| shadow | ellipse 120x120 b16 | aa+cache |  | 1.66 ms |  | 1024 B |  | 995 B |
| shadow | path heart 2 cubics b16 | aa |  | 3.03 ms |  | 4096 B |  | 2007 B |
| shadow | path heart 2 cubics b16 | aa+cache |  | 1.94 ms |  | 41.9 KB |  | 1959 B |
| aa | line w1 290x190 | aa | 2.37 ms | 187.5 us | 12.64x | 1456 B | 187 B | 791 B |
| aa | line w1 290x190 | aa+cache | 2.37 ms | 186.1 us | 12.74x | 1456 B | 187 B | 743 B |
| aa | line w1 290x190 | canvas | 344.5 us |  |  |  | 979 B |  |
| aa | line w5 290x190 | aa | 2.48 ms | 215.1 us | 11.54x | 1516 B | 187 B | 791 B |
| aa | line w5 290x190 | aa+cache | 2.48 ms | 213.7 us | 11.62x | 1516 B | 187 B | 743 B |
| aa | line w5 290x190 | canvas | 396.4 us |  |  |  | 979 B |  |
| aa | line w3 short 20x6 | aa | 16.9 us | 16.8 us | 1.00x | 512 B | 187 B | 891 B |
| aa | line w3 short 20x6 | aa+cache | 16.8 us | 16.6 us | 1.01x | 512 B | 187 B | 843 B |
| aa | line w3 short 20x6 | canvas | 34.0 us |  |  |  | 1255 B |  |
| aa | polyline 32pt w3 round | aa | 2.71 ms | 2.54 ms | 1.07x | 4096 B | 267 B | 1243 B |
| aa | polyline 32pt w3 round | aa+cache | 2.71 ms | 1.54 ms | 1.76x | 8956 B | 275 B | 995 B |
| aa | polyline 32pt w3 round | canvas | 12.90 ms |  |  |  | 1255 B |  |
| aa | graph 101pt w4 bevel alpha | aa | 2.02 ms | 867.8 us | 2.33x | 4096 B | 399 B | 1231 B |
| aa | graph 101pt w4 bevel alpha | aa+cache | 2.02 ms | 498.8 us | 4.05x | 10.4 KB | 399 B | 871 B |
| aa | graph 101pt w4 bevel alpha | canvas | 1.38 ms |  |  |  | 979 B |  |
| aa | graph tail 5pt clipped | aa | 36.3 us | 23.4 us | 1.55x | 512 B | 399 B | 919 B |
| aa | graph tail 5pt clipped | aa+cache | 36.2 us | 23.1 us | 1.56x | 512 B | 399 B | 871 B |
| aa | graph tail 5pt clipped | canvas | 44.8 us |  |  |  | 979 B |  |
| aa | polygon star w2 miter | aa | 1.06 ms | 361.6 us | 2.93x | 2340 B | 367 B | 991 B |
| aa | polygon star w2 miter | aa+cache | 1.06 ms | 351.3 us | 3.02x | 2340 B | 367 B | 943 B |
| aa | polygon star w2 miter | canvas | 1.22 ms |  |  |  | 979 B |  |
| aa | filled rrect 24x24 r6 | aa | 26.4 us | 18.3 us | 1.44x | 512 B | 147 B | 699 B |
| aa | filled rrect 24x24 r6 | aa+cache | 26.3 us | 18.1 us | 1.45x | 512 B | 147 B | 651 B |
| aa | filled rrect 24x24 r6 | canvas | 29.4 us |  |  |  | 1271 B |  |
| aa | filled rrect 200x150 r24 | aa | 482.2 us | 128.5 us | 3.75x | 1744 B | 147 B | 699 B |
| aa | filled rrect 200x150 r24 | aa+cache | 482.1 us | 125.9 us | 3.83x | 1744 B | 147 B | 651 B |
| aa | filled rrect 200x150 r24 | canvas | 226.6 us |  |  |  | 1271 B |  |
| aa | rrect stroke 200x150 r24 w3 | aa | 2.06 ms | 196.1 us | 10.53x | 2648 B | 147 B | 943 B |
| aa | rrect stroke 200x150 r24 w3 | aa+cache | 2.06 ms | 191.0 us | 10.81x | 2648 B | 147 B | 895 B |
| aa | rrect stroke 200x150 r24 w3 | canvas | 385.1 us |  |  |  | 1271 B |  |
| aa | filled circle r8 | aa | 17.0 us | 17.0 us | 1.00x | 512 B | 171 B | 643 B |
| aa | filled circle r8 | aa+cache | 16.9 us | 16.7 us | 1.01x | 512 B | 171 B | 595 B |
| aa | filled circle r8 | canvas | 33.6 us |  |  |  | 1255 B |  |
| aa | filled circle r100 | aa | 1.46 ms | 233.2 us | 6.26x | 2496 B | 171 B | 643 B |
| aa | filled circle r100 | aa+cache | 1.46 ms | 228.8 us | 6.38x | 2496 B | 171 B | 595 B |
| aa | filled circle r100 | canvas | 470.9 us |  |  |  | 1255 B |  |
| aa | filled arc 270deg r60 | aa | 1.01 ms | 126.4 us | 8.01x | 1588 B | 171 B | 643 B |
| aa | filled arc 270deg r60 | aa+cache | 1.01 ms | 120.6 us | 8.40x | 1588 B | 171 B | 595 B |
| aa | filled arc 270deg r60 | canvas | 194.8 us |  |  |  | 1263 B |  |
| aa | arc 270deg r60 w4 | aa | 630.7 us | 186.5 us | 3.38x | 2544 B | 235 B | 1055 B |
| aa | arc 270deg r60 w4 | aa+cache | 630.6 us | 172.4 us | 3.66x | 2544 B | 235 B | 1007 B |
| aa | arc 270deg r60 w4 | canvas | 467.7 us |  |  |  | 1255 B |  |
| aa | filled polygon star 10pt | canvas | 522.6 us |  |  |  | 979 B |  |
| aa | filled polygon star 10pt evenodd | canvas | 527.9 us |  |  |  | 979 B |  |
| aa | paint rrect 200x150 linear | canvas | 2.56 ms |  |  |  | 1471 B |  |
| aa | paint rrect 200x150 radial | canvas | 2.92 ms |  |  |  | 1499 B |  |
| aa | paint rrect 200x150 texture | canvas | 3.12 ms |  |  |  | 1387 B |  |
| aa | paint rrect 200x150 radial focal | canvas | 2.92 ms |  |  |  | 1499 B |  |
| aa | paint rrect 200x150 texture rotated 30deg nearest | canvas | 4.89 ms |  |  |  | 1547 B |  |
| aa | paint rrect 200x150 linear repeat 5 stops | canvas | 2.71 ms |  |  |  | 1471 B |  |
| aa | paint circle r100 linear alpha | canvas | 3.76 ms |  |  |  | 1471 B |  |
| aa | paint rrect 24x24 linear | canvas | 101.7 us |  |  |  | 1471 B |  |
| aa | paint stroke rrect 200x150 w8 linear | canvas | 1.10 ms |  |  |  | 1463 B |  |
| aa | paint stretch 32x32 to 200x150 nearest | canvas | 4.67 ms |  |  |  | 1523 B |  |
| aa | paint stretch 32x32 to 200x150 bilinear | aa | 23.17 ms | 11.21 ms | 2.07x | 1024 B | 215 B | 1567 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa | 72.43 ms | 37.28 ms | 1.94x | 1024 B | 503 B | 1603 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa | 4.00 ms | 2.34 ms | 1.71x | 1024 B | 91 B | 1463 B |
| aa | filled path heart 2 cubics | canvas | 381.5 us |  |  |  | 1287 B |  |
| aa | filled path circle r100 2 arcs | canvas | 475.6 us |  |  |  | 1279 B |  |
| aa | filled path cloud 7 quads | canvas | 287.3 us |  |  |  | 1279 B |  |
| aa | filled polygon star 10pt | aa |  | 224.5 us |  | 1240 B |  | 651 B |
| aa | filled polygon star 10pt | aa+cache |  | 223.3 us |  | 1240 B |  | 603 B |
| aa | filled polygon star 10pt evenodd | aa |  | 297.5 us |  | 1240 B |  | 687 B |
| aa | filled polygon star 10pt evenodd | aa+cache |  | 296.3 us |  | 1240 B |  | 639 B |
| aa | paint rrect 200x150 linear | aa |  | 1.14 ms |  | 3280 B |  | 1435 B |
| aa | paint rrect 200x150 linear | aa+cache |  | 1.14 ms |  | 3280 B |  | 1387 B |
| aa | paint rrect 200x150 radial | aa |  | 2.78 ms |  | 3280 B |  | 1387 B |
| aa | paint rrect 200x150 radial | aa+cache |  | 2.78 ms |  | 3280 B |  | 1339 B |
| aa | paint rrect 200x150 texture | aa |  | 2.23 ms |  | 1744 B |  | 1015 B |
| aa | paint rrect 200x150 texture | aa+cache |  | 2.22 ms |  | 1744 B |  | 967 B |
| aa | paint rrect 200x150 radial focal | aa |  | 4.24 ms |  | 3280 B |  | 1387 B |
| aa | paint rrect 200x150 radial focal | aa+cache |  | 4.24 ms |  | 3280 B |  | 1339 B |
| aa | paint rrect 200x150 conic | aa |  | 2.37 ms |  | 3280 B |  | 1171 B |
| aa | paint rrect 200x150 conic | aa+cache |  | 2.37 ms |  | 3280 B |  | 1123 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa |  | 12.83 ms |  | 1744 B |  | 1231 B |
| aa | paint rrect 200x150 texture rotated 30deg bilinear | aa+cache |  | 12.83 ms |  | 1744 B |  | 1183 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa |  | 2.60 ms |  | 1744 B |  | 1127 B |
| aa | paint rrect 200x150 texture rotated 30deg nearest | aa+cache |  | 2.60 ms |  | 1744 B |  | 1079 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa |  | 1.25 ms |  | 3280 B |  | 1435 B |
| aa | paint rrect 200x150 linear repeat 5 stops | aa+cache |  | 1.24 ms |  | 3280 B |  | 1387 B |
| aa | paint circle r100 linear alpha | aa |  | 2.72 ms |  | 4544 B |  | 1195 B |
| aa | paint circle r100 linear alpha | aa+cache |  | 2.72 ms |  | 4544 B |  | 1147 B |
| aa | paint rrect 24x24 linear | aa |  | 101.3 us |  | 1536 B |  | 1435 B |
| aa | paint rrect 24x24 linear | aa+cache |  | 100.5 us |  | 1536 B |  | 1387 B |
| aa | paint stroke rrect 200x150 w8 linear | aa |  | 695.0 us |  | 4460 B |  | 1203 B |
| aa | paint stroke rrect 200x150 w8 linear | aa+cache |  | 688.7 us |  | 4460 B |  | 1155 B |
| aa | paint stretch 32x32 to 200x150 nearest | aa+cache |  | 2.34 ms |  | 1024 B |  | 1415 B |
| aa | paint stretch 32x32 to 200x150 bicubic | aa+cache |  | 37.28 ms |  | 1024 B |  | 1555 B |
| aa | paint stretch 32x32 to 200x150 bilinear | aa+cache |  | 11.21 ms |  | 1024 B |  | 1519 B |
| aa | stroke circle r100 w3 | aa |  | 344.7 us |  | 4052 B |  | 727 B |
| aa | stroke circle r100 w3 | aa+cache |  | 336.1 us |  | 4052 B |  | 679 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa |  | 14.75 ms |  | 4096 B |  | 1283 B |
| aa | stroke polyline 32pt w3 dashed 8 4 | aa+cache |  | 3.28 ms |  | 122.9 KB |  | 1035 B |
| aa | stroke path heart 2 cubics w3 | aa |  | 556.4 us |  | 4096 B |  | 1611 B |
| aa | stroke path heart 2 cubics w3 | aa+cache |  | 366.6 us |  | 8684 B |  | 1539 B |
| aa | filled path heart 2 cubics | aa |  | 196.7 us |  | 2996 B |  | 1015 B |
| aa | filled path heart 2 cubics | aa+cache |  | 186.1 us |  | 2996 B |  | 967 B |
| aa | filled path circle r100 2 arcs | aa |  | 255.3 us |  | 2784 B |  | 1007 B |
| aa | filled path circle r100 2 arcs | aa+cache |  | 244.7 us |  | 2784 B |  | 959 B |
| aa | filled path cloud 7 quads | aa |  | 148.7 us |  | 2956 B |  | 983 B |
| aa | filled path cloud 7 quads | aa+cache |  | 139.1 us |  | 2956 B |  | 935 B |
| aa | filled polygon star 10pt alpha | aa+cache |  | 322.9 us |  | 1240 B |  | 611 B |
| aa | filled circle r100 alpha | aa+cache |  | 437.3 us |  | 2496 B |  | 627 B |
| aa | filled path heart 2 cubics geometryr | aa+cache |  | 186.1 us |  | 2996 B |  | 887 B |
| aa | filled path circle r100 2 arcs prerecorded | aa+cache |  | 236.5 us |  | 2784 B |  | 583 B |
| aa | filled circle r100 clipped to rrect | aa+cache |  | 214.9 us |  | 20.6 KB |  | 1087 B |
| aa | filled polygon star 10pt rotated 30deg | aa+cache |  | 238.2 us |  | 1536 B |  | 643 B |
| aa | filled rrect 200x150 r24 rotated 30deg | aa+cache |  | 250.1 us |  | 2124 B |  | 715 B |
| aa | filled rrect 200x150 r24 rotated 30.5deg matrixr | aa+cache |  | 247.8 us |  | 2124 B |  | 707 B |
| aa | filled polygon star 10pt clipped to circle | aa+cache |  | 227.9 us |  | 18.5 KB |  | 1031 B |
| strips | text ttf paragraph | whole |  | 730.8 us |  | 14.6 KB |  | 1703 B |
| strips | text ttf paragraph | strips |  | 923.2 us |  | 14.3 KB |  | 1727 B |
| strips | filled rrect 200x150 r24 | whole |  | 125.8 us |  | 1744 B |  | 659 B |
| strips | filled rrect 200x150 r24 | strips |  | 134.2 us |  | 1104 B |  | 683 B |
| strips | rrect stroke 200x150 r24 w3 | whole |  | 191.1 us |  | 2648 B |  | 903 B |
| strips | rrect stroke 200x150 r24 w3 | strips |  | 210.9 us |  | 2512 B |  | 927 B |
| strips | graph 101pt w4 bevel alpha | whole |  | 503.7 us |  | 10.5 KB |  | 871 B |
| strips | graph 101pt w4 bevel alpha | strips |  | 553.0 us |  | 7400 B |  | 895 B |
| strips | filled rectangle 200x150 | whole |  | 22.6 us |  | 0 B |  | 35 B |
| strips | filled rectangle 200x150 | strips |  | 23.6 us |  | 0 B |  | 35 B |

### aa: gfx3 against each 2.x rasterizer

One row per shape. Ratios are 2.x time over gfx3 time: above 1 means gfx3 is faster. Empty cells are shapes one library doesn't draw (2.x has no clip shapes, matrices, dashes or stroked paths on these).

| case | 2.x aa_ | 2.x aa_+cache | 2.x canvas | gfx3 | gfx3+cache | aa_ / gfx3 | aa_+cache / gfx3+cache | canvas / gfx3+cache |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| line w1 290x190 | 2.37 ms | 2.37 ms | 344.5 us | 187.5 us | 186.1 us | 12.64x | 12.74x | 1.85x |
| line w5 290x190 | 2.48 ms | 2.48 ms | 396.4 us | 215.1 us | 213.7 us | 11.54x | 11.62x | 1.86x |
| line w3 short 20x6 | 16.9 us | 16.8 us | 34.0 us | 16.8 us | 16.6 us | 1.00x | 1.01x | 2.04x |
| polyline 32pt w3 round | 2.71 ms | 2.71 ms | 12.90 ms | 2.54 ms | 1.54 ms | 1.07x | 1.76x | 8.39x |
| graph 101pt w4 bevel alpha | 2.02 ms | 2.02 ms | 1.38 ms | 867.8 us | 498.8 us | 2.33x | 4.05x | 2.78x |
| graph tail 5pt clipped | 36.3 us | 36.2 us | 44.8 us | 23.4 us | 23.1 us | 1.55x | 1.56x | 1.94x |
| polygon star w2 miter | 1.06 ms | 1.06 ms | 1.22 ms | 361.6 us | 351.3 us | 2.93x | 3.02x | 3.47x |
| filled rrect 24x24 r6 | 26.4 us | 26.3 us | 29.4 us | 18.3 us | 18.1 us | 1.44x | 1.45x | 1.62x |
| filled rrect 200x150 r24 | 482.2 us | 482.1 us | 226.6 us | 128.5 us | 125.9 us | 3.75x | 3.83x | 1.80x |
| rrect stroke 200x150 r24 w3 | 2.06 ms | 2.06 ms | 385.1 us | 196.1 us | 191.0 us | 10.53x | 10.81x | 2.02x |
| filled circle r8 | 17.0 us | 16.9 us | 33.6 us | 17.0 us | 16.7 us | 1.00x | 1.01x | 2.01x |
| filled circle r100 | 1.46 ms | 1.46 ms | 470.9 us | 233.2 us | 228.8 us | 6.26x | 6.38x | 2.06x |
| filled arc 270deg r60 | 1.01 ms | 1.01 ms | 194.8 us | 126.4 us | 120.6 us | 8.01x | 8.40x | 1.62x |
| arc 270deg r60 w4 | 630.7 us | 630.6 us | 467.7 us | 186.5 us | 172.4 us | 3.38x | 3.66x | 2.71x |
| filled polygon star 10pt |  |  | 522.6 us | 224.5 us | 223.3 us |  |  | 2.34x |
| filled polygon star 10pt evenodd |  |  | 527.9 us | 297.5 us | 296.3 us |  |  | 1.78x |
| paint rrect 200x150 linear |  |  | 2.56 ms | 1.14 ms | 1.14 ms |  |  | 2.25x |
| paint rrect 200x150 radial |  |  | 2.92 ms | 2.78 ms | 2.78 ms |  |  | 1.05x |
| paint rrect 200x150 texture |  |  | 3.12 ms | 2.23 ms | 2.22 ms |  |  | 1.41x |
| paint rrect 200x150 radial focal |  |  | 2.92 ms | 4.24 ms | 4.24 ms |  |  | 0.69x |
| paint rrect 200x150 texture rotated 30deg nearest |  |  | 4.89 ms | 2.60 ms | 2.60 ms |  |  | 1.88x |
| paint rrect 200x150 linear repeat 5 stops |  |  | 2.71 ms | 1.25 ms | 1.24 ms |  |  | 2.18x |
| paint circle r100 linear alpha |  |  | 3.76 ms | 2.72 ms | 2.72 ms |  |  | 1.38x |
| paint rrect 24x24 linear |  |  | 101.7 us | 101.3 us | 100.5 us |  |  | 1.01x |
| paint stroke rrect 200x150 w8 linear |  |  | 1.10 ms | 695.0 us | 688.7 us |  |  | 1.60x |
| paint stretch 32x32 to 200x150 nearest | 4.00 ms |  | 4.67 ms | 2.34 ms | 2.34 ms | 1.71x |  | 1.99x |
| paint stretch 32x32 to 200x150 bilinear | 23.17 ms |  |  | 11.21 ms | 11.21 ms | 2.07x |  |  |
| paint stretch 32x32 to 200x150 bicubic | 72.43 ms |  |  | 37.28 ms | 37.28 ms | 1.94x |  |  |
| filled path heart 2 cubics |  |  | 381.5 us | 196.7 us | 186.1 us |  |  | 2.05x |
| filled path circle r100 2 arcs |  |  | 475.6 us | 255.3 us | 244.7 us |  |  | 1.94x |
| filled path cloud 7 quads |  |  | 287.3 us | 148.7 us | 139.1 us |  |  | 2.07x |
| paint rrect 200x150 conic |  |  |  | 2.37 ms | 2.37 ms |  |  |  |
| paint rrect 200x150 texture rotated 30deg bilinear |  |  |  | 12.83 ms | 12.83 ms |  |  |  |
| stroke circle r100 w3 |  |  |  | 344.7 us | 336.1 us |  |  |  |
| stroke polyline 32pt w3 dashed 8 4 |  |  |  | 14.75 ms | 3.28 ms |  |  |  |
| stroke path heart 2 cubics w3 |  |  |  | 556.4 us | 366.6 us |  |  |  |
| filled polygon star 10pt alpha |  |  |  |  | 322.9 us |  |  |  |
| filled circle r100 alpha |  |  |  |  | 437.3 us |  |  |  |
| filled path heart 2 cubics geometryr |  |  |  |  | 186.1 us |  |  |  |
| filled path circle r100 2 arcs prerecorded |  |  |  |  | 236.5 us |  |  |  |
| filled circle r100 clipped to rrect |  |  |  |  | 214.9 us |  |  |  |
| filled polygon star 10pt rotated 30deg |  |  |  |  | 238.2 us |  |  |  |
| filled rrect 200x150 r24 rotated 30deg |  |  |  |  | 250.1 us |  |  |  |
| filled rrect 200x150 r24 rotated 30.5deg matrixr |  |  |  |  | 247.8 us |  |  |  |
| filled polygon star 10pt clipped to circle |  |  |  |  | 227.9 us |  |  |  |
