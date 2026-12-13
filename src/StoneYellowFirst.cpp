#include "StoneYellowFirst.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "StoneOptionPositions.hpp"
#include "WeaponStoneInfo.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "NativeBombPulseViews.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"

namespace th20 {
extern std::array<AnimationHandle,4> yellow_reimu_option_animations;
extern std::array<DamageHandle,4> yellow_reimu_option_damage;
extern std::array<AnimationHandle,4> yellow_marisa_option_animations;
extern std::array<DamageHandle,4> yellow_marisa_option_damage;
AnimationHandle yellow_reimu_phase_animation;
AnimationHandle yellow_marisa_phase_animation;

std::int32_t weapon_phase_duration();
std::uint8_t weapon_shooting_suppressed();

void Timer::subtract(float amount) { add(-amount); }
void Timer::operator-=(float amount) { subtract(amount); }
void PlayerOption::default_option_motion() {}
}
using namespace th20;

#define STONE_WEAPON_OWNER StoneYellowReimuInf
#include "StoneWeaponOptionOffsets.inc"
#undef STONE_WEAPON_OWNER
#define YELLOW_FIRST_OWNER StoneYellowReimuInf
#define YELLOW_FIRST_ANIMATIONS yellow_reimu_option_animations
#define YELLOW_FIRST_DAMAGE yellow_reimu_option_damage
#define YELLOW_FIRST_PHASE_ANIMATION yellow_reimu_phase_animation
#include "StoneYellowFirstBehavior.inc"
#undef YELLOW_FIRST_PHASE_ANIMATION
#undef YELLOW_FIRST_DAMAGE
#undef YELLOW_FIRST_ANIMATIONS
#undef YELLOW_FIRST_OWNER
#define STONE_WEAPON_OWNER StoneYellowMarisaInf
#include "StoneWeaponOptionOffsets.inc"
#undef STONE_WEAPON_OWNER
#define YELLOW_FIRST_OWNER StoneYellowMarisaInf
#define YELLOW_FIRST_ANIMATIONS yellow_marisa_option_animations
#define YELLOW_FIRST_DAMAGE yellow_marisa_option_damage
#define YELLOW_FIRST_PHASE_ANIMATION yellow_marisa_phase_animation
#include "StoneYellowFirstBehavior.inc"
#undef YELLOW_FIRST_PHASE_ANIMATION
#undef YELLOW_FIRST_DAMAGE
#undef YELLOW_FIRST_ANIMATIONS
#undef YELLOW_FIRST_OWNER

void StoneYellowReimuInf::initialize_focused_option(PlayerOption* option,int) {
    option->field_11c = &PlayerOption::default_option_motion;
}
void StoneYellowReimuInf::initialize_unfocused_option(PlayerOption* option,int) {
    option->field_120 = &PlayerOption::default_option_motion;
}

namespace th20 {
extern const char yellow_reimu_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponyellow.cpp:71 StoneYellowReimuInf";
extern const char yellow_marisa_allocation_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponyellow_m.cpp:72 StoneYellowMarisaInf";
Weapon* create_yellow_reimu_weapon() {
    return process_allocator->allocate_object<::StoneYellowReimuInf>(yellow_reimu_allocation_label);
}
Weapon* create_yellow_marisa_weapon() {
    return process_allocator->allocate_object<::StoneYellowMarisaInf>(yellow_marisa_allocation_label);
}
}
