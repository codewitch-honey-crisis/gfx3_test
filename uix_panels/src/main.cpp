// Espmon's app (../espmon/espmon.hpp) on real panels, fed made-up packets: that uix 2 shows it
// right, how fast it goes, and how long update() keeps the CPU. See README.md.
//
// Partial mode on the SPI and I8080 panels, in buffers of a tenth of a frame and at most
// 32 KB. Direct mode on the RGB and MIPI ones, in the driver's own frame buffers.
#include <esp_heap_caps.h>
#include <esp_idf_version.h>
#include <esp_log.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <panel.h>
#include <stdio.h>
#if LCD_BUS == PANEL_BUS_RGB
#include <esp_cache.h>
#include <esp_lcd_panel_rgb.h>
// An sdkconfig.<env> that's there already is kept, whatever sdkconfig.defaults says now
#if !defined(CONFIG_SPIRAM_XIP_FROM_PSRAM) || defined(CONFIG_LCD_RGB_RESTART_IN_VSYNC)
#error This was made with old settings, and the panel will lose sync. Delete the sdkconfig.<env> files in uix_panels (not the sdkconfig.defaults ones), and build again.
#endif
#endif

// (PlatformIO's library finder looks for this one here)
#include <gfx.hpp>
#include <espmon.hpp>
#ifdef CONTROLS_DEMO
#include "controls_demo.hpp"
#endif

// (panel.h only declares it for panels that have transfer buffers)
extern "C" void* panel_lcd_handle(void);

// The panels' bytes: big endian, unless panels.h says they're little, or it's an I8080 bus
// that swaps them itself
#if (defined(LCD_DATA_ENDIAN_LITTLE) && LCD_DATA_ENDIAN_LITTLE > 0) || (defined(LCD_LITTLE_ENDIAN) && LCD_LITTLE_ENDIAN > 0) || (LCD_BUS == PANEL_BUS_I8080 && defined(LCD_SWAP_COLOR_BYTES) && LCD_SWAP_COLOR_BYTES > 0)
using px_t = gfx::rgb_pixel<16, gfx::endian::little>;
#else
using px_t = gfx::rgb_pixel<16, gfx::endian::big>;
#endif
#if LCD_BUS == PANEL_BUS_RGB || LCD_BUS == PANEL_BUS_MIPI
#define DIRECT 1
#else
#define DIRECT 0
#endif

// PSRAM for the big panels' graph, and internal RAM for everything else. That's counted
struct counted {
    uint32_t caps;
    size_t now, most;
};
static counted graph_heap = {DIRECT ? MALLOC_CAP_SPIRAM : MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT, 0, 0}, draw_heap = {MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT, 0, 0};
static gfx::allocator make_allocator(counted& heap) {
    gfx::allocator a = {};
    a.allocate = [](void* state, size_t size, size_t) {
        counted& h = *(counted*)state;
        void* const p = heap_caps_malloc(size, h.caps);
        if (p != nullptr && (h.now += size) > h.most) h.most = h.now;
        return p;
    };
    a.deallocate = [](void* state, void* p, size_t size) {
        if (p != nullptr) ((counted*)state)->now -= size;
        heap_caps_free(p);
    };
    a.state = &heap;
    a.caps = gfx::allocator_caps::heap();
    return a;
}
static gfx::allocator graph_alloc = make_allocator(graph_heap), draw_alloc = make_allocator(draw_heap);
static espmon<px_t> app(graph_alloc, draw_alloc);
static espmon<px_t>::display_type& disp = app.display();

