#include "app/cycle_runner.h"
#include "app/software_components.h"

void CycleRunner::init(SoftwareComponents * software_components)
{
    door_handler = software_components->door_handler();
    pump_handler = software_components->pump_handler();
}

CycleStartFeedback CycleRunner::begin_cycles(uint32_t cycle_count, uint32_t cycle_duration_minutes)
{
    //if door_handler->door_open() return false;
    //if pump_handler->ready() return false;
    return CycleStartFeedback::SuccessfulStart;
}
