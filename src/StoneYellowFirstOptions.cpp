#include "StoneYellowFirst.hpp"
#include "Player.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "HitCtrlInf.hpp"
#include "ItemResourceOwners.hpp"

namespace th20 {
std::array<AnimationHandle,4> yellow_reimu_option_animations;
std::array<DamageHandle,4> yellow_reimu_option_damage;
std::array<AnimationHandle,4> yellow_marisa_option_animations;
std::array<DamageHandle,4> yellow_marisa_option_damage;

void DamageRegion::set_value_9c(std::int32_t value) { value_9c = value; }
void DamageHandle::set_position(const Vector3& position) {
    if (resolve()) {
        DamageRegion* region = resolve();
        region->set_position(position);
    }
}
}

using namespace th20;

PlayerOption* PlayerInf::option(std::int32_t index) { return &options.at(index); }

#define YELLOW_FIRST_OWNER StoneYellowReimuInf
#define YELLOW_FIRST_ANIMATIONS yellow_reimu_option_animations
#define YELLOW_FIRST_DAMAGE yellow_reimu_option_damage
#include "StoneYellowFirstOptions.inc"
#undef YELLOW_FIRST_DAMAGE
#undef YELLOW_FIRST_ANIMATIONS
#undef YELLOW_FIRST_OWNER

#define YELLOW_FIRST_OWNER StoneYellowMarisaInf
#define YELLOW_FIRST_ANIMATIONS yellow_marisa_option_animations
#define YELLOW_FIRST_DAMAGE yellow_marisa_option_damage
#include "StoneYellowFirstOptions.inc"
#undef YELLOW_FIRST_DAMAGE
#undef YELLOW_FIRST_ANIMATIONS
#undef YELLOW_FIRST_OWNER
