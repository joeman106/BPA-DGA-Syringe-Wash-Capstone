#include "app/network_handler.h"
#include "app/software_components.h"

void NetworkHandler::init(SoftwareComponents * software_components)
{
    runtime_data = software_components->runtime_data();
    cycle_runner = software_components->cycle_runner();
}
