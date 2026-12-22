// ESP32, ESP8266 and Teensy 4.x bench runner for gfx2 and gfx3. The env's include path
// decides which case list "bench_cases.hpp" is: ../bench/src (gfx2-* envs) or
// ../bench/gfx3/src (gfx3-*). Prints the table as cases run, then the CSV rows for
// ../bench/collate.py.
#include <Arduino.h>
#if defined(ESP8266) || defined(TEENSYDUINO)
#include <stdlib.h>
#else
#include <esp_heap_caps.h>
#include <esp_timer.h>
#endif

// (before gfx.hpp: gfx3's says where draws take their scratch memory from, so it's counted)
#define BENCH_PRINTF Serial.printf
#include "bench_cases.hpp"
// PlatformIO's library finder only links a library it sees #included from the
// project's own sources. bench_cases.hpp comes in through a -I path outside
// the project, so name the library header here: in each env it resolves to
// that env's library (2.x from the registry, or gfx3 via symlink).
#include <gfx.hpp>
using namespace gfx;
#ifdef ESP8266
extern "C" {
#include <cont.h>
extern cont_t* g_pcont;
}
#endif

#ifndef BENCH_BUDGET_MS
#define BENCH_BUDGET_MS 500
#endif

#ifdef ESP8266
// ESP8266: one heap of internal RAM (about 50 KB free), no PSRAM. Only the
// sram group's strip fits; the env defines BENCH_SRAM_ONLY so the rest isn't
// built. The software watchdog needs a yield() at least every ~3 s.
// where the sketch's own 4 KB stack ends, for the stack column
static const void* stack_end() { return g_pcont->stack; }
static void* alloc_internal(size_t bytes) { return malloc(bytes); }
[[maybe_unused]] static void* alloc_psram(size_t) { return nullptr; }
static void free_mem(void* p) { free(p); }
static size_t largest_internal_block() { return ESP.getMaxFreeBlockSize(); }
static const char* chip_name() { return "esp8266"; }
static unsigned cpu_mhz() { return (unsigned)ESP.getCpuFreqMHz(); }
static int64_t now_us() { return (int64_t)micros64(); }
static void pause_task() { yield(); }
#elif defined(TEENSYDUINO)
// Teensy 4.x (i.MX RT1062, Cortex-M7 with a double-precision FPU). RAM1 (DTCM,
// 512 KB) is tightly coupled and uncached; malloc() comes from RAM2 (OCRAM,
// 512 KB), behind the 32 KB data cache, which is where a display's frame
// buffer usually lives (DMAMEM). So the sram group's strip is a static buffer
// in DTCM, the fastest RAM, and the 320x240 bitmap is a malloc() in RAM2
// (the target name says "ram2"), playing PSRAM's part on the ESP32s.
// EXTMEM (the 4.1's optional PSRAM chips) isn't used.
extern unsigned long _ebss;  // the stack grows down to it
static const void* stack_end() { return &_ebss; }
static uint8_t g_dtcm_strip[32 * 1024] __attribute__((aligned(32)));
static bool g_dtcm_strip_used = false;
static void* alloc_internal(size_t bytes) {
    if (!g_dtcm_strip_used && bytes <= sizeof(g_dtcm_strip)) {
        g_dtcm_strip_used = true;
        return g_dtcm_strip;
    }
    return nullptr;  // the big bitmap goes to alloc_psram(): RAM2
}
static void* alloc_psram(size_t bytes) { return malloc(bytes); }
static void free_mem(void* p) {
    if (p == g_dtcm_strip) {
        g_dtcm_strip_used = false;
        return;
    }
    free(p);
}
static size_t largest_internal_block() { return g_dtcm_strip_used ? 0 : sizeof(g_dtcm_strip); }
#if defined(ARDUINO_TEENSY41)
static const char* chip_name() { return "teensy41"; }
#elif defined(ARDUINO_TEENSY40)
static const char* chip_name() { return "teensy40"; }
#else
static const char* chip_name() { return "teensy"; }
#endif
static unsigned cpu_mhz() { return (unsigned)(F_CPU_ACTUAL / 1000000u); }
// micros() is 32 bits (it wraps every 71 minutes): carry it into 64 bits
static int64_t now_us() {
    static uint32_t last = 0, high = 0;
    const uint32_t t = micros();
    if (t < last) ++high;
    last = t;
    return (int64_t)(((uint64_t)high << 32) | t);
}
static void pause_task() { yield(); }
#else
static const void* stack_end() { return pxTaskGetStackStart(nullptr); }
static void* alloc_internal(size_t bytes) { return heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); }
static void* alloc_psram(size_t bytes) { return heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT); }
static void free_mem(void* p) { heap_caps_free(p); }
static size_t largest_internal_block() { return heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL); }
static const char* chip_name() { return CONFIG_IDF_TARGET; }
static unsigned cpu_mhz() { return (unsigned)getCpuFrequencyMhz(); }
static int64_t now_us() { return (int64_t)esp_timer_get_time(); }
static void pause_task() { vTaskDelay(1); }
#endif

