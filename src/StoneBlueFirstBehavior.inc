void BLUE_FIRST_OWNER::shoot_main(int frame, int secondary_frame, int count) {
    if (!active) {
        weapon_stone_info(0)->clear_field_78();
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
    } else {
        weapon_stone_info(0)->set_field_78();
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + 15 + count);
    }
}

void BLUE_FIRST_OWNER::initialize_focused_option(PlayerOption* option, int index) {
    option->field_11c = &PlayerOption::BLUE_OPTION_MOTION;
    if (player_record(0)->available_option_count() != 0) {
        option->set_orbit_angle(static_cast<float>(index) *
            (3.1415927410125732f * 2.0f / static_cast<float>(player_record(0)->available_option_count())));
    }
}

void BLUE_FIRST_OWNER::initialize_unfocused_option(PlayerOption* option, int index) {
    option->field_120 = &PlayerOption::BLUE_OPTION_MOTION;
    if (player_record(0)->available_option_count() != 0) {
        option->set_orbit_angle(static_cast<float>(index) *
            (3.1415927410125732f * 2.0f / static_cast<float>(player_record(0)->available_option_count())));
    }
}

void BLUE_FIRST_OWNER::initialize_passive() {
    if (player_record(0)->field_2f_value()) {
        player_record(0)->set_field_a0(7);
    } else {
        player_record(0)->set_field_a0(12);
    }
}
int BLUE_FIRST_OWNER::script_variant() { return stone_id; }
void BLUE_FIRST_OWNER::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    timer_24 = 0;
}
int BLUE_FIRST_OWNER::update_phase() {
    if (timer_14.at_most(0)) {
        return 1;
    } else {
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<std::int32_t>(timer_14)) /
            weapon_phase_duration());
    }
    if (!player(0)->shot_controller()->emitted_shot_this_frame()) {
        timer_24++;
    } else {
        timer_24 = 0;
    }
    if (timer_24.less_than(30) || timer_24 % 4 == 0)
        timer_14--;
    return 0;
}
std::uint8_t BLUE_FIRST_OWNER::passive_active() { return unfocused_shooting(); }
