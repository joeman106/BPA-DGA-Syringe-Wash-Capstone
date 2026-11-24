#ifdef SIMULATOR

#include "hal.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>

static const char *VALVE_NAMES[VALVE_COUNT] = {"solvent", "waste", "air"};

static bool pump_on = false;
static std::chrono::steady_clock::time_point start_time;

void hal_init() {
    start_time = std::chrono::steady_clock::now();
    printf("[hal_sim] init\n");
}

void hal_set_pump(bool on) {
    if (on != pump_on) {
        printf("[hal_sim] pump %s\n", on ? "ON" : "OFF");
    }
    pump_on = on;
}

void hal_set_valve(Valve valve, bool open) {
    printf("[hal_sim] valve %s %s\n", VALVE_NAMES[valve], open ? "OPEN" : "CLOSED");
}

uint32_t hal_read_flow_ml_per_min() {
    // ~50 mL/min with a little noise while the pump runs
    return pump_on ? 48 + (rand() % 5) : 0;
}

bool hal_door_closed() {
    return true;  // the simulated door is always closed
}

uint32_t hal_millis() {
    auto elapsed = std::chrono::steady_clock::now() - start_time;
    return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
}

#endif
