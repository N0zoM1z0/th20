#include "GameplayProtocol.hpp"
#include "StoneBlueFirst.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "StoneOptionPositions.hpp"
#include "WeaponStoneInfo.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
std::int32_t weapon_phase_duration();
std::uint8_t weapon_shooting_suppressed();

void WeaponStoneInf::set_phase_shot_active() { phase_shot_active = 1; }
std::uint32_t PlayerShotController::emitted_shot_this_frame() const {
    return (shot_flags.bits >> shot_controller_flag::shot_input_this_frame_bit) & 1u;
}
}

using namespace th20;

#define STONE_WEAPON_OWNER StoneBlueReimuInf
#include "StoneWeaponOptionShooting.inc"
#undef STONE_WEAPON_OWNER
#define STONE_WEAPON_OWNER StoneBlueMarisaInf
#include "StoneWeaponOptionShooting.inc"
#undef STONE_WEAPON_OWNER

#define BLUE_FIRST_OWNER StoneBlueReimuInf
#define BLUE_OPTION_MOTION update_blue_reimu_motion
#include "StoneBlueFirstBehavior.inc"
#undef BLUE_OPTION_MOTION
#undef BLUE_FIRST_OWNER
#define BLUE_FIRST_OWNER StoneBlueMarisaInf
#define BLUE_OPTION_MOTION update_blue_marisa_motion
#include "StoneBlueFirstBehavior.inc"
#undef BLUE_OPTION_MOTION
#undef BLUE_FIRST_OWNER

namespace th20 {
extern const char blue_reimu_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponblue.cpp:39 StoneBlueReimuInf";
extern const char blue_marisa_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponblue_m.cpp:39 StoneBlueMarisaInf";
Weapon* create_blue_reimu_weapon() {
    return process_allocator->allocate_object<::StoneBlueReimuInf>(blue_reimu_allocation_label);
}
Weapon* create_blue_marisa_weapon() {
    return process_allocator->allocate_object<::StoneBlueMarisaInf>(blue_marisa_allocation_label);
}
}
