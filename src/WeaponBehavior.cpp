#include "Weapon.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "WeaponStoneInfo.hpp"
#include <algorithm>

namespace th20 {

std::int32_t PlayerRecord::clamped_phase_bonus() {
    field_a8 = std::clamp(field_a8, 0, 100);
    return field_a8;
}

std::int32_t weapon_phase_duration() {
    std::int32_t duration = player_record(0)->clamped_field_54() * 1200 / 100;
    return player_record(0)->clamped_phase_bonus() * duration / 100 + duration;
}

std::uint8_t weapon_shooting_suppressed() {
    return weapon_stone_info(0)->beam_suppressed();
}

void Weapon::reset() {
    timer_14 = 0;
    timer_24 = 0;
    active = 0;
    passive = 0;
}
void Weapon::initialize_main() {}
void Weapon::shoot_main(int, int, int) {}
void Weapon::shoot_focused(int, int, int) {}
void Weapon::shoot_unfocused(int, int, int) {}
const Vector2* Weapon::focused_offset(int, int) { return nullptr; }
const Vector2* Weapon::unfocused_offset(int, int) { return nullptr; }
void Weapon::activate_main() {}
void Weapon::activate_focused() {}
void Weapon::activate_unfocused() {}
void Weapon::initialize_focused_option(PlayerOption*, int) {}
void Weapon::initialize_unfocused_option(PlayerOption*, int) {}
void Weapon::update_focused_option(PlayerOption*, int) {}
void Weapon::update_unfocused_option(PlayerOption*, int) {}
void Weapon::initialize_passive() {}
void Weapon::update_main() {}
void Weapon::update_focused() {}
void Weapon::update_unfocused() {}
void Weapon::update_passive() { passive = 0; }
int Weapon::script_variant() { return 0; }
void Weapon::start_phase() {}
int Weapon::update_phase() { return 0; }
int Weapon::end_phase() { active = 0; return 0; }
int Weapon::cancel_phase() { return 0; }
const Vector3* Weapon::phase_position() { return nullptr; }
int Weapon::shot_script_index() {
    switch (role) {
    case 0: return stone_id * 20 + player_record(0)->available_option_count();
    case 1: return stone_id * 20 + player_record(0)->available_option_count() + 5;
    case 2: return stone_id * 20 + player_record(0)->available_option_count() + 10;
    default: return 0;
    }
}
std::uint8_t Weapon::phase_active() { return active; }
bool Weapon::unfocused_shooting() {
    return !weapon_shooting_suppressed() && player(0) &&
        player(0)->shot_controller()->shot_frame() >= 0 && !player(0)->focused_mode();
}
bool Weapon::focused_shooting() {
    return !weapon_shooting_suppressed() && player(0) &&
        player(0)->shot_controller()->shot_frame() >= 0 && player(0)->focused_mode();
}
std::uint8_t Weapon::passive_active() { return passive; }

} // namespace th20
