/* Counts the heap gfx 2.x uses, for the ram column of the desktop bench. 2.x
 * takes allocator functions in places and calls malloc() itself in others
 * (plutovg's stroker, stb_truetype), so its whole build is compiled with this
 * header included first, and every malloc() in it is a counting one. C and
 * C++. Not used on devices: there the 2.x column is empty. */
#ifndef GFX_BENCH_MALLOC_H
#define GFX_BENCH_MALLOC_H
#include <stdlib.h>
#ifdef __cplusplus
/* (these declare or use the names, so they come before the macros) */
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
extern "C" {
#endif
void* bench_malloc(size_t size);
void* bench_calloc(size_t count, size_t size);
void* bench_realloc(void* ptr, size_t size);
void bench_free(void* ptr);
size_t bench_heap_live(void);
size_t bench_heap_peak(void);
void bench_heap_reset_peak(void);
#ifdef __cplusplus
}
#endif
#define malloc bench_malloc
#define calloc bench_calloc
#define realloc bench_realloc
#define free bench_free
#endif
