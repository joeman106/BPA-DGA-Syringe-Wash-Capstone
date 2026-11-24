#pragma once

#include <cstdint>
#include <list>

#include "app/cycle.h"
class SoftwareComponents;
class DoorHandler;
class PumpHandler;

// Time for the simulated fluid to fully fill or fully empty the enclosure.
static const uint32_t FLUID_TRANSFER_MS = 5000;

enum class CycleStartFeedback
{
    SolventDoorIsOpenError,
    TankDoorIsOpenError,
    TemperatureTooHighError,
    CyclesAlreadyActiveError,
    InvalidSettingsError,
    SuccessfulStart,
};

enum class CycleUpdateFeedback
{
    NotStarted,
    CyclesActive,
    Done,
    EmergencyShutdown,
};

// A run goes Filling -> Cycling -> Draining -> Idle. Canceling skips to Draining.
enum class RunPhase
{
    Idle,
    Filling,
    Cycling,
    Draining,
};

// A series of cycles that ran to the end.
struct CompletedWash
{
    uint32_t cycles = 0;
    uint32_t cycle_seconds = 0;
};

class CycleRunner
{
    private:
    std::list<Cycle> cycles;
    DoorHandler * door_handler = nullptr;
    PumpHandler * pump_handler = nullptr;
    RunPhase phase = RunPhase::Idle;
    uint32_t fluid_ms = 0;  // 0 = enclosure empty, FLUID_TRANSFER_MS = full
    uint32_t cycle_duration_ms = 0;
    uint32_t total_duration_ms = 0;
    CompletedWash current_wash;
    CompletedWash finished_wash;
    bool has_finished_wash = false;

    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * software_components);

    CycleStartFeedback begin_cycles(uint32_t cycle_count, uint32_t cycle_duration_seconds);

    // Stops the countdown and drains whatever fluid has been moved so far.
    void cancel_cycles();

    // Advances the run by delta_time (ms). Returns Done once, on the pass where
    // the last cycle's countdown finishes (draining still follows).
    CycleUpdateFeedback update(uint32_t delta_time);

    // Hands over a finished series once, so it's only logged once.
    bool take_completed_wash(CompletedWash & wash);

    bool is_active() const { return phase != RunPhase::Idle; }
    bool can_cancel() const { return phase == RunPhase::Filling || phase == RunPhase::Cycling; }
    bool is_transferring() const { return phase == RunPhase::Filling || phase == RunPhase::Draining; }
    uint32_t get_fluid_ms() const { return fluid_ms; }
    uint32_t get_cycles_left() const { return (uint32_t)cycles.size(); }
    uint32_t get_cycle_duration() const { return cycle_duration_ms; }
    uint32_t get_total_duration() const { return total_duration_ms; }
    uint32_t get_cycle_time_left() const;
    uint32_t get_total_time_left() const;
};
