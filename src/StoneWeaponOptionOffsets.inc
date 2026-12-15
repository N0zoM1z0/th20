// Preserve the original scoped case terminators; the return makes the first
// four breaks unreachable in each native switch. The last case ends directly.
const Vector2* STONE_WEAPON_OWNER::focused_offset(int count, int index) {
    switch (count) {
    default: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[1].one[0];
    }
    break;
    case 1: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[1].one[index];
    }
    break;
    case 2: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[1].two[index];
    }
    break;
    case 3: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[1].three[index];
    }
    break;
    case 4: return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[1].four[index];
    }
}
const Vector2* STONE_WEAPON_OWNER::unfocused_offset(int count, int index) {
    switch (count) {
    default: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[0].one[0];
    }
    break;
    case 1: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[0].one[index];
    }
    break;
    case 2: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[0].two[index];
    }
    break;
    case 3: {
        return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[0].three[index];
    }
    break;
    case 4: return &player(0)->shot_data_value()->stone_option_positions[stone_id].focus_states[0].four[index];
    }
}

