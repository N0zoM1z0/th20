#include "PlayerRecord.hpp"
#include "Enemy.hpp"
#include <algorithm>

namespace th20 {

std::int32_t PlayerRecord::stone_attack_variant() { return field_94 = std::clamp(field_94, 0, 999999); }

void EnemyPattern::set_stone_count(std::uint32_t kind, std::uint32_t value) { set_count(kind, value); }
void PlayerRecord::add_stone_red(std::int32_t amount) { field_84 += amount; field_84 = std::clamp(field_84, 0, 999999); }
void PlayerRecord::add_stone_blue(std::int32_t amount) { field_88 += amount; field_88 = std::clamp(field_88, 0, 999999); }
void PlayerRecord::add_stone_yellow(std::int32_t amount) { field_8c += amount; field_8c = std::clamp(field_8c, 0, 999999); }
void PlayerRecord::add_stone_green(std::int32_t amount) { field_90 += amount; field_90 = std::clamp(field_90, 0, 999999); }
void PlayerRecord::add_stone_total(std::int32_t amount) { field_94 += amount; field_94 = std::clamp(field_94, 0, 999999); }
void PlayerRecord::add_stone_limit(std::int32_t amount) { field_60 += amount; field_60 = std::clamp(field_60, 0, 5000); }

} // namespace th20

using namespace th20;

EnemyCounters& EnemyInf::stone_counters() { return state.counters; }

EnemyPattern& EnemyInf::stone_pattern() { return state.pattern; }
