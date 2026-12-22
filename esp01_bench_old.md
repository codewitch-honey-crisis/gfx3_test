## esp8266@160MHz

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 |
|---|---|---|---:|---:|---:|
| sram | bitmap fill 320x48 |  | 249.3 us | 289.2 us | 0.86x |
| sram | point x1000 |  | 1.23 ms | 1.04 ms | 1.19x |
| sram | line vertical 40 |  | 8057 ns | 4763 ns | 1.69x |
| sram | line diagonal 300x40 |  | 158.1 us | 86.9 us | 1.82x |
| sram | rectangle 200x40 |  | 30.7 us | 17.6 us | 1.75x |
| sram | filled rectangle 200x40 |  | 134.1 us | 156.8 us | 0.86x |
| sram | filled rectangle 200x40 alpha |  | 1.98 ms | 985.0 us | 2.01x |
| sram | ellipse 120x40 |  | 187.2 us | 121.1 us | 1.55x |
| sram | filled ellipse 120x40 |  | 244.9 us | 152.3 us | 1.61x |
| sram | filled ellipse 120x40 alpha |  | 1.16 ms | 546.3 us | 2.13x |
| sram | rounded rectangle 200x40 r20x4 |  | 614.5 us | 42.6 us | 14.42x |
| sram | filled rounded rect 200x40 r20x4 |  | 877.0 us | 204.6 us | 4.29x |
| sram | arc quarter 60x20 |  | 385.4 us | 61.5 us | 6.27x |
| sram | filled arc quarter 60x20 |  | 614.1 us | 67.6 us | 9.08x |
| sram | polygon star 10pt small |  | 219.3 us | 85.7 us | 2.56x |
| sram | filled polygon star 10pt small evenodd |  | 825.5 us | 279.7 us | 2.95x |
| sram | aa line w1 300x40 | aa | 5.70 ms | 2.06 ms | 2.76x |
| sram | aa line w1 300x40 | aa+cache | 5.70 ms | 946.9 us | 6.02x |
| sram | aa line w3 short 20x6 | aa | 258.3 us | 239.2 us | 1.08x |
| sram | aa line w3 short 20x6 | aa+cache | 255.6 us | 252.3 us | 1.01x |
| sram | aa polyline 32pt w3 round | aa | 13.83 ms | 65.69 ms | 0.21x |
| sram | aa polyline 32pt w3 round | aa+cache | 13.83 ms | 21.41 ms | 0.65x |
| sram | aa polygon star small w2 miter | aa | 5.00 ms | 2.94 ms | 1.70x |
| sram | aa polygon star small w2 miter | aa+cache | 5.00 ms | 1.31 ms | 3.83x |
| sram | aa rrect stroke 200x40 r12 w3 | aa | 8.91 ms | 1.79 ms | 4.98x |
| sram | aa rrect stroke 200x40 r12 w3 | aa+cache | 8.91 ms | 830.8 us | 10.73x |
| sram | aa arc 270deg r20 w4 | aa | 2.41 ms | 4.16 ms | 0.58x |
| sram | aa arc 270deg r20 w4 | aa+cache | 2.41 ms | 1.41 ms | 1.71x |
| sram | aa filled circle r8 | aa | 373.8 us | 256.6 us | 1.46x |
| sram | aa filled circle r8 | aa+cache | 371.1 us | 263.3 us | 1.41x |
| sram | aa filled rrect 200x40 r12 | aa | 3.76 ms | 752.9 us | 4.99x |
| sram | aa filled rrect 200x40 r12 | aa+cache | 3.76 ms | 734.2 us | 5.12x |
| sram | 1bpp point x1000 |  | 1.09 ms | 871.7 us | 1.25x |
| sram | copy 565 to 565 64x40 |  | 62.9 us | 40.5 us | 1.55x |
| sram | copy 888 to 565 64x40 |  | 5.68 ms | 420.8 us | 13.50x |
| sram | copy rgba8888 to 565 64x40 alpha |  | 953.8 us | 908.6 us | 1.05x |
| sram | copy scroll 300x40 within |  | 158.4 us | 135.7 us | 1.17x |
| sram | ega 4bpp point x1000 |  |  | 6.51 ms |  |
| sram | ega 4bpp ellipse 120x40 |  |  | 263.6 us |  |
| sram | ega 4bpp filled ellipse 120x40 |  |  | 194.0 us |  |

