void GREEN_SECOND_OWNER::shoot_main(int frame, int secondary_frame, int count) {
#if defined(GREEN_FIRST_VARIANT)
    player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
#else
    if (!active) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count);
    }
#endif
}
void GREEN_SECOND_OWNER::shoot_focused(int frame, int secondary_frame, int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count + 10);
    }
}
void GREEN_SECOND_OWNER::shoot_unfocused(int frame, int secondary_frame, int count) {
    if (!weapon_shooting_suppressed()) {
        player(0)->shot_controller()->fire(frame, secondary_frame, stone_id * 20 + count + 5);
    }
}

const Vector2* GREEN_SECOND_OWNER::focused_offset(int count, int index) {
    switch (count) {
    default: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].one[0];
    case 1: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].one[index];
    case 2: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].two[index];
    case 3: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].three[index];
    case 4: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].four[index];
    }
}
const Vector2* GREEN_SECOND_OWNER::unfocused_offset(int count, int index) {
    switch (count) {
    default: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].one[0];
    case 1: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].one[index];
    case 2: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].two[index];
    case 3: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].three[index];
    case 4: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].four[index];
    }
}

void GREEN_SECOND_OWNER::initialize_passive() {
#if defined(GREEN_FIRST_VARIANT)
    if (player_record(0)->field_2f_value()) {
        player_record(0)->set_field_ac(20);
    } else {
        player_record(0)->set_field_ac(30);
    }
#else
    if (player_record(0)->field_2f_value()) {
        player_record(0)->set_field_a8(10);
    } else {
        player_record(0)->set_field_a8(15);
    }
#endif
}

int GREEN_SECOND_OWNER::script_variant() { return stone_id; }
int GREEN_SECOND_OWNER::end_phase() {
    phase_animation.retire();
    return Weapon::end_phase();
}
int GREEN_SECOND_OWNER::cancel_phase() {
    phase_animation.set_flag_4b4_recursively();
    phase_animation.clear_flag0_recursively();
    return 0;
}
#if !defined(GREEN_FIRST_VARIANT)
std::uint8_t GREEN_SECOND_OWNER::passive_active() {
    return weapon_stone_info(0)->phase_one();
}
#endif
