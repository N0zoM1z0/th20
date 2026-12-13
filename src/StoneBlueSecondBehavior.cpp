#include "StoneBlueReimu2.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "StoneOptionPositions.hpp"
#include "AnimationFile.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
std::uint8_t weapon_shooting_suppressed();
void __fastcall cancel_animation_handle(const AnimationHandle&);
extern const float native_screen_height_448_56d7c0;
}
using namespace th20;

#define STONE_WEAPON_OWNER StoneBlueReimu2Inf
#include "StoneWeaponOptionShooting.inc"
#undef STONE_WEAPON_OWNER
#define STONE_WEAPON_OWNER StoneBlueMarisa2Inf
#include "StoneWeaponOptionShooting.inc"
#undef STONE_WEAPON_OWNER

#define BLUE_SECOND_OWNER StoneBlueReimu2Inf
#include "StoneBlueSecondBehavior.inc"
#undef BLUE_SECOND_OWNER
#define BLUE_SECOND_OWNER StoneBlueMarisa2Inf
#include "StoneBlueSecondBehavior.inc"
#undef BLUE_SECOND_OWNER

void StoneBlueReimu2Inf::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    phase_animation.retire();
    phase_y = native_screen_height_448_56d7c0;
    Vector3 position(0.0f, phase_y, 0.0f);
    phase_animation = player(0)->animation_file_ref()->spawn("pl00", 25, position, 0.0f, -1, nullptr);
}
void StoneBlueMarisa2Inf::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    phase_animation.retire();
    phase_y = native_screen_height_448_56d7c0;
    Vector3 position(0.0f, phase_y, 0.0f);
    phase_animation = player(0)->animation_file_ref()->spawn("pl01", 24, position, 0.0f, -1, nullptr);
}

namespace th20 {
extern const char blue_reimu2_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponblue2.cpp:51 StoneBlueReimu2Inf";
extern const char blue_marisa2_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponblue2_m.cpp:52 StoneBlueMarisa2Inf";
Weapon* create_blue_2_reimu_weapon() {
    return process_allocator->allocate_object<::StoneBlueReimu2Inf>(blue_reimu2_allocation_label);
}
Weapon* create_blue_2_marisa_weapon() {
    return process_allocator->allocate_object<::StoneBlueMarisa2Inf>(blue_marisa2_allocation_label);
}
}
