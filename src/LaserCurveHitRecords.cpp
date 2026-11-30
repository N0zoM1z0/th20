#include "LaserCurveInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"
#include <cstring>

namespace th20 {
extern const float native_16, native_half;
extern const float native_one_56c8cc, native_screen_half_2_56c8d0;

std::int32_t LaserCurveInf::build_hit_records(LaserRuntimeState* output) {
    LaserRuntimeState* record = runtime_state_6d8;
    std::int32_t count = 0;
    flags |= 0x40;
    float distance = 0.0f;
    LaserCurvePathPoint* point = point_data;
    field_84_real = native_one_56c8cc;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count) - 1; ++index) {
        Vector3 center;
        polar(center, point->direction, point->speed * native_half);
        center += point->position;
        distance += point->speed;
        if (distance >= native_16) {
            Vector3 offset;
            float half_width = speed * native_half;
            float length = point->speed;
            polar(offset, angle, length / native_screen_half_2_56c8d0);
            center += offset;
            record->vector_00 = center;
            record->vector_18.x = length * 1.1f;
            record->vector_18.y = half_width * field_131c;
            record->field_24 = point->direction;
            record->field_28 = point->direction;
            record->flags.word &= ~1u;
            record->flags.word &= ~2u;
            record->flags.word |= 4u;
            record->field_2c = point->speed;
            ++count;
            ++record;
        }
        ++point;
    }
    field_6e0 = count;
    if (count != 0 && output != nullptr)
        std::memcpy(output, runtime_state_6d8, count * sizeof(LaserRuntimeState));
    return count;
}
} // namespace th20
