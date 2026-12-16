#include "Enemy.hpp"

namespace th20 {

// Returns state. Session::table sits at the same offset (0x88), so the
// compiled getter is identical to Session::player_table (0x004989F0) and the
// two share one body. Used by opcode 802.
} // namespace th20

using namespace th20;

EnemyState& EnemyInf::state_value() { return state; }
