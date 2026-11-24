#pragma once

class SoftwareComponents;

class DoorHandler
{
    public:
    // Called by SoftwareComponents after every component exists.
    void init(SoftwareComponents * software_components);

    bool is_closed() const;
};
