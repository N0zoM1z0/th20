#include "GameplayProtocol.hpp"
#include "Enemy.hpp"
#include "Animation.hpp"
#include "ClockScalar.hpp"

using namespace th20;

int EnemyInf::tick() {
    if (state.slowdown <= 0.0f) {
        if ((state.flags.state_word >> enemy_state_flag::was_slowed_bit) & 1u) {
            for (auto& link : state.animations) {
                auto* animation = link.handle.resolve();
                if (animation) animation->set_slowdown(0.0f);
            }
        }
        return state.tick();
    } else {
        float clock = default_timer_clock;
        float reduced_clock = clock - clock * state.slowdown;
        if (reduced_clock > 1.0f) reduced_clock = 1.0f;
        else if (reduced_clock < 0.0f) reduced_clock = 0.0f;
        default_timer_clock.set(reduced_clock);
        for (auto& link : state.animations) {
            auto* animation = link.handle.resolve();
            if (animation) animation->set_slowdown(state.slowdown);
        }
        int result = state.tick();
        default_timer_clock.set(clock);
        state.flags.state_word |= enemy_state_flag::was_slowed;
        return result;
    }
}
