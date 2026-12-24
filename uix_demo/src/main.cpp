// Every control in uix 2, on one long page. Scroll it with a finger. Left alone for 6 seconds, it scrolls by
// itself, for boards with no touch panel. The page is in controls_demo.hpp: this is only the board.
#include <esp_heap_caps.h>
#include <esp_idf_version.h>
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
#error This was made with old settings, and the panel will lose sync. Delete the sdkconfig.<env> files in uix_demo (not the sdkconfig.defaults ones), and build again.
#endif
#endif
// (PlatformIO's library finder looks for this one here)
#include <gfx.hpp>
#include <uix.hpp>

#include "controls_demo.hpp"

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

static uix::display<px_t> disp({LCD_WIDTH, LCD_HEIGHT});

// what's kept of the graph and the picture: PSRAM, with the big panels
static gfx::allocator make_big() {
    gfx::allocator a = {};
    a.allocate = [](void*, size_t size, size_t) { return heap_caps_malloc(size, DIRECT ? MALLOC_CAP_SPIRAM : MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); };
    a.deallocate = [](void*, void* p, size_t) { heap_caps_free(p); };
    a.caps = gfx::allocator_caps::heap();
    return a;
}
static gfx::allocator big = make_big();

// ---- the panel ----
#if DIRECT
// Set once the driver has been given a new frame buffer, until it's showing it
static volatile bool swapping = false;
static IRAM_ATTR void frame_shown() {
    if (!swapping) return;
    swapping = false;
    disp.flush_complete();
}
#if LCD_BUS == PANEL_BUS_RGB && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 4, 0)
static IRAM_ATTR bool on_frame(esp_lcd_panel_handle_t, const esp_lcd_rgb_panel_event_data_t*, void*) {
    frame_shown();
    return false;
}
#else
extern "C" IRAM_ATTR void panel_lcd_on_vsync() { frame_shown(); }
#endif
extern "C" IRAM_ATTR void panel_lcd_flush_complete(void) {}
#else
extern "C" IRAM_ATTR void panel_lcd_flush_complete(void) { disp.flush_complete(); }
#endif

static int frames = 0;
static void flush(const uix::flush_info& info, void*) {
    if (info.last) ++frames;
#if LCD_BUS == PANEL_BUS_RGB
    // Interrupts are off while a piece of the cache is written back, and the panel's can't wait
    // long. So it's a few rows at a time, and the driver, which would do all it's given at once, gets one row
    for (int y = info.drawn.y1; y <= info.drawn.y2; y += 4) {
        const int rows = info.drawn.y2 - y + 1 < 4 ? info.drawn.y2 - y + 1 : 4;
        (void)esp_cache_msync((uint8_t*)info.data + size_t(y) * LCD_WIDTH * 2u, size_t(rows) * LCD_WIDTH * 2u, ESP_CACHE_MSYNC_FLAG_DIR_C2M | ESP_CACHE_MSYNC_FLAG_UNALIGNED);
    }
    panel_lcd_flush(0, 0, LCD_WIDTH - 1, 0, info.data);
#else
    const uix::rect16& r = DIRECT ? info.drawn : info.bounds;
    panel_lcd_flush(r.x1, r.y1, r.x2, r.y2, info.data);
#endif
#if DIRECT
    swapping = true;
#endif
}

// ---- touch ----
#ifdef TOUCH_BUS
static void read_touch(uix::pointer_data& data, void*) {
    uint16_t x[UIX_CONTACTS], y[UIX_CONTACTS], strength[UIX_CONTACTS];
    size_t count = UIX_CONTACTS;
    panel_touch_update();
    panel_touch_read(&count, x, y, strength);
    for (size_t i = 0; i < count; ++i) data.add(int16_t(x[i]), int16_t(y[i]));
}
static uix::pointer_input touch(read_touch);
#endif

static void demo_task(void*) {
    disp.on_flush_callback(flush);
#if DIRECT
#if LCD_BUS == PANEL_BUS_RGB && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 4, 0)
    esp_lcd_rgb_panel_event_callbacks_t cbs = {};
    cbs.on_frame_buf_complete = on_frame;
    ESP_ERROR_CHECK(esp_lcd_rgb_panel_register_event_callbacks((esp_lcd_panel_handle_t)panel_lcd_handle(), &cbs, nullptr));
#endif
    // the panel starts out showing buffer 0, so that one's drawn in last
    void* const third = panel_lcd_framebuffer(2);
    const size_t bytes = size_t(LCD_WIDTH) * LCD_HEIGHT * 2u;
    const uix::uix_result set = third != nullptr ? disp.buffers(uix::update_mode::direct, bytes, panel_lcd_framebuffer(1), third, panel_lcd_framebuffer(0))
                                                 : disp.buffers(uix::update_mode::direct, bytes, panel_lcd_framebuffer(1), panel_lcd_framebuffer(0));
#else
    size_t bytes = size_t(LCD_WIDTH) * LCD_HEIGHT * 2u / 10u;
    if (bytes > 32768) bytes = 32768;
    if (bytes > LCD_TRANSFER_SIZE) bytes = LCD_TRANSFER_SIZE;
    const uix::uix_result set = disp.buffers(uix::update_mode::partial, bytes, panel_lcd_transfer_buffer(), panel_lcd_transfer_buffer2());
#endif
    if (set != uix::uix_result::success) {
        printf("the display wouldn't take the buffers: %d\n", int(set));
        vTaskDelete(nullptr);
    }
#ifdef TOUCH_BUS
    touch.release_delay(30);  // (an FT6x36 loses sight of a finger now and then)
    disp.add(touch);
#endif
    static controls_demo<px_t> demo(disp, big);
    printf("\nuix 2's controls, on %dx%d. Scroll them\n", LCD_WIDTH, LCD_HEIGHT);
    int64_t said = esp_timer_get_time(), rested = said;
    for (;;) {
        demo.run();
        (void)disp.update();
        const int64_t now = esp_timer_get_time();
        if (now - said >= 5000000) {
            printf("%.1f frames a second, internal RAM free %u, stack left %u\n", double(frames) * 1e6 / double(now - said), unsigned(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)), unsigned(uxTaskGetStackHighWaterMark(nullptr)));
            said = now;
            frames = 0;
        }
        // the idle task has to run now and then, and there's nothing to hurry for when nothing's moving
        if (now - rested > 500000 || disp.state() != uix::update_state::busy) {
            vTaskDelay(1);
            rested = now;
        }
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
    // on the core that has the panel's interrupt, which is this one: see espmon_panels' README.md
    xTaskCreatePinnedToCore(demo_task, "uix", 16384, nullptr, 5, nullptr, xPortGetCoreID());
}
