#pragma once

#include <memory>

// Forward declarations: the full classes are only needed in the .cpp,
// where the components are created and destroyed.
class CycleRunner;
class DoorHandler;
class GuiHandler;
class NetworkHandler;
class PumpHandler;
class RuntimeData;

// Owns every software component and lets them find each other.
class SoftwareComponents
{
    private:
    std::unique_ptr<CycleRunner> _cycle_runner;
    std::unique_ptr<DoorHandler> _door_handler;
    std::unique_ptr<GuiHandler> _gui_handler;
    std::unique_ptr<NetworkHandler> _network_handler;
    std::unique_ptr<PumpHandler> _pump_handler;
    std::unique_ptr<RuntimeData> _runtime_data;

    public:
    // Creates every component, then calls init() on each to connect them.
    SoftwareComponents();
    // Defined in the .cpp: unique_ptr needs the full classes to delete them.
    ~SoftwareComponents();

    // Used for one component accessing another's public data/methods.
    CycleRunner * cycle_runner() { return _cycle_runner.get(); }
    DoorHandler * door_handler() { return _door_handler.get(); }
    GuiHandler * gui_handler() { return _gui_handler.get(); }
    NetworkHandler * network_handler() { return _network_handler.get(); }
    PumpHandler * pump_handler() { return _pump_handler.get(); }
    RuntimeData * runtime_data() { return _runtime_data.get(); }
};
