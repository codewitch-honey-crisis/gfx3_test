## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 289.2 us | 0.86x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 1.23 ms | 1.04 ms | 1.19x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 8020 ns | 4757 ns | 1.69x | 0 B | 0 B | 112 B | 0 B |
| sram | line diagonal 300x40 |  | 164.0 us | 86.7 us | 1.89x | 0 B | 0 B | 160 B | 32 B |
| sram | rectangle 200x40 |  | 30.6 us | 17.6 us | 1.74x | 0 B | 0 B | 128 B | 16 B |
| sram | filled rectangle 200x40 |  | 134.0 us | 156.8 us | 0.86x | 0 B | 0 B | 0 B | 0 B |
| sram | filled rectangle 200x40 alpha |  | 2.03 ms | 985.0 us | 2.07x | 0 B | 0 B | 80 B | 0 B |
| sram | ellipse 120x40 |  | 187.2 us | 120.8 us | 1.55x | 0 B | 0 B | 48 B | 80 B |
| sram | filled ellipse 120x40 |  | 243.6 us | 152.1 us | 1.60x | 0 B | 0 B | 272 B | 80 B |
| sram | filled ellipse 120x40 alpha |  | 1.19 ms | 546.3 us | 2.17x | 0 B | 0 B | 288 B | 64 B |
| sram | rounded rectangle 200x40 r20x4 |  | 587.4 us | 42.5 us | 13.81x | 0 B | 0 B | 128 B | 80 B |
| sram | filled rounded rect 200x40 r20x4 |  | 540.8 us | 204.4 us | 2.65x | 0 B | 0 B | 336 B | 80 B |
| sram | arc quarter 60x20 |  | 386.1 us | 61.4 us | 6.29x | 0 B | 0 B | 96 B | 336 B |
| sram | filled arc quarter 60x20 |  | 329.6 us | 67.5 us | 4.88x | 0 B | 0 B | 288 B | 336 B |
| sram | polygon star 10pt small |  | 223.9 us | 85.6 us | 2.61x | 0 B | 0 B | 176 B | 48 B |
| sram | filled polygon star 10pt small evenodd |  | 823.4 us | 280.0 us | 2.94x | 0 B | 0 B | 64 B | 112 B |
| sram | aa line w1 300x40 | aa | 5.71 ms | 3.23 ms | 1.77x | 312 B | 0 B | 224 B | 1632 B |
| sram | aa line w1 300x40 | aa+cache | 5.70 ms | 1.64 ms | 3.48x | 312 B | 4096 B | 224 B | 1456 B |
| sram | aa line w3 short 20x6 | aa | 259.1 us | 499.5 us | 0.52x | 32 B | 0 B | 224 B | 1552 B |
| sram | aa line w3 short 20x6 | aa+cache | 255.9 us | 499.6 us | 0.51x | 32 B | 512 B | 224 B | 1552 B |
| sram | aa polyline 32pt w3 round | aa | 13.77 ms | 73.03 ms | 0.19x | 1328 B | 0 B | 464 B | 1776 B |
| sram | aa polyline 32pt w3 round | aa+cache | 13.76 ms | 22.85 ms | 0.60x | 1328 B | 4096 B | 160 B | 1776 B |
| sram | aa polygon star small w2 miter | aa | 4.99 ms | 5.36 ms | 0.93x | 3592 B | 0 B | 496 B | 1776 B |
| sram | aa polygon star small w2 miter | aa+cache | 4.99 ms | 1.41 ms | 3.53x | 3592 B | 4096 B | 496 B | 1664 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 8.92 ms | 1.96 ms | 4.55x | 208 B | 0 B | 0 B | 1792 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 8.91 ms | 1.09 ms | 8.20x | 208 B | 4096 B | 64 B | 1616 B |
| sram | aa arc 270deg r20 w4 | aa | 2.41 ms | 5.06 ms | 0.48x | 48 B | 0 B | 128 B | 1760 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 2.41 ms | 1.62 ms | 1.49x | 48 B | 4096 B | 128 B | 1664 B |
| sram | aa filled circle r8 | aa | 374.3 us | 302.0 us | 1.24x | 24 B | 0 B | 48 B | 1312 B |
| sram | aa filled circle r8 | aa+cache | 371.2 us | 302.0 us | 1.23x | 24 B | 512 B | 48 B | 1312 B |
| sram | aa filled rrect 200x40 r12 | aa | 3.75 ms | 848.1 us | 4.42x | 208 B | 0 B | 64 B | 1408 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 3.74 ms | 677.1 us | 5.53x | 208 B | 4096 B | 272 B | 1344 B |
| sram | ega 4bpp point x1000 |  | 7.10 ms | 6.80 ms | 1.04x | 0 B | 0 B | 0 B | 208 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.78 ms | 263.3 us | 6.76x | 0 B | 0 B | 128 B | 144 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 512.6 us | 193.9 us | 2.64x | 0 B | 0 B | 320 B | 144 B |
| sram | 1bpp point x1000 |  | 1.31 ms | 1.01 ms | 1.30x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.6 us | 1.55x | 0 B | 0 B | 192 B | 0 B |
| sram | copy 888 to 565 64x40 |  | 5.74 ms | 421.1 us | 13.62x | 0 B | 0 B | 432 B | 0 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 966.0 us | 892.7 us | 1.08x | 0 B | 0 B | 144 B | 52 B |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.8 us | 1.17x | 0 B | 0 B | 192 B | 0 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 5.36 ms |  |  | 0 B |  | 1584 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.68 ms |  |  | 744 B |  | 1584 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 5.79 ms |  |  | 0 B |  | 2592 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 3.95 ms |  |  | 2000 B |  | 2544 B |

