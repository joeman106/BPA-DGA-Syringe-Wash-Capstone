#ifdef SIMULATOR

#include "hardware_interfaces/sim_paths.h"

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

std::filesystem::path sim_software_root()
{
    wchar_t exe[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return std::filesystem::path(".");
    return std::filesystem::path(exe).parent_path().parent_path().parent_path().parent_path();
}

#endif
