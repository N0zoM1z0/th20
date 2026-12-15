#include "FloatConstants.hpp"
// Both native classes have the same phase algorithm with distinct member offsets.
void GREEN_SECOND_OWNER::reset() {
    active = 0;
    phase_timer = 0;
    unread_reset_flag = 1;
    shot_idle_timer = 0;
    center = FVector();
    radius = 0.0f;
    radius_curve.stop();
    phase_animation = 0;
    unread_first_timer = 0;
    unread_second_timer = 0;
}

void GREEN_SECOND_OWNER::start_phase() {
    phase_timer = weapon_phase_duration();
    active = 1;
    phase_animation.retire();
    EffectParameters parameters;
    parameters.position = player(0)->position_ref();
    phase_animation = particle_effect_info_for_session(0)->spawn_effect(9, parameters, nullptr);
    radius = constants::sixteen;
    phase_animation.set_scale(radius, constants::one);
    center = player(0)->position_ref();
    { radius_curve.begin(20, 4, 16.0f, 96.0f); }
    {
        (&phase_animation)->bind_owner(this);
        phase_animation.set_entry_callback_forward([](SprtInf* animation) {
            auto* owner = static_cast<GREEN_SECOND_OWNER*>(animation->user_data);
            owner->radius = owner->radius_curve.sample();
            owner->center.y -= green_phase_travel / static_cast<float>(weapon_phase_duration());
            animation->set_position(owner->center);
            animation->set_scale(owner->radius, constants::one);
            return 0;
        });
    }
}

int GREEN_SECOND_OWNER::OnStoneAttack() {
    if (phase_timer.at_most(0)) {
        phase_animation.retire();
        return 1;
    } else {
        phase_animation.clear_flag_4b4_recursively();
        phase_animation.set_flag0_recursively();
        player_record(0)->set_weapon_gauge(
            (player_record(0)->clamped_weapon_gauge_max() * static_cast<std::int32_t>(phase_timer)) /
            weapon_phase_duration());
        bullet_controller(0)->cancel_near_limited(center, radius, 0, 99999, 0);
        laser_controller(0)->cancel_near(center, radius, 0, 1);
        auto damage = hit_controller(0)->create_circle(center, radius, 0.0f, 2, 20);
        damage.resolve()->set_bit6(1);
    }
    phase_timer--;
    return 0;
}

const FVector* GREEN_SECOND_OWNER::phase_position() { return &center; }
