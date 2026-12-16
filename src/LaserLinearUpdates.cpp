#include "GameplayProtocol.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"

namespace th20 {

std::int32_t LaserInfiniteInf::update() {
    if (advance() != 0)
        return 1;
    check_player_collision(0);
    animation_0.set_scale_x(width / animation_0.sprite_data()->width);
    animation_0.set_scale_y(length / animation_0.sprite_data()->height);
    animation_0.update();
    if (start_offset == 0.0f)
        animation_1.update();
    flags &= ~laser_flag::advanced_this_frame;
    return 0;
}

std::int32_t LaserLineInf::update() {
    if (advance() != 0)
        return 1;
    check_player_collision(0);
    animation_0.set_scale_x(width / animation_0.sprite_data()->width);
    animation_0.set_scale_y(length / animation_0.sprite_data()->height);
    animation_0.update();
    if (start_offset == 0.0f)
        animation_1.update();
    animation_2.update();
    path_time++;
    flags &= ~laser_flag::advanced_this_frame;
    return 0;
}
} // namespace th20
