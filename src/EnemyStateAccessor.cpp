#include "Enemy.hpp"

namespace th20 {

// Returns the state at +0x88. The compiled getter is identical to
// Session::player_table (0x004989F0), so the two share one body. Used by
// opcode 802.
} // namespace th20

using namespace th20;

EnemyState& EnemyInf::state_value() { return state; }
