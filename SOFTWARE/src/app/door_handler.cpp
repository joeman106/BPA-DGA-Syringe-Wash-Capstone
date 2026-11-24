#include "app/door_handler.h"
#include "app/software_components.h"
#include "hardware_interfaces/hal.h"

void DoorHandler::init(SoftwareComponents * software_components)
{
}

bool DoorHandler::is_closed() const
{
    return hal_door_closed();
}
