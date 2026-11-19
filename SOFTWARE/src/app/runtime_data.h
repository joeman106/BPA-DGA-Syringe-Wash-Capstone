#pragma once

class SoftwareComponents;

class RuntimeData
{
    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * software_components);
};
