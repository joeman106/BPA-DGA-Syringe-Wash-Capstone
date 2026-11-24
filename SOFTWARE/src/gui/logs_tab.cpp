#include "gui/logs_tab.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <ctime>

#include "gui/EEZOutput/screens.h"
#include "gui/EEZOutput/vars.h"

static const LogCategory CATEGORIES[] = {
    LogCategory::Washes,
    LogCategory::SolventRefills,
    LogCategory::Maintenance,
    LogCategory::Notes,
};
static const char * const CATEGORY_NAMES[] = {"Washes", "Solvent Refills", "Maintenance", "Notes"};

static const int32_t SCREEN_WIDTH = 800;
static const int32_t KEYBOARD_HEIGHT = 200;

// Room for the "too large" notice on top of the largest entry.
static const uint32_t CONTENTS_BOX_MAX_LENGTH = LOG_MAX_CONTENT_BYTES + 128;

// Number pad for the date field.
static const char * const DATE_KEYS[] = {
    "1", "2", "3", LV_SYMBOL_BACKSPACE, "\n",
    "4", "5", "6", "-", "\n",
    "7", "8", "9", LV_SYMBOL_CLOSE, "\n",
    LV_SYMBOL_LEFT, "0", LV_SYMBOL_RIGHT, LV_SYMBOL_OK, "",
};
static const lv_buttonmatrix_ctrl_t DATE_KEY_CTRL[] = {
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
    (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1, (lv_buttonmatrix_ctrl_t)1,
};

// The Logs buttons have no names in EEZ, so find them by their label text.
static lv_obj_t * find_button(lv_obj_t * parent, const char * text)
{
    for (uint32_t i = 0; i < lv_obj_get_child_count(parent); i++)
    {
        lv_obj_t * child = lv_obj_get_child(parent, (int32_t)i);
        if (!lv_obj_check_type(child, &lv_button_class)) continue;

        lv_obj_t * label = lv_obj_get_child(child, 0);
        if (label && lv_obj_check_type(label, &lv_label_class) && strcmp(lv_label_get_text(label), text) == 0)
            return child;
    }
    return nullptr;
}

static std::string display_name(const std::string & file_name)
{
    static const std::string EXTENSION = ".txt";
    if (file_name.size() > EXTENSION.size() &&
        file_name.compare(file_name.size() - EXTENSION.size(), EXTENSION.size(), EXTENSION) == 0)
        return file_name.substr(0, file_name.size() - EXTENSION.size());
    return file_name;
}

static std::string trimmed(const char * text)
{
    std::string value = text;
    const size_t first = value.find_first_not_of(" \t\n");
    if (first == std::string::npos) return "";
    return value.substr(first, value.find_last_not_of(" \t\n") - first + 1);
}

static std::string today()
{
    std::time_t now = std::time(nullptr);
    std::tm * local = std::localtime(&now);
    char text[16] = "";
    if (local) std::strftime(text, sizeof text, "%m-%d-%Y", local);
    return text;
}

static void style_selectable(lv_obj_t * item)
{
    lv_obj_set_style_bg_color(item, lv_palette_main(LV_PALETTE_BLUE), LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(item, LV_OPA_COVER, LV_STATE_CHECKED);
    lv_obj_set_style_text_color(item, lv_color_white(), LV_STATE_CHECKED);
}

static LogsTab * tab_from(lv_event_t * e)
{
    return static_cast<LogsTab *>(lv_event_get_user_data(e));
}

// --- Setup ---

void LogsTab::begin()
{
    log_store_init();

    lv_obj_t * tab = lv_obj_get_parent(objects.entries_list);
    add_button = find_button(tab, "Add Entry");
    edit_button = find_button(tab, "Edit Entry");
    delete_button = find_button(tab, "Delete Entry");
    if (!add_button || !edit_button || !delete_button)
    {
        LV_LOG_ERROR("Logs tab: Add/Edit/Delete Entry button not found");
        return;
    }
    lv_obj_add_event_cb(add_button, on_add_clicked, LV_EVENT_CLICKED, this);
    lv_obj_add_event_cb(edit_button, on_edit_clicked, LV_EVENT_CLICKED, this);
    lv_obj_add_event_cb(delete_button, on_delete_clicked, LV_EVENT_CLICKED, this);

    // The contents box is read-only; editing happens in the Edit popup.
    lv_textarea_set_max_length(objects.log_contents, CONTENTS_BOX_MAX_LENGTH);
    lv_textarea_set_placeholder_text(objects.log_contents, "Select an entry");
    lv_textarea_set_cursor_click_pos(objects.log_contents, false);
    lv_obj_remove_flag(objects.log_contents, LV_OBJ_FLAG_CLICK_FOCUSABLE);

    build_category_menu();
    select_category(0);
}

void LogsTab::build_category_menu()
{
    lv_obj_t * menu = objects.menu_entry_type;
    lv_obj_add_flag(lv_menu_get_main_header(menu), LV_OBJ_FLAG_HIDDEN);

    lv_obj_t * page = lv_menu_page_create(menu, nullptr);
    lv_obj_t * section = lv_menu_section_create(page);

    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        lv_obj_t * item = lv_menu_cont_create(section);
        lv_obj_add_flag(item, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_user_data(item, (void *)(intptr_t)i);
        style_selectable(item);
        lv_obj_add_event_cb(item, on_category_clicked, LV_EVENT_CLICKED, this);

        lv_obj_t * label = lv_label_create(item);
        lv_label_set_text(label, CATEGORY_NAMES[i]);
        category_items[i] = item;
    }
    lv_menu_set_page(menu, page);
}

// --- Automatic wash entries ---

void LogsTab::add_wash_entry(uint32_t cycles_done, uint32_t cycle_seconds)
{
    char contents[128];
    snprintf(contents, sizeof contents,
             "Cycles Completed: %lu , \nCycle Time: %lu seconds,\nTotal Time: %lu seconds",
             (unsigned long)cycles_done, (unsigned long)cycle_seconds,
             (unsigned long)(cycles_done * cycle_seconds));

    std::string file_name;
    if (log_store_add_dated(LogCategory::Washes, today(), contents, file_name) != LogResult::Ok)
    {
        LV_LOG_ERROR("Could not save the wash log entry");
        return;
    }

    // Keep whatever the user has selected, and show the new entry in the list.
    if (category == LogCategory::Washes)
    {
        const std::string current = selected >= 0 ? entries[selected] : "";
        refresh_entries(current);
    }
}

// --- Category and entry selection ---

void LogsTab::select_category(int index)
{
    category = CATEGORIES[index];
    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        if (i == index) lv_obj_add_state(category_items[i], LV_STATE_CHECKED);
        else lv_obj_remove_state(category_items[i], LV_STATE_CHECKED);
    }
    refresh_entries("");
}

void LogsTab::refresh_entries(const std::string & file_to_select)
{
    entries = log_store_list(category);
    selected = -1;
    lv_obj_clean(objects.entries_list);

    if (entries.empty())
    {
        lv_list_add_text(objects.entries_list, "No Entries");
    }

    int index_to_select = -1;
    for (size_t i = 0; i < entries.size(); i++)
    {
        lv_obj_t * item = lv_list_add_button(objects.entries_list, nullptr, display_name(entries[i]).c_str());
        lv_obj_set_user_data(item, (void *)(intptr_t)i);
        style_selectable(item);
        lv_obj_add_event_cb(item, on_entry_clicked, LV_EVENT_CLICKED, this);
        if (entries[i] == file_to_select) index_to_select = (int)i;
    }

    if (index_to_select >= 0) select_entry(index_to_select);
    else clear_selection();
}

void LogsTab::select_entry(int index)
{
    selected = index;
    for (size_t i = 0; i < entries.size(); i++)
    {
        lv_obj_t * item = lv_obj_get_child(objects.entries_list, (int32_t)i);
        if ((int)i == index) lv_obj_add_state(item, LV_STATE_CHECKED);
        else lv_obj_remove_state(item, LV_STATE_CHECKED);
    }
    lv_obj_scroll_to_view(lv_obj_get_child(objects.entries_list, index), LV_ANIM_OFF);

    std::string contents;
    LogResult result = log_store_read(category, entries[index], contents);
    selected_editable = result == LogResult::Ok;

    if (result == LogResult::TooLarge)
        contents = "[Too large to edit. Showing the first 16 KB.]\n\n" + contents;
    else if (result != LogResult::Ok)
        contents = "[Could not read this entry.]";

    set_var_log_entry_contents_string(contents.c_str());
    update_buttons();
}

void LogsTab::clear_selection()
{
    selected = -1;
    selected_editable = false;
    set_var_log_entry_contents_string("");
    update_buttons();
}

void LogsTab::update_buttons()
{
    if (selected >= 0 && selected_editable) lv_obj_remove_state(edit_button, LV_STATE_DISABLED);
    else lv_obj_add_state(edit_button, LV_STATE_DISABLED);

    if (selected >= 0) lv_obj_remove_state(delete_button, LV_STATE_DISABLED);
    else lv_obj_add_state(delete_button, LV_STATE_DISABLED);
}

// --- Popup building blocks ---

lv_obj_t * LogsTab::create_popup(int32_t width, int32_t height, const char * heading)
{
    // Full-screen dimmed layer that blocks clicks on the tab behind it.
    popup = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(popup);
    lv_obj_set_size(popup, LV_PCT(100), LV_PCT(100));
    lv_obj_set_style_bg_color(popup, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(popup, LV_OPA_50, 0);
    lv_obj_add_flag(popup, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(popup, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * panel = lv_obj_create(popup);
    lv_obj_set_size(panel, width, height);
    lv_obj_align(panel, LV_ALIGN_TOP_MID, 0, 4);
    lv_obj_set_style_pad_all(panel, 12, 0);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t * title = lv_label_create(panel);
    lv_obj_set_width(title, width - 280);
    lv_label_set_long_mode(title, LV_LABEL_LONG_DOT);
    lv_label_set_text(title, heading);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_18, 0);
    return panel;
}

lv_obj_t * LogsTab::add_popup_button(lv_obj_t * panel, const char * text, lv_event_cb_t callback, int32_t right_offset)
{
    lv_obj_t * button = lv_button_create(panel);
    lv_obj_set_size(button, 100, 36);
    lv_obj_align(button, LV_ALIGN_TOP_RIGHT, -right_offset, -4);
    lv_obj_add_event_cb(button, callback, LV_EVENT_CLICKED, this);

    lv_obj_t * label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    return button;
}

lv_obj_t * LogsTab::add_input(lv_obj_t * panel, const char * label_text, int32_t x, int32_t width)
{
    lv_obj_t * label = lv_label_create(panel);
    lv_label_set_text(label, label_text);
    lv_obj_set_pos(label, x, 48);

    lv_obj_t * input = lv_textarea_create(panel);
    lv_obj_set_pos(input, x, 70);
    lv_obj_set_width(input, width);
    lv_textarea_set_one_line(input, true);
    lv_obj_add_event_cb(input, on_input_event, LV_EVENT_CLICKED, this);
    return input;
}

void LogsTab::create_keyboard()
{
    keyboard = lv_keyboard_create(popup);
    lv_obj_set_size(keyboard, SCREEN_WIDTH, KEYBOARD_HEIGHT);
    lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_keyboard_set_map(keyboard, LV_KEYBOARD_MODE_USER_1, DATE_KEYS, DATE_KEY_CTRL);
    lv_obj_add_event_cb(keyboard, on_keyboard_event, LV_EVENT_READY, this);
    lv_obj_add_event_cb(keyboard, on_keyboard_event, LV_EVENT_CANCEL, this);
}

void LogsTab::focus_input(lv_obj_t * input)
{
    if (active_input && active_input != input) lv_obj_remove_state(active_input, LV_STATE_FOCUSED);
    active_input = input;
    lv_obj_add_state(input, LV_STATE_FOCUSED);
    lv_keyboard_set_textarea(keyboard, input);
    lv_keyboard_set_mode(keyboard, input == date_input ? LV_KEYBOARD_MODE_USER_1 : LV_KEYBOARD_MODE_TEXT_LOWER);
}

void LogsTab::show_error(const char * message)
{
    if (error_label) lv_label_set_text(error_label, message);
}

void LogsTab::close_popup()
{
    if (!popup) return;

    // This can run inside one of the popup's own events, so delete it afterwards.
    lv_obj_add_flag(popup, LV_OBJ_FLAG_HIDDEN);
    lv_obj_delete_async(popup);

    popup_type = PopupType::None;
    popup = nullptr;
    keyboard = nullptr;
    active_input = nullptr;
    date_input = nullptr;
    title_input = nullptr;
    edit_input = nullptr;
    error_label = nullptr;
    editing_file.clear();
}

// --- Add ---

void LogsTab::open_add_popup()
{
    if (popup) return;

    popup_type = PopupType::Add;
    lv_obj_t * panel = create_popup(640, 264, "New Entry");
    add_popup_button(panel, "Create", on_confirm_clicked, 110);
    add_popup_button(panel, "Cancel", on_cancel_clicked, 0);

    date_input = add_input(panel, "Date (MM-DD-YYYY)", 0, 190);
    lv_textarea_set_accepted_chars(date_input, "0123456789-");
    lv_textarea_set_max_length(date_input, 10);
    lv_textarea_set_text(date_input, today().c_str());

    title_input = add_input(panel, "Title", 206, 406);
    lv_textarea_set_max_length(title_input, LOG_MAX_TITLE_LENGTH);
    lv_textarea_set_placeholder_text(title_input, "Entry title");

    error_label = lv_label_create(panel);
    lv_obj_set_pos(error_label, 0, 130);
    lv_obj_set_width(error_label, 612);
    lv_obj_set_style_text_color(error_label, lv_palette_main(LV_PALETTE_RED), 0);
    lv_label_set_text(error_label, "");

    create_keyboard();
    focus_input(title_input);
}

void LogsTab::confirm_add()
{
    const std::string date = trimmed(lv_textarea_get_text(date_input));
    const std::string title = trimmed(lv_textarea_get_text(title_input));

    std::string file_name;
    switch (log_store_create(category, date, title, file_name))
    {
        case LogResult::Ok:
            close_popup();
            refresh_entries(file_name);
            return;
        case LogResult::InvalidDate:
            show_error("Enter a real date as MM-DD-YYYY.");
            break;
        case LogResult::InvalidTitle:
            show_error("Enter a title. It can't use < > : \" / \\ | ? * or end with a period.");
            break;
        case LogResult::AlreadyExists:
            show_error("An entry with this date and title already exists.");
            break;
        default:
            show_error("Could not create the entry.");
            break;
    }
    focus_input(active_input ? active_input : title_input);
}

// --- Edit ---

void LogsTab::open_edit_popup()
{
    if (popup || selected < 0 || !selected_editable) return;

    // Read it again so the editor never starts from an out-of-date copy.
    std::string contents;
    if (log_store_read(category, entries[selected], contents) != LogResult::Ok)
    {
        refresh_entries(entries[selected]);
        return;
    }

    popup_type = PopupType::Edit;
    editing_file = entries[selected];
    lv_obj_t * panel = create_popup(792, 270, display_name(editing_file).c_str());
    add_popup_button(panel, "Save", on_confirm_clicked, 110);
    add_popup_button(panel, "Cancel", on_cancel_clicked, 0);

    error_label = lv_label_create(panel);
    lv_obj_set_pos(error_label, 0, 26);
    lv_obj_set_style_text_color(error_label, lv_palette_main(LV_PALETTE_RED), 0);
    lv_label_set_text(error_label, "");

    edit_input = lv_textarea_create(panel);
    lv_obj_set_pos(edit_input, 0, 46);
    lv_obj_set_size(edit_input, 766, 198);
    lv_textarea_set_max_length(edit_input, LOG_MAX_CONTENT_BYTES);
    lv_textarea_set_text(edit_input, contents.c_str());
    lv_obj_add_event_cb(edit_input, on_input_event, LV_EVENT_CLICKED, this);

    create_keyboard();
    focus_input(edit_input);
}

void LogsTab::confirm_edit()
{
    const std::string file_name = editing_file;
    LogResult result = log_store_write(category, file_name, lv_textarea_get_text(edit_input));
    if (result == LogResult::Ok)
    {
        close_popup();
        refresh_entries(file_name);
        return;
    }

    show_error(result == LogResult::TooLarge ? "Too long to save (16 KB limit)." : "Could not save the entry.");
    focus_input(edit_input);
}

// --- Delete ---

void LogsTab::open_delete_popup()
{
    if (popup || selected < 0) return;

    popup_type = PopupType::Delete;
    lv_obj_t * panel = create_popup(520, 150, "Are you sure?");
    lv_obj_align(panel, LV_ALIGN_CENTER, 0, 0);
    add_popup_button(panel, "Delete", on_confirm_clicked, 110);
    add_popup_button(panel, "Cancel", on_cancel_clicked, 0);

    lv_obj_t * message = lv_label_create(panel);
    lv_obj_set_pos(message, 0, 52);
    lv_obj_set_width(message, 492);
    lv_label_set_long_mode(message, LV_LABEL_LONG_WRAP);
    const std::string text = "Delete \"" + display_name(entries[selected]) + "\"?";
    lv_label_set_text(message, text.c_str());

    error_label = lv_label_create(panel);
    lv_obj_set_pos(error_label, 0, 96);
    lv_obj_set_style_text_color(error_label, lv_palette_main(LV_PALETTE_RED), 0);
    lv_label_set_text(error_label, "");
}

void LogsTab::confirm_delete()
{
    if (selected < 0)
    {
        close_popup();
        return;
    }

    LogResult result = log_store_delete(category, entries[selected]);
    if (result == LogResult::Ok || result == LogResult::NotFound)
    {
        close_popup();
        refresh_entries("");
        return;
    }
    show_error("Could not delete the entry.");
}

void LogsTab::confirm_popup()
{
    switch (popup_type)
    {
        case PopupType::Add: confirm_add(); break;
        case PopupType::Edit: confirm_edit(); break;
        case PopupType::Delete: confirm_delete(); break;
        case PopupType::None: break;
    }
}

// --- LVGL event callbacks ---

void LogsTab::on_category_clicked(lv_event_t * e)
{
    lv_obj_t * item = static_cast<lv_obj_t *>(lv_event_get_current_target(e));
    tab_from(e)->select_category((int)(intptr_t)lv_obj_get_user_data(item));
}

void LogsTab::on_entry_clicked(lv_event_t * e)
{
    lv_obj_t * item = static_cast<lv_obj_t *>(lv_event_get_current_target(e));
    tab_from(e)->select_entry((int)(intptr_t)lv_obj_get_user_data(item));
}

void LogsTab::on_add_clicked(lv_event_t * e) { tab_from(e)->open_add_popup(); }
void LogsTab::on_edit_clicked(lv_event_t * e) { tab_from(e)->open_edit_popup(); }
void LogsTab::on_delete_clicked(lv_event_t * e) { tab_from(e)->open_delete_popup(); }
void LogsTab::on_confirm_clicked(lv_event_t * e) { tab_from(e)->confirm_popup(); }
void LogsTab::on_cancel_clicked(lv_event_t * e) { tab_from(e)->close_popup(); }

void LogsTab::on_input_event(lv_event_t * e)
{
    LogsTab * tab = tab_from(e);
    if (tab->keyboard) tab->focus_input(static_cast<lv_obj_t *>(lv_event_get_current_target(e)));
}

void LogsTab::on_keyboard_event(lv_event_t * e)
{
    LogsTab * tab = tab_from(e);
    if (lv_event_get_code(e) == LV_EVENT_READY) tab->confirm_popup();
    else tab->close_popup();
}
