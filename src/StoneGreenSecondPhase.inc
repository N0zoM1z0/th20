// Both native classes have the same phase algorithm with distinct member offsets.
void GREEN_SECOND_OWNER::reset() {
    active = 0;
    timer_14 = 0;
    field_10 = 1;
    timer_24 = 0;
    center = Vector3();
    radius = 0.0f;
    radius_curve.stop();
    phase_animation = 0;
    phase_timer = 0;
    secondary_timer = 0;
}

void GREEN_SECOND_OWNER::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    phase_animation.retire();
    EffectParameters parameters;
    parameters.vector_00 = player(0)->position_ref();
    phase_animation = particle_effect_info_for_session_437520(0)->spawn_effect(9, parameters, nullptr);
    radius = native_screen_top_16_56cd90;
    phase_animation.set_scale(radius, native_one);
    center = player(0)->position_ref();
    { radius_curve.begin(20, 4, 16.0f, 96.0f); }
    {
        reinterpret_cast<NativeBombEffectHandleView*>(&phase_animation)->bind_owner_450850(this);
        phase_animation.set_entry_callback_forward_44f100([](Animation* animation) {
            auto* owner = static_cast<GREEN_SECOND_OWNER*>(animation->user_data);
            owner->radius = owner->radius_curve.sample();
            owner->center.y -= green_phase_travel / static_cast<float>(weapon_phase_duration());
            animation->set_position(owner->center);
            animation->set_scale(owner->radius, native_one);
            return 0;
        });
    }
}

int GREEN_SECOND_OWNER::update_phase() {
    if (timer_14.at_most(0)) {
        phase_animation.retire();
        return 1;
    } else {
        phase_animation.clear_flag_4b4_recursively();
        set_animation_handle_flag0_recursively(&phase_animation);
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<std::int32_t>(timer_14)) /
            weapon_phase_duration());
        bullet_controller(0)->cancel_near_limited(center, radius, 0, 99999, 0);
        laser_controller(0)->cancel_near(center, radius, 0, 1);
        auto damage = hit_controller(0)->create_circle(center, radius, 0.0f, 2, 20);
        damage.resolve()->set_bit6(1);
    }
    timer_14--;
    return 0;
}

const Vector3* GREEN_SECOND_OWNER::phase_position() { return &center; }
