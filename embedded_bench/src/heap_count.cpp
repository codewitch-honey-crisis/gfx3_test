// Counts the heap gfx 2.x uses on a device, for the bench's ram column.
//
// 2.x calls malloc() itself in places, so the gfx2-* envs have the linker send
// every malloc(), calloc(), realloc() and free() in the program here (--wrap,
// in platformio.ini) on the way to the real ones. It only counts while a case
// is being measured, which is once, before it's timed: otherwise a call costs
// one test more. (gfx3 counts with its own stats_allocator, so its envs don't
// build this.)
//
// These are the sizes the heap really gave, so they run a little over what was
// asked for, which is what the desktop's column shows.
#ifdef BENCH_WRAP_MALLOC
#include <stddef.h>
#include <stdlib.h>
#ifdef ARDUINO
#include <Arduino.h>
#endif
#if defined(ESP32)
#include <esp_heap_caps.h>
#elif !defined(ESP8266)
#include <malloc.h>
#endif
// (the heap can be used while the flash's cache is off)
#ifndef IRAM_ATTR
#define IRAM_ATTR
#endif

extern "C" {
void* __real_malloc(size_t size);
void* __real_calloc(size_t count, size_t size);
void* __real_realloc(void* ptr, size_t size);
void __real_free(void* ptr);
}
namespace {
volatile bool g_counting = false;
long g_live = 0, g_peak = 0;

#ifdef ESP8266
// its heap doesn't say how big a block is: go by what's left
long g_free = 0;
IRAM_ATTR void changed(long) {
    g_live = g_free - long(ESP.getFreeHeap());
    if (g_live > g_peak) g_peak = g_live;
}
IRAM_ATTR long size_of(void*) { return 0; }
#else
IRAM_ATTR void changed(long by) {
    g_live += by;
    if (g_live > g_peak) g_peak = g_live;
}
IRAM_ATTR long size_of(void* ptr) {
    if (ptr == nullptr) return 0;
#ifdef ESP32
    return long(heap_caps_get_allocated_size(ptr));
#else
    return long(malloc_usable_size(ptr));
#endif
}
#endif
}  // namespace

extern "C" {
IRAM_ATTR void* __wrap_malloc(size_t size) {
    void* const p = __real_malloc(size);
    if (g_counting) changed(size_of(p));
    return p;
}
IRAM_ATTR void* __wrap_calloc(size_t count, size_t size) {
    void* const p = __real_calloc(count, size);
    if (g_counting) changed(size_of(p));
    return p;
}
IRAM_ATTR void* __wrap_realloc(void* ptr, size_t size) {
    if (!g_counting) return __real_realloc(ptr, size);
    const long had = size_of(ptr);
    void* const p = __real_realloc(ptr, size);
    // (when it fails the old block stays; a size of 0 frees it)
    if (p != nullptr || size == 0) changed(size_of(p) - had);
    return p;
}
IRAM_ATTR void __wrap_free(void* ptr) {
    const long had = g_counting ? size_of(ptr) : 0;
    __real_free(ptr);
    if (g_counting && ptr != nullptr) changed(-had);
}

// what bench_ram.hpp asks, in the order it asks: how much is live, start the
// peak again, and (once the case has run) what the peak was
size_t bench_heap_live(void) { return 0; }
void bench_heap_reset_peak(void) {
    g_live = g_peak = 0;
#ifdef ESP8266
    g_free = long(ESP.getFreeHeap());
#endif
    g_counting = true;
}
size_t bench_heap_peak(void) {
    g_counting = false;
    return size_t(g_peak);
}
}
#endif  // BENCH_WRAP_MALLOC
