#include "LaserInfiniteInf.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"

namespace th20 {
extern const float native_zero_56e0e8;

std::int32_t LaserInfiniteInf::update() {
    if (slot_18() != 0)
        return 1;
    check_player_collision(0);
    animation_0.set_scale_x(speed / animation_0.sprite_data()->extent_4c);
    animation_0.set_scale_y(field_74 / animation_0.sprite_data()->extent_48);
    animation_0.update();
    if (field_80 == native_zero_56e0e8)
        animation_1.update();
    flags &= ~0x20u;
    return 0;
}

std::int32_t LaserLineInf::update() {
    if (slot_18() != 0)
        return 1;
    check_player_collision(0);
    animation_0.set_scale_x(speed / animation_0.sprite_data()->extent_4c);
    animation_0.set_scale_y(field_74 / animation_0.sprite_data()->extent_48);
    animation_0.update();
    if (field_80 == native_zero_56e0e8)
        animation_1.update();
    animation_2.update();
    timer_48++;
    flags &= ~0x20u;
    return 0;
}
} // namespace th20
