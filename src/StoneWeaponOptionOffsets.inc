const Vector2* STONE_WEAPON_OWNER::focused_offset(int count, int index) {
    switch (count) {
    default: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].one[0];
    case 1: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].one[index];
    case 2: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].two[index];
    case 3: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].three[index];
    case 4: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[1].four[index];
    }
}
const Vector2* STONE_WEAPON_OWNER::unfocused_offset(int count, int index) {
    switch (count) {
    default: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].one[0];
    case 1: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].one[index];
    case 2: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].two[index];
    case 3: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].three[index];
    case 4: return &reinterpret_cast<const StoneOptionPositions*>(reinterpret_cast<const std::uint8_t*>(player(0)->shot_data_value()) + 0xd4)[stone_id].focus_states[0].four[index];
    }
}

