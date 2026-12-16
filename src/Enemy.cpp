#include "GameplayProtocol.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"

using namespace th20;

EnemyInf::EnemyInf() noexcept : SptInf(), flags{}, controller_link(this), state(),
    spawn_parameters(), children(), parent_link(), callback(nullptr),
    player_index(0), context(nullptr) {}

EnemyInf* EnemyInf::parent() { return parent_link.owner_value()->node_value(); }

FVector& EnemyInf::position_ref() { return state.combined_motion.position_ref(); }

bool EnemyInf::bomb_drop_disabled() { return (state.flags.extra_state_word >> enemy_extra_flag::special_drop_forfeited_bit) & 1u; }

SprtGroupInf* EnemyInf::animation_file(std::int32_t index) {
    auto* controller = context->enemy_controller();
    return controller->animation_file(index);
}

bool EnemyInf::damage_marked() { return (state.flags.extra_state_word >> enemy_extra_flag::damage_marked_bit) & 1u; }
