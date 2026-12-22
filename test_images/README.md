# Test images

Used by the tests and the benches. `test_images.hpp` holds every file here as an array. All of them
were made for this repository and are public domain.

| file | what it is |
| --- | --- |
| `photo.jpg` | the benches' picture (`bench/common/bench_photo.hpp`), 320x240, YCbCr 4:2:0, quality 85 |
| `photo.png` | the same picture, 24 bits |
| `sprite.png` | 64x64 with alpha: a ring and a soft-edged disk |
| `small_444.jpg` | the picture at 48x36, 4:4:4, with restart markers |
| `small_gray.jpg` | 48x36, gray |
| `small_progressive.jpg` | 48x36, progressive: one the decoder turns down |
| `small_palette.png` | 48x36, a 16-color palette, 4 bits |
| `small_interlaced.png` | 48x36, 24 bits, interlaced |
