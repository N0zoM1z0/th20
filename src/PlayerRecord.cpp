#include "GameplayProtocol.hpp"
#include "PlayerRecord.hpp"

#include <algorithm>

namespace th20 {

PlayerRecord::PlayerRecord()
    : score(0),
      character(0),
      main_stone(0),
      focused_stone(0),
      unfocused_stone(0),
      passive_stone(0),
      main_stone_choice(0),
      focused_stone_choice(0),
      unfocused_stone_choice(0),
      passive_stone_choice(0),
      main_component_state(0),
      focused_uses_main_stone(0),
      unfocused_uses_main_stone(0),
      passive_uses_main_stone(0),
      power(0),
      max_power(400),
      power_per_level(100),
      point_items_collected(0),
      point_item_value(10000),
      point_value_bonus(0),
      point_value_bonus_scale(5000),
      weapon_gauge(0),
      weapon_gauge_max(100),
      weapon_phase_length(1),
      unread_after_weapon_phase_length(0),
      stone_gauge(0),
      stone_gauge_threshold(0),
      red_stone_charge(0),
      blue_stone_charge(0),
      yellow_stone_charge(0),
      green_stone_charge(0),
      red_stone_level(0),
      blue_stone_level(0),
      yellow_stone_level(0),
      green_stone_level(0),
      red_stones_summoned(0),
      blue_stones_summoned(0),
      yellow_stones_summoned(0),
      green_stones_summoned(0),
      stones_summoned(0),
      pending_stone_color(-1),
      focused_shot_damage_bonus(0),
      unfocused_shot_damage_bonus(0),
      item_gauge_bonus_enabled(0),
      item_drop_bonus_enabled(0),
      weapon_phase_bonus(0),
      enemy_damage_bonus_percent(0),
      graze_passive_enabled(0),
      graze_passive_counter(0),
      lives(-1),
      max_lives(0),
      life_pieces(0),
      extend_count(0),
      miss_count(0),
      bombs(0),
      bomb_pieces(0),
      default_bombs(2),
      max_bombs(0),
      phase_bonus_declared(0),
      phase_bonus_earned(0),
      graze_count(0),
      hitbox_scale_percent(0),
      record_index(0) {}
void PlayerRecord::add_phase_bonus_declared(std::int32_t delta) {
    phase_bonus_declared = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(phase_bonus_declared) + static_cast<std::uint32_t>(delta));
    phase_bonus_declared = std::clamp(phase_bonus_declared, 0, 999999);
}
void PlayerRecord::add_phase_bonus_earned(std::int32_t delta) {
    phase_bonus_earned = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(phase_bonus_earned) + static_cast<std::uint32_t>(delta));
    phase_bonus_earned = std::clamp(phase_bonus_earned, 0, 999999);
}
std::uint64_t PlayerRecord::current_score() const {return score;}
void PlayerRecord::set_record_index(std::int32_t value) {
    record_index = value;
}
void PlayerRecord::set_power(std::int32_t value) {
    power = value;
    power = std::clamp(power, 0, 400);
}
void PlayerRecord::set_max_power(std::int32_t value) {
    max_power = value;
    max_power = std::clamp(max_power, 400, 400);
}
void PlayerRecord::set_power_per_level(std::int32_t value) {
    power_per_level = value;
    power_per_level = std::clamp(power_per_level, 100, 400);
}
void PlayerRecord::set_default_bombs(std::int32_t value) {
    default_bombs = value;
    default_bombs = std::clamp(default_bombs, 2, 10);
}
void PlayerRecord::set_bomb_pieces(std::int32_t value) {
    bomb_pieces = value;
    bomb_pieces = std::clamp(bomb_pieces, 0, 10);
}
void PlayerRecord::set_life_pieces(std::int32_t value) {
    life_pieces = value;
    life_pieces = std::clamp(life_pieces, 0, 10);
}
void PlayerRecord::set_extend_count(std::int32_t value) {
    extend_count = value;
    extend_count = std::clamp(extend_count, 0, 100);
}
void PlayerRecord::set_graze_count(std::int32_t value) {
    graze_count = value;
    graze_count = std::clamp(graze_count, 0, 99999999);
}
void PlayerRecord::set_weapon_gauge(std::int32_t value) {
    weapon_gauge = value;
    weapon_gauge = std::clamp(weapon_gauge, 0, 500);
}
void PlayerRecord::set_weapon_gauge_max(std::int32_t value) {
    weapon_gauge_max = value;
    weapon_gauge_max = std::clamp(weapon_gauge_max, 100, 500);
}
void PlayerRecord::set_weapon_phase_length(std::int32_t value) {
    weapon_phase_length = value;
    weapon_phase_length = std::clamp(weapon_phase_length, 1, 100);
}
void PlayerRecord::set_focused_shot_damage_bonus(std::int32_t value) {
    focused_shot_damage_bonus = value;
    focused_shot_damage_bonus = std::clamp(focused_shot_damage_bonus, 0, 100);
}
void PlayerRecord::set_unfocused_shot_damage_bonus(std::int32_t value) {
    unfocused_shot_damage_bonus = value;
    unfocused_shot_damage_bonus = std::clamp(unfocused_shot_damage_bonus, 0, 100);
}
void PlayerRecord::set_item_gauge_bonus_enabled(std::uint8_t value) {
    item_gauge_bonus_enabled = value;
}
void PlayerRecord::set_item_drop_bonus_enabled(std::uint8_t value) {
    item_drop_bonus_enabled = value;
}
void PlayerRecord::set_weapon_phase_bonus(std::int32_t value) {
    weapon_phase_bonus = value;
    weapon_phase_bonus = std::clamp(weapon_phase_bonus, 0, 100);
}
void PlayerRecord::set_graze_passive_enabled(std::uint8_t value) {
    graze_passive_enabled = value;
}
void PlayerRecord::set_point_value_bonus(std::int32_t value) {
    point_value_bonus = value;
    point_value_bonus = std::clamp(point_value_bonus, 0, 1000000);
}
void PlayerRecord::set_point_items_collected(std::int32_t value) {
    point_items_collected = value;
    point_items_collected = std::clamp(point_items_collected, 0, 1000000);
}
void PlayerRecord::set_point_item_value(std::int32_t value) {
    point_item_value = value;
    point_item_value = std::clamp(point_item_value, 10000, 1000000);
}
void PlayerRecord::set_point_value_bonus_scale(std::int32_t value) {
    point_value_bonus_scale = value;
    point_value_bonus_scale = std::clamp(point_value_bonus_scale, 5000, 10000);
}
void PlayerRecord::set_enemy_damage_bonus(std::int32_t value) {
    enemy_damage_bonus_percent = value;
    enemy_damage_bonus_percent = std::clamp(enemy_damage_bonus_percent, 0, 100);
}
void PlayerRecord::set_stone_gauge(std::int32_t value) {
    stone_gauge = value;
    stone_gauge = std::clamp(stone_gauge, 0, 10000);
}
void PlayerRecord::set_red_stone_charge(std::int32_t value) {
    red_stone_charge = value;
    red_stone_charge = std::clamp(red_stone_charge, 0, 1000);
}
void PlayerRecord::set_blue_stone_charge(std::int32_t value) {
    blue_stone_charge = value;
    blue_stone_charge = std::clamp(blue_stone_charge, 0, 1000);
}
void PlayerRecord::set_yellow_stone_charge(std::int32_t value) {
    yellow_stone_charge = value;
    yellow_stone_charge = std::clamp(yellow_stone_charge, 0, 1000);
}
void PlayerRecord::set_green_stone_charge(std::int32_t value) {
    green_stone_charge = value;
    green_stone_charge = std::clamp(green_stone_charge, 0, 1000);
}
void PlayerRecord::set_stone_gauge_threshold(std::int32_t value) {
    stone_gauge_threshold = value;
    stone_gauge_threshold = std::clamp(stone_gauge_threshold, 0, 5000);
}
void PlayerRecord::set_red_stone_level(std::int32_t value) {
    red_stone_level = value;
    red_stone_level = std::clamp(red_stone_level, 0, 4);
}
void PlayerRecord::set_blue_stone_level(std::int32_t value) {
    blue_stone_level = value;
    blue_stone_level = std::clamp(blue_stone_level, 0, 4);
}
void PlayerRecord::set_yellow_stone_level(std::int32_t value) {
    yellow_stone_level = value;
    yellow_stone_level = std::clamp(yellow_stone_level, 0, 4);
}
void PlayerRecord::set_green_stone_level(std::int32_t value) {
    green_stone_level = value;
    green_stone_level = std::clamp(green_stone_level, 0, 4);
}
void PlayerRecord::set_red_stones_summoned(std::int32_t value) {
    red_stones_summoned = value;
    red_stones_summoned = std::clamp(red_stones_summoned, 0, 999999);
}
void PlayerRecord::set_blue_stones_summoned(std::int32_t value) {
    blue_stones_summoned = value;
    blue_stones_summoned = std::clamp(blue_stones_summoned, 0, 999999);
}
void PlayerRecord::set_yellow_stones_summoned(std::int32_t value) {
    yellow_stones_summoned = value;
    yellow_stones_summoned = std::clamp(yellow_stones_summoned, 0, 999999);
}
void PlayerRecord::set_green_stones_summoned(std::int32_t value) {
    green_stones_summoned = value;
    green_stones_summoned = std::clamp(green_stones_summoned, 0, 999999);
}
void PlayerRecord::set_stones_summoned(std::int32_t value) {
    stones_summoned = value;
    stones_summoned = std::clamp(stones_summoned, 0, 999999);
}
void PlayerRecord::set_max_lives(std::int32_t value) {
    max_lives = value;
    max_lives = std::clamp(max_lives, 0, 7);
}
void PlayerRecord::set_max_bombs(std::int32_t value) {
    max_bombs = value;
    max_bombs = std::clamp(max_bombs, 0, 7);
}
void PlayerRecord::set_lives(std::int32_t value) {
    lives = value;
    lives = std::clamp(lives, -1, 7);
}
void PlayerRecord::set_main_stone_choice(std::int32_t value) {
    main_stone_choice = value;
}
void PlayerRecord::set_main_stone(std::int32_t value) { main_stone = value; }
void PlayerRecord::set_character(std::int32_t value) { character = value; }
void PlayerRecord::set_focused_stone(std::int32_t value) { focused_stone = value; }
void PlayerRecord::set_unfocused_stone(std::int32_t value) { unfocused_stone = value; }
void PlayerRecord::set_passive_stone(std::int32_t value) { passive_stone = value; }
void PlayerRecord::set_unfocused_stone_choice(std::int32_t value) {
    unfocused_stone_choice = value;
}
void PlayerRecord::set_focused_stone_choice(std::int32_t value) {
    focused_stone_choice = value;
}
void PlayerRecord::set_passive_stone_choice(std::int32_t value) {
    passive_stone_choice = value;
}
std::int32_t PlayerRecord::starting_power() {
    power_per_level = std::clamp(power_per_level, 100, 400);
    return power_per_level;
}

