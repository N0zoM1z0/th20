// Native BombController active-state predicate at 0x00478130.
#include "Bomb.hpp"
namespace th20 {
bool BombController::active() const {
    return active_state == 1;
}
}
