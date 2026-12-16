#include "GameplayProtocol.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"

namespace th20 {

std::int32_t LaserInfiniteInf::update() {
    if (advance() != 0)
        return 1;
    check_player_collision(0);
    body_animation.set_scale_x(width / body_animation.sprite_data()->width);
    body_animation.set_scale_y(length / body_animation.sprite_data()->height);
    body_animation.update();
    if (start_offset == 0.0f)
        origin_animation.update();
    flags &= ~laser_flag::advanced_this_frame;
    return 0;
}

std::int32_t LaserLineInf::update() {
    if (advance() != 0)
        return 1;
    check_player_collision(0);
    body_animation.set_scale_x(width / body_animation.sprite_data()->width);
    body_animation.set_scale_y(length / body_animation.sprite_data()->height);
    body_animation.update();
    if (start_offset == 0.0f)
        origin_animation.update();
    endpoint_animation.update();
    path_time++;
    flags &= ~laser_flag::advanced_this_frame;
    return 0;
}
} // namespace th20
