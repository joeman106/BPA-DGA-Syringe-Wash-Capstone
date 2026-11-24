#include "gui/wash_tab.h"

#include <cstdio>

#include "app/cycle_runner.h"
#include "app/door_handler.h"
#include "gui/EEZOutput/screens.h"
#include "gui/EEZOutput/vars.h"

static const int32_t MIN_WASH_SECONDS = 1;
static const int32_t MAX_WASH_SECONDS = 60;
static const int32_t MIN_WASH_CYCLES = 1;
static const int32_t MAX_WASH_CYCLES = 20;

// Simulated fluid meters (percent): the amount that moves from tank to enclosure.
static const int32_t TANK_LEVEL_EMPTY_ENCLOSURE = 100;
static const int32_t FLUID_MOVED_PERCENT = 90;

static const uint32_t COLOR_LIGHT_OFF = 0x878787;
static const uint32_t COLOR_LIGHT_GREEN = 0x2EB82E;
static const uint32_t COLOR_LIGHT_YELLOW = 0xFFC800;

static const int32_t STATUS_LABEL_WIDTH = 170;
static const int32_t STATUS_LABEL_GAP = 12;

static const char * const VALVE_WARNING = "Make sure the tank valve is closed to avoid solvent spills";

static void set_enabled(lv_obj_t * obj, bool enabled)
{
    if (enabled) lv_obj_remove_state(obj, LV_STATE_DISABLED);
    else lv_obj_add_state(obj, LV_STATE_DISABLED);
}

static void make_display_only(lv_obj_t * arc)
{
    lv_obj_remove_flag(arc, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(arc, LV_OPA_TRANSP, LV_PART_KNOB);
}

// A fixed width with centered text stays centered as the numbers change.
static void center_label_on(lv_obj_t * label, lv_obj_t * arc)
{
    lv_obj_update_layout(arc);
    lv_obj_set_width(label, lv_obj_get_width(arc));
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_align_to(label, arc, LV_ALIGN_CENTER, 0, 0);
}

// A fixed width with right-aligned text keeps the text against its light.
static void right_align_label_to(lv_obj_t * label, lv_obj_t * light)
{
    lv_obj_update_layout(light);
    lv_obj_set_width(label, STATUS_LABEL_WIDTH);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);
    lv_obj_align_to(label, light, LV_ALIGN_OUT_LEFT_MID, -STATUS_LABEL_GAP, 0);
}

// Rounds up, so a cycle shows its full time at the start and 0:00 only at the end.
static void format_time(char * text, size_t size, uint32_t ms)
{
    const uint32_t seconds = ms / 1000 + (ms % 1000 ? 1 : 0);
    snprintf(text, size, "%lu:%02lu", (unsigned long)(seconds / 60), (unsigned long)(seconds % 60));
}

static int32_t percent_done(uint32_t time_left, uint32_t duration)
{
    if (duration == 0) return 0;
    return (int32_t)(((uint64_t)(duration - time_left) * 100) / duration);
}

static WashTab * tab_from(lv_event_t * e)
{
    return static_cast<WashTab *>(lv_event_get_user_data(e));
}

void WashTab::begin(CycleRunner * runner, DoorHandler * door)
{
    cycle_runner = runner;
    door_handler = door;

    lv_slider_set_range(objects.slider_wash_time, MIN_WASH_SECONDS, MAX_WASH_SECONDS);
    lv_slider_set_range(objects.slider_wash_cycles, MIN_WASH_CYCLES, MAX_WASH_CYCLES);
    set_var_wash_time(MIN_WASH_SECONDS);
    set_var_wash_cycles(MIN_WASH_CYCLES);

    make_display_only(objects.cycle_time_left_prog_bar);
    make_display_only(objects.total_time_left_prog_bar);
    center_status_labels();

    lv_obj_add_event_cb(objects.start_wash_button, on_start_clicked, LV_EVENT_CLICKED, this);
    lv_obj_add_event_cb(objects.cancel_wash_button, on_cancel_clicked, LV_EVENT_CLICKED, this);

    update();
}

