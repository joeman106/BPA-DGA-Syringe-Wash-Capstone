#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    _SCREEN_ID_LAST = 1
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *wash_settings_panel;
    lv_obj_t *slider_wash_time;
    lv_obj_t *slider_wash_cycles;
    lv_obj_t *cancel_wash_button;
    lv_obj_t *start_wash_button;
    lv_obj_t *cycle_status_panel;
    lv_obj_t *cycle_status_light;
    lv_obj_t *cycle_status;
    lv_obj_t *cycle_time_left;
    lv_obj_t *total_time_left;
    lv_obj_t *label_cycles_left;
    lv_obj_t *door_status_light;
    lv_obj_t *door_status;
    lv_obj_t *cycle_time_left_prog_bar;
    lv_obj_t *total_time_left_prog_bar;
    lv_obj_t *remind_check_replacement_per_cycle;
    lv_obj_t *remind_check_replacement_per_days;
    lv_obj_t *reminder_entrybox_replacement_cycles;
    lv_obj_t *reminder_entrybox_replacement_days;
    lv_obj_t *reminder_check_cleanout_per_days;
    lv_obj_t *remind_check_cleanout_per_cycle;
    lv_obj_t *reminder_entrybox_cleanout_cycles;
    lv_obj_t *reminder_entrybox_cleanout_days;
    lv_obj_t *text_storage_device_status;
    lv_obj_t *dropdown_storage_device;
    lv_obj_t *text_storage_device_space;
    lv_obj_t *checkbox_check_drain_valve;
    lv_obj_t *log_contents;
    lv_obj_t *menu_entry_type;
    lv_obj_t *obj0;
    lv_obj_t *entries_list;
    lv_obj_t *obj1;
    lv_obj_t *obj2;
    lv_obj_t *obj3;
    lv_obj_t *obj4;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/