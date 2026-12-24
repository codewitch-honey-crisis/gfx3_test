## esp32s3@240MHz

Time per call, lower is better.

ram is the most heap one call takes, its caches included (0 B: none).

stack is the most stack one call takes, measured by running it.

| group | case | variant | gfx3 | gfx3 ram | gfx3 stack |
|---|---|---|---:|---:|---:|
| screen | empty |  | 2.68 ms | 11.6 KB | 2004 B |
| screen | full |  | 13.50 ms | 22.1 KB | 2143 B |
| screen | full lines |  | 9.88 ms | 10.7 KB | 1087 B |
| screen | scroll |  | 2.97 ms | 8050 B | 2083 B |
| screen | scroll lines |  | 594.7 us | 512 B | 1103 B |
| graph | empty |  | 1.04 ms | 0 B | 367 B |
| graph | full |  | 17.72 ms | 11.8 KB | 1295 B |
| graph | full lines |  | 16.69 ms | 11.8 KB | 1215 B |
| graph | scroll |  | 2.19 ms | 1024 B | 1103 B |
| graph | scroll lines |  | 1.07 ms | 1024 B | 1167 B |
| screen | empty | native | 2.67 ms | 11.6 KB | 2083 B |
| screen | full | native | 13.11 ms | 22.1 KB | 2083 B |
| screen | full lines | native | 9.56 ms | 10.7 KB | 1295 B |
| screen | scroll | native | 2.88 ms | 8050 B | 2083 B |
| screen | scroll lines | native | 589.0 us | 512 B | 1103 B |
| graph | empty | native | 1.04 ms | 0 B | 447 B |
| graph | full | native | 17.19 ms | 11.8 KB | 1087 B |
| graph | full lines | native | 16.11 ms | 11.8 KB | 1295 B |
| graph | scroll | native | 2.20 ms | 1024 B | 1247 B |
| graph | scroll lines | native | 1.08 ms | 1024 B | 1103 B |

