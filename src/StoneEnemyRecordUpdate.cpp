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

const Vector3& EnemyID::position() {
    static constexpr Vector3 absent_enemy_position = Vector3::zero();
    return resolve() ? resolve()->position_ref() : absent_enemy_position;
}

std::int32_t StoneEnemyInf::update() {
    if (!enemy_14.resolve()) return 1;
    if (timer_1c.greater_than(60)) {
        EffectParameters effect;
        effect.color = stone_effect_color[field_2c];
        effect.color.channels.red -= script_random.next() % 64;
        effect.color.channels.green -= script_random.next() % 64;
        effect.color.channels.blue -= script_random.next() % 64;
        effect.vector_00 = enemy_14.position();
        particle_effect_info_for_session_437520(0)->spawn_effect(10, effect, nullptr);
    }
    timer_1c++;
    return 0;
}

void StoneEnemyInf::retire() {
    link.detach();
    handle_18.retire();
    process_allocator->release_object(this);
}
