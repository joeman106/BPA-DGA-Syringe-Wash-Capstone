/*
    This file includes Claude-generated code
*/
#include "app/gui_handler.h"
#include "app/cycle_runner.h"
#include "app/software_components.h"

void GuiHandler::init(SoftwareComponents * components)
{
    software_components = components;
}

void GuiHandler::begin()
{
    config_tab.begin();
    logs_tab.begin();
    wash_tab.begin(software_components->cycle_runner(), software_components->door_handler());
}

void GuiHandler::update(uint32_t delta_time)
{
    config_tab.update(delta_time);

    CompletedWash wash;
    if (software_components->cycle_runner()->take_completed_wash(wash))
        logs_tab.add_wash_entry(wash.cycles, wash.cycle_seconds);

    wash_tab.update();
}
