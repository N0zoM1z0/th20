#include "FloatConstants.hpp"
#include "StoneGreenFirst.hpp"
#include "Animation.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "StoneOptionPositions.hpp"
#include "Item.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
std::int32_t weapon_phase_duration();
std::uint8_t weapon_shooting_suppressed();
extern const float front_hide_y;

void PlayerOption::update_green_first_motion() {
    fixed_position = context->player()->focus_toggle_position + offsets[1];
}
}

using namespace th20;

#define GREEN_FIRST_VARIANT
#define GREEN_SECOND_OWNER StoneGreenReimuInf
#include "StoneGreenSecondBehavior.inc"
#include "StoneGreenFirstPhase.inc"
#undef GREEN_SECOND_OWNER
#define GREEN_SECOND_OWNER StoneGreenMarisaInf
#include "StoneGreenSecondBehavior.inc"
#include "StoneGreenFirstPhase.inc"
#undef GREEN_SECOND_OWNER
#undef GREEN_FIRST_VARIANT

namespace th20 {
extern const char green_reimu_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weapongreen.cpp:59 StoneGreenReimuInf";
extern const char green_marisa_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weapongreen_m.cpp:59 StoneGreenMarisaInf";

Weapon* create_green_reimu_weapon() {
    return process_allocator->allocate_object<StoneGreenReimuInf>(green_reimu_allocation_label);
}
Weapon* create_green_marisa_weapon() {
    return process_allocator->allocate_object<StoneGreenMarisaInf>(green_marisa_allocation_label);
}
}
