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
    FLOW_GLOBAL_VARIABLE_WASH_CYCLES_STRING = 3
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

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/