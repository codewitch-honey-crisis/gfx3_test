/* LVGL's settings for the bench: its own defaults (lv_conf_template.h) for everything that
 * draws, with what the bench doesn't use left out. Anything not here has its default.
 * What was changed, and why, is in README.md. */
#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_RGB565
#define LV_COLOR_DEPTH 16

/* LVGL's own heap, as by default: it has no locks, so it's quicker than an ESP32's malloc() */
#define LV_USE_STDLIB_MALLOC LV_STDLIB_BUILTIN
/* (LVGL's default is 64 KB. The bench uses under 16, and a Teensy's RAM1 has none to spare) */
#define LV_MEM_SIZE (24 * 1024U)
/* memcpy() and memset() from the toolchain: quicker than LVGL's own */
#define LV_USE_STDLIB_STRING LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_BUILTIN

#define LV_USE_OS LV_OS_NONE

/* the software renderer, with everything it can do */
#define LV_USE_DRAW_SW 1
#define LV_DRAW_SW_COMPLEX 1
#define LV_DRAW_SW_DRAW_UNIT_CNT 1
#define LV_USE_DRAW_SW_ASM LV_DRAW_SW_ASM_NONE
#define LV_DRAW_SW_CIRCLE_CACHE_SIZE 4
/* The default. Set to at least a shadow's width + radius, it keeps the last shadow's corner
 * (and takes the square of it in RAM): -DBENCH_LV_SHADOW_CACHE=48 for the bench's */
#ifdef BENCH_LV_SHADOW_CACHE
#define LV_DRAW_SW_SHADOW_CACHE_SIZE BENCH_LV_SHADOW_CACHE
#else
#define LV_DRAW_SW_SHADOW_CACHE_SIZE 0
#endif

/* only the formats the bench draws from and to */
#define LV_DRAW_SW_SUPPORT_RGB565 1
#define LV_DRAW_SW_SUPPORT_RGB565_SWAPPED 0
#define LV_DRAW_SW_SUPPORT_RGB565A8 1
#define LV_DRAW_SW_SUPPORT_RGB888 1 /* (horizontal gradients are made in it) */
#define LV_DRAW_SW_SUPPORT_XRGB8888 0
#define LV_DRAW_SW_SUPPORT_ARGB8888 1
#define LV_DRAW_SW_SUPPORT_ARGB8888_PREMULTIPLIED 0
#define LV_DRAW_SW_SUPPORT_L8 0
#define LV_DRAW_SW_SUPPORT_AL88 0
#define LV_DRAW_SW_SUPPORT_A8 1
#define LV_DRAW_SW_SUPPORT_I1 0

/* no checks but the default ones */
#define LV_USE_LOG 0
#define LV_USE_ASSERT_NULL 1
#define LV_USE_ASSERT_MALLOC 1

/* no widgets, themes or layouts: only primitives are drawn */
/* (its own font isn't drawn, and would take 13 KB of a Teensy's RAM1) */
#define LV_FONT_MONTSERRAT_14 0
#define LV_FONT_CUSTOM_DECLARE LV_FONT_DECLARE(noto_sans_bold_15_lv8)
#define LV_FONT_DEFAULT &noto_sans_bold_15_lv8
#define LV_USE_ANIMIMG 0
#define LV_USE_ARC 0
#define LV_USE_ARCLABEL 0
#define LV_USE_BAR 0
#define LV_USE_BUTTON 0
#define LV_USE_BUTTONMATRIX 0
#define LV_USE_CALENDAR 0
#define LV_USE_CANVAS 0
#define LV_USE_CHART 0
#define LV_USE_CHECKBOX 0
#define LV_USE_DROPDOWN 0
#define LV_USE_IMAGE 0
#define LV_USE_IMAGEBUTTON 0
#define LV_USE_KEYBOARD 0
#define LV_USE_LABEL 0
#define LV_USE_LED 0
#define LV_USE_LINE 0
#define LV_USE_LIST 0
#define LV_USE_MENU 0
#define LV_USE_MSGBOX 0
#define LV_USE_ROLLER 0
#define LV_USE_SCALE 0
#define LV_USE_SLIDER 0
#define LV_USE_SPAN 0
#define LV_USE_SPINBOX 0
#define LV_USE_SPINNER 0
#define LV_USE_SWITCH 0
#define LV_USE_TABLE 0
#define LV_USE_TABVIEW 0
#define LV_USE_TEXTAREA 0
#define LV_USE_TILEVIEW 0
#define LV_USE_WIN 0
#define LV_USE_THEME_DEFAULT 0
#define LV_USE_THEME_SIMPLE 0
#define LV_USE_THEME_MONO 0
#define LV_USE_FLEX 0
#define LV_USE_GRID 0
#define LV_USE_OBSERVER 0
#define LV_BUILD_EXAMPLES 0
#define LV_BUILD_DEMOS 0

#endif /* LV_CONF_H */
