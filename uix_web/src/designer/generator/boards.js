// The boards that htcw_esp_panel knows and that were tried with uix (uix_demo and Espmon), with what
// each needs. pio: PlatformIO's libraries. idf: the component registry's. define picks it in panels.h
const OCTAL = ["CONFIG_SPIRAM=y", "CONFIG_SPIRAM_MODE_OCT=y", "CONFIG_SPIRAM_SPEED_80M=y", "CONFIG_SPIRAM_XIP_FROM_PSRAM=y", "CONFIG_SPIRAM_USE_MALLOC=y"];
const QUAD = ["CONFIG_SPIRAM=y", "CONFIG_SPIRAM_MODE_QUAD=y", "CONFIG_SPIRAM_USE_MALLOC=y"];
const flash = (mb) => `CONFIG_ESPTOOLPY_FLASHSIZE_${mb}MB=y`;
const HONEY = "codewitch-honey-crisis";
const GT911 = { pio: [`${HONEY}/htcw_esp_lcd_touch_gt911`], idf: { "espressif/esp_lcd_touch_gt911": "^1.2.0~1" } };
export const BOARDS = [
    { id: "ttgo-t1", label: "LilyGO TTGO T-Display, 240x135", define: "TTGO_T1", width: 240, height: 135, chip: "esp32", pioBoard: "ttgo-t1",
        pio: [`${HONEY}/htcw_ttgo_power`], idf: { [`${HONEY}/htcw_ttgo_power`]: "^0.1.3" }, sdkconfig: [flash(4)] },
    { id: "cyd", label: "Cheap Yellow Display 2432S028, 320x240", define: "CYD_2432S028", width: 320, height: 240, chip: "esp32", pioBoard: "esp32dev",
        pio: [`${HONEY}/htcw_esp_lcd_panel_ili9341`, `${HONEY}/htcw_esp_lcd_touch_xpt2046`], idf: { [`${HONEY}/esp_lcd_touch_xpt2046`]: "^0.2.0", "espressif/esp_lcd_ili9341": "^2.0.2" }, sdkconfig: [flash(4)] },
    { id: "m5stack-core2", label: "M5Stack Core2, 320x240", define: "M5STACK_CORE2", width: 320, height: 240, chip: "esp32", pioBoard: "m5stack-core2",
        pio: [`${HONEY}/htcw_esp_lcd_touch_ft6x36`, `${HONEY}/htcw_esp_lcd_panel_ili9342`, `${HONEY}/htcw_m5_stack_core2_power`],
        idf: { [`${HONEY}/htcw_m5_stack_core2_power`]: "^0.1.4", [`${HONEY}/htcw_esp_lcd_touch_ft6x36`]: "^0.1.2", [`${HONEY}/htcw_esp_lcd_panel_ili9342`]: "^0.2.5" }, sdkconfig: [...QUAD, flash(16)] },
    { id: "matouch-35", label: "MaTouch 3.5\" parallel, 480x320", define: "MATOUCH_ESP_DISPLAY_PARALLEL_35", width: 480, height: 320, endian: "little", chip: "esp32s3", pioBoard: "esp32-s3-devkitc-1",
        pio: [`${HONEY}/htcw_esp_lcd_panel_ili9488`, `${HONEY}/htcw_esp_lcd_touch_ft6x36`], idf: { "cfscn/esp_lcd_touch_ft6x36": "^1.0.8", [`${HONEY}/esp_lcd_panel_ili9488`]: "^0.1.1" }, sdkconfig: [...QUAD, flash(16)] },
    { id: "matouch-4", label: "MaTouch 4\" parallel, 480x480", define: "MATOUCH_ESP_DISPLAY_PARALLEL_4", width: 480, height: 480, chip: "esp32s3", pioBoard: "esp32-s3-devkitc-1", pioPsram: "opi",
        pio: [`${HONEY}/htcw_esp_lcd_st7701`, ...GT911.pio, `${HONEY}/htcw_esp_lcd_panel_io_additions`],
        idf: { ...GT911.idf, "espressif/esp_lcd_panel_io_additions": "^1.0.1", "espressif/esp_lcd_st7701": "^2.0.2" }, sdkconfig: [...OCTAL, flash(16)] },
    { id: "matouch-43", label: "MaTouch 4.3\" parallel, 800x480", define: "MATOUCH_ESP_DISPLAY_PARALLEL_43", width: 800, height: 480, chip: "esp32s3", pioBoard: "esp32-s3-devkitc-1", pioPsram: "opi",
        ...GT911, sdkconfig: [...OCTAL, flash(16)] },
    { id: "matouch-7", label: "MaTouch 7\" parallel, 1024x600", define: "MATOUCH_ESP_DISPLAY_PARALLEL_7", width: 1024, height: 600, chip: "esp32s3", pioBoard: "esp32-s3-devkitc-1", pioPsram: "opi",
        ...GT911, sdkconfig: [...OCTAL, flash(16)] },
    { id: "waveshare-s3-43", label: "Waveshare ESP32-S3 4.3\", 800x480", define: "WAVESHARE_S3_43_DEVKIT", width: 800, height: 480, chip: "esp32s3", pioBoard: "esp32-s3-devkitc-1", pioPsram: "opi",
        ...GT911, sdkconfig: [...OCTAL, flash(8)] },
    { id: "waveshare-p4-86", label: "Waveshare ESP32-P4 Smart 86 Box, 720x720", define: "WAVESHARE_P4_SMART86BOX", width: 720, height: 720, endian: "little", chip: "esp32p4", pioBoard: "esp32-p4",
        pioPlatform: "https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip",
        pio: [`${HONEY}/htcw_esp_lcd_st7703`, ...GT911.pio], idf: { ...GT911.idf, [`${HONEY}/htcw_esp_lcd_st7703`]: "^0.1.5" },
        sdkconfig: ["CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y", "CONFIG_ESP32P4_REV_MIN_1=y", "CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ_360=y", "CONFIG_IDF_EXPERIMENTAL_FEATURES=y", "CONFIG_SPIRAM=y", "CONFIG_SPIRAM_MODE_HEX=y",
            "CONFIG_SPIRAM_SPEED_200M=y", "CONFIG_SPIRAM_USE_MALLOC=y", "CONFIG_ESPTOOLPY_FLASHMODE_QIO=y", "CONFIG_ESPTOOLPY_FLASHFREQ_80M=y", flash(32)] },
    { id: "custom", label: "Another panel (custom_panel.h)", custom: true, chip: "esp32", pioBoard: "esp32dev", pio: [], idf: {}, sdkconfig: [] },
];
export const boardOf = (options) => BOARDS.find((b) => b.id === options.board) ?? BOARDS[1];
