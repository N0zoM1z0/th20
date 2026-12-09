#include "LaserInfiniteInf.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"

namespace th20 {
extern const float native_screen_top_16_56cd90;
extern const float native_screen_half_2_56c8d0;
extern const float native_screen_duration_8_56d7bc;

std::int32_t LaserInfiniteInf::cancel_segments(std::uint8_t* mask, std::int32_t count) {
    std::int32_t cursor = 0;
    Vector3 step;
    polar(step, angle, native_screen_top_16_56cd90 / native_screen_half_2_56c8d0);
    step.z = 0.0f;
    step += step;
    while (cursor < count && mask[cursor] != 0)
        ++cursor;
    std::int32_t span;
    if (cursor != 0) {
        field_74 = 0.0f;
        span = 0;
        goto split_remaining;
    }
    span = 0;
    while (cursor < count && mask[cursor] == 0) {
        ++cursor;
        ++span;
    }
    if (cursor < count) {
        field_74 = static_cast<float>(span) * native_screen_top_16_56cd90;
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
            LaserType0Parameters child;
            child.length = child.initial_length = static_cast<float>(span) * native_screen_top_16_56cd90;
            child.position = position + step * static_cast<float>(start);
            child.speed = native_screen_duration_8_56d7bc;
            child.angle = angle;
            child.width = speed;
            child.type = parameters.type;
            child.color = parameters.color;
            child.length_limit = parameters.length_limit - static_cast<float>(start) * native_screen_top_16_56cd90;
            child.flags_alias_34.bit_0 = (parameters.flags >> 1) & 1u;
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
