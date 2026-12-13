#include "EffectPyramid.hpp"

#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "MotionMath.hpp"
#include "NativeAnimationReadView.hpp"
#include "WindowState.hpp"

namespace th20 {
std::uint32_t __fastcall animation_draw_color_490(Animation* animation);
}

using namespace th20;

#define PYRAMID_DRAW static_cast<AnimationDrawDetailedOwner*>(current_animation_pool)
#define PYRAMID_ALPHA(a) static_cast<NativeAnimationReadView*>(a)->color_alpha_44c650()

std::int32_t EffectPyramidInf::draw() {
    auto* facing = driver.resolve();
    static_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(facing);
    center_marker.set_scale(driver.scale_x(), driver.scale_y());
    Vector3 offset, origin;
    facing->position(offset);
    animation->position(origin);
    origin += offset;
    for (auto& marker : markers) {
        marker.set_scale_58(facing->scale_x_value(), facing->scale_y_value());
    }
    draw_points = points;
    for (auto& point : draw_points) {
        point.x *= animation->scale_x_value();
        point.y *= animation->scale_x_value();
        rotate_xy(point, point, animation->rotation_z_value());
        point.x *= facing->scale_x_value();
        point.y *= facing->scale_x_value();
        rotate_xy(point, point, facing->rotation_z_value());
        point.x *= window_state.scale_value() * 0.5f;
        point.y *= window_state.scale_value() * 0.5f;
        rotate_xy(point, point, facing->rotation_z_value());
    }
    draw_colors = colors;
    for (auto& color : draw_colors) {
        color.average_rgb(PackedColor(animation_draw_color_490(animation)));
        color.channels.alpha = (std::uint32_t(color.channels.alpha) * PYRAMID_ALPHA(animation)) >> 8;
        color.average_rgb(PackedColor(animation_draw_color_490(facing)));
        color.channels.alpha = (std::uint32_t(color.channels.alpha) * PYRAMID_ALPHA(facing)) >> 8;
    }
    if (draw_center) {
        PYRAMID_DRAW->draw_shape_43b960(origin.x, origin.y,
            facing->scale_x_value() * 112.0f * (window_state.scale_value() * 0.5f),
            0.0f, 8, 0x40u, 0xa0000020u);
    }
    PYRAMID_DRAW->draw_vertex_fan_43cb70(3, reinterpret_cast<const Vector2*>(&origin),
        &draw_points.data()[0], reinterpret_cast<const std::uint32_t*>(&draw_colors.data()[0]));
    PYRAMID_DRAW->draw_vertex_fan_43cb70(3, reinterpret_cast<const Vector2*>(&origin),
        &draw_points.data()[3], reinterpret_cast<const std::uint32_t*>(&draw_colors.data()[3]));
    PYRAMID_DRAW->draw_vertex_fan_43cb70(3, reinterpret_cast<const Vector2*>(&origin),
        &draw_points.data()[6], reinterpret_cast<const std::uint32_t*>(&draw_colors.data()[6]));
    PYRAMID_DRAW->draw_vertex_fan_43cb70(3, reinterpret_cast<const Vector2*>(&origin),
        &draw_points.data()[9], reinterpret_cast<const std::uint32_t*>(&draw_colors.data()[9]));

    float ring = radius * facing->scale_x_value() * animation->scale_x_value() / 3.0f;
    ring = window_state.scale_value() * 0.5f * ring;
    PackedColor shadow(0x80000000u);
    shadow.channels.alpha = (std::uint32_t(shadow.channels.alpha) * PYRAMID_ALPHA(animation)) >> 8;
    if (draw_center) ring = ring * 1.8f;
    PYRAMID_DRAW->draw_shape_43b960(draw_points[1].x + origin.x, draw_points[1].y + origin.y,
        highlighted == 3 ? ring : ring / 1.5f, 0.0f, 32, shadow.get(), shadow.get());
    PYRAMID_DRAW->draw_shape_43b960(draw_points[4].x + origin.x, draw_points[4].y + origin.y,
        highlighted == 4 ? ring : ring / 1.5f, 0.0f, 32, shadow.get(), shadow.get());
    PYRAMID_DRAW->draw_shape_43b960(draw_points[7].x + origin.x, draw_points[7].y + origin.y,
        highlighted == 2 ? ring : ring / 1.5f, 0.0f, 32, shadow.get(), shadow.get());
    PYRAMID_DRAW->draw_shape_43b960(draw_points[10].x + origin.x, draw_points[10].y + origin.y,
        highlighted == 1 ? ring : ring / 1.5f, 0.0f, 32, shadow.get(), shadow.get());
    markers[2].set_position_forward(Vector3(draw_points[1].x + origin.x, draw_points[1].y + origin.y, 0.0f) /
        (window_state.scale_value() * 0.5f));
    markers[3].set_position_forward(Vector3(draw_points[4].x + origin.x, draw_points[4].y + origin.y, 0.0f) /
        (window_state.scale_value() * 0.5f));
    markers[1].set_position_forward(Vector3(draw_points[7].x + origin.x, draw_points[7].y + origin.y, 0.0f) /
        (window_state.scale_value() * 0.5f));
    markers[0].set_position_forward(Vector3(draw_points[10].x + origin.x, draw_points[10].y + origin.y, 0.0f) /
        (window_state.scale_value() * 0.5f));
    center_marker.set_position_forward(origin / (window_state.scale_value() * 0.5f));
    int vertex = 0;
    for (const auto& pulse : pulses) {
        if (pulse.enabled) {
            PYRAMID_DRAW->draw_shape_43bc60(draw_points[vertex * 3 + 1].x + origin.x,
                draw_points[vertex * 3 + 1].y + origin.y, ring * pulse.radius, 0.0f, 48, shadow.get());
        }
        ++vertex;
    }
    return 0;
}

#undef PYRAMID_ALPHA
#undef PYRAMID_DRAW
