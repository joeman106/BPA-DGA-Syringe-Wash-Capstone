#pragma once

// Stored by value, so the full classes are needed.
#include "gui/config_tab.h"
#include "gui/logs_tab.h"
#include "gui/wash_tab.h"

#include <cstdint>

class SoftwareComponents;

// Bridge between the EEZ/LVGL GUI and the main logic. GUI behavior lives in
// classes owned here, so the other components don't need to know about LVGL.
class GuiHandler
{
    private:
    SoftwareComponents * software_components = nullptr;
    ConfigTab config_tab;
    LogsTab logs_tab;
    WashTab wash_tab;

    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * components);

    // Call once from main, after ui_init() has created the EEZ widgets.
    void begin();

    // Call every main loop pass with the ms since the last pass.
    void update(uint32_t delta_time);
};
