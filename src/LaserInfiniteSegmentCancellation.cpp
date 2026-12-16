#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "LaserInfiniteInf.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"

namespace th20 {

std::int32_t LaserInfiniteInf::cancel_segments(std::uint8_t* mask, std::int32_t count) {
    std::int32_t cursor = 0;
    FVector step;
    polar(step, angle, constants::sixteen / constants::two);
    step.z = 0.0f;
    step += step;
    while (cursor < count && mask[cursor] != 0)
        ++cursor;
    std::int32_t span;
    if (cursor != 0) {
        length = 0.0f;
        span = 0;
        goto split_remaining;
    }
    span = 0;
    while (cursor < count && mask[cursor] == 0) {
        ++cursor;
        ++span;
    }
    if (cursor < count) {
        length = static_cast<float>(span) * constants::sixteen;
split_remaining:
        while (cursor < count) {
            while (cursor < count && mask[cursor] != 0)
                ++cursor;
            if (cursor >= count)
                break;
            span = 0;
            std::int32_t start = cursor;
            while (cursor < count && mask[cursor] == 0) {
                ++cursor;
                ++span;
            }
            LineLaserParameters child;
            child.length = child.initial_length = static_cast<float>(span) * constants::sixteen;
            child.position = position + step * static_cast<float>(start);
            child.speed = constants::eight;
            child.angle = angle;
            child.width = width;
            child.type = parameters.type;
            child.color = parameters.color;
            child.length_limit = parameters.length_limit - static_cast<float>(start) * constants::sixteen;
            child.flag_fields.bullet_spawned = (parameters.flags >> infinite_laser_parameter_flag::child_segment_marker_bit) & 1u;
            child.radial_offset = 0.0f;
            child.initial_sound = -1;
            child.motion_sound = -1;
            child.view_index = view_index;
            context->laser_controller()->create_laser(0, &child);
        }
    }
    return 0;
}
} // namespace th20
