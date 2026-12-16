#include "GameplayProtocol.hpp"
#include "Enemy.hpp"
namespace th20 {
std::int32_t* EnemyState::integer_argument_destination(std::int32_t index) {
    auto& owner = *entity;
    return owner.integer_argument_destination(index);
}

float* EnemyState::float_argument_destination(std::int32_t index) {
    auto& owner = *entity;
    return owner.float_argument_destination(index);
}

} // namespace th20

using namespace th20;

std::int32_t* EnemyInf::integer_argument_destination(std::int32_t index) {
    auto& runtime = *current_runtime;
    return runtime.integer_destination(index);
}

float* EnemyInf::float_argument_destination(std::int32_t index) {
    auto& runtime = *current_runtime;
    return runtime.float_destination(index);
}

namespace th20 {

int EnemyState::advance_scripts() {
    if ((flags.state_word >> enemy_state_flag::scripts_advanced_this_frame_bit) & 1u) return 0;
    flags.state_word |= enemy_state_flag::scripts_advanced_this_frame;
    if (update_movements()) return -1;
    auto* owner = entity;
    float step = phase_timer.step();
    if (owner->SptInf::tick(step)) return -1;
    if (update_callback && (this->*update_callback)()) return -1;
    return 0;
}
}
