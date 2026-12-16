#include "AnimationProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserLineInf.hpp"
#include "SprtCtrlInf.hpp"
#include "MotionMath.hpp"
#include "SpriteVertices.hpp"
#include "WindowState.hpp"

namespace th20 {

std::int32_t LaserCurveInf::draw() {
    sprtVERTEXC* vertex = vertices;
    LaserCurveVtxInf* point = point_data;
    float u = 0.0f;
    Angle perpendicular;
    Angle previous;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(parameters.count); ++i) {
        vertex->reciprocal_w = 1.0f;
        vertex->color = 0xffffffffu;
        vertex->u = u;
        vertex->v = body_animation.texture_v(0);
        if (i == 0) {
            perpendicular = 3.1415927f / 2.0f + point->direction;
        } else {
            perpendicular = 3.1415927f / 2.0f + point->direction;
            previous = point[-1].direction + 3.1415927f / 2.0f;
            perpendicular += (previous - perpendicular) / 2.0f;
        }
        polar(vertex->position, perpendicular, parameters.width * 0.5f);
        vertex->position += point->position;
        vertex->position.x += static_cast<float>(window_state.mesh_view_x(view_index));
        vertex->position.y += static_cast<float>(window_state.mesh_view_y(view_index));
        vertex->position.z = 0.0f;
        ++vertex;
        vertex->reciprocal_w = 1.0f;
        vertex->color = 0xffffffffu;
        vertex->u = u;
        vertex->v = body_animation.texture_v(2);
        if (i == 0) {
            perpendicular = point->direction - 3.1415927f / 2.0f;
        } else {
            perpendicular = point->direction - 3.1415927f / 2.0f;
            previous = point[-1].direction - 3.1415927f / 2.0f;
            perpendicular += (previous - perpendicular) / 2.0f;
        }
        polar(vertex->position, perpendicular, parameters.width * 0.5f);
        vertex->position += point->position;
        vertex->position.x += static_cast<float>(window_state.mesh_view_x(view_index));
        vertex->position.y += static_cast<float>(window_state.mesh_view_y(view_index));
        vertex->position.z = 0.0f;
        ++vertex;
        ++point;
        u = 1.0f /
            static_cast<float>(static_cast<std::int32_t>(parameters.count) - 1) + u;
    }
    body_animation.base.flags.state_flags |= anm_state_flag::strip_offset_applied;
    current_animation_pool->draw_screen_strip(
        &body_animation, vertices, parameters.count * 2);
    if (static_cast<std::int32_t>(parameters.count) >= static_cast<std::int32_t>(path_time)) {
        origin_animation.set_base_position(point_data[parameters.count - 1].position);
        origin_animation.submit_draw();
    }
    return 0;
}

std::int32_t LaserInfiniteInf::draw() {
    body_animation.set_base_position(position);
    body_animation.set_rotation(add_angles(angle, 3.1415927f / 2.0f));
    body_animation.submit_draw();
    if (start_offset == 0.0f) {
        origin_animation.set_base_position(position);
        origin_animation.submit_draw();
    }
    return 0;
}

std::int32_t LaserLineInf::draw() {
    body_animation.set_base_position(position);
    body_animation.set_rotation(add_angles(angle, 3.1415927f / 2.0f));
    body_animation.submit_draw();
    endpoint(endpoint_animation.position_ref());
    endpoint_animation.submit_draw();
    if (start_offset == 0.0f) {
        origin_animation.set_base_position(position);
        origin_animation.submit_draw();
    }
    return 0;
}

} // namespace th20
