#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_main_slider_wash_time(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_wash_time(value);
        }
    }
}

static void event_handler_cb_main_slider_wash_cycles(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_slider_get_value(ta);
            set_var_wash_cycles(value);
        }
    }
}

static void event_handler_cb_main_cycle_time_left_prog_bar(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_arc_get_value(ta);
            set_var_time_left_current_cycle(value);
        }
    }
}

static void event_handler_cb_main_total_time_left_prog_bar(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            int32_t value = lv_arc_get_value(ta);
            set_var_time_left_total(value);
        }
    }
}

static void event_handler_cb_main_reminder_entrybox_replacement_cycles(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_reminder_replacement_cycles_string(value);
        }
    }
}

static void event_handler_cb_main_reminder_entrybox_replacement_days(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_reminder_replacement_days_string(value);
        }
    }
}

static void event_handler_cb_main_reminder_entrybox_cleanout_cycles(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_reminder_cleanout_cycles_string(value);
        }
    }
}

static void event_handler_cb_main_reminder_entrybox_cleanout_days(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_reminder_cleanout_days_string(value);
        }
    }
}

static void event_handler_cb_main_log_contents(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            const char *value = lv_textarea_get_text(ta);
            set_var_log_entry_contents_string(value);
        }
    }
}

//
// Screens
//

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 800, 480);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_tabview_create(parent_obj);
            lv_obj_set_pos(obj, 0, 0);
            lv_obj_set_size(obj, 800, 480);
            lv_tabview_set_tab_bar_position(obj, LV_DIR_TOP);
            lv_tabview_set_tab_bar_size(obj, 32);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_scroll_dir(obj, LV_DIR_NONE);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Wash");
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // WashSettingsPanel
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.wash_settings_panel = obj;
                            lv_obj_set_pos(obj, 9, 0);
                            lv_obj_set_size(obj, 296, 408);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 1, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "Wash Cycle Settings");
                                }
                                {
                                    // SliderWashTime
                                    lv_obj_t *obj = lv_slider_create(parent_obj);
                                    objects.slider_wash_time = obj;
                                    lv_obj_set_pos(obj, 0, 135);
                                    lv_obj_set_size(obj, 249, 10);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_slider_wash_time, LV_EVENT_ALL, 0);
                                }
                                {
                                    // SliderWashCycles
                                    lv_obj_t *obj = lv_slider_create(parent_obj);
                                    objects.slider_wash_cycles = obj;
                                    lv_obj_set_pos(obj, 1, 75);
                                    lv_obj_set_size(obj, 247, 10);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_slider_wash_cycles, LV_EVENT_ALL, 0);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj1 = obj;
                                    lv_obj_set_pos(obj, 1, 37);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // CancelWashButton
                                    lv_obj_t *obj = lv_button_create(parent_obj);
                                    objects.cancel_wash_button = obj;
                                    lv_obj_set_pos(obj, 148, 298);
                                    lv_obj_set_size(obj, 100, 50);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Cancel");
                                        }
                                    }
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.obj2 = obj;
                                    lv_obj_set_pos(obj, -1, 104);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // StartWashButton
                                    lv_obj_t *obj = lv_button_create(parent_obj);
                                    objects.start_wash_button = obj;
                                    lv_obj_set_pos(obj, -1, 298);
                                    lv_obj_set_size(obj, 100, 50);
                                    {
                                        lv_obj_t *parent_obj = obj;
                                        {
                                            lv_obj_t *obj = lv_label_create(parent_obj);
                                            lv_obj_set_pos(obj, 0, 0);
                                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                            lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                            lv_label_set_text_static(obj, "Start");
                                        }
                                    }
                                }
                            }
                        }
                        {
                            // CycleStatusPanel
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            objects.cycle_status_panel = obj;
                            lv_obj_set_pos(obj, 319, 0);
                            lv_obj_set_size(obj, 429, 408);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_bar_create(parent_obj);
                                    objects.obj3 = obj;
                                    lv_obj_set_pos(obj, 97, 75);
                                    lv_obj_set_size(obj, 84, 97);
                                }
                                {
                                    // CycleStatusLight
                                    lv_obj_t *obj = lv_led_create(parent_obj);
                                    objects.cycle_status_light = obj;
                                    lv_obj_set_pos(obj, 353, -6);
                                    lv_obj_set_size(obj, 32, 32);
                                    lv_led_set_color(obj, lv_color_hex(0x878787));
                                    lv_led_set_brightness(obj, 255);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -3, -8);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Cycles Live Status");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -4, 185);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Current Cycle Progress");
                                }
                                {
                                    // CycleStatus
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.cycle_status = obj;
                                    lv_obj_set_pos(obj, 257, 2);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 251, 185);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Total Progress");
                                }
                                {
                                    // CycleTimeLeft
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.cycle_time_left = obj;
                                    lv_obj_set_pos(obj, 48, 280);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // TotalTimeLeft
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.total_time_left = obj;
                                    lv_obj_set_pos(obj, 272, 280);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // LabelCyclesLeft
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.label_cycles_left = obj;
                                    lv_obj_set_pos(obj, -15, 356);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // DoorStatusLight
                                    lv_obj_t *obj = lv_led_create(parent_obj);
                                    objects.door_status_light = obj;
                                    lv_obj_set_pos(obj, 353, 48);
                                    lv_obj_set_size(obj, 32, 32);
                                    lv_led_set_color(obj, lv_color_hex(0x878787));
                                    lv_led_set_brightness(obj, 255);
                                }
                                {
                                    // DoorStatus
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.door_status = obj;
                                    lv_obj_set_pos(obj, 248, 56);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    // CycleTimeLeftProgBar
                                    lv_obj_t *obj = lv_arc_create(parent_obj);
                                    objects.cycle_time_left_prog_bar = obj;
                                    lv_obj_set_pos(obj, 3, 213);
                                    lv_obj_set_size(obj, 150, 150);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_cycle_time_left_prog_bar, LV_EVENT_ALL, 0);
                                }
                                {
                                    // TotalTimeLeftProgBar
                                    lv_obj_t *obj = lv_arc_create(parent_obj);
                                    objects.total_time_left_prog_bar = obj;
                                    lv_obj_set_pos(obj, 227, 213);
                                    lv_obj_set_size(obj, 150, 150);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_total_time_left_prog_bar, LV_EVENT_ALL, 0);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 4, 45);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Estimated Fluid Levels");
                                }
                                {
                                    lv_obj_t *obj = lv_bar_create(parent_obj);
                                    objects.obj4 = obj;
                                    lv_obj_set_pos(obj, -3, 72);
                                    lv_obj_set_size(obj, 84, 97);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 1, 112);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Enclosure");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 121, 112);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Tank");
                                }
                            }
                        }
                    }
                }
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Configuration");
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, -6, -5);
                            lv_obj_set_size(obj, 375, 250);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -5, -11);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Fluid Replacement Reminders");
                                }
                                {
                                    // RemindCheckReplacementPerCycle
                                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                                    objects.remind_check_replacement_per_cycle = obj;
                                    lv_obj_set_pos(obj, -5, 14);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_checkbox_set_text_static(obj, "Remind after Cycles Ran:");
                                }
                                {
                                    // RemindCheckReplacementPerDays
                                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                                    objects.remind_check_replacement_per_days = obj;
                                    lv_obj_set_pos(obj, -5, 115);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_checkbox_set_text_static(obj, "Remind after Days Passed:");
                                }
                                {
                                    // ReminderEntryboxReplacementCycles
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.reminder_entrybox_replacement_cycles = obj;
                                    lv_obj_set_pos(obj, -3, 50);
                                    lv_obj_set_size(obj, 207, 44);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_one_line(obj, false);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_reminder_entrybox_replacement_cycles, LV_EVENT_ALL, 0);
                                }
                                {
                                    // ReminderEntryboxReplacementDays
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.reminder_entrybox_replacement_days = obj;
                                    lv_obj_set_pos(obj, -3, 155);
                                    lv_obj_set_size(obj, 207, 44);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_one_line(obj, false);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_reminder_entrybox_replacement_days, LV_EVENT_ALL, 0);
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 394, -5);
                            lv_obj_set_size(obj, 376, 250);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -1, -11);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Enclosure Cleanout Reminders");
                                }
                                {
                                    // ReminderCheckCleanoutPerDays
                                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                                    objects.reminder_check_cleanout_per_days = obj;
                                    lv_obj_set_pos(obj, 1, 115);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_checkbox_set_text_static(obj, "Remind after Days Passed:");
                                }
                                {
                                    // RemindCheckCleanoutPerCycle
                                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                                    objects.remind_check_cleanout_per_cycle = obj;
                                    lv_obj_set_pos(obj, -1, 14);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_checkbox_set_text_static(obj, "Remind after Cycles Ran:");
                                }
                                {
                                    // ReminderEntryboxCleanoutCycles
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.reminder_entrybox_cleanout_cycles = obj;
                                    lv_obj_set_pos(obj, -1, 50);
                                    lv_obj_set_size(obj, 209, 44);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_one_line(obj, false);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_reminder_entrybox_cleanout_cycles, LV_EVENT_ALL, 0);
                                }
                                {
                                    // ReminderEntryboxCleanoutDays
                                    lv_obj_t *obj = lv_textarea_create(parent_obj);
                                    objects.reminder_entrybox_cleanout_days = obj;
                                    lv_obj_set_pos(obj, -1, 156);
                                    lv_obj_set_size(obj, 209, 44);
                                    lv_textarea_set_max_length(obj, 128);
                                    lv_textarea_set_one_line(obj, false);
                                    lv_textarea_set_password_mode(obj, false);
                                    lv_obj_add_event_cb(obj, event_handler_cb_main_reminder_entrybox_cleanout_days, LV_EVENT_ALL, 0);
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, -6, 259);
                            lv_obj_set_size(obj, 375, 149);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // TextStorageDeviceStatus
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.text_storage_device_status = obj;
                                    lv_obj_set_pos(obj, 148, 67);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -7, 67);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Storage Device Status:");
                                }
                                {
                                    // DropdownStorageDevice
                                    lv_obj_t *obj = lv_dropdown_create(parent_obj);
                                    objects.dropdown_storage_device = obj;
                                    lv_obj_set_pos(obj, -12, 14);
                                    lv_obj_set_size(obj, 199, LV_SIZE_CONTENT);
                                    lv_dropdown_set_options_static(obj, "USB A Flash Drive\nUSB C\nThis Device (16 MB)");
                                    lv_dropdown_set_selected(obj, 0);
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -12, -10);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Data Storage Settings");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -7, 89);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Storage Free Capacity:");
                                }
                                {
                                    // TextStorageDeviceSpace
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.text_storage_device_space = obj;
                                    lv_obj_set_pos(obj, 148, 89);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 394, 259);
                            lv_obj_set_size(obj, 376, 149);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -1, 42);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_12, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_text_letter_space(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_opa(obj, 160, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "When on, a \"Make sure the drain valve is closed\" \nreminder will be displayed before every soak cycle \nseries is run.");
                                }
                                {
                                    // CheckboxCheckDrainValve
                                    lv_obj_t *obj = lv_checkbox_create(parent_obj);
                                    objects.checkbox_check_drain_valve = obj;
                                    lv_obj_set_pos(obj, -1, 14);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_checkbox_set_text_static(obj, "Enable \"Check Drain Valve\" Warnings");
                                }
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, -1, -10);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Other Settings");
                                }
                            }
                        }
                    }
                }
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Logs");
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, 160, 348);
                            lv_obj_set_size(obj, 573, 60);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                        }
                        {
                            // LogContents
                            lv_obj_t *obj = lv_textarea_create(parent_obj);
                            objects.log_contents = obj;
                            lv_obj_set_pos(obj, 366, 32);
                            lv_obj_set_size(obj, 367, 284);
                            lv_textarea_set_max_length(obj, 128);
                            lv_textarea_set_placeholder_text(obj, "hello");
                            lv_textarea_set_one_line(obj, false);
                            lv_textarea_set_password_mode(obj, false);
                            lv_obj_add_event_cb(obj, event_handler_cb_main_log_contents, LV_EVENT_ALL, 0);
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 226, -2);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_label_set_text_static(obj, "Entries");
                        }
                        {
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            lv_obj_set_pos(obj, 460, -2);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_label_set_text_static(obj, "Selected Entry Contents");
                        }
                        {
                            // MenuEntryType
                            lv_obj_t *obj = lv_menu_create(parent_obj);
                            objects.menu_entry_type = obj;
                            lv_obj_set_pos(obj, -3, 6);
                            lv_obj_set_size(obj, 137, 388);
                        }
                        {
                            lv_obj_t *obj = lv_button_create(parent_obj);
                            lv_obj_set_pos(obj, 207, 359);
                            lv_obj_set_size(obj, 120, 35);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 0, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Add Entry");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_button_create(parent_obj);
                            objects.obj0 = obj;
                            lv_obj_set_pos(obj, 525, 359);
                            lv_obj_set_size(obj, 135, 35);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2196f3), LV_PART_MAIN | LV_STATE_SCROLLED);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 0, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Delete Entry");
                                }
                            }
                        }
                        {
                            lv_obj_t *obj = lv_button_create(parent_obj);
                            lv_obj_set_pos(obj, 366, 359);
                            lv_obj_set_size(obj, 120, 35);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 0, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text_static(obj, "Edit Entry");
                                }
                            }
                        }
                        {
                            // EntriesList
                            lv_obj_t *obj = lv_list_create(parent_obj);
                            objects.entries_list = obj;
                            lv_obj_set_pos(obj, 162, 32);
                            lv_obj_set_size(obj, 180, 284);
                        }
                    }
                }
                {
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Sync");
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE|LV_OBJ_FLAG_GESTURE_BUBBLE|LV_OBJ_FLAG_PRESS_LOCK|LV_OBJ_FLAG_SCROLLABLE|LV_OBJ_FLAG_SCROLL_CHAIN_HOR|LV_OBJ_FLAG_SCROLL_CHAIN_VER|LV_OBJ_FLAG_SCROLL_ELASTIC|LV_OBJ_FLAG_SCROLL_MOMENTUM|LV_OBJ_FLAG_SCROLL_WITH_ARROW|LV_OBJ_FLAG_SNAPPABLE);
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    {
        int32_t new_val = get_var_wash_time();
        int32_t cur_val = lv_slider_get_value(objects.slider_wash_time);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.slider_wash_time;
            lv_slider_set_value(objects.slider_wash_time, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_wash_cycles();
        int32_t cur_val = lv_slider_get_value(objects.slider_wash_cycles);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.slider_wash_cycles;
            lv_slider_set_value(objects.slider_wash_cycles, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_wash_cycles_string();
        const char *cur_val = lv_label_get_text(objects.obj1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj1;
            lv_label_set_text(objects.obj1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_wash_time_string();
        const char *cur_val = lv_label_get_text(objects.obj2);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj2;
            lv_label_set_text(objects.obj2, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_simulated_tank_level();
        int32_t cur_val = lv_bar_get_value(objects.obj3);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj3;
            lv_bar_set_value(objects.obj3, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_cycle_status_string();
        const char *cur_val = lv_label_get_text(objects.cycle_status);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.cycle_status;
            lv_label_set_text(objects.cycle_status, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_time_left_current_cycle_string();
        const char *cur_val = lv_label_get_text(objects.cycle_time_left);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.cycle_time_left;
            lv_label_set_text(objects.cycle_time_left, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_time_left_total_string();
        const char *cur_val = lv_label_get_text(objects.total_time_left);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.total_time_left;
            lv_label_set_text(objects.total_time_left, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_cycles_remaining_string();
        const char *cur_val = lv_label_get_text(objects.label_cycles_left);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.label_cycles_left;
            lv_label_set_text(objects.label_cycles_left, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_door_locked_status_string();
        const char *cur_val = lv_label_get_text(objects.door_status);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.door_status;
            lv_label_set_text(objects.door_status, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_time_left_current_cycle();
        int32_t cur_val = lv_arc_get_value(objects.cycle_time_left_prog_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.cycle_time_left_prog_bar;
            lv_arc_set_value(objects.cycle_time_left_prog_bar, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_time_left_total();
        int32_t cur_val = lv_arc_get_value(objects.total_time_left_prog_bar);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.total_time_left_prog_bar;
            lv_arc_set_value(objects.total_time_left_prog_bar, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_simulated_enclosure_level();
        int32_t cur_val = lv_bar_get_value(objects.obj4);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.obj4;
            lv_bar_set_value(objects.obj4, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_reminder_replacement_cycles_string();
        const char *cur_val = lv_textarea_get_text(objects.reminder_entrybox_replacement_cycles);
        uint32_t max_length = lv_textarea_get_max_length(objects.reminder_entrybox_replacement_cycles);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.reminder_entrybox_replacement_cycles;
            lv_textarea_set_text(objects.reminder_entrybox_replacement_cycles, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_reminder_replacement_days_string();
        const char *cur_val = lv_textarea_get_text(objects.reminder_entrybox_replacement_days);
        uint32_t max_length = lv_textarea_get_max_length(objects.reminder_entrybox_replacement_days);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.reminder_entrybox_replacement_days;
            lv_textarea_set_text(objects.reminder_entrybox_replacement_days, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_reminder_cleanout_cycles_string();
        const char *cur_val = lv_textarea_get_text(objects.reminder_entrybox_cleanout_cycles);
        uint32_t max_length = lv_textarea_get_max_length(objects.reminder_entrybox_cleanout_cycles);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.reminder_entrybox_cleanout_cycles;
            lv_textarea_set_text(objects.reminder_entrybox_cleanout_cycles, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_reminder_cleanout_days_string();
        const char *cur_val = lv_textarea_get_text(objects.reminder_entrybox_cleanout_days);
        uint32_t max_length = lv_textarea_get_max_length(objects.reminder_entrybox_cleanout_days);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.reminder_entrybox_cleanout_days;
            lv_textarea_set_text(objects.reminder_entrybox_cleanout_days, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_storage_device_status();
        const char *cur_val = lv_label_get_text(objects.text_storage_device_status);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.text_storage_device_status;
            lv_label_set_text(objects.text_storage_device_status, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_storage_device_space();
        const char *cur_val = lv_label_get_text(objects.text_storage_device_space);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.text_storage_device_space;
            lv_label_set_text(objects.text_storage_device_space, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_log_entry_contents_string();
        const char *cur_val = lv_textarea_get_text(objects.log_contents);
        uint32_t max_length = lv_textarea_get_max_length(objects.log_contents);
        if (strncmp(new_val, cur_val, max_length) != 0) {
            tick_value_change_obj = objects.log_contents;
            lv_textarea_set_text(objects.log_contents, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 1) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_main();
}