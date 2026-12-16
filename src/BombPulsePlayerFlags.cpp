// 0x004790A0: set player flag bit 2 once a bomb has started.
#include "GameplayProtocol.hpp"
#include "BombPulse.hpp"
#include "Player.hpp"
using namespace th20;
void PlayerInf::mark_bomb_used() {
    reinterpret_cast<Player*>(this)->entity_flags.bits |= player_flag::bomb_used;
}
