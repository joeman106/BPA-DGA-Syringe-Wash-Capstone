#include "wash.h"

#include "../hardware_interfaces/hal.h"

struct WashStep {
    WashState state;
    uint32_t duration_ms;
};

// TODO: replace with the real procedure/timings
static const WashStep STEPS[] = {
    {WashState::Rinse, 5000},
    {WashState::Flush, 5000},
    {WashState::Dry, 4000},
};
static const uint8_t STEP_COUNT = sizeof(STEPS) / sizeof(STEPS[0]);

static WashState state = WashState::Idle;
static uint8_t step_index = 0;
static uint32_t step_started_ms = 0;

static void all_off() {
    hal_set_pump(false);
    for (uint8_t v = 0; v < VALVE_COUNT; v++) {
        hal_set_valve((Valve)v, false);
    }
}

static void enter_step(uint8_t index) {
    step_index = index;
    step_started_ms = hal_millis();
    state = STEPS[index].state;

    all_off();
    switch (state) {
        case WashState::Rinse:
            hal_set_valve(VALVE_SOLVENT, true);
            hal_set_pump(true);
            break;
        case WashState::Flush:
            hal_set_valve(VALVE_WASTE, true);
            hal_set_pump(true);
            break;
        case WashState::Dry:
            hal_set_valve(VALVE_AIR, true);
            break;
        default:
            break;
    }
}

void wash_start() {
    if (state == WashState::Idle || state == WashState::Done) {
        enter_step(0);
    }
}

void wash_stop() {
    all_off();
    state = WashState::Idle;
}

void wash_update() {
    if (state == WashState::Idle || state == WashState::Done) {
        return;
    }

    if (hal_millis() - step_started_ms >= STEPS[step_index].duration_ms) {
        if (step_index + 1 < STEP_COUNT) {
            enter_step(step_index + 1);
        } else {
            all_off();
            state = WashState::Done;
        }
    }
}

WashState wash_state() {
    return state;
}

const char *wash_state_name(WashState s) {
    switch (s) {
        case WashState::Idle: return "Idle";
        case WashState::Rinse: return "Rinsing";
        case WashState::Flush: return "Flushing";
        case WashState::Dry: return "Drying";
        case WashState::Done: return "Done";
    }
    return "?";
}

uint8_t wash_progress() {
    if (state == WashState::Idle) return 0;
    if (state == WashState::Done) return 100;

    uint32_t total_ms = 0;
    uint32_t done_ms = 0;
    for (uint8_t i = 0; i < STEP_COUNT; i++) {
        total_ms += STEPS[i].duration_ms;
        if (i < step_index) done_ms += STEPS[i].duration_ms;
    }
    uint32_t in_step = hal_millis() - step_started_ms;
    if (in_step > STEPS[step_index].duration_ms) in_step = STEPS[step_index].duration_ms;
    done_ms += in_step;

    return (uint8_t)(done_ms * 100 / total_ms);
}
