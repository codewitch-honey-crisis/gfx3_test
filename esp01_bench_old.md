## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx2 ram | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 79.5 us | 3.14x | 0 B | 0 B | 0 B | 0 B |
| sram | point x1000 |  | 1.23 ms | 1.04 ms | 1.19x | 0 B | 0 B | 0 B | 0 B |
| sram | line vertical 40 |  | 8026 ns | 4751 ns | 1.69x | 0 B | 0 B | 112 B | 0 B |
| sram | line diagonal 300x40 |  | 164.3 us | 80.0 us | 2.05x | 0 B | 0 B | 160 B | 48 B |
| sram | rectangle 200x40 |  | 30.6 us | 13.1 us | 2.34x | 0 B | 0 B | 128 B | 32 B |
| sram | filled rectangle 200x40 |  | 134.0 us | 63.3 us | 2.12x | 0 B | 0 B | 0 B | 48 B |
| sram | filled rectangle 200x40 alpha |  | 1.98 ms | 985.2 us | 2.01x | 0 B | 0 B | 80 B | 16 B |
| sram | ellipse 120x40 |  | 187.2 us | 111.7 us | 1.68x | 0 B | 0 B | 48 B | 80 B |
| sram | filled ellipse 120x40 |  | 243.9 us | 106.8 us | 2.28x | 0 B | 0 B | 272 B | 80 B |
| sram | filled ellipse 120x40 alpha |  | 1.16 ms | 554.6 us | 2.10x | 0 B | 0 B | 288 B | 64 B |
| sram | rounded rectangle 200x40 r20x4 |  | 588.9 us | 36.9 us | 15.94x | 0 B | 0 B | 128 B | 80 B |
| sram | filled rounded rect 200x40 r20x4 |  | 540.3 us | 102.7 us | 5.26x | 0 B | 0 B | 336 B | 80 B |
| sram | arc quarter 60x20 |  | 386.5 us | 58.1 us | 6.65x | 0 B | 0 B | 96 B | 352 B |
| sram | filled arc quarter 60x20 |  | 329.0 us | 59.3 us | 5.55x | 0 B | 0 B | 288 B | 352 B |
| sram | polygon star 10pt small |  | 224.3 us | 88.5 us | 2.53x | 0 B | 0 B | 176 B | 144 B |
| sram | filled polygon star 10pt small evenodd |  | 823.7 us | 270.3 us | 3.05x | 0 B | 0 B | 64 B | 128 B |
| sram | aa line w1 300x40 | aa | 5.70 ms | 3.66 ms | 1.56x | 312 B | 0 B | 224 B | 1680 B |
| sram | aa line w1 300x40 | aa+cache | 5.70 ms | 920.1 us | 6.19x | 312 B | 1492 B | 224 B | 768 B |
| sram | aa line w3 short 20x6 | aa | 258.6 us | 418.5 us | 0.62x | 32 B | 0 B | 224 B | 1408 B |
| sram | aa line w3 short 20x6 | aa+cache | 255.5 us | 425.0 us | 0.60x | 32 B | 512 B | 224 B | 864 B |
| sram | aa polyline 32pt w3 round | aa | 13.81 ms | 66.46 ms | 0.21x | 1328 B | 0 B | 160 B | 2032 B |
| sram | aa polyline 32pt w3 round | aa+cache | 13.81 ms | 17.42 ms | 0.79x | 1328 B | 4096 B | 368 B | 1200 B |
| sram | aa polygon star small w2 miter | aa | 4.99 ms | 2.80 ms | 1.78x | 3592 B | 0 B | 496 B | 1872 B |
| sram | aa polygon star small w2 miter | aa+cache | 4.98 ms | 974.4 us | 5.11x | 3592 B | 1456 B | 496 B | 976 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 8.92 ms | 1.93 ms | 4.61x | 208 B | 0 B | 64 B | 1840 B |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 8.91 ms | 770.3 us | 11.57x | 208 B | 2264 B | 272 B | 928 B |
| sram | aa arc 270deg r20 w4 | aa | 2.41 ms | 3.90 ms | 0.62x | 48 B | 0 B | 128 B | 1792 B |
| sram | aa arc 270deg r20 w4 | aa+cache | 2.40 ms | 1.07 ms | 2.25x | 48 B | 1496 B | 128 B | 992 B |
| sram | aa filled circle r8 | aa | 374.1 us | 204.6 us | 1.83x | 24 B | 0 B | 48 B | 1232 B |
| sram | aa filled circle r8 | aa+cache | 371.0 us | 204.5 us | 1.81x | 24 B | 512 B | 48 B | 688 B |
| sram | aa filled rrect 200x40 r12 | aa | 3.75 ms | 796.7 us | 4.70x | 208 B | 0 B | 64 B | 1472 B |
| sram | aa filled rrect 200x40 r12 | aa+cache | 3.74 ms | 469.9 us | 7.97x | 208 B | 1552 B | 272 B | 720 B |
| sram | ega 4bpp point x1000 |  | 7.10 ms | 6.80 ms | 1.04x | 0 B | 0 B | 0 B | 0 B |
| sram | ega 4bpp ellipse 120x40 |  | 1.78 ms | 262.8 us | 6.76x | 0 B | 0 B | 128 B | 144 B |
| sram | ega 4bpp filled ellipse 120x40 |  | 512.7 us | 193.7 us | 2.65x | 0 B | 0 B | 320 B | 144 B |
| sram | 1bpp point x1000 |  | 1.32 ms | 1.01 ms | 1.30x | 0 B | 0 B | 0 B | 0 B |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.6 us | 1.55x | 0 B | 0 B | 192 B | 0 B |
| sram | copy 888 to 565 64x40 |  | 5.77 ms | 421.1 us | 13.70x | 0 B | 0 B | 432 B | 0 B |
| sram | copy rgba8888 to 565 64x40 alpha |  | 966.3 us | 893.4 us | 1.08x | 0 B | 0 B | 144 B | 52 B |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.8 us | 1.17x | 0 B | 0 B | 192 B | 0 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa |  | 5.35 ms |  |  | 0 B |  | 1520 B |
| sram | aa shadow rrect 120x24 r6 b8 | aa+cache |  | 2.66 ms |  |  | 1024 B |  | 960 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa |  | 4.67 ms |  |  | 0 B |  | 2784 B |
| sram | aa shadow inset rrect 120x40 r6 b8 | aa+cache |  | 2.84 ms |  |  | 3028 B |  | 1664 B |

