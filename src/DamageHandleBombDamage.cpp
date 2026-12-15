#include "DamageRegion.hpp"

namespace th20 {

void HitInf::enable_bomb_damage() {
    flags.bits |= 0x10u;
}

DamageHandle DamageHandle::enable_bomb_damage() {
    if (resolve())
        resolve()->enable_bomb_damage();
    return *this;
}

} // namespace th20
