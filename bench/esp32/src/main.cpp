// ESP32 bench runner for gfx2 and gfx3. The env's include path decides which
// case list "bench_cases.hpp" is: ../src (gfx2-* envs) or ../gfx3/src (gfx3-*).
// Prints the table as cases run, then the CSV rows for ../collate.py.
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>

// PlatformIO's library finder only links a library it sees #included from the
// project's own sources. bench_cases.hpp comes in through a -I path outside
// the project, so name the library header here: in each env it resolves to
// that env's library (2.x from the registry, or gfx3 via symlink).
#include <gfx.hpp>

#define BENCH_PRINTF Serial.printf
#include "bench_cases.hpp"

#ifndef BENCH_BUDGET_MS
#define BENCH_BUDGET_MS 500
#endif

static void run() {
    // the sram group's strip goes in internal RAM, allocated first so the big
    // bitmap can't take that memory on boards where it would fit internally
    void* sram_mem = heap_caps_malloc(bench::sram_buffer_bytes(), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!sram_mem) Serial.printf("no %u bytes of internal RAM for the sram strip: skipping that group\n", (unsigned)bench::sram_buffer_bytes());
    const size_t bytes = bench::buffer_bytes();
    // internal RAM first (what a real frame buffer would use), PSRAM if it won't fit
    bool psram = false;
    void* mem = heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!mem) {
        mem = heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        psram = mem != nullptr;
    }
    if (!mem) {
        Serial.printf("cannot allocate %u contiguous bytes for the 320x240 bitmap "
                      "(largest internal block %u): running the sram group only. "
                      "Use a board with PSRAM for the rest.\n",
                      (unsigned)bytes, (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
        if (!sram_mem) return;
    }
    // the target names the chip, clock and where the big bitmap lives, so
    // results only join with runs measured the same way (the sram group's
    // strip is always in internal RAM)
    char target[48];
    snprintf(target, sizeof(target), "%s@%uMHz%s", CONFIG_IDF_TARGET, (unsigned)getCpuFrequencyMhz(), psram ? "-psram" : "");
    static bench::reporter rep(bench::k_lib, target);  // static: it holds every result
    Serial.printf("%d ms per measurement\n", BENCH_BUDGET_MS);
    rep.begin(bench::k_description);
    auto now_ns = [] { return (int64_t)esp_timer_get_time() * 1000; };
    auto ctx = bench::make_context(rep, now_ns, (int64_t)BENCH_BUDGET_MS * 1000000LL, [] { vTaskDelay(1); });
    bench::run_all(mem, sram_mem, ctx, [](const char*, const char*, const bench::bmp_t&) {});
    if (mem) heap_caps_free(mem);
    if (sram_mem) heap_caps_free(sram_mem);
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
