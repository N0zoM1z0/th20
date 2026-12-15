void YELLOW_SECOND_OWNER::reset() {
    active = 0;
    phase_timer = 0;
    unread_reset_flag = 1;
    shot_idle_timer = 0;
    YELLOW_SECOND_ANIMATIONS.fill(SprtID(0));
    YELLOW_SECOND_DAMAGE.fill(DamageHandle(0));
    YELLOW_SECOND_END_ANIMATION = 0;
    shot_timer = 0;
    cancel_timer = 0;
#if defined(YELLOW_SECOND_MARISA)
    cancel_delay = 0;
#endif
}

void YELLOW_SECOND_OWNER::shoot_main(int frame, int secondary_frame, int count) {
    player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
}
void YELLOW_SECOND_OWNER::shoot_focused(int frame, int secondary_frame, int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count + 10);
    }
    update_unfocused_options(count);
}
void YELLOW_SECOND_OWNER::shoot_unfocused(int frame, int secondary_frame, int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count + 5);
    }
    update_unfocused_options(count);
}

void YELLOW_SECOND_OWNER::activate_main() {
    for (auto& handle : YELLOW_SECOND_ANIMATIONS) {
        handle.retire();
        handle = 0;
    }
    for (auto& handle : YELLOW_SECOND_DAMAGE) handle.retire();
}
void YELLOW_SECOND_OWNER::activate_focused() {
    if (player_record(0)->main_stone_value() != 5 || !weapon_stone_info(0)->phase_one()) {
        for (auto& handle : YELLOW_SECOND_ANIMATIONS) {
            handle.retire();
            handle = 0;
        }
    }
    for (auto& handle : YELLOW_SECOND_DAMAGE) handle.retire();
}

void YELLOW_SECOND_OWNER::activate_unfocused() {
    if (player_record(0)->main_stone_value() != 5 || !weapon_stone_info(0)->phase_one()) {
        for (auto& handle : YELLOW_SECOND_ANIMATIONS) {
            handle.retire();
            handle = 0;
        }
    }
    for (auto& handle : YELLOW_SECOND_DAMAGE) handle.retire();
}

void YELLOW_SECOND_OWNER::initialize_passive() { shot_timer = 0; }
int YELLOW_SECOND_OWNER::script_variant() { return stone_id; }
void YELLOW_SECOND_OWNER::start_phase() {
    phase_timer = weapon_phase_duration();
    active = 1;
}
int YELLOW_SECOND_OWNER::end_phase() {
    cancel_timer = 60;
    YELLOW_SECOND_END_ANIMATION = player(0)->animation_file_ref()->spawn(
        YELLOW_SECOND_SCRIPT, YELLOW_SECOND_SCRIPT_ID, player(0)->position_ref(), 0.0f, -1, nullptr);
    return Weapon::end_phase();
}
