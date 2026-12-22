// The benches as Cortex-M7 code under QEMU, counting instructions: see run.sh.
// Whichever bench_cases.hpp the include path has is the one that's run.
#include <stdlib.h>
#include <sys/types.h>

#define BENCH_CSV_LIVE
#include "bench_cases.hpp"

// mps2-an500: a 25 MHz timer, counting down. QEMU runs with -icount shift=0, one
// instruction a nanosecond, so "ns" is instructions (in steps of 40).
#define TIMER ((volatile uint32_t*)0x40000000)
static int64_t now() {
    return int64_t(0xFFFFFFFFu - TIMER[1]) * 40;
}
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
    static const char m[] = "FAULT\n";
    register int op __asm__("r0") = 4;
    register const char* s __asm__("r1") = m;
    __asm__ volatile("bkpt 0xab" : : "r"(op), "r"(s));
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
int main() {
    TIMER[2] = 0xFFFFFFFFu;  // reload
    TIMER[1] = 0xFFFFFFFFu;
    TIMER[0] = 1;
    static char filter[64];
    if (FILE* f = fopen("filter.txt", "r")) {
        if (!fgets(filter, sizeof(filter), f)) filter[0] = 0;
        fclose(f);
        filter[strcspn(filter, "\r\n")] = 0;
    }
    void* const mem = malloc(bench::buffer_bytes());
    void* const strip = malloc(bench::sram_buffer_bytes());
    static bench::reporter rep(bench::k_lib, "cortex-m7-instructions");
    rep.begin(bench::k_description);
    auto ctx = bench::make_context(rep, now, 1000000, [] {}, filter);
    bench::run_all(mem, strip, ctx, [](const char*, const char*, const bench::bmp_t&) {});
    return 0;
}
