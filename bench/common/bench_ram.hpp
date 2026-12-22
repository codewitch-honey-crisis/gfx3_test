// How much RAM each case takes, for both libraries' runners. No gfx dependency.
//
// Before a case is timed, everything that keeps memory between draws (a draw
// cache, a glyph cache, 2.x's canvas) gives it back, the case runs once, and
// the most heap it had at any moment is its figure. So a cached case counts
// its cache, at the size that case needs, and the timing isn't touched.
//
// It counts what goes through ram_source(): a stats_allocator for gfx3, a
// counting malloc() for gfx 2.x (bench_malloc.h on the desktop, and
// embedded_bench/src/heap_count.cpp on devices). Stack is a figure of its own
// (bench_stack.hpp), so 0 means "stack only".
#ifndef GFX_BENCH_RAM_HPP
#define GFX_BENCH_RAM_HPP
#include <stddef.h>

namespace bench {
// where the counts come from. No functions: nothing is counted
struct ram_counter {
    size_t (*live)();      // bytes in use
    size_t (*peak)();      // the most live() has been since reset_peak()
    void (*reset_peak)();  // starts peak() over from live()
};
inline ram_counter& ram_source() {
    static ram_counter c = {nullptr, nullptr, nullptr};
    return c;
}

// something that keeps memory between draws, while it's in scope
class ram_keeper {
    ram_keeper* m_next;
    static ram_keeper*& first() {
        static ram_keeper* f = nullptr;
        return f;
    }

   protected:
    ram_keeper() : m_next(first()) { first() = this; }
    ~ram_keeper() {
        ram_keeper** p = &first();
        while (*p != this) p = &(*p)->m_next;
        *p = m_next;
    }
    virtual void release() = 0;
    virtual void prepare() {}

   public:
    ram_keeper(const ram_keeper&) = delete;
    ram_keeper& operator=(const ram_keeper&) = delete;
    static void release_all() {
        for (ram_keeper* k = first(); k != nullptr; k = k->m_next) k->release();
    }
    static void prepare_all() {
        for (ram_keeper* k = first(); k != nullptr; k = k->m_next) k->prepare();
    }
};
// one made of a function that gives the memory back, and one that sets up again
struct ram_nothing {
    void operator()() const {}
};
template <typename Release, typename Prepare = ram_nothing>
class ram_kept final : ram_keeper {
    Release m_release;
    Prepare m_prepare;
    void release() override { m_release(); }
    void prepare() override { m_prepare(); }

   public:
    explicit ram_kept(Release release, Prepare prepare = Prepare()) : m_release(release), m_prepare(prepare) {}
};

// the most heap one call of fn takes, in bytes; -1 when nothing is counting
template <typename Fn>
long ram_of(Fn& fn) {
    const ram_counter& c = ram_source();
    if (c.live == nullptr) return -1;
    ram_keeper::release_all();
    const size_t before = c.live();
    c.reset_peak();
    ram_keeper::prepare_all();
    fn();
    return (long)(c.peak() - before);
}
}  // namespace bench
#endif
