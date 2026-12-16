#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"

namespace th20 {

std::int32_t LaserCurveInf::update() {
    if (advance() != 0)
        return -1;
    check_player_collision(0);
    body_animation.update();
    origin_animation.update();
    path_time += frame_time_scale * time_scale;
    flags &= ~laser_flag::advanced_this_frame;
    return 0;
}

} // namespace th20
