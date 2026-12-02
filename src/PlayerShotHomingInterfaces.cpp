#include "Player.hpp"
#include "EnemyController.hpp"
namespace th20 {
float Motion::speed() const { return value_18; }
std::int32_t EnemyState::targeting_disabled() {
    return (flags.word_00&1u) || ((flags.word_00>>5)&1u) ||
        ((flags.word_04>>11)&1u) || ((flags.word_04>>10)&1u) ? 1 : 0;
}
std::int32_t Enemy::targeting_disabled() { return state.targeting_disabled(); }
Timer& PlayerShot::timer_ref() { return timer_1c; }
}
