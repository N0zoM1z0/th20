#include "GameplayProtocol.hpp"
#include "MenuProtocol.hpp"
#include "FloatConstants.hpp"
#include "LaserLineInf.hpp"
#include "Angle.hpp"
#include "BulletScreenBounds.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"

namespace th20 {

std::int32_t LaserLineInf::reflect_at_bounds() {
    FVector endpoint;
    polar(endpoint, angle, length);
    endpoint += position;
    endpoint.z = 0.0f;
    if (bullet_position_outside_screen(endpoint, 0.0f, 0.0f) != 0) {
        std::int32_t changed = 0;
        if ((commands.at(4).counter_or_edges & boundary_edge::top) != 0 && endpoint.y < 0.0f) {
            if ((commands.at(4).counter_or_edges & boundary_edge::detect_only) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    constants::negative_two_hundred_fifty_six, 0.0f, constants::two_hundred_fifty_six, 0.0f,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = -angle;
                parameters.speed = commands.at(4).speed;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if ((commands.at(4).counter_or_edges & boundary_edge::bottom) != 0 && endpoint.y > constants::four_hundred_forty_eight) {
            if ((commands.at(4).counter_or_edges & boundary_edge::detect_only) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    constants::negative_two_hundred_fifty_six, constants::four_hundred_forty_eight, constants::two_hundred_fifty_six, constants::four_hundred_forty_eight,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = -angle;
                parameters.speed = commands.at(4).speed;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if ((commands.at(4).counter_or_edges & boundary_edge::left) != 0 &&
            endpoint.x < constants::negative_three_hundred_eighty_four / constants::two) {
            if ((commands.at(4).counter_or_edges & boundary_edge::detect_only) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    constants::negative_three_hundred_eighty_four / constants::two, -192.0f,
                    constants::negative_three_hundred_eighty_four / constants::two, constants::four_hundred_forty_eight + 192.0f,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = normalize_angle(-angle - constants::pi);
                parameters.speed = commands.at(4).speed;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if ((commands.at(4).counter_or_edges & boundary_edge::right) != 0 &&
            endpoint.x > constants::three_hundred_eighty_four / constants::two) {
            if ((commands.at(4).counter_or_edges & boundary_edge::detect_only) == 0) {
                geometry::segment_intersection_point(parameters.position.x, parameters.position.y,
                    constants::three_hundred_eighty_four / constants::two, -192.0f,
                    constants::three_hundred_eighty_four / constants::two, constants::four_hundred_forty_eight + 192.0f,
                    endpoint.x, endpoint.y, position.x, position.y);
                parameters.position.z = 0;
                parameters.angle = normalize_angle(-angle - constants::pi);
                parameters.speed = commands.at(4).speed;
                parameters.radial_offset = 0;
                context->laser_controller()->create_laser(0, &parameters);
            }
            changed = 1;
        }
        if (changed != 0) {
            active_command_words.low &= ~bullet_command_flag::boundary_reflection;
            if (parameters.motion_sound >= 0)
                process_sound.request_effect(parameters.motion_sound, 0);
            return 1;
        }
    }
    return 0;
}
} // namespace th20
