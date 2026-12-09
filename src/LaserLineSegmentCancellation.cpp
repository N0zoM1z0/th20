#include "LaserLineInf.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"

namespace th20 {
extern const float native_screen_top_16_56cd90;
extern const float native_screen_half_2_56c8d0;

std::int32_t LaserLineInf::cancel_segments(std::uint8_t* mask, std::int32_t count) {
    const Vector3 original_position = position;
    std::int32_t cursor = 0;
    Vector3 step;
    polar(step, angle, native_screen_top_16_56cd90 / native_screen_half_2_56c8d0);
    step.z = 0.0f;
    step += step;
    while (cursor < count && mask[cursor] != 0)
        ++cursor;
    if (cursor != 0) {
        position += step * static_cast<float>(cursor);
        field_74 -= static_cast<float>(cursor) * native_screen_top_16_56cd90;
        if (field_74 > native_screen_top_16_56cd90 * 1.5f) {
            parameters.length = field_74;
            field_80 = static_cast<float>(cursor) * native_screen_top_16_56cd90;
        } else {
            flags = (flags & 0xfffffff9u) | 2u;
            return 1;
        }
    }
    std::int32_t span = 0;
    while (cursor < count && mask[cursor] == 0) {
        ++cursor;
        ++span;
    }
    if (cursor < count) {
        parameters.length -= field_74 - static_cast<float>(span) * native_screen_top_16_56cd90;
        field_74 = static_cast<float>(span) * native_screen_top_16_56cd90;
        if (field_74 < native_screen_top_16_56cd90 * 1.5f)
            flags = (flags & 0xfffffff9u) | 2u;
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
            LaserType0Parameters child(parameters);
            child.length = child.initial_length = static_cast<float>(span) * native_screen_top_16_56cd90;
            if (child.length > native_screen_top_16_56cd90 * 1.5f) {
                child.position = original_position + step * static_cast<float>(start);
                context->laser_controller()->create_laser(0, &child);
            }
        }
    }
    return 0;
}
} // namespace th20
