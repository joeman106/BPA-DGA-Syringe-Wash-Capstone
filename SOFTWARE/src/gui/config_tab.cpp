#include "gui/config_tab.h"

#include <cstdio>
#include <map>

#include "gui/EEZOutput/screens.h"
#include "gui/EEZOutput/vars.h"
#include "hardware_interfaces/settings_store.h"
#include "hardware_interfaces/storage_info.h"

static const char * const DIGITS = "0123456789";
static const char * const OFF_TEXT = "Off";
static const uint32_t MAX_DIGITS = 9;  // always fits in an int32_t

static const char * const NUMBER_KEYS[] = {
    "1", "2", "3", LV_SYMBOL_BACKSPACE, "\n",
    "4", "5", "6", LV_SYMBOL_CLOSE, "\n",
    "7", "8", "9", LV_SYMBOL_OK, "\n",
    LV_SYMBOL_LEFT, "0", LV_SYMBOL_RIGHT, "",
};
static const lv_buttonmatrix_ctrl_t NUMBER_KEY_CTRL[] = {
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
};

static bool is_valid_number(const std::string & text)
{
    return !text.empty() && text.size() <= MAX_DIGITS &&
           text.find_first_not_of(DIGITS) == std::string::npos;
}

// Dropdown rows, in the order they're listed in EEZ. USB isn't supported yet.
static const StorageDevice STORAGE_DEVICES[] = {StorageDevice::UsbA, StorageDevice::UsbC, StorageDevice::ThisDevice};
static const uint32_t UNAVAILABLE_ROWS = 2;
static const uint32_t DEFAULT_STORAGE_ROW = 2;
static const uint32_t STORAGE_REFRESH_MS = 1000;

static const char * const DRAIN_WARNING_KEY = "check_drain_valve_enabled";

static ConfigTab * tab_from(lv_event_t * e)
{
    return static_cast<ConfigTab *>(lv_event_get_user_data(e));
}

void ConfigTab::begin()
{
    boxes[0].settings_key = "reminder_replacement_cycles";
    boxes[0].checkbox = objects.remind_check_replacement_per_cycle;
    boxes[0].entry = objects.reminder_entrybox_replacement_cycles;
    boxes[0].get_text = get_var_reminder_replacement_cycles_string;
    boxes[0].set_text = set_var_reminder_replacement_cycles_string;

    boxes[1].settings_key = "reminder_replacement_days";
    boxes[1].checkbox = objects.remind_check_replacement_per_days;
    boxes[1].entry = objects.reminder_entrybox_replacement_days;
    boxes[1].get_text = get_var_reminder_replacement_days_string;
    boxes[1].set_text = set_var_reminder_replacement_days_string;

    boxes[2].settings_key = "reminder_cleanout_cycles";
    boxes[2].checkbox = objects.remind_check_cleanout_per_cycle;
    boxes[2].entry = objects.reminder_entrybox_cleanout_cycles;
    boxes[2].get_text = get_var_reminder_cleanout_cycles_string;
    boxes[2].set_text = set_var_reminder_cleanout_cycles_string;

    boxes[3].settings_key = "reminder_cleanout_days";
    boxes[3].checkbox = objects.reminder_check_cleanout_per_days;
    boxes[3].entry = objects.reminder_entrybox_cleanout_days;
    boxes[3].get_text = get_var_reminder_cleanout_days_string;
    boxes[3].set_text = set_var_reminder_cleanout_days_string;

    begin_storage();
    load_settings();

    for (ReminderBox & box : boxes)
    {
        lv_textarea_set_one_line(box.entry, true);
        lv_textarea_set_max_length(box.entry, MAX_DIGITS);
        lv_obj_remove_flag(box.entry, LV_OBJ_FLAG_CLICK_FOCUSABLE);

        lv_obj_add_event_cb(box.checkbox, on_checkbox_changed, LV_EVENT_VALUE_CHANGED, this);
        lv_obj_add_event_cb(box.entry, on_entry_clicked, LV_EVENT_CLICKED, this);
        apply_checkbox(box);
    }

    lv_obj_add_event_cb(objects.checkbox_check_drain_valve, on_checkbox_changed, LV_EVENT_VALUE_CHANGED, this);
}

