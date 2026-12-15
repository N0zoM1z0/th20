#include "LaserParameters.hpp"

namespace th20 {

// 0x004C9300: adds a new laser to the front of the active list.
void LaserInf::register_laser(LaserDataInf* chosen) {
    auto* link = &chosen->link;
    link->initialize(chosen);
    auto* list = &active;
    list->prepend(&chosen->link);
    ++count;
}

} // namespace th20
