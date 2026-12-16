#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"
#include <cstring>

namespace th20 {

std::int32_t LaserCurveInf::build_hit_records(LaserHitDataInf* output) {
    LaserHitDataInf* record = hit_data;
    std::int32_t count = 0;
    flags |= laser_flag::hit_records_built;
    float distance = 0.0f;
    LaserCurveVtxInf* point = point_data;
    frame_time_scale = 1.0f;
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count) - 1; ++index) {
        FVector center;
        polar(center, point->direction, point->speed * 0.5f);
        center += point->position;
        distance += point->speed;
        if (distance >= 16.0f) {
            FVector offset;
            float half_width = width * 0.5f;
            float length = point->speed;
            polar(offset, angle, length / 2.0f);
            center += offset;
            record->center = center;
            record->size.x = length * 1.1f;
            record->size.y = half_width * hit_width_scale;
            record->angle = point->direction;
            record->motion_direction = point->direction;
            record->flags.word &= ~laser_hit_flag::first_cleared_on_build;
            record->flags.word &= ~laser_hit_flag::second_cleared_on_build;
            record->flags.word |= laser_hit_flag::set_on_build;
            record->speed = point->speed;
            ++count;
            ++record;
        }
        ++point;
    }
    hit_count = count;
    if (count != 0 && output != nullptr)
        std::memcpy(output, hit_data, count * sizeof(LaserHitDataInf));
    return count;
}
} // namespace th20
