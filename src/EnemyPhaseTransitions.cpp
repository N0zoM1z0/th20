#include "GameplayProtocol.hpp"
#include "Enemy.hpp"
#include "Card.hpp"
#include "EnemyController.hpp"
#include "HudGauge.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"

namespace th20 {

} // namespace th20

using namespace th20;

const char* EnemyInf::check_timed_phase() {
    for (auto& phase : state.phases) {
        if (phase.life >= 0 && phase.time > 0) {
            if ((state.flags.state_word >> enemy_state_flag::boss_bit) & 1u) {
                current_front->set_phase_time(
                    (phase.time - state.phase_timer) / 60,
                    (phase.time - state.phase_timer) % 60 * 100 / 60);
            }
            if (state.phase_timer.at_least(phase.time)) {
                state.health = phase.life;
                phase.life = -1;
                state.phase_timer = 0;
                state.flags.state_word |= enemy_state_flag::phase_timed_out;
                if (!context->card()->bonus_frozen()) {
                    context->card()->request_phase_timeout();
                    context->card()->refresh();
                    context->enemy_controller()->set_capture_eligible(0);
                } else if (context->card()->bonus_frozen() && context->card()->active()) {
                    state.flags.state_word &= ~enemy_state_flag::phase_timed_out;
                    context->player_record()->add_phase_bonus_earned(state.section_credit);
                }
                state.section_credit = 0;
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
                if (state.section_credit != 0 && state.section == session.clamped_chapter()) {
                    context->player_record()->add_phase_bonus_earned(state.section_credit);
                    state.section_credit = 0;
                }
                state.health = phase.life;
                phase.life = -1;
                state.phase_timer = 0;
                state.flags.state_word &= ~enemy_state_flag::phase_timed_out;
                return phase.script;
            }
            break;
        }
        ++consumed;
    }
    return nullptr;
}
