#ifdef SIMULATOR

// Simulator log storage: plain files in SOFTWARE/logs/<category>/.

#include "hardware_interfaces/log_store.h"
#include "hardware_interfaces/sim_paths.h"

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <system_error>

namespace fs = std::filesystem;

static std::string to_utf8(const fs::path &path)
{
    const auto text = path.u8string();
    return std::string(text.begin(), text.end());
}

static fs::path from_utf8(const std::string &text)
{
    int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0);
    std::wstring wide(length, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), wide.data(), length);
    return fs::path(wide);
}

static std::string lowercase(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return (char)std::tolower(c); });
    return text;
}

static std::string without_txt(std::string name)
{
    static const std::string EXTENSION = ".txt";
    if (name.size() > EXTENSION.size() && name.compare(name.size() - EXTENSION.size(), EXTENSION.size(), EXTENSION) == 0)
        name.resize(name.size() - EXTENSION.size());
    return name;
}

// Ignores case and compares numbers by value, so "date", "date-2", "date-10"
// list in that order.
static bool name_comes_first(const std::string &a, const std::string &b)
{
    const std::string x = without_txt(lowercase(a)), y = without_txt(lowercase(b));
    const auto is_digit = [](char c) { return std::isdigit((unsigned char)c) != 0; };

    size_t i = 0, j = 0;
    while (i < x.size() && j < y.size())
    {
        if (is_digit(x[i]) && is_digit(y[j]))
        {
            size_t i_end = i, j_end = j;
            while (i_end < x.size() && is_digit(x[i_end])) i_end++;
            while (j_end < y.size() && is_digit(y[j_end])) j_end++;
            while (i + 1 < i_end && x[i] == '0') i++;
            while (j + 1 < j_end && y[j] == '0') j++;

            const std::string left = x.substr(i, i_end - i), right = y.substr(j, j_end - j);
            if (left.size() != right.size()) return left.size() < right.size();
            if (left != right) return left < right;
            i = i_end;
            j = j_end;
        }
        else
        {
            if (x[i] != y[j]) return x[i] < y[j];
            i++;
            j++;
        }
    }
    if ((x.size() - i) != (y.size() - j)) return (x.size() - i) < (y.size() - j);
    return a < b;
}

static fs::path logs_root()
{
    return sim_software_root() / "logs";
}

static fs::path category_dir(LogCategory category)
{
    switch (category)
    {
        case LogCategory::Washes: return logs_root() / "washes";
        case LogCategory::SolventRefills: return logs_root() / "solvent_refills";
        case LogCategory::Maintenance: return logs_root() / "maintenance";
        case LogCategory::Notes: return logs_root() / "notes";
    }
    return logs_root();
}

// Rejects anything that could point outside the category folder.
static bool is_plain_file_name(const std::string &name)
{
    return !name.empty() && name != "." && name != ".." &&
           name.find_first_of("/\\:") == std::string::npos;
}

