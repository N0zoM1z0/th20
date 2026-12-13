#include "StoneYellowReimu2.hpp"
#include "StoneYellowMarisa2.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
extern const char yellow_reimu2_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponyellow2.cpp:81 StoneYellowReimu2Inf";
extern const char yellow_marisa2_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponyellow2_m.cpp:81 StoneYellowMarisa2Inf";

Weapon* create_yellow_2_reimu_weapon() {
    return process_allocator->allocate_object<::StoneYellowReimu2Inf>(yellow_reimu2_allocation_label);
}
Weapon* create_yellow_2_marisa_weapon() {
    return process_allocator->allocate_object<::StoneYellowMarisa2Inf>(yellow_marisa2_allocation_label);
}
}
