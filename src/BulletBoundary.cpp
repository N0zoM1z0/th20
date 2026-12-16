// Bullet boundary handling: route to one of four reflection functions.
// The rectangle test (0x00485420) is in BulletRectangle.cpp.
#include "GameplayProtocol.hpp"
#include "MenuProtocol.hpp"
#include "Bullet.hpp"
#include "BulletRectangle.hpp"
#include "SoundInf.hpp"
#include "MotionMath.hpp"
namespace th20 {

int Bullet::handle_boundary() {
    if ((context->bullet_controller()->reflection_bounds_ref().x <= 0.0f &&
         bullet_outside_rectangle(position, 0.0f, 0.0f,
                       commands.at(4).bounds_or_position.x, commands.at(4).bounds_or_position.y)) ||
        (context->bullet_controller()->reflection_bounds_ref().x > 0.0f &&
         bullet_outside_rectangle(position, 0.0f, 0.0f,
                      context->bullet_controller()->reflection_bounds_ref().x,
                      context->bullet_controller()->reflection_bounds_ref().y))) {
        std::int32_t reflected = 0;
        if ((commands.at(4).mode_or_edges & boundary_edge::top) && reflect_at_upper_y()) reflected = 1;
        if ((commands.at(4).mode_or_edges & boundary_edge::bottom) && reflect_at_y_limit()) reflected = 1;
        if ((commands.at(4).mode_or_edges & boundary_edge::right) && reflect_at_right_x()) reflected = 1;
        if ((commands.at(4).mode_or_edges & boundary_edge::left) && reflect_at_left_x()) reflected = 1;
        if (reflected) {
            if (commands.at(4).speed > (-9.9e+02f))
                speed = commands.at(4).speed;
            polar(velocity, static_cast<float>(angle), speed);
            ++commands.at(4).duration_or_count;
            if (sound_effect_index >= 0) process_sound.request_effect(sound_effect_index,0);
        }
        if (static_cast<std::int32_t>(commands.at(4).duration_or_count) >= static_cast<std::int32_t>(commands.at(4).limit_or_mode)) {
            command_flags.words.low &= ~bullet_command_flag::boundary_reflection;
            return 1;
        }
    }
    return 0;
}
}
