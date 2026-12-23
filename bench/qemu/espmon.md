## cortex-m7-instructions

Time per call, lower is better. The last column is gfx2 time over gfx3 time: above 1 means gfx3 is faster.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx2 | gfx3 | gfx2 / gfx3 | gfx3 ram | gfx2 stack | gfx3 stack |
|---|---|---|---:|---:|---:|---:|---:|---:|
| screen | empty |  | 615.9 us | 440.7 us | 1.40x | 11.6 KB | 1599 B | 1503 B |
| screen | full |  | 7.59 ms | 2.40 ms | 3.16x | 22.1 KB | 1599 B | 1623 B |
| screen | full lines |  | 6.90 ms | 1.92 ms | 3.60x | 10.7 KB | 455 B | 919 B |
| screen | scroll |  | 794.6 us | 378.9 us | 2.10x | 8050 B | 1155 B | 1551 B |
| screen | scroll lines |  | 135.5 us | 85.9 us | 1.58x | 512 B | 559 B | 1023 B |
| graph | empty |  | 325.5 us | 228.6 us | 1.42x | 0 B | 331 B | 299 B |
| graph | full |  | 14.11 ms | 3.39 ms | 4.17x | 11.8 KB | 455 B | 919 B |
| graph | full lines |  | 13.85 ms | 3.21 ms | 4.32x | 11.8 KB | 455 B | 919 B |
| graph | scroll |  | 700.1 us | 371.5 us | 1.88x | 1024 B | 583 B | 1023 B |
| graph | scroll lines |  | 352.9 us | 174.9 us | 2.02x | 1024 B | 559 B | 1023 B |
| screen | empty | native |  | 435.5 us |  | 11.6 KB |  | 1583 B |
| screen | full | native |  | 2.37 ms |  | 22.1 KB |  | 1583 B |
| screen | full lines | native |  | 1.89 ms |  | 10.7 KB |  | 919 B |
| screen | scroll | native |  | 370.4 us |  | 8050 B |  | 1631 B |
| screen | scroll lines | native |  | 84.8 us |  | 512 B |  | 1023 B |
| graph | empty | native |  | 228.7 us |  | 0 B |  | 379 B |
| graph | full | native |  | 3.35 ms |  | 11.8 KB |  | 919 B |
| graph | full lines | native |  | 3.16 ms |  | 11.8 KB |  | 919 B |
| graph | scroll | native |  | 368.9 us |  | 1024 B |  | 1023 B |
| graph | scroll lines | native |  | 172.1 us |  | 1024 B |  | 1023 B |

