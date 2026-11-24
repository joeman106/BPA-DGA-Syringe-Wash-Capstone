#pragma once

#include <cstdint>

#include "lvgl.h"

class CycleRunner;
class DoorHandler;

// Behavior of the Wash tab: settings sliders, Start/Cancel, the drain valve
// warning, and the live status widgets (fluid meters, progress arcs, time
// labels, status lights).
class WashTab
{
    private:
    enum class StatusDisplay { NotActive, Transferring, Active };

    CycleRunner * cycle_runner = nullptr;
    DoorHandler * door_handler = nullptr;
    lv_obj_t * valve_popup = nullptr;

    bool shown_active = false;
    StatusDisplay shown_status = StatusDisplay::NotActive;
    bool shown_door_closed = false;
    bool first_refresh = true;

    void center_status_labels();
    void refresh_controls(bool active);
    void refresh_status(StatusDisplay status);
    void refresh_door();
    void refresh_progress();
    void refresh_fluid_levels();

    void start_wash();
    void open_valve_popup();
    void close_valve_popup();

    static void on_start_clicked(lv_event_t * e);
    static void on_cancel_clicked(lv_event_t * e);
    static void on_valve_ok_clicked(lv_event_t * e);
    static void on_valve_cancel_clicked(lv_event_t * e);

    public:
    // Call once, after ui_init() has created the EEZ widgets.
    void begin(CycleRunner * runner, DoorHandler * door);

    // Call every main loop pass.
    void update();
};
