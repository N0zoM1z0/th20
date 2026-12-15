#include "StoneRed.hpp"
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
}
using namespace th20;

#define STONE_WEAPON_OWNER StoneRedReimuInf
#define TIMED_STONE_OWNER STONE_WEAPON_OWNER
#include "StoneWeaponOptionShooting.inc"
#include "StoneTimedShotPhase.inc"
#undef STONE_WEAPON_OWNER
#define STONE_WEAPON_OWNER StoneRedMarisaInf
#include "StoneWeaponOptionShooting.inc"
#include "StoneTimedShotPhase.inc"
#undef STONE_WEAPON_OWNER
#define STONE_WEAPON_OWNER StoneRedReimu2Inf
#include "StoneWeaponOptionShooting.inc"
#include "StoneTimedShotPhase.inc"
#undef STONE_WEAPON_OWNER
#define STONE_WEAPON_OWNER StoneRedMarisa2Inf
#include "StoneWeaponOptionShooting.inc"
#include "StoneTimedShotPhase.inc"
#undef STONE_WEAPON_OWNER
#undef TIMED_STONE_OWNER

void StoneRedReimuInf::initialize_passive() {
    if (player_record(0)->passive_uses_main_stone_value()) {
        player_record(0)->set_focused_shot_damage_bonus(7);
    } else {
        player_record(0)->set_focused_shot_damage_bonus(12);
    }
}
void StoneRedMarisaInf::initialize_passive() {
    if (player_record(0)->passive_uses_main_stone_value()) {
        player_record(0)->set_focused_shot_damage_bonus(7);
    } else {
        player_record(0)->set_focused_shot_damage_bonus(12);
    }
}
void StoneRedReimu2Inf::initialize_passive() { player_record(0)->set_item_gauge_bonus_enabled(1); }
void StoneRedMarisa2Inf::initialize_passive() { player_record(0)->set_item_gauge_bonus_enabled(1); }
std::uint8_t StoneRedReimuInf::passive_active() { return focused_shooting(); }
std::uint8_t StoneRedMarisaInf::passive_active() { return focused_shooting(); }
int StoneRedReimu2Inf::script_variant() { return stone_id; }

namespace th20 {
extern const char red_reimu_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponred.cpp:42 StoneRedReimuInf";
extern const char red_marisa_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponred_m.cpp:37 StoneRedMarisaInf";
extern const char red_reimu2_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponred2.cpp:35 StoneRedReimu2Inf";
extern const char red_marisa2_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponred2_m.cpp:36 StoneRedMarisa2Inf";

Weapon* create_red_reimu_weapon() {
    return process_allocator->allocate_object<::StoneRedReimuInf>(red_reimu_allocation_label);
}
Weapon* create_red_marisa_weapon() {
    return process_allocator->allocate_object<::StoneRedMarisaInf>(red_marisa_allocation_label);
}
Weapon* create_red_2_reimu_weapon() {
    return process_allocator->allocate_object<::StoneRedReimu2Inf>(red_reimu2_allocation_label);
}
Weapon* create_red_2_marisa_weapon() {
    return process_allocator->allocate_object<::StoneRedMarisa2Inf>(red_marisa2_allocation_label);
}
}
