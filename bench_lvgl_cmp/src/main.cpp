// The device runner: embedded_bench's, cut down to the three boards here. Prints each
// result as a CSV row as it's measured. Save the monitor's log and give it to collate.py.
#ifdef ARDUINO
#include <Arduino.h>
#if defined(TEENSYDUINO)
#include <stdlib.h>
#else
#include <esp_heap_caps.h>
#include <esp_timer.h>
#endif

#define BENCH_PRINTF Serial.printf
#define BENCH_CSV_LIVE
#include "runner.hpp"
// (PlatformIO's library finder looks for these in the project's own sources)
#include <gfx.hpp>
#include <lvgl.h>

#ifndef BENCH_BUDGET_MS
#define BENCH_BUDGET_MS 500
#endif

#if defined(TEENSYDUINO)
// Teensy 4.1: the strip is in RAM1 (DTCM), and the 320x240 screen a malloc() in RAM2
// (OCRAM, cached), as in embedded_bench
extern unsigned long _ebss;  // the stack grows down to it
static const void* stack_end() { return &_ebss; }
static uint8_t g_strip[cmp::k_strip_bytes] __attribute__((aligned(32)));
static void* alloc_strip() { return g_strip; }
static void* alloc_screen(const char** where) {
    *where = "ram2";
    return malloc(cmp::k_screen_bytes);
}
void* cmp::scratch_alloc(size_t bytes) { return malloc(bytes); }
void cmp::scratch_free(void* p) { free(p); }
static const char* chip_name() { return "teensy41"; }
static unsigned cpu_mhz() { return unsigned(F_CPU_ACTUAL / 1000000u); }
// micros() is 32 bits (it wraps every 71 minutes): carry it into 64 bits
static int64_t now_us() {
    static uint32_t last = 0, high = 0;
    const uint32_t t = micros();
    if (t < last) ++high;
    last = t;
    return int64_t(uint64_t(high) << 32 | t);
}
static void pause_task() { yield(); }
#else
static const void* stack_end() { return pxTaskGetStackStart(nullptr); }
static void* internal(size_t bytes) { return heap_caps_malloc(bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); }
static void* alloc_strip() { return internal(cmp::k_strip_bytes); }
static void* alloc_screen(const char** where) {
    // PSRAM or nothing: internal RAM that size is only there on some boards
    *where = "psram";
    return heap_caps_malloc(cmp::k_screen_bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
}
// scratch memory is internal, as LVGL's pool is
void* cmp::scratch_alloc(size_t bytes) { return internal(bytes); }
void cmp::scratch_free(void* p) { heap_caps_free(p); }
static const char* chip_name() { return CONFIG_IDF_TARGET; }
static unsigned cpu_mhz() { return unsigned(getCpuFrequencyMhz()); }
static int64_t now_us() { return int64_t(esp_timer_get_time()); }
static void pause_task() { vTaskDelay(1); }
#endif

void setup() {
    Serial.begin(115200);
    delay(3000);  // time to open the monitor (and for USB CDC to enumerate)
    bench::stack_floor() = stack_end;
    void* const strip = alloc_strip();
    if (strip == nullptr) {
        Serial.printf("no %u bytes of internal RAM for the strip\n", unsigned(cmp::k_strip_bytes));
        return;
    }
    const char* where = "";
    void* const screen = alloc_screen(&where);
    if (screen == nullptr) Serial.println("no memory for a 320x240 bitmap: leaving out the screen group");
    char target[48];
    snprintf(target, sizeof(target), "%s@%uMHz%s%s", chip_name(), cpu_mhz(), screen != nullptr ? "-" : "", screen != nullptr ? where : "");
    Serial.printf("%d ms per measurement\n", BENCH_BUDGET_MS);
    cmp::run_all(strip, screen, target, [] { return now_us() * 1000; }, int64_t(BENCH_BUDGET_MS) * 1000000, [] { pause_task(); }, [](const char*, const char*, const char*, const cmp::window&) {});
    Serial.println("\ndone: save this log and pass it to collate.py");
}
void loop() { delay(1000); }
#endif
