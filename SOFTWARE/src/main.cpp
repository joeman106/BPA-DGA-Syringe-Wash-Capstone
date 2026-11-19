#ifdef SIMULATOR

// Desktop simulator entry point: LVGL in an SDL window, mouse acts as touch.

#define SDL_MAIN_HANDLED  // keep our own main() instead of SDL's WinMain wrapper
#include <SDL2/SDL.h>
#include "lvgl.h"
//#include "app/wash.h"
#include "gui/EEZOutput/ui.h"
#include "hardware_interfaces/hal.h"

#include <memory>
#include "app/software_components.h"

static const int SCREEN_WIDTH = 800;
static const int SCREEN_HEIGHT = 480;

int main() 
{
    hal_init();
    const auto software_components = std::make_unique<SoftwareComponents>();

    lv_init();
    lv_sdl_window_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_sdl_mouse_create();

    ui_init();  // EEZ Studio export (src/gui/EEZOutput/ui.c)

    while (true) 
    {
        //wash_update();
        ui_tick();  // EEZ: refreshes the active screen's bound values
        uint32_t idle_ms = lv_timer_handler();
        SDL_Delay(idle_ms < 5 ? idle_ms : 5);
    }
}

#endif
