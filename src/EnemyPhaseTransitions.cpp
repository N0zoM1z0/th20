#include "Enemy.hpp"
#include "Card.hpp"
#include "EnemyController.hpp"
#include "HudGauge.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"

namespace th20 {
struct NativeCardCaptureRefreshView { void refresh_487bb0(); };

} // namespace th20

using namespace th20;

const char* EnemyInf::check_timed_phase() {
    for (auto& phase : state.phases) {
        if (phase.life >= 0 && phase.time > 0) {
            if ((state.flags.word_04 >> 7) & 1u) {
                current_front->set_phase_time(
                    (phase.time - state.timer_a8) / 60,
                    (phase.time - state.timer_a8) % 60 * 100 / 60);
            }
            if (state.timer_a8.at_least(phase.time)) {
                state.health = phase.life;
                phase.life = -1;
                state.timer_a8 = 0;
                state.flags.word_04 |= 0x100u;
                if (!context->card()->flag_3_value()) {
                    context->card()->request_phase_timeout();
                    reinterpret_cast<NativeCardCaptureRefreshView*>(context->card())->refresh_487bb0();
                    context->enemy_controller()->set_field_50(0);
                } else if (context->card()->flag_3_value() && context->card()->active()) {
                    state.flags.word_04 &= ~0x100u;
                    context->player_record()->add_field_e0(state.field_284);
                }
                state.field_284 = 0;
                return phase.timeout_script;
            }
            break;
        }
    }
    return nullptr;
}

const char* EnemyInf::check_life_phase() {
    {
        state.health.set_phase(state.health.get_health());
        state.health.set_threshold(0);
    }
    // Each consumed record still advances the original traversal count.
    [[maybe_unused]] int consumed = 0;
    for (auto& phase : state.phases) {
        if (phase.life >= 0) {
            {
                state.health.set_phase(state.health.get_health() - phase.life);
                state.health.set_threshold(phase.life);
            }
            if (static_cast<std::int32_t>(state.health.get_health()) <= phase.life) {
                if (state.field_284 != 0 && state.field_280 == session.clamped_field_1fc()) {
                    context->player_record()->add_field_e0(state.field_284);
                    state.field_284 = 0;
                }
                state.health = phase.life;
                phase.life = -1;
                state.timer_a8 = 0;
                state.flags.word_04 &= ~0x100u;
                return phase.script;
            }
            break;
        }
        ++consumed;
    }
    return nullptr;
}
