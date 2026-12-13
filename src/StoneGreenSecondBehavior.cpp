#include "StoneGreenSecond.hpp"
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "WeaponStoneInfo.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
std::uint8_t weapon_shooting_suppressed();

void AnimationHandle::set_flag_4b4_recursively() {
    auto* animation = current_animation_pool->resolve_handle(value);
    if (!animation) return;
    animation->set_flag_4b4_recursively();
}
}

using namespace th20;

namespace {
// The SHT option positions have four groups of 1, 2, 3 and 4
// two-dimensional offsets per focus state, and one record per stone.
struct OptionPositionGroups {
    Vector2 one[1], two[2], three[3], four[4];
};
struct StoneOptionPositions {
    OptionPositionGroups focus_states[2];
};
static_assert(sizeof(StoneOptionPositions) == 0xa0);

}

#define GREEN_SECOND_OWNER StoneGreenReimu2Inf
#include "StoneGreenSecondBehavior.inc"
#undef GREEN_SECOND_OWNER
#define GREEN_SECOND_OWNER StoneGreenMarisa2Inf
#include "StoneGreenSecondBehavior.inc"
#undef GREEN_SECOND_OWNER

namespace th20 {
Weapon* create_green_2_reimu_weapon() {
    return process_allocator->allocate_object<StoneGreenReimu2Inf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weapongreen2.cpp:73 StoneGreenReimu2Inf");
}
Weapon* create_green_2_marisa_weapon() {
    return process_allocator->allocate_object<StoneGreenMarisa2Inf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weapongreen2_m.cpp:72 StoneGreenMarisa2Inf");
}
}
