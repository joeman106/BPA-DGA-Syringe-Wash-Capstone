#pragma once

#include <cstdint>

enum class CycleStatus
{
    Waiting,
    Active,
    Done,
};

// A cycle with stored time left (in ms)
class Cycle
{
    private:
    uint32_t time_left;
    CycleStatus status;

    public:
    Cycle(uint32_t time_to_run);

    // Advances the cycle by delta_time (ms) and returns its new status.
    CycleStatus update(uint32_t delta_time);

    uint32_t get_time_left() const { return time_left; }
};
