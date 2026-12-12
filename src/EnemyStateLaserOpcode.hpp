#pragma once
#include <cstdint>

namespace th20 {
struct EnemyState;

// Source fragments for the lookup and mutation cases. The four creation
// cases live in EnemyState::execute_opcode.
bool execute_enemy_laser_lookup_opcode(EnemyState& state, std::int32_t opcode);
bool execute_enemy_laser_mutation_opcode(EnemyState& state, std::int32_t opcode);
}