void ConfigTab::update(uint32_t delta_time)
{
    storage_refresh_ms += delta_time;
    if (storage_refresh_ms < STORAGE_REFRESH_MS) return;
    storage_refresh_ms = 0;
    refresh_storage();
}

void ConfigTab::begin_storage()
{
    lv_obj_t * dropdown = objects.dropdown_storage_device;
    lv_dropdown_set_selected(dropdown, DEFAULT_STORAGE_ROW);
    lv_obj_add_event_cb(dropdown, on_storage_changed, LV_EVENT_VALUE_CHANGED, this);
    lv_obj_add_event_cb(lv_dropdown_get_list(dropdown), on_storage_list_draw, LV_EVENT_DRAW_POST, this);
    refresh_storage();
}

void ConfigTab::refresh_storage()
{
    const uint32_t row = lv_dropdown_get_selected(objects.dropdown_storage_device);
    const StorageInfo info = storage_get_info(STORAGE_DEVICES[row]);

    set_var_storage_device_status(info.available ? "Available" : "Not Found");
    if (info.available)
    {
        char text[32];
        snprintf(text, sizeof text, "%.2f MB", info.free_kb / 1024.0);
        set_var_storage_device_space(text);
    }
    else
    {
        set_var_storage_device_space("Not Available");
    }
}

void ConfigTab::on_storage_changed(lv_event_t * e)
{
    // LVGL can't disable single dropdown rows, so undo a click on a grayed-out one.
    lv_obj_t * dropdown = objects.dropdown_storage_device;
    if (lv_dropdown_get_selected(dropdown) < UNAVAILABLE_ROWS) lv_dropdown_set_selected(dropdown, DEFAULT_STORAGE_ROW);
    tab_from(e)->refresh_storage();
}

void ConfigTab::on_storage_list_draw(lv_event_t * e)
{
    // Paints a translucent layer over the unavailable rows to gray them out.
    lv_obj_t * list = static_cast<lv_obj_t *>(lv_event_get_current_target(e));
    lv_obj_t * label = lv_obj_get_child(list, 0);
    if (!label) return;

    const lv_font_t * font = lv_obj_get_style_text_font(label, LV_PART_MAIN);
    const int32_t row_height = lv_font_get_line_height(font) + lv_obj_get_style_text_line_space(label, LV_PART_MAIN);

    lv_area_t area;
    lv_obj_get_coords(list, &area);
    const int32_t bottom = area.y2;

    lv_area_t label_area;
    lv_obj_get_coords(label, &label_area);
    area.y1 = label_area.y1 - row_height / 4;
    area.y2 = label_area.y1 + row_height * (int32_t)UNAVAILABLE_ROWS - row_height / 4 - 1;
    if (area.y2 > bottom) area.y2 = bottom;

    lv_draw_rect_dsc_t veil;
    lv_draw_rect_dsc_init(&veil);
    veil.bg_color = lv_color_white();
    veil.bg_opa = LV_OPA_70;
    lv_draw_rect(lv_event_get_layer(e), &veil, &area);
}

void ConfigTab::load_settings()
{
    const auto settings = settings_store_load();

    const auto drain_warning = settings.find(DRAIN_WARNING_KEY);
    if (drain_warning != settings.end() && drain_warning->second == "1")
        lv_obj_add_state(objects.checkbox_check_drain_valve, LV_STATE_CHECKED);
    else
        lv_obj_remove_state(objects.checkbox_check_drain_valve, LV_STATE_CHECKED);

    for (ReminderBox & box : boxes)
    {
        const std::string key = box.settings_key;

        // Ignore anything a hand-edited or damaged file put here.
        const auto value = settings.find(key + "_value");
        if (value != settings.end() && is_valid_number(value->second)) box.value = value->second;

        const auto enabled = settings.find(key + "_enabled");
        if (enabled != settings.end() && enabled->second == "1") lv_obj_add_state(box.checkbox, LV_STATE_CHECKED);
        else lv_obj_remove_state(box.checkbox, LV_STATE_CHECKED);
    }
}

