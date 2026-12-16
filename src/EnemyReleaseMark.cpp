#include "GameplayProtocol.hpp"
#include "Enemy.hpp"

namespace th20 {

// 0x00497240: sets bit 9 of the enemy state flag word.
void __fastcall mark_enemy_for_release(EnemyInf* enemy) {
    enemy->state.flags.state_word |= enemy_state_flag::marked_for_release;
}

} // namespace th20
