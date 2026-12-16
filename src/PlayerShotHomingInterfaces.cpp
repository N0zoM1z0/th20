#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
namespace th20 {
float Motion::speed() const { return move_speed; }
std::int32_t EnemyState::targeting_disabled() {
    return (flags.script_word&enemy_script_flag::hurtbox_disabled) || ((flags.script_word>>enemy_script_flag::intangible_bit)&1u) ||
        ((flags.state_word>>enemy_state_flag::untargetable_bit)&1u) || ((flags.state_word>>enemy_state_flag::viewport_relative_bit)&1u) ? 1 : 0;
}
} // namespace th20

using namespace th20;

std::int32_t EnemyInf::targeting_disabled() { return state.targeting_disabled(); }

namespace th20 {
Timer& ShotInf::timer_ref() { return age; }
}
