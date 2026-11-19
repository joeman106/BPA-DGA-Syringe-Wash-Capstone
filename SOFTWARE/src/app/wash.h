#pragma once

#include <stdint.h>

/*
 * Wash cycle state machine. Hardware-independent: drives the HAL only.
 * Step order and durations are placeholders until the wash procedure is final.
 */

enum class WashState : uint8_t {
    Idle,
    Rinse,
    Flush,
    Dry,
    Done
};

void wash_start();
void wash_stop();

// Call often from the main loop
void wash_update();

WashState wash_state();
const char *wash_state_name(WashState state);

// 0-100 across the whole cycle
uint8_t wash_progress();
