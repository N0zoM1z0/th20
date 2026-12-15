#include "Enemy.hpp"

namespace th20 {

// 0x00497240: sets bit 9 of the enemy state flag word.
void __fastcall set_enemy_state_flag_04_bit_9(EnemyInf* enemy) {
    enemy->state.flags.state_word |= 0x200u;
}

} // namespace th20
