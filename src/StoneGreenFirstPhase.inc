void GREEN_SECOND_OWNER::reset() {
    active = 0;
    timer_14 = 0;
    field_10 = 1;
    timer_24 = 0;
    phase_animation = 0;
    phase_timer = 0;
    secondary_timer = 0;
}

Timer& GREEN_SECOND_OWNER::phase_timer_ref() { return timer_14; }

void GREEN_SECOND_OWNER::initialize_focused_option(PlayerOption* option, int) {
    option->field_11c = &PlayerOption::update_green_first_motion;
}

void GREEN_SECOND_OWNER::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    phase_animation.retire();
    EffectParameters parameters;
    parameters.vector_00 = player(0)->position_ref();
    phase_animation = particle_effect_info_for_session_437520(0)->spawn_effect(8, parameters, nullptr);
    phase_animation.set_scale(front_hide_y_56fb80, native_one);
    auto* animation = phase_animation.resolve();
    animation->user_data = this;
    animation->set_field_5dc([](Animation* animation) {
        auto* owner = static_cast<GREEN_SECOND_OWNER*>(animation->user_data);
        animation->set_position(player(0)->position_ref());
        animation->set_scale(owner->phase_timer_ref().fraction() * front_hide_y_56fb80 /
            static_cast<float>(weapon_phase_duration()), 1.0f);
        return 0;
    });
}

int GREEN_SECOND_OWNER::update_phase() {
    if (timer_14.at_most(0)) {
        item_controller(0)->spawn(6, Vector3(0.0f, 64.0f, 0.0f), 0xffffffffu,
            -3.1415927410125732f / 2.0f, 2.2f, 0, 0, -1);
        phase_animation.retire();
        return 1;
    } else {
        phase_animation.clear_flag_4b4_recursively();
        set_animation_handle_flag0_recursively(&phase_animation);
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<std::int32_t>(timer_14)) /
            weapon_phase_duration());
    }
    timer_14--;
    return 0;
}
