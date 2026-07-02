#include "helpers.h"
bool last_packet = false;
bool get_packet(plane_packet* ptr)
{
    last_packet = !last_packet;
    return true;
}
