#pragma once

#include <cstdint>

// What the GUI needs to know about a storage device. The GIGA can provide its
// own version later. The simulator's is storage_info_sim.cpp.

enum class StorageDevice
{
    UsbA,
    UsbC,
    ThisDevice,
};

struct StorageInfo
{
    bool available = false;
    uint32_t free_kb = 0;
};

StorageInfo storage_get_info(StorageDevice device);
