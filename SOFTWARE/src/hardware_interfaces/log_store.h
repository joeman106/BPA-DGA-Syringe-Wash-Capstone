#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Log file storage. The GUI only uses this interface, so the GIGA can provide
// its own version (USB/flash) later. The simulator's is log_store_sim.cpp.
//
// An entry is identified by its file name, e.g. "11-24-2026-Refill.txt".

enum class LogCategory
{
    Washes,
    SolventRefills,
    Maintenance,
    Notes,
};

enum class LogResult
{
    Ok,
    InvalidDate,
    InvalidTitle,
    AlreadyExists,
    NotFound,
    TooLarge,  // read only: contents were cut off at LOG_MAX_CONTENT_BYTES
    IoError,
};

// Largest entry the GUI will show or save.
static const size_t LOG_MAX_CONTENT_BYTES = 16 * 1024;
static const size_t LOG_MAX_TITLE_LENGTH = 48;

// Creates the category folders if they don't exist.
void log_store_init();

// File names in a category, sorted by name (ignoring case).
std::vector<std::string> log_store_list(LogCategory category);

LogResult log_store_read(LogCategory category, const std::string &file_name, std::string &contents);
LogResult log_store_write(LogCategory category, const std::string &file_name, const std::string &contents);
LogResult log_store_delete(LogCategory category, const std::string &file_name);

// Creates an empty "{date}-{title}.txt". date must be a real MM-DD-YYYY date.
// Names that differ only by case count as duplicates.
LogResult log_store_create(LogCategory category, const std::string &date, const std::string &title,
                           std::string &file_name);

// Creates "{date}.txt" with these contents. If that name is taken, uses
// "{date}-2.txt", "{date}-3.txt", and so on.
LogResult log_store_add_dated(LogCategory category, const std::string &date, const std::string &contents,
                              std::string &file_name);