void ConfigTab::save_settings()
{
    std::map<std::string, std::string> settings = settings_store_load();  // keep other settings
    for (const ReminderBox & box : boxes)
    {
        const std::string key = box.settings_key;
        settings[key + "_enabled"] = lv_obj_has_state(box.checkbox, LV_STATE_CHECKED) ? "1" : "0";
        settings[key + "_value"] = box.value;
    }
    settings[DRAIN_WARNING_KEY] = lv_obj_has_state(objects.checkbox_check_drain_valve, LV_STATE_CHECKED) ? "1" : "0";

    if (!settings_store_save(settings)) LV_LOG_ERROR("Could not save the settings");
}

void ConfigTab::apply_checkbox(ReminderBox & box)
{
    if (lv_obj_has_state(box.checkbox, LV_STATE_CHECKED))
    {
        lv_textarea_set_accepted_chars(box.entry, DIGITS);
        lv_obj_remove_state(box.entry, LV_STATE_DISABLED);
        box.set_text(box.value.c_str());
    }
    else
    {
        // "Off" isn't a number, so lift the filter before ui_tick() shows it.
        lv_textarea_set_accepted_chars(box.entry, nullptr);
        lv_obj_add_state(box.entry, LV_STATE_DISABLED);
        box.set_text(OFF_TEXT);
    }
}

void ConfigTab::open_keyboard(ReminderBox & box)
{
    if (editing || !lv_obj_has_state(box.checkbox, LV_STATE_CHECKED)) return;
    editing = &box;

    // Invisible layer: clicking anywhere outside the keyboard finishes the edit.
    overlay = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(overlay);
    lv_obj_set_size(overlay, LV_PCT(100), LV_PCT(100));
    lv_obj_add_flag(overlay, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(overlay, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(overlay, on_outside_clicked, LV_EVENT_CLICKED, this);

    keyboard = lv_keyboard_create(overlay);
    lv_obj_set_size(keyboard, 360, 196);
    lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_keyboard_set_map(keyboard, LV_KEYBOARD_MODE_USER_1, NUMBER_KEYS, NUMBER_KEY_CTRL);
    lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_USER_1);
    lv_keyboard_set_textarea(keyboard, box.entry);
    lv_obj_add_event_cb(keyboard, on_keyboard_event, LV_EVENT_READY, this);
    lv_obj_add_event_cb(keyboard, on_keyboard_event, LV_EVENT_CANCEL, this);

    lv_obj_add_state(box.entry, LV_STATE_FOCUSED);
    lv_textarea_set_cursor_pos(box.entry, LV_TEXTAREA_CURSOR_LAST);
}

void ConfigTab::finish_editing(bool keep_changes)
{
    if (!editing) return;

    if (keep_changes)
    {
        const char * text = lv_textarea_get_text(editing->entry);
        editing->value = text[0] == '\0' ? "1" : text;
        save_settings();
    }
    editing->set_text(editing->value.c_str());
    lv_obj_remove_state(editing->entry, LV_STATE_FOCUSED);

    // This runs inside the keyboard's own events, so delete it afterwards.
    lv_obj_add_flag(overlay, LV_OBJ_FLAG_HIDDEN);
    lv_obj_delete_async(overlay);
    overlay = nullptr;
    keyboard = nullptr;
    editing = nullptr;
}

void ConfigTab::on_checkbox_changed(lv_event_t * e)
{
    ConfigTab * tab = tab_from(e);
    lv_obj_t * checkbox = static_cast<lv_obj_t *>(lv_event_get_current_target(e));
    for (ReminderBox & box : tab->boxes)
    {
        if (box.checkbox == checkbox) tab->apply_checkbox(box);
    }
    tab->save_settings();
}

void ConfigTab::on_entry_clicked(lv_event_t * e)
{
    ConfigTab * tab = tab_from(e);
    lv_obj_t * entry = static_cast<lv_obj_t *>(lv_event_get_current_target(e));
    for (ReminderBox & box : tab->boxes)
    {
        if (box.entry == entry) tab->open_keyboard(box);
    }
}

void ConfigTab::on_keyboard_event(lv_event_t * e)
{
    tab_from(e)->finish_editing(lv_event_get_code(e) == LV_EVENT_READY);
}

void ConfigTab::on_outside_clicked(lv_event_t * e)
{
    tab_from(e)->finish_editing(true);
}
