#include "app/cycle.h"

Cycle::Cycle(uint32_t time_to_run)
{
    time_left = time_to_run;
    status = CycleStatus::Waiting;
}

CycleStatus Cycle::update(uint32_t delta_time)
{
    time_left -= delta_time;
    if (time_left <= 0)
        return CycleStatus::Done;
    else
        return CycleStatus::Active;
}
