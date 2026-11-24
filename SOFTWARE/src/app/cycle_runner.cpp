#include "app/cycle_runner.h"

#include <algorithm>

#include "app/door_handler.h"
#include "app/software_components.h"

void CycleRunner::init(SoftwareComponents * software_components)
{
    door_handler = software_components->door_handler();
    pump_handler = software_components->pump_handler();
}

CycleStartFeedback CycleRunner::begin_cycles(uint32_t cycle_count, uint32_t cycle_duration_seconds)
{
    if (is_active()) return CycleStartFeedback::CyclesAlreadyActiveError;
    if (!door_handler->is_closed()) return CycleStartFeedback::SolventDoorIsOpenError;
    //if pump_handler->ready() return false;

    const uint64_t cycle_ms = (uint64_t)cycle_duration_seconds * 1000;
    const uint64_t total_ms = cycle_ms * cycle_count;
    if (cycle_ms == 0 || total_ms == 0 || total_ms > UINT32_MAX) return CycleStartFeedback::InvalidSettingsError;

    cycle_duration_ms = (uint32_t)cycle_ms;
    total_duration_ms = (uint32_t)total_ms;
    current_wash.cycles = cycle_count;
    current_wash.cycle_seconds = cycle_duration_seconds;
    for (uint32_t i = 0; i < cycle_count; i++) cycles.emplace_back(cycle_duration_ms);

    fluid_ms = 0;
    phase = RunPhase::Filling;
    return CycleStartFeedback::SuccessfulStart;
}

void CycleRunner::cancel_cycles()
{
    if (!can_cancel()) return;

    cycles.clear();
    cycle_duration_ms = 0;
    total_duration_ms = 0;
    phase = fluid_ms > 0 ? RunPhase::Draining : RunPhase::Idle;
}

CycleUpdateFeedback CycleRunner::update(uint32_t delta_time)
{
    if (phase == RunPhase::Idle) return CycleUpdateFeedback::NotStarted;

    CycleUpdateFeedback feedback = CycleUpdateFeedback::CyclesActive;

    // Time left over from one step carries into the next.
    while (delta_time > 0 && phase != RunPhase::Idle)
    {
        uint32_t step = 0;
        switch (phase)
        {
            case RunPhase::Filling:
                step = std::min(delta_time, FLUID_TRANSFER_MS - fluid_ms);
                fluid_ms += step;
                if (fluid_ms == FLUID_TRANSFER_MS) phase = RunPhase::Cycling;
                break;

            case RunPhase::Cycling:
                step = std::min(delta_time, cycles.front().get_time_left());
                if (cycles.front().update(step) == CycleStatus::Done) cycles.pop_front();
                if (cycles.empty())
                {
                    finished_wash = current_wash;
                    has_finished_wash = true;
                    feedback = CycleUpdateFeedback::Done;
                    phase = RunPhase::Draining;
                }
                break;

            case RunPhase::Draining:
                step = std::min(delta_time, fluid_ms);
                fluid_ms -= step;
                if (fluid_ms == 0) phase = RunPhase::Idle;
                break;

            case RunPhase::Idle:
                break;
        }
        delta_time -= step;
    }
    return feedback;
}

bool CycleRunner::take_completed_wash(CompletedWash & wash)
{
    if (!has_finished_wash) return false;

    wash = finished_wash;
    has_finished_wash = false;
    return true;
}

uint32_t CycleRunner::get_cycle_time_left() const
{
    return cycles.empty() ? 0 : cycles.front().get_time_left();
}

uint32_t CycleRunner::get_total_time_left() const
{
    if (cycles.empty()) return 0;
    return (uint32_t)(cycles.size() - 1) * cycle_duration_ms + cycles.front().get_time_left();
}