// ---- the panel's side ----
#if DIRECT
// Set once the driver has been given a new frame buffer, until it's showing it
static volatile bool swapping = false;
static IRAM_ATTR void frame_shown() {
    if (!swapping) return;
    swapping = false;
    app.transfer_complete();
}
#if LCD_BUS == PANEL_BUS_RGB && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 4, 0)
// This, and not vsync: with bounce buffers the driver is a few of them ahead of the panel, and
// it goes to the next frame buffer when it's copied the last of this one. A buffer that it's
// given after that has to wait for the frame after, though vsync comes in between.
#define COUNT_SLIPS 1
// The driver finishes copying exactly one frame between two vsyncs. When it doesn't, its
// interrupt was late, and the picture has moved: that's a slip.
static volatile uint32_t copied = 0, vsyncs = 0, slips = 0;
static volatile uint32_t copied_before = 0;
static IRAM_ATTR bool on_frame(esp_lcd_panel_handle_t, const esp_lcd_rgb_panel_event_data_t*, void*) {
    copied = copied + 1;
    frame_shown();
    return false;
}
static IRAM_ATTR bool on_vsync(esp_lcd_panel_handle_t, const esp_lcd_rgb_panel_event_data_t*, void*) {
    const uint32_t c = copied;
    if (c - copied_before != 1) slips = slips + 1;
    copied_before = c;
    vsyncs = vsyncs + 1;
    return false;
}
#else
// (MIPI: this comes from the driver as it goes to the next frame buffer, so it's exact.
// RGB, before ESP-IDF 5.4: it's vsync, and it's not)
extern "C" IRAM_ATTR void panel_lcd_on_vsync() { frame_shown(); }
#endif
extern "C" IRAM_ATTR void panel_lcd_flush_complete(void) {}
#else
extern "C" IRAM_ATTR void panel_lcd_flush_complete(void) { app.transfer_complete(); }
#endif

#if LCD_BUS == PANEL_BUS_RGB
// Interrupts are off while a piece of the cache is written back, and the panel's can't wait long.
// So it's a few rows at a time.
static void write_back(void* fb, int y1, int y2) {
    for (int y = y1; y <= y2; y += 4) {
        const int rows = y2 - y + 1 < 4 ? y2 - y + 1 : 4;
        (void)esp_cache_msync((uint8_t*)fb + size_t(y) * LCD_WIDTH * 2u, size_t(rows) * LCD_WIDTH * 2u, ESP_CACHE_MSYNC_FLAG_DIR_C2M | ESP_CACHE_MSYNC_FLAG_UNALIGNED);
    }
}
// Changes to another frame buffer. ESP-IDF 6's driver writes back all of the area it's given, in
// one go, so it's given one row
static void show(void* fb) { panel_lcd_flush(0, 0, LCD_WIDTH - 1, 0, fb); }
#endif

static int64_t flush_us = 0;
static void flush(const uix::flush_info& info, void*) {
    const int64_t t = esp_timer_get_time();
    // (a driver that has to write back the cache does it for the area it's given)
    const uix::rect16& r = DIRECT ? info.drawn : info.bounds;
#if LCD_BUS == PANEL_BUS_RGB
    write_back(info.data, r.y1, r.y2);
    show(info.data);
#else
    panel_lcd_flush(r.x1, r.y1, r.x2, r.y2, info.data);
#endif
#if DIRECT
    swapping = true;
#endif
    flush_us += esp_timer_get_time() - t;
}

// ---- touch ----
static bool tapped = false;
#ifdef TOUCH_BUS
static void read_touch(uix::pointer_data& data, void*) {
    uint16_t x[UIX_CONTACTS], y[UIX_CONTACTS], strength[UIX_CONTACTS];
    size_t count = UIX_CONTACTS;
    panel_touch_update();
    panel_touch_read(&count, x, y, strength);
    for (size_t i = 0; i < count; ++i) data.add(int16_t(x[i]), int16_t(y[i]));
}
static uix::pointer_input touch(read_touch);
static bool touched(const uix::event& e, uix::control_base&, void*) {
    static const char* const types[] = {"press", "move", "release", "cancel", "click", "value_changed"};
    static const char* const parts[] = {"nothing", "the top label", "value 1", "bar 1", "value 2", "bar 2", "the bottom label", "value 3", "bar 3", "value 4", "bar 4", "the graph"};
    if (e.type == uix::event_type::move) return true;  // (there'd be a lot of them)
    printf("(%s, contact %u, at %d,%d, on %s)\n", types[int(e.type)], unsigned(e.contact), e.location.x, e.location.y, parts[int(app.hit_test(e.location)) + 1]);
    if (e.type == uix::event_type::click) tapped = true;
    return true;
}
#endif

