// ESP32 runner for the shared bench cases (../src/bench_cases.hpp).
// Prints the same table as the desktop build over the serial monitor.
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>

#define BENCH_PRINTF Serial.printf
#include "bench_cases.hpp"

using namespace gfx;
using namespace bench;

#ifndef BENCH_BUDGET_MS
#define BENCH_BUDGET_MS 500
#endif

static void run() {
    init_geometry();
    const size_t bytes = bmp_t::sizeof_buffer(k_dim);
    // internal RAM first (what a real frame buffer would use), PSRAM if it won't fit
    const char* where = "internal RAM";
    void* mem = heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    if (!mem) {
        mem = heap_caps_malloc(bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        where = "PSRAM";
    }
    if (!mem) {
        Serial.printf("cannot allocate %u contiguous bytes for the 320x240 bitmap "
                      "(largest internal block %u). Use a board with PSRAM.\n",
                      (unsigned)bytes, (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));
        return;
    }
    bmp_t bmp(k_dim, mem);
    canvas cvs(k_dim);
    if (gfx_result::success != cvs.initialize() || gfx_result::success != draw::canvas(bmp, cvs)) {
        Serial.println("canvas init failed");
        return;
    }
    Serial.printf("target: %s, %u MHz, bitmap in %s, %d ms per measurement\n",
                  CONFIG_IDF_TARGET, (unsigned)getCpuFrequencyMhz(), where, BENCH_BUDGET_MS);
    auto now_ns = [] { return (int64_t)esp_timer_get_time() * 1000; };
    run_all(bmp, cvs, now_ns, (int64_t)BENCH_BUDGET_MS * 1000000LL,
            [] { vTaskDelay(1); }, [](const bench_case&) {});
    Serial.println("\ndone");
    heap_caps_free(mem);
}

void setup() {
    Serial.begin(115200);
    delay(3000);  // time to open the monitor (and for USB CDC to enumerate)
    run();
}

void loop() {
    delay(1000);
}
