#pragma once

// Forward declarations: only pointers to these, so no includes needed.
class SoftwareComponents;
class RuntimeData;
class CycleRunner;

class NetworkHandler
{
    private:
    RuntimeData * runtime_data = nullptr;
    CycleRunner * cycle_runner = nullptr;

    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * software_components);
};
