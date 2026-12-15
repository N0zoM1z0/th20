// Shared physical heads for timed shot-group transitions.
void TIMED_STONE_OWNER::shoot_main(int frame, int secondary_frame, int count) {
    if (!active) {
        weapon_stone_info(0)->clear_field_78();
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
    } else {
        weapon_stone_info(0)->set_field_78();
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + 15 + count);
    }
}

void TIMED_STONE_OWNER::start_phase() {
    timer_14 = weapon_phase_duration();
    active = 1;
    timer_24 = 0;
}
int TIMED_STONE_OWNER::OnStoneAttack() {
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
