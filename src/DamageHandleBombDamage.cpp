#include "GameplayProtocol.hpp"
#include "DamageRegion.hpp"

namespace th20 {

void HitInf::enable_bomb_damage() {
    flags.bits |= damage_region_flag::bomb_damage;
}

DamageHandle DamageHandle::enable_bomb_damage() {
    if (resolve())
        resolve()->enable_bomb_damage();
    return *this;
}

} // namespace th20