static bool is_valid_date(const std::string &date)
{
    if (date.size() != 10 || date[2] != '-' || date[5] != '-') return false;
    for (size_t i = 0; i < date.size(); i++)
    {
        if (i != 2 && i != 5 && !std::isdigit((unsigned char)date[i])) return false;
    }

    int month = std::stoi(date.substr(0, 2));
    int day = std::stoi(date.substr(3, 2));
    int year = std::stoi(date.substr(6, 4));
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;

    static const int DAYS[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    int days_in_month = DAYS[month - 1] + (month == 2 && leap ? 1 : 0);
    return day <= days_in_month;
}

static bool is_valid_title(const std::string &title)
{
    if (title.empty() || title.size() > LOG_MAX_TITLE_LENGTH) return false;
    if (title.front() == ' ' || title.back() == ' ' || title.back() == '.') return false;
    for (unsigned char c : title)
    {
        if (c < 0x20 || c > 0x7E || std::strchr("<>:\"/\\|?*", c)) return false;
    }
    return true;
}

void log_store_init()
{
    std::error_code error;
    for (LogCategory category : {LogCategory::Washes, LogCategory::SolventRefills,
                                 LogCategory::Maintenance, LogCategory::Notes})
    {
        fs::create_directories(category_dir(category), error);
    }
}

std::vector<std::string> log_store_list(LogCategory category)
{
    std::vector<std::string> names;
    std::error_code error;
    for (fs::directory_iterator it(category_dir(category), error), end; !error && it != end; it.increment(error))
    {
        std::error_code type_error;
        if (it->is_regular_file(type_error)) names.push_back(to_utf8(it->path().filename()));
    }

    std::sort(names.begin(), names.end(), name_comes_first);
    return names;
}

LogResult log_store_read(LogCategory category, const std::string &file_name, std::string &contents)
{
    contents.clear();
    if (!is_plain_file_name(file_name)) return LogResult::NotFound;

    std::ifstream file(category_dir(category) / from_utf8(file_name), std::ios::binary);
    if (!file) return LogResult::NotFound;

    contents.resize(LOG_MAX_CONTENT_BYTES + 1);
    file.read(contents.data(), (std::streamsize)contents.size());
    if (file.bad()) return LogResult::IoError;
    contents.resize((size_t)file.gcount());

    bool too_large = contents.size() > LOG_MAX_CONTENT_BYTES;
    if (too_large)
    {
        size_t end = LOG_MAX_CONTENT_BYTES;
        while (end > 0 && ((unsigned char)contents[end] & 0xC0) == 0x80) end--;  // keep UTF-8 whole
        contents.resize(end);
    }

    contents.erase(std::remove(contents.begin(), contents.end(), '\r'), contents.end());
    contents.erase(std::find(contents.begin(), contents.end(), '\0'), contents.end());
    return too_large ? LogResult::TooLarge : LogResult::Ok;
}

LogResult log_store_write(LogCategory category, const std::string &file_name, const std::string &contents)
{
    if (!is_plain_file_name(file_name)) return LogResult::NotFound;
    if (contents.size() > LOG_MAX_CONTENT_BYTES) return LogResult::TooLarge;

    // Write to a temporary file first, so a failed save can't damage the entry.
    const fs::path target = category_dir(category) / from_utf8(file_name);
    fs::path temporary = target;
    temporary += L".saving";
    {
        std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
        file.write(contents.data(), (std::streamsize)contents.size());
        file.close();
        if (!file)
        {
            std::error_code ignored;
            fs::remove(temporary, ignored);
            return LogResult::IoError;
        }
    }

    std::error_code error;
    fs::rename(temporary, target, error);
    if (error)
    {
        std::error_code ignored;
        fs::remove(temporary, ignored);
        return LogResult::IoError;
    }
    return LogResult::Ok;
}

LogResult log_store_delete(LogCategory category, const std::string &file_name)
{
    if (!is_plain_file_name(file_name)) return LogResult::NotFound;

    std::error_code error;
    bool removed = fs::remove(category_dir(category) / from_utf8(file_name), error);
    if (error) return LogResult::IoError;
    return removed ? LogResult::Ok : LogResult::NotFound;
}

LogResult log_store_create(LogCategory category, const std::string &date, const std::string &title,
                           std::string &file_name)
{
    if (!is_valid_date(date)) return LogResult::InvalidDate;
    if (!is_valid_title(title)) return LogResult::InvalidTitle;

    const std::string name = date + "-" + title + ".txt";
    const std::string lower_name = lowercase(name);
    for (const std::string &existing : log_store_list(category))
    {
        if (lowercase(existing) == lower_name) return LogResult::AlreadyExists;
    }

    std::error_code error;
    fs::create_directories(category_dir(category), error);
    std::ofstream file(category_dir(category) / from_utf8(name), std::ios::binary);
    if (!file) return LogResult::IoError;

    file_name = name;
    return LogResult::Ok;
}

LogResult log_store_add_dated(LogCategory category, const std::string &date, const std::string &contents,
                              std::string &file_name)
{
    if (!is_valid_date(date)) return LogResult::InvalidDate;

    std::vector<std::string> taken = log_store_list(category);
    for (std::string &existing : taken) existing = lowercase(existing);

    static const int MAX_ENTRIES_PER_DATE = 9999;
    for (int number = 1; number <= MAX_ENTRIES_PER_DATE; number++)
    {
        const std::string name = date + (number == 1 ? "" : "-" + std::to_string(number)) + ".txt";
        if (std::find(taken.begin(), taken.end(), lowercase(name)) != taken.end()) continue;

        std::error_code error;
        fs::create_directories(category_dir(category), error);
        const LogResult result = log_store_write(category, name, contents);
        if (result == LogResult::Ok) file_name = name;
        return result;
    }
    return LogResult::AlreadyExists;
}

#endif
