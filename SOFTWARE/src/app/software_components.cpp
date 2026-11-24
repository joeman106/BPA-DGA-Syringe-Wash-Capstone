#include "app/software_components.h"

#include "app/cycle_runner.h"
#include "app/door_handler.h"
#include "app/gui_handler.h"
#include "app/network_handler.h"
#include "app/pump_handler.h"
#include "app/runtime_data.h"

SoftwareComponents::SoftwareComponents()
{
    // 1. Create everything first...
    _cycle_runner = std::make_unique<CycleRunner>();
    _door_handler = std::make_unique<DoorHandler>();
    _gui_handler = std::make_unique<GuiHandler>();
    _network_handler = std::make_unique<NetworkHandler>();
    _pump_handler = std::make_unique<PumpHandler>();
    _runtime_data = std::make_unique<RuntimeData>();

    // 2. ...then connect them, so every pointer a component asks for is valid.
    _cycle_runner->init(this);
    _door_handler->init(this);
    _gui_handler->init(this);
    _network_handler->init(this);
    _pump_handler->init(this);
    _runtime_data->init(this);
}

SoftwareComponents::~SoftwareComponents() = default;
