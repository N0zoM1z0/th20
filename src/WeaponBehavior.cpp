#include "GameplayProtocol.hpp"
#include "Weapon.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "WeaponStoneInfo.hpp"
#include <algorithm>

namespace th20 {

std::int32_t PlayerRecord::clamped_phase_bonus() {
    weapon_phase_bonus = std::clamp(weapon_phase_bonus, 0, 100);
    return weapon_phase_bonus;
}

std::int32_t weapon_phase_duration() {
    std::int32_t duration = player_record(0)->clamped_weapon_phase_length() * 1200 / 100;
    return player_record(0)->clamped_phase_bonus() * duration / 100 + duration;
}

std::uint8_t weapon_shooting_suppressed() {
    return weapon_stone_info(0)->beam_suppressed();
}

} // namespace th20

using namespace th20;

void StoneBaseInf::reset() {
    phase_timer = 0;
    shot_idle_timer = 0;
    active = 0;
    passive = 0;
}
void StoneBaseInf::initialize_main() {}
void StoneBaseInf::shoot_main(int, int, int) {}
void StoneBaseInf::shoot_focused(int, int, int) {}
void StoneBaseInf::shoot_unfocused(int, int, int) {}
const Vector2* StoneBaseInf::focused_offset(int, int) { return nullptr; }
const Vector2* StoneBaseInf::unfocused_offset(int, int) { return nullptr; }
void StoneBaseInf::activate_main() {}
void StoneBaseInf::activate_focused() {}
void StoneBaseInf::activate_unfocused() {}
void StoneBaseInf::initialize_focused_option(PlayerOption*, int) {}
void StoneBaseInf::initialize_unfocused_option(PlayerOption*, int) {}
void StoneBaseInf::update_focused_option(PlayerOption*, int) {}
void StoneBaseInf::update_unfocused_option(PlayerOption*, int) {}
void StoneBaseInf::initialize_passive() {}
void StoneBaseInf::CalcMain() {}
void StoneBaseInf::update_focused() {}
void StoneBaseInf::update_unfocused() {}
void StoneBaseInf::CalcSub() { passive = 0; }
int StoneBaseInf::script_variant() { return 0; }
void StoneBaseInf::start_phase() {}
int StoneBaseInf::OnStoneAttack() { return 0; }
int StoneBaseInf::end_phase() { active = 0; return 0; }
int StoneBaseInf::cancel_phase() { return 0; }
const FVector* StoneBaseInf::phase_position() { return nullptr; }
int StoneBaseInf::shot_script_index() {
    switch (role) {
    case stone_role::main: return stone_id * 20 + player_record(0)->available_option_count();
    case stone_role::unfocused: return stone_id * 20 + player_record(0)->available_option_count() + 5;
    case stone_role::focused: return stone_id * 20 + player_record(0)->available_option_count() + 10;
    default: return 0;
    }
}
std::uint8_t StoneBaseInf::phase_active() { return active; }
bool StoneBaseInf::unfocused_shooting() {
    return !weapon_shooting_suppressed() && player(0) &&
        player(0)->shot_controller()->shot_frame() >= 0 && !player(0)->focused_mode();
}
bool StoneBaseInf::focused_shooting() {
    return !weapon_shooting_suppressed() && player(0) &&
        player(0)->shot_controller()->shot_frame() >= 0 && player(0)->focused_mode();
}
std::uint8_t StoneBaseInf::passive_active() { return passive; }
