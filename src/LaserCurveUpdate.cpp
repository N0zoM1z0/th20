#include "LaserCurveInf.hpp"

namespace th20 {

std::int32_t LaserCurveInf::update() {
    if (slot_18() != 0)
        return -1;
    check_player_collision(0);
    animation_0.update();
    animation_1.update();
    timer_48 += field_84_real * field_88_real;
    flags &= ~0x20u;
    return 0;
}

} // namespace th20
