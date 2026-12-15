#include "PlayerRecord.hpp"
#include "Enemy.hpp"
#include <algorithm>

namespace th20 {

std::int32_t PlayerRecord::stone_attack_variant() { return stones_summoned = std::clamp(stones_summoned, 0, 999999); }

void EnemyPattern::set_stone_count(std::uint32_t kind, std::uint32_t value) { set_count(kind, value); }
void PlayerRecord::add_stone_red(std::int32_t amount) { red_stones_summoned += amount; red_stones_summoned = std::clamp(red_stones_summoned, 0, 999999); }
void PlayerRecord::add_stone_blue(std::int32_t amount) { blue_stones_summoned += amount; blue_stones_summoned = std::clamp(blue_stones_summoned, 0, 999999); }
void PlayerRecord::add_stone_yellow(std::int32_t amount) { yellow_stones_summoned += amount; yellow_stones_summoned = std::clamp(yellow_stones_summoned, 0, 999999); }
void PlayerRecord::add_stone_green(std::int32_t amount) { green_stones_summoned += amount; green_stones_summoned = std::clamp(green_stones_summoned, 0, 999999); }
void PlayerRecord::add_stone_total(std::int32_t amount) { stones_summoned += amount; stones_summoned = std::clamp(stones_summoned, 0, 999999); }
void PlayerRecord::add_stone_limit(std::int32_t amount) { stone_gauge_threshold += amount; stone_gauge_threshold = std::clamp(stone_gauge_threshold, 0, 5000); }

} // namespace th20

using namespace th20;

EnemyCounters& EnemyInf::stone_counters() { return state.counters; }

EnemyPattern& EnemyInf::stone_pattern() { return state.pattern; }
