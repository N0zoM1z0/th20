#include "LaserCurveInf.hpp"

namespace th20 {

std::int32_t LaserCurveInf::update() {
    if (advance() != 0)
        return -1;
    check_player_collision(0);
    animation_0.update();
    animation_1.update();
    path_time += frame_time_scale * time_scale;
    flags &= ~0x20u;
    return 0;
}

} // namespace th20
