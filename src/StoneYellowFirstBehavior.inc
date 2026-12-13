void YELLOW_FIRST_OWNER::reset() {
    active = 0;
    timer_14 = 0;
    field_10 = 1;
    timer_24 = 0;
    auxiliary_timer = 0;
    YELLOW_FIRST_ANIMATIONS.fill(AnimationHandle(0));
    YELLOW_FIRST_DAMAGE.fill(DamageHandle(0));
    YELLOW_FIRST_PHASE_ANIMATION = 0;
}

void YELLOW_FIRST_OWNER::shoot_main(int frame,int secondary_frame,int count) {
    player(0)->shot_controller()->fire(frame, secondary_frame, stone_id*20 + count);
}
void YELLOW_FIRST_OWNER::shoot_focused(int frame,int secondary_frame,int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id*20 + count + 10);
    }
    update_options(count);
}
void YELLOW_FIRST_OWNER::shoot_unfocused(int frame,int secondary_frame,int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id*20 + count + 5);
    }
    update_options(count);
}

void YELLOW_FIRST_OWNER::activate_main() {
    for (auto& handle : YELLOW_FIRST_ANIMATIONS) {
        handle.retire();
        handle = 0;
    }
    for (auto& handle : YELLOW_FIRST_DAMAGE) handle.retire();
}
void YELLOW_FIRST_OWNER::activate_focused() {
    for (auto& handle : YELLOW_FIRST_ANIMATIONS) {
        handle.retire();
        handle = 0;
    }
    for (auto& handle : YELLOW_FIRST_DAMAGE) handle.retire();
}
void YELLOW_FIRST_OWNER::activate_unfocused() {
    for (auto& handle : YELLOW_FIRST_ANIMATIONS) {
        handle.retire();
        handle = 0;
    }
    for (auto& handle : YELLOW_FIRST_DAMAGE) handle.retire();
}

void YELLOW_FIRST_OWNER::initialize_passive() {
    player_record(0)->set_field_b0(1);
    player_record(0)->set_bullet_graze(0);
}
int YELLOW_FIRST_OWNER::script_variant() { return stone_id; }
Timer& YELLOW_FIRST_OWNER::phase_timer_ref() { return timer_14; }

void YELLOW_FIRST_OWNER::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    EffectParameters parameters;
    parameters.vector_00 = player(0)->position_ref();
    YELLOW_FIRST_PHASE_ANIMATION.retire();
    YELLOW_FIRST_PHASE_ANIMATION = particle_effect_info_for_session_437520(0)->spawn_effect(7, parameters, nullptr);
    reinterpret_cast<NativeBombEffectHandleView*>(&YELLOW_FIRST_PHASE_ANIMATION)->bind_owner_450850(this);
    YELLOW_FIRST_PHASE_ANIMATION.set_entry_callback_forward_44f100([](Animation* animation) {
        auto* owner = static_cast<YELLOW_FIRST_OWNER*>(animation->user_data);
        animation->set_scale(static_cast<float>(static_cast<int>(owner->phase_timer_ref())) * 96.0f /
            static_cast<float>(weapon_phase_duration()) + 26.0f, 1.0f);
        animation->set_position(player(0)->position_ref());
        return 0;
    });
}

int YELLOW_FIRST_OWNER::update_phase() {
    if (timer_14.at_most(0)) {
        return 1;
    } else {
        YELLOW_FIRST_PHASE_ANIMATION.clear_flag_4b4_recursively();
        set_animation_handle_flag0_recursively(&YELLOW_FIRST_PHASE_ANIMATION);
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<int>(timer_14)) /
            weapon_phase_duration());
    }
    timer_14--;
    return 0;
}

int YELLOW_FIRST_OWNER::end_phase() {
    if (weapon_stone_info(0)->phase_value() == 2) {
        bullet_controller(0)->cancel_near_limited(player(0)->position_ref(),32.0f,0,99999,0);
        laser_controller(0)->cancel_near(player(0)->position_ref(),32.0f,0,1);
        timer_14 -= 200.0f;
        return 1;
    }
    YELLOW_FIRST_PHASE_ANIMATION.retire();
    return Weapon::end_phase();
}

int YELLOW_FIRST_OWNER::cancel_phase() {
    YELLOW_FIRST_PHASE_ANIMATION.set_flag_4b4_recursively();
    YELLOW_FIRST_PHASE_ANIMATION.clear_flag0_recursively();
    return 0;
}
