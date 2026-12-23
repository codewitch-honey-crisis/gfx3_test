// The cases as Cortex-M7 code in QEMU, counting instructions: see qemu.sh. "ns" is
// instructions. It has no caches or wait states, so it isn't a board's time.
#ifdef BENCH_QEMU
#define BENCH_CSV_LIVE
#include <stdlib.h>

#include "runner.hpp"
#define TIMER ((volatile uint32_t*)0x40000000)
static int64_t now() { return int64_t(0xFFFFFFFFu - TIMER[1]) * 40; }
extern "C" {
extern uint32_t __StackTop, __bss_start__, __bss_end__;
int main();
void* __dso_handle = nullptr;
void _init() {}
void _fini() {}
void __libc_init_array();
void initialise_monitor_handles();
void reset() {
    *(volatile uint32_t*)0xE000ED88 |= 0xFu << 20;  // the FPU
    __asm__ volatile("dsb\nisb");
    for (uint32_t* p = &__bss_start__; p < &__bss_end__; ++p) *p = 0;
    initialise_monitor_handles();
    __libc_init_array();
    exit(main());
}
void fault() {
    puts("FAULT");
    abort();
}
__attribute__((section(".vectors"), used)) void* const vectors[16] = {&__StackTop, (void*)reset, (void*)fault, (void*)fault, (void*)fault, (void*)fault, (void*)fault};
extern char __heap_start__;
void* _sbrk(ptrdiff_t n) {
    static char* p = &__heap_start__;
    char* const was = p;
    p += n;
    return was;
}
}
namespace cmp {
void* scratch_alloc(size_t bytes) { return malloc(bytes); }
void scratch_free(void* p) { free(p); }
}  // namespace cmp
int main() {
    TIMER[2] = TIMER[1] = 0xFFFFFFFFu;
    TIMER[0] = 1;
    void* const strip = malloc(cmp::k_strip_bytes);
    void* const screen = malloc(cmp::k_screen_bytes);
    cmp::run_all(strip, screen, "cortex-m7-instructions", now, 1000000, [] {}, [](const char*, const char*, const char*, const cmp::window&) {});
    return 0;
}
#endif
