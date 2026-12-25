// The ESP-IDF, with htcw_esp_panel for the board: as a PlatformIO project, or one for idf.py
import { GENERATED } from './ui';
import { boardOf } from './boards';
import { formatOf } from '../formats';

const PANEL = "^0.15.0", UIX = "^2.0.0";
const header = `${GENERATED}//
// The display: the board's own panel, through htcw_esp_panel.
#ifndef UI_DISPLAY_HPP
#define UI_DISPLAY_HPP
#include "ui_types.hpp"

/// The display
extern ui::display_type lcd;
/// Turns the panel on, and gets the display ready to use. Call it from the task that calls ui_display_update()
/// @return false if it couldn't
bool ui_display_initialize();
/// Draws what has to be drawn, and reads the touch panel. Call it over and over
void ui_display_update();
#endif
`;
// (from uix_demo, which has run on these boards)
const source = `${GENERATED}#include "ui_display.hpp"

#include <esp_heap_caps.h>
#include <esp_idf_version.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <panel.h>
#if LCD_BUS == PANEL_BUS_RGB
#include <esp_cache.h>
#include <esp_lcd_panel_rgb.h>
#endif

#ifndef LCD_BUS
#error There is no panel. Pick a board in the build settings, or fill in custom_panel.h
#endif
// (panel.h only declares it for panels that have transfer buffers)
extern "C" void* panel_lcd_handle(void);

#if LCD_BUS == PANEL_BUS_RGB || LCD_BUS == PANEL_BUS_MIPI
#define UI_DIRECT 1
#else
#define UI_DIRECT 0
#endif
// The panel's bytes are big endian, unless its settings say otherwise, or it's an I8080 bus that swaps them itself
#if (defined(LCD_DATA_ENDIAN_LITTLE) && LCD_DATA_ENDIAN_LITTLE > 0) || (defined(LCD_LITTLE_ENDIAN) && LCD_LITTLE_ENDIAN > 0) || (LCD_BUS == PANEL_BUS_I8080 && defined(LCD_SWAP_COLOR_BYTES) && LCD_SWAP_COLOR_BYTES > 0)
#define UI_PANEL_ENDIAN gfx::endian::little
#else
#define UI_PANEL_ENDIAN gfx::endian::big
#endif
static_assert(ui::width == LCD_WIDTH && ui::height == LCD_HEIGHT, "The screens were designed for a display of another size");
static_assert(ui::pixel_type::bit_depth == LCD_BIT_DEPTH, "The screens were designed for another color depth");
static_assert(ui::pixel_type::bit_depth <= 8 || ui::pixel_type::byte_order == UI_PANEL_ENDIAN, "The panel has the other byte order: change it in the designer, under Display");

ui::display_type lcd({ui::width, ui::height}, ui::display_palette());
static gfx::font_glyph_cache glyphs;
static gfx::static_draw_cache<4096> scratch;

#if UI_DIRECT
// Set once the driver has been given a new frame buffer, until it's showing it
static volatile bool swapping = false;
static IRAM_ATTR void frame_shown() {
    if (!swapping) return;
    swapping = false;
    lcd.flush_complete();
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
extern "C" IRAM_ATTR void panel_lcd_flush_complete(void) { lcd.flush_complete(); }
#endif

static void flush(const uix::flush_info& info, void*) {
#if LCD_BUS == PANEL_BUS_RGB
    // Interrupts are off while a piece of the cache is written back, and the panel's can't wait
    // long. So it's a few rows at a time, and the driver, which would do all it's given at once, gets one row
    constexpr size_t row = size_t(ui::width) * ui::pixel_type::bit_depth / 8;
    for (int y = info.drawn.y1; y <= info.drawn.y2; y += 4) {
        const int rows = info.drawn.y2 - y + 1 < 4 ? info.drawn.y2 - y + 1 : 4;
        (void)esp_cache_msync((uint8_t*)info.data + size_t(y) * row, size_t(rows) * row, ESP_CACHE_MSYNC_FLAG_DIR_C2M | ESP_CACHE_MSYNC_FLAG_UNALIGNED);
    }
    panel_lcd_flush(0, 0, ui::width - 1, 0, info.data);
#else
    const uix::rect16& r = UI_DIRECT ? info.drawn : info.bounds;
    panel_lcd_flush(r.x1, r.y1, r.x2, r.y2, info.data);
#endif
#if UI_DIRECT
    swapping = true;
#endif
}

#ifdef TOUCH_BUS
static uix::pointer_input touch([](uix::pointer_data& data, void*) {
    uint16_t x[UIX_CONTACTS], y[UIX_CONTACTS], strength[UIX_CONTACTS];
    size_t count = UIX_CONTACTS;
    panel_touch_update();
    panel_touch_read(&count, x, y, strength);
    for (size_t i = 0; i < count; ++i) data.add(int(x[i]), int(y[i]));
});
#endif

bool ui_display_initialize() {
    // power first: some displays have none until this is done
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
    lcd.on_flush_callback(flush);
    lcd.glyph_cache(&glyphs);
    lcd.draw_cache(&scratch);
#ifdef TOUCH_BUS
    touch.release_delay(30);  // (some touch panels lose sight of a finger now and then)
    lcd.add(touch);
#endif
#if UI_DIRECT
#if LCD_BUS == PANEL_BUS_RGB && ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 4, 0)
    esp_lcd_rgb_panel_event_callbacks_t callbacks = {};
    callbacks.on_frame_buf_complete = on_frame;
    if (esp_lcd_rgb_panel_register_event_callbacks((esp_lcd_panel_handle_t)panel_lcd_handle(), &callbacks, nullptr) != ESP_OK) return false;
#endif
    // the panel starts out showing buffer 0, so that one's drawn in last
    void* const third = panel_lcd_framebuffer(2);
    const size_t bytes = size_t(ui::width) * ui::height * ui::pixel_type::bit_depth / 8;
    const uix::uix_result result = third != nullptr ? lcd.buffers(uix::update_mode::direct, bytes, panel_lcd_framebuffer(1), third, panel_lcd_framebuffer(0))
                                                    : lcd.buffers(uix::update_mode::direct, bytes, panel_lcd_framebuffer(1), panel_lcd_framebuffer(0));
#else
    size_t bytes = (size_t(ui::width) * ui::height * ui::pixel_type::bit_depth / 8 + 9) / 10;
    if (bytes > 32768) bytes = 32768;
    if (bytes > LCD_TRANSFER_SIZE) bytes = LCD_TRANSFER_SIZE;
    const uix::uix_result result = lcd.buffers(uix::update_mode::partial, bytes, panel_lcd_transfer_buffer(), panel_lcd_transfer_buffer2());
#endif
    return result == uix::uix_result::success;
}
void ui_display_update() {
    static int64_t rested = 0;
    (void)lcd.update();
    // the idle task has to run now and then, and there's nothing to hurry for when nothing's moving
    const int64_t now = esp_timer_get_time();
    if (now - rested > 500000 || lcd.state() != uix::update_state::busy) {
        vTaskDelay(1);
        rested = now;
    }
}
`;
const main = `// This file is yours. The designer makes it to begin with, and you keep your own when you generate again.
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "ui.hpp"
#include "ui_display.hpp"

// Only this task can use the display and the controls. (See "One thread for each display" in uix's documentation)
static void ui_task(void*) {
    if (!ui_display_initialize()) {
        ESP_LOGE("ui", "the display wouldn't start");
        vTaskDelete(nullptr);
    }
    const uix::uix_result result = ui::initialize(lcd);
    if (result != uix::uix_result::success) {
        ESP_LOGE("ui", "a font or picture couldn't be read: %d", int(result));
        vTaskDelete(nullptr);
    }
    for (;;) {
        ui_display_update();
        // whatever else has to be done to the controls goes here, as long as it doesn't take long
    }
}
extern "C" void app_main() {
    // on the core that has the panel's interrupt, which is this one
    xTaskCreatePinnedToCore(ui_task, "ui", 16384, nullptr, 5, nullptr, xPortGetCoreID());
}
`;
// (what's here is an ILI9341 on SPI, for something to change)
const customPanel = (project) => `// This file is yours: what the panel is, and which pins it's on.
//
// The easy way is to make it with https://codewitch-honey-crisis.github.io/htcw_esp_panel/ and put that
// here instead. This is a 240x320 ST7789 on SPI, turned on its side. The names are explained in
// https://github.com/codewitch-honey-crisis/htcw_esp_panel
#ifndef CUSTOM_PANEL_H
#define CUSTOM_PANEL_H
#define LCD_SPI_HOST SPI_2
#define LCD_PIN_NUM_MOSI 23
#define LCD_PIN_NUM_CLK 18
#define LCD_PIN_NUM_CS 5
#define LCD_PIN_NUM_DC 21
#define LCD_PIN_NUM_RST 22
#define LCD_INIT esp_lcd_new_panel_st7789
#define LCD_HRES ${Math.min(project.display.width, project.display.height)}
#define LCD_VRES ${Math.max(project.display.width, project.display.height)}
#define LCD_SWAP_XY ${project.display.width > project.display.height ? 1 : 0}
#define LCD_COLOR_SPACE LCD_COLOR_RGB
#define LCD_BIT_DEPTH ${formatOf(project.display).bits}${project.display.endian === "little" ? "\n#define LCD_DATA_ENDIAN_LITTLE 1" : ""}
#define LCD_CLOCK_HZ (40 * 1000 * 1000)
#endif // CUSTOM_PANEL_H
`;
const sdkconfig = (board, idf) => `${idf ? `CONFIG_IDF_TARGET="${board.chip}"\n` : ""}CONFIG_COMPILER_OPTIMIZATION_PERF=y
CONFIG_FREERTOS_HZ=1000
${board.chip === "esp32p4" ? "" : "CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ_240=y\n"}${board.chip === "esp32p4" && !idf ? 'CONFIG_PARTITION_TABLE_CUSTOM=y\nCONFIG_PARTITION_TABLE_CUSTOM_FILENAME="partitions.csv"' : "CONFIG_PARTITION_TABLE_SINGLE_APP_LARGE=y"}
${board.sdkconfig.map((l) => `${l}\n`).join("")}`;
const YOURS = "This file is yours. The designer makes it to begin with, and you keep your own when you generate again.";

