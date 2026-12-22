// How much stack each case takes, for both libraries' runners. No gfx dependency.
//
// The memory below the current frame is filled with a pattern, the case runs
// once, and the lowest byte that changed shows how deep it went, less what
// running nothing takes. A buffer that's never written to isn't seen, and on
// a device an interrupt that lands in the middle can add a little.
#ifndef GFX_BENCH_STACK_HPP
#define GFX_BENCH_STACK_HPP
#include <stddef.h>
#include <stdint.h>

#if defined(_MSC_VER)
#define BENCH_NOINLINE __declspec(noinline)
#else
#define BENCH_NOINLINE __attribute__((noinline))
#endif

namespace bench {
// The lowest address the stack may use. A device's runner sets this. Null on a
// desktop, where there's plenty.
inline const void* (*&stack_floor())() {
    static const void* (*f)() = nullptr;
    return f;
}
namespace stack_impl {
constexpr uint8_t k_paint = 0xC5;
#if defined(ARDUINO)
constexpr size_t k_depth = 65536;
#else
constexpr size_t k_depth = 262144;
// touches each page on the way down: Windows only grows a stack in order
BENCH_NOINLINE inline void reach() {
    volatile uint8_t pages[k_depth + 8192];
    for (size_t i = sizeof(pages); i >= 1024; i -= 1024) pages[i - 1] = 0;
}
#endif
inline uintptr_t bottom(uintptr_t base) {
    const uintptr_t low = base - k_depth;
    if (stack_floor() == nullptr) return low;
    const uintptr_t floor = uintptr_t(stack_floor()()) + 64;  // (the end can hold a guard)
    return base < k_depth || floor > low ? floor : low;
}
BENCH_NOINLINE inline void paint(uintptr_t base) {
    volatile uint8_t here = 0;
    // (a margin for this function's own frame)
    for (uintptr_t p = bottom(base), end = uintptr_t(&here) - 128; p < end; ++p) *reinterpret_cast<volatile uint8_t*>(p) = k_paint;
}
BENCH_NOINLINE inline size_t deepest(uintptr_t base) {
    uintptr_t p = bottom(base);
    while (p < base && *reinterpret_cast<volatile uint8_t*>(p) == k_paint) ++p;
    return size_t(base - p);
}
template <typename Fn>
BENCH_NOINLINE void call(Fn& fn) {
    fn();
}
template <typename Fn>
BENCH_NOINLINE size_t depth(Fn& fn) {
    volatile uint8_t here = 0;
    const uintptr_t base = uintptr_t(&here);
    paint(base);
    call(fn);
    return deepest(base);
}
struct nothing {
    void operator()() const {}
};
}  // namespace stack_impl

// the stack one call of fn takes, in bytes
template <typename Fn>
long stack_of(Fn& fn) {
#if !defined(ARDUINO)
    stack_impl::reach();
#endif
    stack_impl::nothing none;
    const size_t empty = stack_impl::depth(none), used = stack_impl::depth(fn);
    return used > empty ? long(used - empty) : 0;
}
}  // namespace bench
#endif
