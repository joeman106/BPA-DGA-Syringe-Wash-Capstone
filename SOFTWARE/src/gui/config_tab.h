#pragma once

#include <cstdint>
#include <string>

#include "lvgl.h"

// Behavior of the Configuration tab's reminder boxes: numbers only, blank
// becomes 1, and a box shows "Off" and is locked while its checkbox is off.
// Changes are saved right away and restored on the next start.
class ConfigTab
{
    private:
    struct ReminderBox
    {
        const char * settings_key = nullptr;
        lv_obj_t * checkbox = nullptr;
        lv_obj_t * entry = nullptr;
        const char * (*get_text)() = nullptr;
        void (*set_text)(const char *) = nullptr;
        std::string value = "1";  // kept while the box is off
    };

    static const int BOX_COUNT = 4;

    ReminderBox boxes[BOX_COUNT];
    ReminderBox * editing = nullptr;
    lv_obj_t * overlay = nullptr;
    lv_obj_t * keyboard = nullptr;
    uint32_t storage_refresh_ms = 0;

    void begin_storage();
    void refresh_storage();
    void load_settings();
    void save_settings();
    void apply_checkbox(ReminderBox & box);
    void open_keyboard(ReminderBox & box);
    void finish_editing(bool keep_changes);

    static void on_storage_changed(lv_event_t * e);
    static void on_storage_list_draw(lv_event_t * e);
    static void on_checkbox_changed(lv_event_t * e);
    static void on_entry_clicked(lv_event_t * e);
    static void on_keyboard_event(lv_event_t * e);
    static void on_outside_clicked(lv_event_t * e);

    public:
    // Call once, after ui_init() has created the EEZ widgets.
    void begin();

    // Call every main loop pass with the ms since the last pass.
    void update(uint32_t delta_time);
};