// ---- the PC's side: what Espmon would be sent ----
static void send_screen(int index) {
    static const struct {
        const char *top, *bottom, *units[4];
    } screens[] = {{"CPU", "GPU", {"%", "\xC2\xB0""C", "%", "\xC2\xB0""C"}}, {"CPU", "Disk", {"GHz", "\xC2\xB0""C", "MB/s", "%"}}};
    static const uint8_t colors[4][3] = {{0, 128, 0}, {255, 165, 0}, {255, 255, 255}, {128, 0, 128}};
    response_t r = {};
    r.screen.header.index = int8_t(index);
    r.screen.header.flags = 0x0A;  // the second and the fourth are gradients
    response_screen_entry_t* const parts[2] = {&r.screen.top, &r.screen.bottom};
    for (int i = 0; i < 2; ++i) {
        snprintf(parts[i]->label, sizeof(parts[i]->label), "%s", i ? screens[index].bottom : screens[index].top);
        parts[i]->color = {255, 160, 200, 255};
        response_screen_value_entry_t* const values[2] = {&parts[i]->value1, &parts[i]->value2};
        for (int k = 0; k < 2; ++k) {
            const uint8_t* const c = colors[i * 2 + k];
            values[k]->color = {255, c[0], c[1], c[2]};
            snprintf(values[k]->suffix, sizeof(values[k]->suffix), "%s", screens[index].units[i * 2 + k]);
        }
    }
    app.accept_packet(CMD_SCREEN, r, false);
}
// four values that wander
static void packet() {
    static uint32_t seed = 12345;
    static float values[4] = {25, 45, 60, 80};
    response_t r = {};
    response_value_t* const to[4] = {&r.data.top.value1, &r.data.top.value2, &r.data.bottom.value1, &r.data.bottom.value2};
    for (int i = 0; i < 4; ++i) {
        seed = seed * 1103515245u + 12345u;
        float v = values[i] + float(int((seed >> 16) % 1601) - 800) / 100.f;
        values[i] = v = v < 0.f ? 0.f : v > 100.f ? 100.f : v;
        *to[i] = {v, v / 100.f};
    }
    app.accept_packet(CMD_DATA, r, false);
}

