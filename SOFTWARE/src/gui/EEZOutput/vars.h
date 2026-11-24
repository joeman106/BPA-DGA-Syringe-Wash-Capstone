#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_WASH_TIME = 0,
    FLOW_GLOBAL_VARIABLE_WASH_CYCLES = 1,
    FLOW_GLOBAL_VARIABLE_WASH_TIME_STRING = 2,
    FLOW_GLOBAL_VARIABLE_WASH_CYCLES_STRING = 3,
    FLOW_GLOBAL_VARIABLE_CYCLE_STATUS_STRING = 4,
    FLOW_GLOBAL_VARIABLE_TIME_LEFT_CURRENT_CYCLE = 5,
    FLOW_GLOBAL_VARIABLE_TIME_LEFT_TOTAL = 6,
    FLOW_GLOBAL_VARIABLE_CYCLES_REMAINING_STRING = 7,
    FLOW_GLOBAL_VARIABLE_DOOR_LOCKED_STATUS_STRING = 8,
    FLOW_GLOBAL_VARIABLE_STORAGE_DEVICE_STATUS = 9,
    FLOW_GLOBAL_VARIABLE_STORAGE_DEVICE_SPACE = 10,
    FLOW_GLOBAL_VARIABLE_TIME_LEFT_CURRENT_CYCLE_STRING = 11,
    FLOW_GLOBAL_VARIABLE_TIME_LEFT_TOTAL_STRING = 12,
    FLOW_GLOBAL_VARIABLE_SIMULATED_TANK_LEVEL = 13,
    FLOW_GLOBAL_VARIABLE_SIMULATED_ENCLOSURE_LEVEL = 14,
    FLOW_GLOBAL_VARIABLE_LOG_ENTRY_CONTENTS_STRING = 15,
    FLOW_GLOBAL_VARIABLE_REMINDER_REPLACEMENT_CYCLES_STRING = 16,
    FLOW_GLOBAL_VARIABLE_REMINDER_REPLACEMENT_DAYS_STRING = 17,
    FLOW_GLOBAL_VARIABLE_REMINDER_CLEANOUT_CYCLES_STRING = 18,
    FLOW_GLOBAL_VARIABLE_REMINDER_CLEANOUT_DAYS_STRING = 19
};

// Native global variables

extern int32_t get_var_wash_time();
extern void set_var_wash_time(int32_t value);
extern int32_t get_var_wash_cycles();
extern void set_var_wash_cycles(int32_t value);
extern const char *get_var_wash_time_string();
extern void set_var_wash_time_string(const char *value);
extern const char *get_var_wash_cycles_string();
extern void set_var_wash_cycles_string(const char *value);
extern const char *get_var_cycle_status_string();
extern void set_var_cycle_status_string(const char *value);
extern int32_t get_var_time_left_current_cycle();
extern void set_var_time_left_current_cycle(int32_t value);
extern int32_t get_var_time_left_total();
extern void set_var_time_left_total(int32_t value);
extern const char *get_var_cycles_remaining_string();
extern void set_var_cycles_remaining_string(const char *value);
extern const char *get_var_door_locked_status_string();
extern void set_var_door_locked_status_string(const char *value);
extern const char *get_var_storage_device_status();
extern void set_var_storage_device_status(const char *value);
extern const char *get_var_storage_device_space();
extern void set_var_storage_device_space(const char *value);
extern const char *get_var_time_left_current_cycle_string();
extern void set_var_time_left_current_cycle_string(const char *value);
extern const char *get_var_time_left_total_string();
extern void set_var_time_left_total_string(const char *value);
extern int32_t get_var_simulated_tank_level();
extern void set_var_simulated_tank_level(int32_t value);
extern int32_t get_var_simulated_enclosure_level();
extern void set_var_simulated_enclosure_level(int32_t value);
extern const char *get_var_log_entry_contents_string();
extern void set_var_log_entry_contents_string(const char *value);
extern const char *get_var_reminder_replacement_cycles_string();
extern void set_var_reminder_replacement_cycles_string(const char *value);
extern const char *get_var_reminder_replacement_days_string();
extern void set_var_reminder_replacement_days_string(const char *value);
extern const char *get_var_reminder_cleanout_cycles_string();
extern void set_var_reminder_cleanout_cycles_string(const char *value);
extern const char *get_var_reminder_cleanout_days_string();
extern void set_var_reminder_cleanout_days_string(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/