std::int32_t PlayerRecord::focused_stone_value() {return focused_stone;}
std::int32_t PlayerRecord::unfocused_stone_value() {return unfocused_stone;}
std::uint8_t PlayerRecord::item_drop_bonus_enabled_value() {return item_drop_bonus_enabled;}
std::uint8_t PlayerRecord::passive_uses_main_stone_value() {return passive_uses_main_stone;}

// The addition wraps as a 32-bit value before the signed clamp is applied.
void PlayerRecord::add_graze_count(std::int32_t amount) {
    graze_count = static_cast<std::int32_t>(static_cast<std::uint32_t>(graze_count)
        + static_cast<std::uint32_t>(amount));
    graze_count = std::clamp(graze_count, 0, 99999999);
}
void PlayerRecord::add_point_value_bonus(std::int32_t amount) {
    point_value_bonus = static_cast<std::int32_t>(static_cast<std::uint32_t>(point_value_bonus)
        + static_cast<std::uint32_t>(amount));
    point_value_bonus = std::clamp(point_value_bonus, 0, 1000000);
}
void PlayerRecord::add_stone_gauge(std::int32_t amount) {
    stone_gauge = static_cast<std::int32_t>(static_cast<std::uint32_t>(stone_gauge)
        + static_cast<std::uint32_t>(amount));
    stone_gauge = std::clamp(stone_gauge, 0, 10000);
}

