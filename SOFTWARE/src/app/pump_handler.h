#pragma once

class SoftwareComponents;

class PumpHandler
{
    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * software_components);
};
