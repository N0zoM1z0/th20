void BLUE_SECOND_OWNER::reset() {
    active = 0;
    timer_14 = 0;
    field_10 = 1;
    timer_24 = 0;
    phase_animation = 0;
    phase_y = 0.0f;
}
void BLUE_SECOND_OWNER::shoot_main(int frame, int secondary_frame, int count) {
    if (!active) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
    } else {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + 15 + count);
    }
}
void BLUE_SECOND_OWNER::initialize_passive() { player_record(0)->set_field_a5(1); }
int BLUE_SECOND_OWNER::script_variant() { return stone_id; }
int BLUE_SECOND_OWNER::end_phase() {
    cancel_animation_handle(phase_animation);
    Weapon::end_phase();
    return 0;
}
int BLUE_SECOND_OWNER::cancel_phase() {
    phase_animation.clear_flag0_recursively();
    return 0;
}
