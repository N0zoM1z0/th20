#include "Enemy.hpp"

namespace th20 {

// This typed EnemyInf view emits the same relocation-free +0x88 getter as the
// existing Session::player_table head at 0x004989F0. It is a shared physical
// alias used by opcode 802, not a second original function or byte credit.
} // namespace th20

using namespace th20;

EnemyState& EnemyInf::state_value() { return state; }
