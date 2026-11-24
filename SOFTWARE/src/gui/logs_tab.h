#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "lvgl.h"

#include "hardware_interfaces/log_store.h"

// Behavior of the Logs tab: category menu, entries list, contents box, and the
// add/edit/delete popups. The layout itself is designed in EEZ Studio.
class LogsTab
{
    private:
    enum class PopupType { None, Add, Edit, Delete };

    static const int CATEGORY_COUNT = 4;

    LogCategory category = LogCategory::Washes;
    std::vector<std::string> entries;  // file names, sorted
    int selected = -1;                 // index in entries, -1 = nothing selected
    bool selected_editable = false;

    lv_obj_t * category_items[CATEGORY_COUNT] = {};
    lv_obj_t * add_button = nullptr;
    lv_obj_t * edit_button = nullptr;
    lv_obj_t * delete_button = nullptr;

    PopupType popup_type = PopupType::None;
    lv_obj_t * popup = nullptr;
    lv_obj_t * keyboard = nullptr;
    lv_obj_t * active_input = nullptr;
    lv_obj_t * date_input = nullptr;
    lv_obj_t * title_input = nullptr;
    lv_obj_t * edit_input = nullptr;
    lv_obj_t * error_label = nullptr;
    std::string editing_file;

    void build_category_menu();
    void select_category(int index);
    void refresh_entries(const std::string & file_to_select);
    void select_entry(int index);
    void clear_selection();
    void update_buttons();

    lv_obj_t * create_popup(int32_t width, int32_t height, const char * heading);
    lv_obj_t * add_popup_button(lv_obj_t * panel, const char * text, lv_event_cb_t callback, int32_t right_offset);
    lv_obj_t * add_input(lv_obj_t * panel, const char * label, int32_t x, int32_t width);
    void create_keyboard();
    void focus_input(lv_obj_t * input);
    void show_error(const char * message);
    void close_popup();

    void open_add_popup();
    void open_edit_popup();
    void open_delete_popup();
    void confirm_popup();
    void confirm_add();
    void confirm_edit();
    void confirm_delete();

    static void on_category_clicked(lv_event_t * e);
    static void on_entry_clicked(lv_event_t * e);
    static void on_add_clicked(lv_event_t * e);
    static void on_edit_clicked(lv_event_t * e);
    static void on_delete_clicked(lv_event_t * e);
    static void on_confirm_clicked(lv_event_t * e);
    static void on_cancel_clicked(lv_event_t * e);
    static void on_input_event(lv_event_t * e);
    static void on_keyboard_event(lv_event_t * e);

    public:
    // Call once, after ui_init() has created the EEZ widgets.
    void begin();

    // Records a finished series of cycles in the Washes log.
    void add_wash_entry(uint32_t cycles_done, uint32_t cycle_seconds);
};
