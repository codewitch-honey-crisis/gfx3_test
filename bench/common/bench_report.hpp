// Shared by every bench runner (gfx2 and gfx3, desktop and ESP32). No gfx
// dependency, so both libraries can use it without their namespaces meeting.
//
// Output is collatable: besides the readable table printed as cases run,
// csv() emits one line per result:
//
//   bench,<lib>,<target>,<group>,<case>,<variant>,<ns_per_call>,<calls>,<ram>,<stack>
//
// ram is the most heap one call takes, in bytes (see bench_ram.hpp), empty
// where it isn't counted. stack is the most stack it takes (bench_stack.hpp).
//
// Every line starts with "bench," so collate.py can pull them out of a CSV
// file or straight out of a serial monitor log. Rows from different libraries
// on the same target join on (group, case, variant). Names never contain
// commas.
//
// With BENCH_CSV_LIVE defined (the devices), each result is printed as its CSV
// line and nothing else: none are kept, so there's nothing to print at the end.
#ifndef GFX_BENCH_REPORT_HPP
#define GFX_BENCH_REPORT_HPP
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "bench_ram.hpp"
#include "bench_stack.hpp"

// the device build routes output to its serial port
#ifndef BENCH_PRINTF
#define BENCH_PRINTF printf
#endif

namespace bench {
// most results one run keeps (static storage, not stack). Small-RAM boards
// lower it with -DBENCH_MAX_RESULTS=n; later results still print, but the CSV
// leaves them out, and says so.
#ifdef BENCH_CSV_LIVE
#undef BENCH_MAX_RESULTS
#define BENCH_MAX_RESULTS 1
#endif
#ifndef BENCH_MAX_RESULTS
#define BENCH_MAX_RESULTS 320
#endif
static constexpr size_t k_max_results = BENCH_MAX_RESULTS;

struct result {
    const char* group;
    const char* name;
    const char* variant;
    double ns;
    long calls;
    long ram;    // bytes, -1: not counted
    long stack;  // the same
};

class reporter final {
    const char* m_lib;
    char m_target[64];
    result m_rows[k_max_results];
    size_t m_count, m_lost;
    static constexpr const char* k_header = "bench,lib,target,group,case,variant,ns_per_call,calls,ram,stack";

    // a result as a line of CSV
    void format(const result& r, char* buf, size_t size) const {
        snprintf(buf, size, "bench,%s,%s,%s,%s,%s,%.1f,%ld,", m_lib, m_target, r.group, r.name, r.variant, r.ns, r.calls);
        size_t n = strlen(buf);
        if (r.ram >= 0) snprintf(buf + n, size - n, "%ld", r.ram);
        n = strlen(buf);
        if (r.stack >= 0) snprintf(buf + n, size - n, ",%ld", r.stack);
        else snprintf(buf + n, size - n, ",");
    }

   public:
    reporter(const char* lib, const char* target) : m_lib(lib), m_target(), m_rows(), m_count(0), m_lost(0) {
        snprintf(m_target, sizeof(m_target), "%s", target);
    }
    const char* lib() const { return m_lib; }
    const char* target() const { return m_target; }
    void begin(const char* description) const {
        BENCH_PRINTF("%s on %s: %s\nns per call, lower is better\n\n", m_lib, m_target, description);
#ifdef BENCH_CSV_LIVE
        BENCH_PRINTF("%s\n", k_header);
#else
        BENCH_PRINTF("%-6s %-38s %-9s %12s %9s %9s %7s\n", "group", "case", "variant", "ns", "calls", "ram", "stack");
#endif
    }
    void add(const char* group, const char* name, const char* variant, double ns, long calls, long ram = -1, long stack = -1) {
#ifdef BENCH_CSV_LIVE
        char buf[200];
        format(result{group, name, variant, ns, calls, ram, stack}, buf, sizeof(buf));
        BENCH_PRINTF("%s\n", buf);
#else
        char mem[24] = "-", deep[24] = "-";
        if (ram >= 0) snprintf(mem, sizeof(mem), "%ld", ram);
        if (stack >= 0) snprintf(deep, sizeof(deep), "%ld", stack);
        BENCH_PRINTF("%-6s %-38s %-9s %12.0f %9ld %9s %7s\n", group, name, variant, ns, calls, mem, deep);
        if (m_count < k_max_results) m_rows[m_count++] = result{group, name, variant, ns, calls, ram, stack};
        else ++m_lost;
#endif
    }
    // calls line(text) once for the header and once per result. Each text
    // has no newline.
    template <typename Line>
    void csv(Line line) const {
        char buf[200];
        line(k_header);
        for (size_t i = 0; i < m_count; ++i) {
            format(m_rows[i], buf, sizeof(buf));
            line(buf);
        }
        if (m_lost != 0) BENCH_PRINTF("%u results didn't fit and aren't in the CSV: raise BENCH_MAX_RESULTS\n", (unsigned)m_lost);
    }
};

// Times fn: one warm-up call, then `rounds` rounds that each repeat fn in
// doubling batches until budget_ns / rounds has passed (and at least 3
// calls). Returns the best round's ns per call: anything that interrupts a
// round (the OS, other load, an ISR) only adds time, so the fastest round is
// the steadiest figure. NowNs returns a monotonic time in nanoseconds.
// *out_calls gets the total number of calls.
template <typename NowNs, typename Fn>
double time_ns_per_call(NowNs now_ns, int64_t budget_ns, Fn fn, long* out_calls = nullptr, int rounds = 5) {
    fn();
    const int64_t round_ns = budget_ns / rounds;
    double best = 0;
    long total = 0;
    for (int r = 0; r < rounds; ++r) {
        long calls = 0, batch = 1;
        const int64_t t0 = now_ns();
        int64_t t1 = t0;
        while (calls < 3 || (t1 - t0) < round_ns) {
            for (long i = 0; i < batch; ++i) fn();
            calls += batch;
            if (batch < 4096) batch *= 2;
            t1 = now_ns();
        }
        const double ns = (double)(t1 - t0) / (double)calls;
        if (r == 0 || ns < best) best = ns;
        total += calls;
    }
    if (out_calls) *out_calls = total;
    return best;
}

// What a case list needs to time things: the reporter, a clock, the budget,
// and a hook to yield between measurements (a device's scheduler; a no-op on
// desktop).
template <typename NowNs, typename Idle>
struct context {
    reporter& rep;
    NowNs now_ns;
    int64_t budget_ns;
    Idle idle;
    // when set, only cases whose group or name contains this text run
    const char* filter;
    // true when the filter leaves this case out
    bool skips(const char* group, const char* name) const { return filter && *filter && !strstr(name, filter) && !strstr(group, filter); }
    template <typename Fn>
    void run(const char* group, const char* name, const char* variant, Fn fn) {
        if (skips(group, name)) return;
        long stack = -1;
        auto once = [&] { stack = stack_of(fn); };
        const long ram = ram_of(once);
        if (stack < 0) once();  // (nothing counts the heap)
        long calls = 0;
        const double ns = time_ns_per_call(now_ns, budget_ns, fn, &calls);
        rep.add(group, name, variant, ns, calls, ram, stack);
        idle();
    }
};
template <typename NowNs, typename Idle>
context<NowNs, Idle> make_context(reporter& rep, NowNs now_ns, int64_t budget_ns, Idle idle, const char* filter = nullptr) {
    return context<NowNs, Idle>{rep, now_ns, budget_ns, idle, filter};
}

// keeps results of pure computations alive under the optimizer
inline volatile uint32_t& sink() {
    static volatile uint32_t s = 0;
    return s;
}
}  // namespace bench
#endif
