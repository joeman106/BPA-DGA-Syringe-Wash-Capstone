#include "app/cycle.h"

Cycle::Cycle(uint32_t time_to_run)
{
    time_left = time_to_run;
    status = CycleStatus::Waiting;
}

CycleStatus Cycle::update(uint32_t delta_time)
{
    time_left = delta_time >= time_left ? 0 : time_left - delta_time;
    status = time_left == 0 ? CycleStatus::Done : CycleStatus::Active;
    return status;
}
