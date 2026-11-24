#pragma once

#include <filesystem>

// The SOFTWARE folder. Found from program.exe's location (.pio/build/native),
// so data files work no matter which folder the simulator is started from.
std::filesystem::path sim_software_root();