const platformio = (project, board) => `; ${YOURS}
[env:${board.id}]
platform = ${board.pioPlatform ?? "espressif32"}
board = ${board.pioBoard}
framework = espidf
monitor_speed = 115200
upload_speed = 921600
monitor_filters = esp32_exception_decoder
${board.pioPsram ? `board_build.psram_type = ${board.pioPsram}\n` : ""}${board.chip === "esp32p4" ? "board_build.partitions = partitions.csv\n" : ""}build_unflags = -std=gnu++11 -std=gnu++14
build_flags = -std=gnu++17
${board.custom ? "    -Iinclude" : `    -D${board.define}`}
lib_ldf_mode = deep
lib_deps =
    codewitch-honey-crisis/htcw_uix@${UIX}
    codewitch-honey-crisis/htcw_esp_panel@${PANEL}
${board.pio.map((l) => `    ${l}\n`).join("")}`;

const idfOf = (options) => options.build === "idf";
export const espidf = {
    id: "espidf", label: "ESP-IDF (ESP32)", folderOf: (options) => idfOf(options) ? "main" : "src",
    problems: (project) => {
        const board = boardOf(project.target.options), d = project.display, result = [];
        if (board.custom) return result;
        if (d.width !== board.width || d.height !== board.height) result.push(`${board.label.replace(/,[^,]*$/, "")} is ${board.width}x${board.height}, and the display here is ${d.width}x${d.height}`);
        if (d.format !== "rgb16" || d.custom.on) result.push(`${board.label.replace(/,[^,]*$/, "")} has 16-bit color (RGB565)`);
        else if (d.endian !== (board.endian ?? "big")) result.push(`${board.label.replace(/,[^,]*$/, "")} is ${board.endian ?? "big"} endian`);
        return result;
    },
    generate: (project, name) => {
        const { options } = project.target, board = boardOf(options), idf = idfOf(options), folder = idf ? "main" : "src";
        const files = [
            { path: `${folder}/ui_display.hpp`, text: header },
            { path: `${folder}/ui_display.cpp`, text: source },
            { path: `${folder}/main.cpp`, text: main, yours: true },
            { path: "sdkconfig.defaults", text: sdkconfig(board, idf), yours: true },
        ];
        const root = (extra) => `# ${YOURS}\ncmake_minimum_required(VERSION 3.16.0)\ninclude($ENV{IDF_PATH}/tools/cmake/project.cmake)\n${extra}project(${name})\n`;
        const sources = `# ${YOURS}\nfile(GLOB SOURCES CONFIGURE_DEPENDS "\${CMAKE_CURRENT_LIST_DIR}/*.cpp" "\${CMAKE_CURRENT_LIST_DIR}/assets/*.cpp")\nidf_component_register(SRCS \${SOURCES} INCLUDE_DIRS ".")\n`;
        if (board.custom) files.push({ path: idf ? "main/custom_panel.h" : "include/custom_panel.h", text: customPanel(project), yours: true });
        if (idf) {
            const dependencies = { "codewitch-honey-crisis/htcw_uix": UIX, "codewitch-honey-crisis/htcw_esp_panel": PANEL, ...board.idf };
            files.push(
                { path: "CMakeLists.txt", text: root(board.custom ? "" : `# which board it is, for htcw_esp_panel\nidf_build_set_property(COMPILE_DEFINITIONS "${board.define}" APPEND)\n`), yours: true },
                { path: "main/CMakeLists.txt", text: sources.replace("CONFIGURE_DEPENDS ", ""), yours: true },
                { path: "main/idf_component.yml", text: `# ${YOURS}\ndependencies:\n  idf: ">=5.0.0"\n${Object.entries(dependencies).map(([k, v]) => `  ${k}: "${v}"\n`).join("")}`, yours: true });
        } else {
            files.push(
                { path: "platformio.ini", text: platformio(project, board), yours: true },
                { path: "CMakeLists.txt", text: root(""), yours: true },
                { path: "src/CMakeLists.txt", text: sources.replace("CONFIGURE_DEPENDS ", ""), yours: true });
            if (board.chip === "esp32p4") files.push({ path: "partitions.csv", text: "# Name,   Type, SubType, Offset,  Size, Flags\nnvs,      data, nvs,     0x9000,  0x6000,\nphy_init, data, phy,     0xf000,  0x1000,\nfactory,  app,  factory, 0x10000, 0x600000,\n", yours: true });
        }
        return files;
    },
    readme: (name, options) => {
        const board = boardOf(options);
        const panel = board.custom ? `First, put your panel's settings in \`${idfOf(options) ? "main" : "include"}/custom_panel.h\`. The [panel generator](https://codewitch-honey-crisis.github.io/htcw_esp_panel/) makes one. If its driver is in a library of its own, add that to ${idfOf(options) ? "`main/idf_component.yml`" : "`platformio.ini`"}. If the chip isn't an ESP32, change ${idfOf(options) ? "`CONFIG_IDF_TARGET` in `sdkconfig.defaults`" : "`board` in `platformio.ini`"}.\n\n` : "";
        return idfOf(options)
            ? `${panel}It needs the ESP-IDF, 5.0 or later. Its chip is in \`sdkconfig.defaults\` already.\n\n\`\`\`\nidf.py build flash monitor\n\`\`\`\n`
            : `${panel}Open the folder in PlatformIO, or:\n\n\`\`\`\npio run -t upload -t monitor\n\`\`\`\n\nIf you change \`sdkconfig.defaults\`, delete \`sdkconfig.${board.id}\`, as PlatformIO keeps it otherwise.\n`;
    },
};