std::int32_t PlayerRecord::reward_limit() { return 1000; }
void PlayerRecord::add_red_stone_charge(std::int32_t amount) {
    red_stone_charge = static_cast<std::int32_t>(static_cast<std::uint32_t>(red_stone_charge)
        + static_cast<std::uint32_t>(amount));
    if (red_stone_charge >= reward_limit()) {
        red_stone_charge = reward_limit();
        if (pending_stone_color < 0) pending_stone_color = 0;
    }
}
void PlayerRecord::add_blue_stone_charge(std::int32_t amount) {
    blue_stone_charge = static_cast<std::int32_t>(static_cast<std::uint32_t>(blue_stone_charge)
        + static_cast<std::uint32_t>(amount));
    if (blue_stone_charge >= reward_limit()) {
        blue_stone_charge = reward_limit();
        if (pending_stone_color < 0) pending_stone_color = 1;
    }
}
void PlayerRecord::add_yellow_stone_charge(std::int32_t amount) {
    yellow_stone_charge = static_cast<std::int32_t>(static_cast<std::uint32_t>(yellow_stone_charge)
        + static_cast<std::uint32_t>(amount));
    if (yellow_stone_charge >= reward_limit()) {
        yellow_stone_charge = reward_limit();
        if (pending_stone_color < 0) pending_stone_color = 2;
    }
}
void PlayerRecord::add_green_stone_charge(std::int32_t amount) {
    green_stone_charge = static_cast<std::int32_t>(static_cast<std::uint32_t>(green_stone_charge)
        + static_cast<std::uint32_t>(amount));
    if (green_stone_charge >= reward_limit()) {
        green_stone_charge = reward_limit();
        if (pending_stone_color < 0) pending_stone_color = 3;
    }
}
void PlayerRecord::add_reward(std::int32_t kind, std::int32_t amount) {
    switch (kind) {
    case stone_choice::red: case stone_choice::red_2: default: add_red_stone_charge(amount); break;
    case stone_choice::blue: case stone_choice::blue_2: add_blue_stone_charge(amount); break;
    case stone_choice::yellow: case stone_choice::yellow_2: add_yellow_stone_charge(amount); break;
    case stone_choice::green: case stone_choice::green_2: add_green_stone_charge(amount); break;
    }
}

} // namespace th20