#ifdef COUNT_SLIPS
// ---- the panel by itself, without uix or gfx ----
static void bars(void* fb) {
    static const uint16_t colors[8] = {0xFFFF, 0xFFE0, 0x07FF, 0x07E0, 0xF81F, 0xF800, 0x001F, 0x0000};
    uint16_t* p = (uint16_t*)fb;
    for (int y = 0; y < LCD_HEIGHT; ++y) {
        for (int x = 0; x < LCD_WIDTH; ++x) {
            const bool edge = x == 0 || y == 0 || x == LCD_WIDTH - 1 || y == LCD_HEIGHT - 1 || y == LCD_HEIGHT / 2;
            const uint16_t c = edge ? 0xFFFF : colors[x * 8 / LCD_WIDTH];
            *p++ = px_t::byte_order == gfx::endian::big ? uint16_t((c >> 8) | (c << 8)) : c;
        }
    }
}
struct probe_job {
    const char* name;
    bool swap, draw, driver_writes_back;
    int core;
    volatile bool done;
};
static void probe_task(void* arg) {
    probe_job& job = *(probe_job*)arg;
    const uint32_t v0 = vsyncs, s0 = slips;
    const int64_t end = esp_timer_get_time() + 5000000;
    int which = 0;
    while (esp_timer_get_time() < end) {
        if (!job.swap) {
            vTaskDelay(10);
            continue;
        }
        which ^= 1;
        void* const fb = panel_lcd_framebuffer(which);
        if (job.draw) {
            bars(fb);
            write_back(fb, 0, LCD_HEIGHT - 1);
        }
        const uint32_t before = copied;
        if (job.driver_writes_back) panel_lcd_flush(0, 0, LCD_WIDTH - 1, LCD_HEIGHT - 1, fb);
        else show(fb);
        for (int i = 0; copied == before && i < 200; ++i) vTaskDelay(1);
    }
    printf("| %s | %u | %u |\n", job.name, unsigned(vsyncs - v0), unsigned(slips - s0));
    job.done = true;
    vTaskDelete(nullptr);
}
// The same picture all through: whatever moves on the panel shouldn't
static void probe() {
    const int here = xPortGetCoreID();
    printf("\nPSRAM at %d MHz, pixel clock %d Hz, %dx%d, bounce buffers of %d rows, core %d\n", int(CONFIG_SPIRAM_SPEED), int(LCD_CLOCK_HZ), LCD_HRES, LCD_VRES, int(LCD_VRES / LCD_DIVISOR), here);
    for (int i = 0; i < 2; ++i) {
        bars(panel_lcd_framebuffer(i));
        write_back(panel_lcd_framebuffer(i), 0, LCD_HEIGHT - 1);
    }
    vTaskDelay(pdMS_TO_TICKS(200));
    printf("\n**The panel by itself: colored bars that should never move, 5 seconds each**\n\n| | frames | slips |\n|---|---:|---:|\n");
    static probe_job jobs[] = {
        {"1. nothing happens", false, false, false, here, false},
        {"2. changing frame buffers", true, false, false, here, false},
        {"3. changing, and the driver writes back all of it", true, false, true, here, false},
        {"4. drawing on this core, and changing", true, true, false, here, false},
        {"5. drawing on the other core, and changing", true, true, false, 1 - here, false},
    };
    for (probe_job& job : jobs) {
        printf("(%s)\n", job.name);
        if (xTaskCreatePinnedToCore(probe_task, "probe", 4096, &job, 5, nullptr, job.core) != pdPASS) continue;
        while (!job.done) vTaskDelay(10);
    }
    // uix takes it that buffer 0 is what's showing
    const uint32_t before = copied;
    show(panel_lcd_framebuffer(0));
    for (int i = 0; copied == before && i < 200; ++i) vTaskDelay(1);
}
#endif

// ---- the tests ----
static void give_way() {
    // (the idle task has to run now and then, for the watchdog)
    static int64_t last = 0;
    const int64_t t = esp_timer_get_time();
    if (t - last > 500000) {
        vTaskDelay(1);
        last = t;
    }
}
// waits until the panel has everything. (An application needn't: this is for changing buffers)
static bool settle() {
    const int64_t end = esp_timer_get_time() + 3000000;
    while (disp.dirty() || disp.flushing()) {
        (void)disp.update();
        if (esp_timer_get_time() > end) {
            printf("  the panel never finished: is flush_complete() called?\n");
            return false;
        }
        vTaskDelay(1);
    }
    return true;
}
// rate: packets a second, or 0 for as fast as it goes
static void run(const char* name, bool full, int rate, bool whole = false) {
    if (!settle()) return;
    int64_t working = 0, longest = 0;
    int frames = 0, calls = 0;
    flush_us = 0;
#ifdef COUNT_SLIPS
    const uint32_t slips_before = slips;
#endif
    const int64_t start = esp_timer_get_time(), end = start + 4000000;
    int64_t next = start;
    for (int64_t now = start; now < end; now = esp_timer_get_time()) {
        if (tapped) {
            // the other screen, as Espmon does
            tapped = false;
            send_screen(1 - app.screen_index());
        }
        const bool due = rate == 0 ? !disp.dirty() : now >= next;
        if (due) {
            if (whole) app.invalidate();
            packet();
            ++frames;
            working += esp_timer_get_time() - now;
            if (rate != 0) next += 1000000 / rate;
        }
        if (disp.state() == uix::update_state::busy) {
            const int64_t t = esp_timer_get_time();
            (void)disp.update(full);
            const int64_t took = esp_timer_get_time() - t;
            working += took;
            if (took > longest) longest = took;
            ++calls;
        } else if (rate != 0) {
            (void)disp.update(full);  // (there's nothing to draw, but there's touch)
            vTaskDelay(1);
        } else {
            (void)disp.update(full);  // (it may have finished: this looks, and doesn't wait)
        }
        give_way();
    }
    const int64_t took = esp_timer_get_time() - start;
    printf("| %s | %.1f | %.2f ms | %.2f ms | %.2f ms | %d%% |\n", name, double(frames) * 1e6 / double(took), double(working) / 1e3 / (frames ? frames : 1), double(flush_us) / 1e3 / (frames ? frames : 1),
           double(longest) / 1e3, int(working * 100 / took));
#ifdef COUNT_SLIPS
    if (slips != slips_before) printf("(the panel slipped %u times in that one)\n", unsigned(slips - slips_before));
#endif
    (void)calls;
}
static void heading(const char* what) {
    printf("\n**%s**\n\n| | frames a second | CPU a frame | of that, in the driver's flush | longest update() | CPU busy |\n|---|---:|---:|---:|---:|---:|\n", what);
}

