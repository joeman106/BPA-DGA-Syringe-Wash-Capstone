#ifdef SIMULATOR

// Simulator storage: no USB devices, and "This Device" is a pretend 16 MB drive
// whose used space is the real size of the logs and settings folders.

#include "hardware_interfaces/sim_paths.h"
#include "hardware_interfaces/storage_info.h"

#include <filesystem>
#include <system_error>

namespace fs = std::filesystem;

static const uint64_t THIS_DEVICE_BYTES = 16ULL * 1024 * 1024;

static uint64_t folder_bytes(const fs::path & folder)
{
    uint64_t total = 0;
    std::error_code error;
    for (fs::recursive_directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
    {
        std::error_code entry_error;
        if (!it->is_regular_file(entry_error)) continue;
        const uint64_t size = it->file_size(entry_error);
        if (!entry_error) total += size;
    }
    return total;
}

StorageInfo storage_get_info(StorageDevice device)
{
    StorageInfo info;
    if (device != StorageDevice::ThisDevice) return info;

    const uint64_t used = folder_bytes(sim_software_root() / "logs") + folder_bytes(sim_software_root() / "settings");
    info.available = true;
    info.free_kb = used >= THIS_DEVICE_BYTES ? 0 : (uint32_t)((THIS_DEVICE_BYTES - used) / 1024);
    return info;
}

#endif
