#include "StoneGreenSecond.hpp"
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "HitCtrlInf.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "NativeBombPulseViews.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
std::int32_t weapon_phase_duration();
extern const float native_screen_top_16_56cd90, native_card_y_edge_96_56fe7c, native_one;
extern const float green_phase_travel;

void AnimationHandle::clear_flag_4b4_recursively() {
    auto* animation = current_animation_pool->resolve_handle(value);
    if (!animation) return;
    animation->clear_flag_4b4_recursively();
}

extern const float green_phase_travel = 280.0f;
}

using namespace th20;

#define GREEN_SECOND_OWNER StoneGreenReimu2Inf
#include "StoneGreenSecondPhase.inc"
#undef GREEN_SECOND_OWNER

#define GREEN_SECOND_OWNER StoneGreenMarisa2Inf
#include "StoneGreenSecondPhase.inc"
#undef GREEN_SECOND_OWNER
