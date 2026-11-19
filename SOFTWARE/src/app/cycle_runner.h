#pragma once

#include <cstdint>
#include <list>

#include "app/cycle.h"
class SoftwareComponents;
class DoorHandler;
class PumpHandler;

enum class CycleStartFeedback
{
    SolventDoorIsOpenError,
    TankDoorIsOpenError,
    TemperatureTooHighError,
    CyclesAlreadyActiveError,
    SuccessfulStart,
};

enum class CycleUpdateFeedback
{
    NotStarted,
    CyclesActive,
    Done,
    EmergencyShutdown,
};

class CycleRunner
{
    private:
    std::list<Cycle> cycles;
    DoorHandler * door_handler = nullptr;
    PumpHandler * pump_handler = nullptr;

    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * software_components);

    CycleStartFeedback begin_cycles(uint32_t cycle_count, uint32_t cycle_duration_minutes);
    CycleUpdateFeedback update(uint32_t delta_time);
};