static void test_task(void*) {
    printf("\n## uix 2 on %dx%d, %s, %s endian\n\nESP-IDF %s, internal RAM free %u (biggest block %u), PSRAM free %u\n", LCD_WIDTH, LCD_HEIGHT, DIRECT ? "direct" : "partial", px_t::byte_order == gfx::endian::little ? "little" : "big", esp_get_idf_version(),
           unsigned(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)), unsigned(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)), unsigned(heap_caps_get_free_size(MALLOC_CAP_SPIRAM)));
    if (app.dimensions({LCD_WIDTH, LCD_HEIGHT}) != uix::uix_result::success) printf("the app wouldn't take the size\n");
    app.initialize();

#ifdef COUNT_SLIPS
    esp_lcd_rgb_panel_event_callbacks_t cbs = {};
    cbs.on_frame_buf_complete = on_frame;
    cbs.on_vsync = on_vsync;
    ESP_ERROR_CHECK(esp_lcd_rgb_panel_register_event_callbacks((esp_lcd_panel_handle_t)panel_lcd_handle(), &cbs, nullptr));
    probe();
#endif

    app.set_flush_callback(flush);
#ifdef TOUCH_BUS
    touch.release_delay(30);  // (an FT6x36 loses sight of a finger now and then)
    app.on_event_callback(touched);
    disp.add(touch);
#endif
#if DIRECT
    const size_t bytes = size_t(LCD_WIDTH) * LCD_HEIGHT * 2u;
#ifdef LCD_FRAMEBUFFER_COUNT
    static_assert(LCD_FRAMEBUFFER_COUNT >= 2, "swapping takes two frame buffers");
#endif
    // the panel starts out showing buffer 0, so that one's drawn in last
    void* const third = panel_lcd_framebuffer(2);
    const uix::uix_result set = third != nullptr ? disp.buffers(uix::update_mode::direct, bytes, panel_lcd_framebuffer(1), third, panel_lcd_framebuffer(0))
                                                 : disp.buffers(uix::update_mode::direct, bytes, panel_lcd_framebuffer(1), panel_lcd_framebuffer(0));
#else
    // (panels.h can give more than this, but this is what there should be a need for)
    size_t bytes = size_t(LCD_WIDTH) * LCD_HEIGHT * 2u / 10u;
    if (bytes > 32768) bytes = 32768;
    if (bytes > LCD_TRANSFER_SIZE) bytes = LCD_TRANSFER_SIZE;
    const uix::uix_result set = disp.buffers(uix::update_mode::partial, bytes, panel_lcd_transfer_buffer(), panel_lcd_transfer_buffer2());
