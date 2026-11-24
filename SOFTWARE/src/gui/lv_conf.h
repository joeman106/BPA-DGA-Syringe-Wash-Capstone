/**
 * LVGL configuration, shared by the simulator and the GIGA build.
 * Anything not set here falls back to LVGL's defaults (lv_conf_internal.h).
 */
#ifndef LV_CONF_H
#define LV_CONF_H

/* GIGA Display Shield is RGB565 */
#define LV_COLOR_DEPTH 16

/* Heap used by LVGL for widgets/styles */
#define LV_MEM_SIZE (256 * 1024U)

#define LV_DEF_REFR_PERIOD 16

#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

/* Fonts */
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_DEFAULT &lv_font_montserrat_14  // must match EEZ Studio's preview

/* Desktop simulator display + mouse driver */
#ifdef SIMULATOR
#define LV_USE_SDL 1
#define LV_SDL_INCLUDE_PATH <SDL2/SDL.h>
#define LV_SDL_RENDER_MODE LV_DISPLAY_RENDER_MODE_DIRECT
#define LV_SDL_BUF_COUNT 1
#define LV_SDL_FULLSCREEN 0
#endif

#endif /* LV_CONF_H */
