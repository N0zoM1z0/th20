#include "DamageRegion.hpp"

namespace th20 {

void DamageRegion::enable_flag4() {
    flags.bits |= 0x10u;
}

DamageHandle DamageHandle::enable_damage_flag4() {
    if (resolve())
        resolve()->enable_flag4();
    return *this;
}

} // namespace th20