void WashTab::center_status_labels()
{
    center_label_on(objects.cycle_time_left, objects.cycle_time_left_prog_bar);
    center_label_on(objects.total_time_left, objects.total_time_left_prog_bar);
    right_align_label_to(objects.cycle_status, objects.cycle_status_light);
    right_align_label_to(objects.door_status, objects.door_status_light);

    // Cycles Remaining sits between the arcs, centered in the status panel.
    lv_obj_set_x(objects.label_cycles_left, 0);
    lv_obj_set_width(objects.label_cycles_left, LV_PCT(100));
    lv_obj_set_style_text_align(objects.label_cycles_left, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
}

void WashTab::update()
{
    const bool active = cycle_runner->is_active();
    if (first_refresh || active != shown_active) refresh_controls(active);

    const StatusDisplay status = cycle_runner->is_transferring() ? StatusDisplay::Transferring
                               : active                          ? StatusDisplay::Active
                                                                 : StatusDisplay::NotActive;
    if (first_refresh || status != shown_status) refresh_status(status);
    set_enabled(objects.cancel_wash_button, cycle_runner->can_cancel());

    refresh_door();
    first_refresh = false;

    refresh_progress();
    refresh_fluid_levels();
}

void WashTab::refresh_controls(bool active)
{
    shown_active = active;

    set_enabled(objects.start_wash_button, !active);
    set_enabled(objects.slider_wash_time, !active);
    set_enabled(objects.slider_wash_cycles, !active);
}

void WashTab::refresh_status(StatusDisplay status)
{
    shown_status = status;

    const char * text = "Not Active";
    uint32_t color = COLOR_LIGHT_OFF;
    if (status == StatusDisplay::Transferring)
    {
        text = "Transferring Fluids";
        color = COLOR_LIGHT_YELLOW;
    }
    else if (status == StatusDisplay::Active)
    {
        text = "Active";
        color = COLOR_LIGHT_GREEN;
    }

    set_var_cycle_status_string(text);
    lv_led_set_color(objects.cycle_status_light, lv_color_hex(color));
}

void WashTab::refresh_door()
{
    const bool closed = door_handler->is_closed();
    if (!first_refresh && closed == shown_door_closed) return;

    shown_door_closed = closed;
    set_var_door_locked_status_string(closed ? "Door: Closed" : "Door: Open");
    lv_led_set_color(objects.door_status_light, lv_color_hex(closed ? COLOR_LIGHT_GREEN : COLOR_LIGHT_OFF));

    // Clears a "Door Open" message from a failed start.
    if (!cycle_runner->is_active()) set_var_cycle_status_string("Not Active");
}

void WashTab::refresh_progress()
{
    char text[32];

    format_time(text, sizeof text, cycle_runner->get_cycle_time_left());
    set_var_time_left_current_cycle_string(text);
    format_time(text, sizeof text, cycle_runner->get_total_time_left());
    set_var_time_left_total_string(text);

    snprintf(text, sizeof text, "Cycles Remaining: %lu", (unsigned long)cycle_runner->get_cycles_left());
    set_var_cycles_remaining_string(text);

    // The arcs sit under "Progress" headings, so they fill up as time passes.
    const bool active = cycle_runner->is_active();
    set_var_time_left_current_cycle(active ? percent_done(cycle_runner->get_cycle_time_left(), cycle_runner->get_cycle_duration()) : 0);
    set_var_time_left_total(active ? percent_done(cycle_runner->get_total_time_left(), cycle_runner->get_total_duration()) : 0);
}

void WashTab::refresh_fluid_levels()
{
    const int32_t moved = (int32_t)(((uint64_t)cycle_runner->get_fluid_ms() * FLUID_MOVED_PERCENT) / FLUID_TRANSFER_MS);
    set_var_simulated_tank_level(TANK_LEVEL_EMPTY_ENCLOSURE - moved);
    set_var_simulated_enclosure_level(moved);
}

void WashTab::start_wash()
{
    const CycleStartFeedback result =
        cycle_runner->begin_cycles((uint32_t)get_var_wash_cycles(), (uint32_t)get_var_wash_time());

    if (result == CycleStartFeedback::SolventDoorIsOpenError) set_var_cycle_status_string("Door Open");
    else if (result != CycleStartFeedback::SuccessfulStart) set_var_cycle_status_string("Can't Start");
    else update();
}

void WashTab::open_valve_popup()
{
    // Full-screen dimmed layer that blocks clicks on the tab behind it.
    valve_popup = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(valve_popup);
    lv_obj_set_size(valve_popup, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_color(valve_popup, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(valve_popup, LV_OPA_50, 0);
    lv_obj_add_flag(valve_popup, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(valve_popup, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * panel = lv_obj_create(valve_popup);
    lv_obj_set_size(panel, 460, 170);
    lv_obj_center(panel);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * message = lv_label_create(panel);
    lv_obj_set_width(message, LV_PCT(100));
    lv_label_set_long_mode(message, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(message, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(message, &lv_font_montserrat_18, 0);
    lv_label_set_text(message, VALVE_WARNING);
    lv_obj_align(message, LV_ALIGN_TOP_MID, 0, 4);

    const struct { const char * text; lv_event_cb_t callback; int32_t x; } buttons[] = {
        {"Valve is Closed", on_valve_ok_clicked, -85},
        {"Cancel", on_valve_cancel_clicked, 85},
    };
    for (const auto & entry : buttons)
    {
        lv_obj_t * button = lv_button_create(panel);
        lv_obj_set_size(button, 150, 40);
        lv_obj_align(button, LV_ALIGN_BOTTOM_MID, entry.x, 0);
        lv_obj_add_event_cb(button, entry.callback, LV_EVENT_CLICKED, this);

        lv_obj_t * label = lv_label_create(button);
        lv_label_set_text(label, entry.text);
        lv_obj_center(label);
    }
}

void WashTab::close_valve_popup()
{
    if (!valve_popup) return;

    // This runs inside the popup's own button event, so delete it afterwards.
    lv_obj_add_flag(valve_popup, LV_OBJ_FLAG_HIDDEN);
    lv_obj_delete_async(valve_popup);
    valve_popup = nullptr;
}

void WashTab::on_start_clicked(lv_event_t * e)
{
    WashTab * tab = tab_from(e);
    if (tab->valve_popup || tab->cycle_runner->is_active()) return;

    if (lv_obj_has_state(objects.checkbox_check_drain_valve, LV_STATE_CHECKED)) tab->open_valve_popup();
    else tab->start_wash();
}

void WashTab::on_cancel_clicked(lv_event_t * e)
{
    WashTab * tab = tab_from(e);
    tab->cycle_runner->cancel_cycles();
    tab->update();
}

void WashTab::on_valve_ok_clicked(lv_event_t * e)
{
    WashTab * tab = tab_from(e);
    tab->close_valve_popup();
    tab->start_wash();
}

void WashTab::on_valve_cancel_clicked(lv_event_t * e)
{
    tab_from(e)->close_valve_popup();
}
