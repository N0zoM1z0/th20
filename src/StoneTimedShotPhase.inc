// Shared physical heads for timed shot-group transitions.
void TIMED_STONE_OWNER::shoot_main(int frame, int secondary_frame, int count) {
    if (!active) {
        weapon_stone_info(0)->clear_phase_shot_active();
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
    } else {
        weapon_stone_info(0)->set_phase_shot_active();
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + 15 + count);
    }
}

void TIMED_STONE_OWNER::start_phase() {
    phase_timer = weapon_phase_duration();
    active = 1;
    shot_idle_timer = 0;
}
int TIMED_STONE_OWNER::OnStoneAttack() {
    if (phase_timer.at_most(0)) {
        return 1;
    } else {
        player_record(0)->set_weapon_gauge(
            (player_record(0)->clamped_weapon_gauge_max() * static_cast<std::int32_t>(phase_timer)) /
            weapon_phase_duration());
    }
    if (!player(0)->shot_controller()->emitted_shot_this_frame()) {
        shot_idle_timer++;
    } else {
        shot_idle_timer = 0;
    }
    if (shot_idle_timer.less_than(30) || shot_idle_timer % 4 == 0)
        phase_timer--;
    return 0;
}