#endif
    if (set != uix::uix_result::success) {
        printf("the display wouldn't take the buffers: %d\n", int(set));
        vTaskDelete(nullptr);
    }
    printf("%u buffers of %u bytes\n", unsigned(disp.buffer_count()), unsigned(bytes));
#ifdef CONTROLS_DEMO
    {
        static controls_demo<px_t> demo(disp, graph_alloc, draw_alloc);
        printf("every control. Touch them\n");
        int64_t next = 0, said = 0, longest = 0;
        for (;;) {
            const int64_t t = esp_timer_get_time();
            if (t >= next) {
                demo.sample();
                next = t + 50000;
            }
            (void)disp.update();
            const int64_t took = esp_timer_get_time() - t;
            if (took > longest) longest = took;
            if (t - said > 5000000) {
                printf("longest update() %.1f ms, the heap has %u, the pictures %u, internal RAM free %u, stack left %u\n", double(longest) / 1e3, unsigned(draw_heap.now), unsigned(graph_heap.now),
                       unsigned(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)), unsigned(uxTaskGetStackHighWaterMark(nullptr)));
                said = t;
                longest = 0;
            }
            vTaskDelay(1);
        }
    }
#endif
    if (settle()) vTaskDelay(pdMS_TO_TICKS(2000));  // [ disconnected ]
    // From the least work to the most, so that it's clear what a panel can't stand
    for (int round = 0;; ++round) {
        send_screen(round & 1);
        for (int i = 0; round == 0 && i < 101; ++i) packet();
        printf("\n(Nothing moves for 5 seconds)\n");
        if (settle()) {
            const int64_t end = esp_timer_get_time() + 5000000;
            while (esp_timer_get_time() < end && !tapped) {
                (void)disp.update();
                vTaskDelay(1);
            }
        }
        heading("10 packets a second, as Espmon does");
        run("update()", true, 10);
        run("update(false)", false, 10);
        heading("As fast as it goes");
        run("a data packet, update()", true, 0);
        run("a data packet, update(false)", false, 0);
        run("the whole screen, update()", true, 0, true);
        run("the whole screen, update(false)", false, 0, true);
#if !DIRECT
        if (settle()) {
            // one buffer: nothing's drawn while it's sent
            (void)disp.buffers(uix::update_mode::partial, bytes, panel_lcd_transfer_buffer());
            run("a data packet, 1 buffer", true, 0);
            if (settle()) (void)disp.buffers(uix::update_mode::partial, bytes, panel_lcd_transfer_buffer(), panel_lcd_transfer_buffer2());
        }
#endif
        printf("\nheap the draws and caches hold: %u, and at most %u, and the graph %u. Internal RAM free: %u, least ever %u. Stack left: %u\n", unsigned(draw_heap.now), unsigned(draw_heap.most), unsigned(app.graph_bytes()),
               unsigned(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)), unsigned(heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL)), unsigned(uxTaskGetStackHighWaterMark(nullptr)));
    }
}

extern "C" void app_main() {
    // power first: a Core2's display has none until this is done
#ifdef POWER
    panel_power_init();
#endif
#ifdef EXPANDER_BUS
    panel_expander_init();
#endif
    panel_lcd_init();
#ifdef TOUCH_BUS
    panel_touch_init();
#endif
#ifdef LCD_BCKL_PWM
    panel_lcd_backlight(192);
#endif
    // On the core that the panel's interrupt is on, which is the one that made it: this one. An RGB
    // panel's bounce buffers are filled by an interrupt that copies from PSRAM. Drawing in PSRAM
    // on the other core slows it down until it's late, and then the picture jumps about. On this
    // core, drawing stops while it copies.
    xTaskCreatePinnedToCore(test_task, "uix", 12288, nullptr, 5, nullptr, xPortGetCoreID());
}
