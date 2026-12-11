#include "LaserLineInf.hpp"
#include "Angle.hpp"
#include "BulletScreenBounds.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern const float native_negative_256, native_256, native_screen_height_448_56d7c0;
extern const float native_neg_384, native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_half_2_56c8d0;
extern const float native_pi;

std::int32_t LaserLineInf::slot_6c() {
    Vector3 endpoint;
    polar(endpoint, angle, field_74);
    endpoint += position;
    endpoint.z = 0.0f;
    if (bullet_position_outside_screen(endpoint, 0.0f, 0.0f) != 0) {
        std::int32_t changed = 0;
        if ((commands.at(4).word_38 & 1u) != 0 && endpoint.y < 0.0f) {
            if ((commands.at(4).word_38 & 0x10u) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    native_negative_256, 0.0f, native_256, 0.0f,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = -angle;
                parameters.speed = commands.at(4).scalar_10;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if ((commands.at(4).word_38 & 2u) != 0 && endpoint.y > native_screen_height_448_56d7c0) {
            if ((commands.at(4).word_38 & 0x10u) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    native_negative_256, native_screen_height_448_56d7c0, native_256, native_screen_height_448_56d7c0,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = -angle;
                parameters.speed = commands.at(4).scalar_10;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if ((commands.at(4).word_38 & 4u) != 0 &&
            endpoint.x < native_neg_384 / native_screen_half_2_56c8d0) {
            if ((commands.at(4).word_38 & 0x10u) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    native_neg_384 / native_screen_half_2_56c8d0, -192.0f,
                    native_neg_384 / native_screen_half_2_56c8d0, native_screen_height_448_56d7c0 + 192.0f,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = normalize_angle(-angle - native_pi);
                parameters.speed = commands.at(4).scalar_10;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if ((commands.at(4).word_38 & 8u) != 0 &&
            endpoint.x > native_screen_rect_inner_width_384_56cda4 / native_screen_half_2_56c8d0) {
            if ((commands.at(4).word_38 & 0x10u) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    native_screen_rect_inner_width_384_56cda4 / native_screen_half_2_56c8d0, -192.0f,
                    native_screen_rect_inner_width_384_56cda4 / native_screen_half_2_56c8d0, native_screen_height_448_56d7c0 + 192.0f,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = normalize_angle(-angle - native_pi);
                parameters.speed = commands.at(4).scalar_10;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if (changed != 0) {
            active_command_words.low &= ~0x40u;
            if (parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            return 1;
        }
    }
    return 0;
}
} // namespace th20