static void run() {
    bench::stack_floor() = stack_end;
    // the sram group's strip goes in internal RAM, allocated first so the big
    // bitmap can't take that memory on boards where it would fit internally
    void* sram_mem = alloc_internal(bench::sram_buffer_bytes());
    if (!sram_mem) {
        Serial.printf("no %u bytes of internal RAM for the sram strip (largest block %u): skipping that group\n",
                      (unsigned)bench::sram_buffer_bytes(), (unsigned)largest_internal_block());
    }
    bool psram = false;
    void* mem = nullptr;
#ifndef BENCH_SRAM_ONLY
    const size_t bytes = bench::buffer_bytes();
    // internal RAM first (what a real frame buffer would use), PSRAM if it won't fit
    mem = alloc_internal(bytes);
    if (!mem) {
        mem = alloc_psram(bytes);
        psram = mem != nullptr;
    }
    if (!mem) {
        Serial.printf("cannot allocate %u contiguous bytes for the 320x240 bitmap "
                      "(largest internal block %u): running the sram group only. "
                      "Use a board with PSRAM for the rest.\n",
                      (unsigned)bytes, (unsigned)largest_internal_block());
    }
#else
    Serial.println("BENCH_SRAM_ONLY: running the sram group only");
#endif
    if (!mem && !sram_mem) return;
    // the target names the chip, clock and where the big bitmap lives, so
    // results only join with runs measured the same way (the sram group's
    // strip is always in internal RAM)
    char target[48];
#ifdef TEENSYDUINO
    snprintf(target, sizeof(target), "%s@%uMHz%s", chip_name(), cpu_mhz(), psram ? "-ram2" : "");
#else
    snprintf(target, sizeof(target), "%s@%uMHz%s", chip_name(), cpu_mhz(), psram ? "-psram" : "");
#endif
    static bench::reporter rep(bench::k_lib, target);  // static: it holds every result
    Serial.printf("%d ms per measurement\n", BENCH_BUDGET_MS);
    rep.begin(bench::k_description);
    auto now_ns = [] { return now_us() * 1000; };
    auto ctx = bench::make_context(rep, now_ns, (int64_t)BENCH_BUDGET_MS * 1000000LL, [] { pause_task(); });
    bench::run_all(mem, sram_mem, ctx, [](const char*, const char*, const bench::bmp_t&) {});
    if (mem) free_mem(mem);
    if (sram_mem) free_mem(sram_mem);
    Serial.println("\n--- csv: save this log and pass it to bench/collate.py ---");
    rep.csv([](const char* line) { Serial.println(line); });
    Serial.println("--- end csv ---\ndone");
}

void setup() {
    Serial.begin(115200);
    delay(3000);  // time to open the monitor (and for USB CDC to enumerate)
    run();
}

void loop() {
    delay(1000);
}

