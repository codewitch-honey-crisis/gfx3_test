// the counting malloc() behind bench_malloc.h: each block's size sits in front of it
// (the build includes bench_malloc.h ahead of every file: this one needs the real names)
#include "bench_malloc.h"
#undef malloc
#undef calloc
#undef realloc
#undef free

#include <stdint.h>
#include <string.h>

namespace {
struct alignas(16) header {
    size_t size;
};
size_t g_live = 0, g_peak = 0;
void add(size_t size) {
    g_live += size;
    if (g_live > g_peak) g_peak = g_live;
}
}  // namespace
extern "C" {
void* bench_malloc(size_t size) {
    header* const h = size > SIZE_MAX - sizeof(header) ? nullptr : static_cast<header*>(malloc(size + sizeof(header)));
    if (h == nullptr) return nullptr;
    h->size = size;
    add(size);
    return h + 1;
}
void* bench_calloc(size_t count, size_t size) {
    if (size != 0 && count > SIZE_MAX / size) return nullptr;
    void* const p = bench_malloc(count * size);
    if (p != nullptr) memset(p, 0, count * size);
    return p;
}
void* bench_realloc(void* ptr, size_t size) {
    if (ptr == nullptr) return bench_malloc(size);
    if (size > SIZE_MAX - sizeof(header)) return nullptr;
    header* const was = static_cast<header*>(ptr) - 1;
    const size_t old = was->size;
    header* const h = static_cast<header*>(realloc(was, size + sizeof(header)));
    if (h == nullptr) return nullptr;
    h->size = size;
    g_live -= old;
    add(size);
    return h + 1;
}
void bench_free(void* ptr) {
    if (ptr == nullptr) return;
    header* const h = static_cast<header*>(ptr) - 1;
    g_live -= h->size;
    free(h);
}
size_t bench_heap_live(void) { return g_live; }
size_t bench_heap_peak(void) { return g_peak; }
void bench_heap_reset_peak(void) { g_peak = g_live; }
}
