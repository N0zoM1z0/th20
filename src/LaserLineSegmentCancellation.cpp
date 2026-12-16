#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "LaserLineInf.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"

namespace th20 {

std::int32_t LaserLineInf::cancel_segments(std::uint8_t* mask, std::int32_t count) {
    const FVector original_position = position;
    std::int32_t cursor = 0;
    FVector step;
    polar(step, angle, constants::sixteen / constants::two);
    step.z = 0.0f;
    step += step;
    while (cursor < count && mask[cursor] != 0)
        ++cursor;
    if (cursor != 0) {
        position += step * static_cast<float>(cursor);
        length -= static_cast<float>(cursor) * constants::sixteen;
        if (length > constants::sixteen * 1.5f) {
            parameters.length = length;
            start_offset = static_cast<float>(cursor) * constants::sixteen;
        } else {
            flags = (flags & ~laser_flag::retirement_phase) | 2u;
            return 1;
        }
    }
    std::int32_t span = 0;
    while (cursor < count && mask[cursor] == 0) {
        ++cursor;
        ++span;
    }
    if (cursor < count) {
        parameters.length -= length - static_cast<float>(span) * constants::sixteen;
        length = static_cast<float>(span) * constants::sixteen;
        if (length < constants::sixteen * 1.5f)
            flags = (flags & ~laser_flag::retirement_phase) | 2u;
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
            LineLaserParameters child(parameters);
            child.length = child.initial_length = static_cast<float>(span) * constants::sixteen;
            if (child.length > constants::sixteen * 1.5f) {
                child.position = original_position + step * static_cast<float>(start);
                context->laser_controller()->create_laser(0, &child);
            }
        }
    }
    return 0;
}
} // namespace th20
