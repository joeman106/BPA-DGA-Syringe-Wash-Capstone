#pragma once

#include <stdint.h>

/*
 * Hardware abstraction layer.
 *
 * The wash logic and UI only talk to pumps, valves and sensors through these
 * functions. hal_sim.cpp fakes them for the Windows simulator; a GIGA version
 * (hal_giga.cpp) will drive the real hardware.
 */

enum Valve : uint8_t {
    VALVE_SOLVENT = 0,
    VALVE_WASTE,
    VALVE_AIR,
    VALVE_COUNT
};

void hal_init();

void hal_set_pump(bool on);
void hal_set_valve(Valve valve, bool open);

// Flow through the syringe line, in mL/min
uint32_t hal_read_flow_ml_per_min();

// True while the enclosure door is closed
bool hal_door_closed();

// Milliseconds since startup
uint32_t hal_millis();
