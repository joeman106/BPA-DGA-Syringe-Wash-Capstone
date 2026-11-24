// Native variables for the EEZ Studio GUI (declared in EEZOutput/vars.h).
//
// EEZ calls set_var_<name>() when the user moves a slider, and on every
// ui_tick() it reads get_var_<name>() to update the bound widgets.
// Setting a slider's value also rewrites the text of the label above it,
// so each label follows its slider.
//
// Other code can read the current values with get_var_wash_cycles() and
// get_var_wash_time(), or set them with the setters (the slider follows).
//
// This file is ours, not generated: EEZ Build doesn't touch it.

#include <cstdio>
#include <cstring>
#include <string>

#include "gui/EEZOutput/vars.h"  // extern "C", so these get C linkage

static int32_t wash_cycles = 0;
static int32_t wash_time = 0;  // seconds per cycle

static char wash_cycles_string[32] = "Cycles: 0";
static char wash_time_string[32] = "Time: 0 sec";

// --- wash_cycles: slider 1 + its label ---

int32_t get_var_wash_cycles() { return wash_cycles; }

void set_var_wash_cycles(int32_t value)
{
    wash_cycles = value;
    snprintf(wash_cycles_string, sizeof wash_cycles_string, "Cycles: %ld", (long)value);
}

const char *get_var_wash_cycles_string() { return wash_cycles_string; }

void set_var_wash_cycles_string(const char *value)
{
    strncpy(wash_cycles_string, value, sizeof wash_cycles_string - 1);
}

// --- wash_time: slider 2 + its label ---

int32_t get_var_wash_time() { return wash_time; }

void set_var_wash_time(int32_t value)
{
    wash_time = value;
    snprintf(wash_time_string, sizeof wash_time_string, "Time: %ld sec", (long)value);
}

const char *get_var_wash_time_string() { return wash_time_string; }

void set_var_wash_time_string(const char *value)
{
    strncpy(wash_time_string, value, sizeof wash_time_string - 1);
}

// --- Status values: set these from app code; the bound widgets follow ---

// Defines storage plus get_var_<name>() / set_var_<name>() for an integer.
#define INT_VAR(name)                                  \
    static int32_t name = 0;                           \
    int32_t get_var_##name() { return name; }          \
    void set_var_##name(int32_t value) { name = value; }

// Same for a label's text. Longer text is cut off to fit the buffer.
#define STRING_VAR(name)                               \
    static char name[32] = "";                         \
    const char *get_var_##name() { return name; }      \
    void set_var_##name(const char *value)             \
    {                                                  \
        snprintf(name, sizeof name, "%s", value);      \
    }

INT_VAR(time_left_current_cycle)
INT_VAR(time_left_total)
INT_VAR(simulated_tank_level)
INT_VAR(simulated_enclosure_level)

STRING_VAR(cycle_status_string)
STRING_VAR(cycles_remaining_string)
STRING_VAR(door_locked_status_string)
STRING_VAR(storage_device_status)
STRING_VAR(storage_device_space)
STRING_VAR(time_left_current_cycle_string)
STRING_VAR(time_left_total_string)
STRING_VAR(reminder_replacement_cycles_string)
STRING_VAR(reminder_replacement_days_string)
STRING_VAR(reminder_cleanout_cycles_string)
STRING_VAR(reminder_cleanout_days_string)

// --- Logs tab: contents of the selected entry (can be much longer than a label) ---

static std::string log_entry_contents_string;

const char *get_var_log_entry_contents_string() { return log_entry_contents_string.c_str(); }

void set_var_log_entry_contents_string(const char *value)
{
    log_entry_contents_string = value;
}
