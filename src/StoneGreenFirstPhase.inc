#include "FloatConstants.hpp"
void GREEN_SECOND_OWNER::reset() {
    active = 0;
    phase_timer = 0;
    unread_reset_flag = 1;
    shot_idle_timer = 0;
    phase_animation = 0;
    unread_first_timer = 0;
    unread_second_timer = 0;
}

Timer& GREEN_SECOND_OWNER::phase_timer_ref() { return phase_timer; }

void GREEN_SECOND_OWNER::initialize_focused_option(PlayerOption* option, int) {
    option->focused_motion = &PlayerOption::update_green_first_motion;
}

void GREEN_SECOND_OWNER::start_phase() {
    phase_timer = weapon_phase_duration();
    active = 1;
    phase_animation.retire();
    EffectParameters parameters;
    parameters.position = player(0)->position_ref();
    phase_animation = particle_effect_info_for_session(0)->spawn_effect(8, parameters, nullptr);
    phase_animation.set_scale(constants::one_hundred_sixty, constants::one);
    auto* animation = phase_animation.resolve();
    animation->user_data = this;
    animation->set_update_callback([](SprtInf* animation) {
        auto* owner = static_cast<GREEN_SECOND_OWNER*>(animation->user_data);
        animation->set_position(player(0)->position_ref());
        animation->set_scale(owner->phase_timer_ref().fraction() * constants::one_hundred_sixty /
            static_cast<float>(weapon_phase_duration()), 1.0f);
        return 0;
    });
}

int GREEN_SECOND_OWNER::OnStoneAttack() {
    if (phase_timer.at_most(0)) {
        item_controller(0)->spawn(6, FVector(0.0f, 64.0f, 0.0f), 0xffffffffu,
            -3.1415927410125732f / 2.0f, 2.2f, 0, 0, -1);
        phase_animation.retire();
        return 1;
    } else {
        phase_animation.resume_recursively();
        phase_animation.enable_drawing_recursively();
        player_record(0)->set_weapon_gauge(
            (player_record(0)->clamped_weapon_gauge_max() * static_cast<std::int32_t>(phase_timer)) /
            weapon_phase_duration());
    }
    phase_timer--;
    return 0;
}
