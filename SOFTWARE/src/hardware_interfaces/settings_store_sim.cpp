#ifdef SIMULATOR

// Simulator settings storage: "key=value" lines in SOFTWARE/settings/settings.txt.

#include "hardware_interfaces/settings_store.h"
#include "hardware_interfaces/sim_paths.h"

#include <filesystem>
#include <fstream>
#include <system_error>

namespace fs = std::filesystem;

static fs::path settings_file()
{
    return sim_software_root() / "settings" / "settings.txt";
}

std::map<std::string, std::string> settings_store_load()
{
    std::map<std::string, std::string> settings;
    std::ifstream file(settings_file());

    std::string line;
    while (std::getline(file, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        const size_t separator = line.find('=');
        if (separator == std::string::npos || separator == 0) continue;
        settings[line.substr(0, separator)] = line.substr(separator + 1);
    }
    return settings;
}

bool settings_store_save(const std::map<std::string, std::string> & settings)
{
    const fs::path target = settings_file();
    std::error_code error;
    fs::create_directories(target.parent_path(), error);
    if (error) return false;

    // Write to a temporary file first, so a failed save can't damage the settings.
    fs::path temporary = target;
    temporary += L".saving";
    {
        std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
        for (const auto & setting : settings) file << setting.first << '=' << setting.second << '\n';
        file.close();
        if (!file)
        {
            fs::remove(temporary, error);
            return false;
        }
    }

    fs::rename(temporary, target, error);
    if (error)
    {
        std::error_code ignored;
        fs::remove(temporary, ignored);
        return false;
    }
    return true;
}

#endif
