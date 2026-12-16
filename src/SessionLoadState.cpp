#include "SystemProtocol.hpp"
#include "Session.hpp"

#include <algorithm>

namespace th20 {

// Loading resets the live records through their setters. Construction has
// different defaults and also initializes fields retained by this protocol.
void PlayerRecord::reset_for_load(std::int32_t index) {
    set_record_index(index);
    set_power(0);
    set_max_power(400);
    set_power_per_level(100);
    set_default_bombs(2);
    set_bombs(clamped_default_bombs());
    set_bomb_pieces(0);
    set_life_pieces(0);
    set_extend_count(0);
    set_graze_count(0);
    set_weapon_gauge(0);
    set_weapon_gauge_max(100);
    set_weapon_phase_length(1);
    set_focused_shot_damage_bonus(0);
    set_unfocused_shot_damage_bonus(0);
    set_item_gauge_bonus_enabled(0);
    set_item_drop_bonus_enabled(0);
    set_weapon_phase_bonus(0);
    set_graze_passive_enabled(0);
    set_point_value_bonus(0);
    set_point_items_collected(0);
    set_point_item_value(10000);
    set_point_value_bonus_scale(5000);
    set_enemy_damage_bonus(0);
    set_stone_gauge(0);
    set_red_stone_charge(0);
    set_blue_stone_charge(0);
    set_yellow_stone_charge(0);
    set_green_stone_charge(0);
    set_stone_gauge_threshold(0);
    set_red_stone_level(0);
    set_blue_stone_level(0);
    set_yellow_stone_level(0);
    set_green_stone_level(0);
    set_red_stones_summoned(0);
    set_blue_stones_summoned(0);
    set_yellow_stones_summoned(0);
    set_green_stones_summoned(0);
    set_stones_summoned(0);
}

void PlayerTable::reset_for_load() {
    unread_load_word = 0;
    miss_count = 0;
    for (std::int32_t index = 0; index < 2; ++index)
        players[index].reset_for_load(index);
}

void PlayerRecord::set_score(std::uint64_t value) { score = value; }

void PlayerTable::set_mode(std::int32_t value) { difficulty = value; }
void PlayerTable::set_continue_count(std::int32_t value) {
    continue_count = value;
    continue_count = std::clamp(continue_count, 0, 9);
}
void PlayerTable::set_stage_frames(std::int32_t value) {
    stage_frames = value;
    stage_frames = std::clamp(stage_frames, 0, 999999999);
}
void PlayerTable::set_music_frames(std::int32_t value) {
    music_frames = value;
    music_frames = std::clamp(music_frames, 0, 999999999);
}
void PlayerTable::set_start_stage(std::int32_t value) {
    start_stage = value;
    start_stage = std::clamp(start_stage, 0, 999);
}
void PlayerTable::set_bounded_minimum(std::int32_t value) { bounded_minimum = value; }
void PlayerTable::set_bounded_maximum(std::int32_t value) { bounded_maximum = value; }
std::int32_t PlayerTable::bounded_minimum_value() { return bounded_minimum; }
void PlayerTable::set_scaled_bounded_value(float value) {
    bounded_value = static_cast<std::int32_t>(value * 100.0f);
    if (bounded_value >= bounded_maximum)
        bounded_value = bounded_maximum;
    else if (bounded_value < bounded_minimum)
        bounded_value = bounded_minimum;
}

bool Session::is_practice() { return practice_mode != practice_kind::none; }
void Session::clear_high_score_beaten() { flags.bits &= ~session_flag::high_score_beaten; }
void Session::set_advancing_stage(std::uint32_t value) { flags.fields.advancing_stage = value; }
void Session::set_high_score(std::uint64_t value) { high_score = value; }
std::uint64_t Session::high_score_value() { return high_score; }
void Session::set_high_score_continues(std::int32_t value) { high_score_continues = value; }
std::uint64_t Session::current_score() { return table.player(0).current_score(); }
void Session::set_primary_score(std::uint32_t value) { table.player(0).set_score(value); }
void Session::set_mode(std::int32_t value) { table.set_mode(value); }
void Session::set_continue_count(std::int32_t value) { table.set_continue_count(value); }
void Session::set_start_stage(std::int32_t value) { table.set_start_stage(value); }

} // namespace th20
