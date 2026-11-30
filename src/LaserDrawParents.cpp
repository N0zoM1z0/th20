#include "LaserCurveInf.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserLineInf.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "MotionMath.hpp"
#include "SpriteVertices.hpp"
#include "WindowState.hpp"

namespace th20 {
extern const float native_zero_56e0e8, native_pi, native_two, native_half;
extern const float native_one_56c8cc;

std::int32_t LaserCurveInf::draw() {
    SpriteTexturedVertex* vertex = field_132c;
    LaserCurvePathPoint* point = point_data;
    float u = 0.0f;
    Angle perpendicular;
    Angle previous;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(parameters.count); ++i) {
        vertex->reciprocal_w = native_one_56c8cc;
        vertex->color = 0xffffffffu;
        vertex->u = u;
        vertex->v = animation_0.texture_v(0);
        if (i == 0) {
            perpendicular = native_pi / native_two + point->direction;
        } else {
            perpendicular = native_pi / native_two + point->direction;
            previous = point[-1].direction + native_pi / native_two;
            perpendicular += (previous - perpendicular) / 2.0f;
        }
        polar(vertex->position, perpendicular, parameters.width * native_half);
        vertex->position += point->position;
        vertex->position.x += static_cast<float>(window_state.mesh_view_x(view_index));
        vertex->position.y += static_cast<float>(window_state.mesh_view_y(view_index));
        vertex->position.z = 0.0f;
        ++vertex;
        vertex->reciprocal_w = native_one_56c8cc;
        vertex->color = 0xffffffffu;
        vertex->u = u;
        vertex->v = animation_0.texture_v(2);
        if (i == 0) {
            perpendicular = point->direction - native_pi / native_two;
        } else {
            perpendicular = point->direction - native_pi / native_two;
            previous = point[-1].direction - native_pi / native_two;
            perpendicular += (previous - perpendicular) / 2.0f;
        }
        polar(vertex->position, perpendicular, parameters.width * native_half);
        vertex->position += point->position;
        vertex->position.x += static_cast<float>(window_state.mesh_view_x(view_index));
        vertex->position.y += static_cast<float>(window_state.mesh_view_y(view_index));
        vertex->position.z = 0.0f;
        ++vertex;
        ++point;
        u = native_one_56c8cc /
            static_cast<float>(static_cast<std::int32_t>(parameters.count) - 1) + u;
    }
    animation_0.base.flags.word_04 |= 0x200000u;
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_strip_mode9(
        &animation_0, field_132c, parameters.count * 2);
    if (static_cast<std::int32_t>(parameters.count) >= static_cast<std::int32_t>(timer_48)) {
        animation_1.set_base_position(point_data[parameters.count - 1].position);
        animation_1.submit_draw();
    }
    return 0;
}

std::int32_t LaserInfiniteInf::draw() {
    animation_0.set_base_position(position);
    animation_0.set_rotation(add_angles(angle, native_pi / native_two));
    animation_0.submit_draw();
    if (field_80 == native_zero_56e0e8) {
        animation_1.set_base_position(position);
        animation_1.submit_draw();
    }
    return 0;
}

std::int32_t LaserLineInf::draw() {
    animation_0.set_base_position(position);
    animation_0.set_rotation(add_angles(angle, native_pi / native_two));
    animation_0.submit_draw();
    endpoint(animation_2.position_ref());
    animation_2.submit_draw();
    if (field_80 == native_zero_56e0e8) {
        animation_1.set_base_position(position);
        animation_1.submit_draw();
    }
    return 0;
}

} // namespace th20
