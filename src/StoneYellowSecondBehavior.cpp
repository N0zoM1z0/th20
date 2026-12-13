#include "StoneYellowReimu2.hpp"
#include "StoneYellowMarisa2.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "StoneOptionPositions.hpp"
#include "WeaponStoneInfo.hpp"
#include "DamageHandle.hpp"
#include "AnimationFile.hpp"

namespace th20 {
std::uint8_t weapon_shooting_suppressed();
std::array<AnimationHandle,4> yellow_reimu2_phase_animations;
std::array<DamageHandle,4> yellow_reimu2_damage_handles;
AnimationHandle yellow_reimu2_end_animation;
std::array<AnimationHandle,4> yellow_marisa2_phase_animations;
std::array<DamageHandle,4> yellow_marisa2_damage_handles;
AnimationHandle yellow_marisa2_end_animation;

} // namespace th20

using namespace th20;

#define STONE_WEAPON_OWNER StoneYellowReimu2Inf
#include "StoneWeaponOptionOffsets.inc"
#undef STONE_WEAPON_OWNER
#define STONE_WEAPON_OWNER StoneYellowMarisa2Inf
#include "StoneWeaponOptionOffsets.inc"
#undef STONE_WEAPON_OWNER

#define YELLOW_SECOND_OWNER StoneYellowReimu2Inf
#define YELLOW_SECOND_ANIMATIONS yellow_reimu2_phase_animations
#define YELLOW_SECOND_DAMAGE yellow_reimu2_damage_handles
#define YELLOW_SECOND_END_ANIMATION yellow_reimu2_end_animation
#define YELLOW_SECOND_SCRIPT "pl00"
#define YELLOW_SECOND_SCRIPT_ID 31
#include "StoneYellowSecondBehavior.inc"
#undef YELLOW_SECOND_SCRIPT_ID
#undef YELLOW_SECOND_SCRIPT
#undef YELLOW_SECOND_END_ANIMATION
#undef YELLOW_SECOND_DAMAGE
#undef YELLOW_SECOND_ANIMATIONS
#undef YELLOW_SECOND_OWNER

#define YELLOW_SECOND_MARISA
#define YELLOW_SECOND_OWNER StoneYellowMarisa2Inf
#define YELLOW_SECOND_ANIMATIONS yellow_marisa2_phase_animations
#define YELLOW_SECOND_DAMAGE yellow_marisa2_damage_handles
#define YELLOW_SECOND_END_ANIMATION yellow_marisa2_end_animation
#define YELLOW_SECOND_SCRIPT "pl01"
#define YELLOW_SECOND_SCRIPT_ID 27
#include "StoneYellowSecondBehavior.inc"
#undef YELLOW_SECOND_SCRIPT_ID
#undef YELLOW_SECOND_SCRIPT
#undef YELLOW_SECOND_END_ANIMATION
#undef YELLOW_SECOND_DAMAGE
#undef YELLOW_SECOND_ANIMATIONS
#undef YELLOW_SECOND_OWNER
#undef YELLOW_SECOND_MARISA
