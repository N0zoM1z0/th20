// Whether a bomb is active (0x00478130).
#include "Bomb.hpp"
namespace th20 {
bool BombInf::active() const {
    return active_state == 1;
}
}
