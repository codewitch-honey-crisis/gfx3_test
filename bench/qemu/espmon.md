## cortex-m7-instructions

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|
| screen | empty |  | 615.9 us | 443.6 us | 1.39x | 11.6 KB | 1599 B | 1535 B |
| screen | full |  | 7.59 ms | 2.39 ms | 3.17x | 22.1 KB | 1599 B | 1615 B |
| screen | full lines |  | 6.90 ms | 1.91 ms | 3.62x | 10.7 KB | 455 B | 879 B |
| screen | scroll |  | 794.6 us | 381.8 us | 2.08x | 8050 B | 1155 B | 1583 B |
| screen | scroll lines |  | 135.5 us | 84.9 us | 1.60x | 512 B | 559 B | 983 B |
| graph | empty |  | 325.5 us | 228.6 us | 1.42x | 0 B | 331 B | 291 B |
| graph | full |  | 14.11 ms | 3.37 ms | 4.18x | 11.8 KB | 455 B | 879 B |
| graph | full lines |  | 13.85 ms | 3.19 ms | 4.34x | 11.8 KB | 455 B | 879 B |
| graph | scroll |  | 700.1 us | 370.2 us | 1.89x | 1024 B | 583 B | 983 B |
| graph | scroll lines |  | 352.9 us | 173.7 us | 2.03x | 1024 B | 559 B | 983 B |
| screen | empty | native |  | 438.3 us |  | 11.6 KB |  | 1615 B |
| screen | full | native |  | 2.36 ms |  | 22.1 KB |  | 1615 B |
| screen | full lines | native |  | 1.88 ms |  | 10.7 KB |  | 879 B |
| screen | scroll | native |  | 373.3 us |  | 8050 B |  | 1663 B |
| screen | scroll lines | native |  | 83.8 us |  | 512 B |  | 983 B |
| graph | empty | native |  | 228.7 us |  | 0 B |  | 371 B |
| graph | full | native |  | 3.33 ms |  | 11.8 KB |  | 879 B |
| graph | full lines | native |  | 3.15 ms |  | 11.8 KB |  | 879 B |
| graph | scroll | native |  | 367.6 us |  | 1024 B |  | 983 B |
| graph | scroll lines | native |  | 170.9 us |  | 1024 B |  | 983 B |
