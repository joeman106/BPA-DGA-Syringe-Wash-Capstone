#pragma once

#include <map>
#include <string>

// Saved settings as key/value text pairs. The GUI only uses this interface, so
// the GIGA can provide its own version later. The simulator's is
// settings_store_sim.cpp.

// Returns an empty map if nothing has been saved yet.
std::map<std::string, std::string> settings_store_load();

// Replaces the saved settings. Returns false if they couldn't be written.
bool settings_store_save(const std::map<std::string, std::string> & settings);
