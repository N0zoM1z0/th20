#include "StoneEnemyRecord.hpp"
#include "DiagnosticAllocator.hpp"
#include "EnemyController.hpp"
#include "GameRandom.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"

namespace th20 {
extern GameRandom script_random;

namespace {
std::uint32_t stone_effect_color[] = {0xffff4040, 0xff4040ff, 0xfff0f040, 0xff40f040};
}

} // namespace th20

using namespace th20;

const FVector& EnemyID::position() {
    static constexpr FVector absent_enemy_position = FVector::zero();
    return resolve() ? resolve()->position_ref() : absent_enemy_position;
}

std::int32_t StoneEnemyInf::update() {
    if (!enemy_handle.resolve()) return 1;
    if (effect_timer.greater_than(60)) {
        EffectParameters effect;
        effect.color = stone_effect_color[stone_class];
        effect.color.channels.red -= script_random.next() % 64;
        effect.color.channels.green -= script_random.next() % 64;
        effect.color.channels.blue -= script_random.next() % 64;
        effect.position = enemy_handle.position();
        particle_effect_info_for_session(0)->spawn_effect(10, effect, nullptr);
    }
    effect_timer++;
    return 0;
}

void StoneEnemyInf::retire() {
    link.detach();
    marker_animation.retire();
    process_allocator->release_object(this);
}
