#include "Enemy.hpp"

namespace th20 {

// 0x00497240: sets bit 9 of the enemy state flag word.
void __fastcall mark_enemy_for_release(EnemyInf* enemy) {
    enemy->state.flags.state_word |= 0x200u;
}

} // namespace th20
