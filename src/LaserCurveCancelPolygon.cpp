#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "Context.hpp"
#include "CollisionGeometry.hpp"
#include <cstdint>
#include <cstring>

namespace th20 {

std::int32_t LaserCurveInf::cancel_polygon(
    const FVector& center, float radius, float direction, std::int32_t sides,
    std::int32_t, std::int32_t argument) {
    if (argument != 0 && cancel_protection_frames != 0) return 0;

    LaserCurveVtxInf* current_point;
    std::int32_t hit_count = 0;
    std::int32_t point_index = 0;
    FVector point;
    const FVector base_position_snapshot = this->position;
    std::uint8_t segment_mask[512];
    std::memset(segment_mask, 0, sizeof(segment_mask));

    current_point = point_data;
    point_index = 0;
    for (; point_index < static_cast<std::int32_t>(parameters.count); ++point_index) {
        point = current_point->position;
        if (geometry::regular_polygon_point(point.x, point.y, center.x, center.y,
                                             radius, direction, sides)) {
            segment_mask[point_index] = 1;
            ++hit_count;
            ++context->bullet_controller()->cancel_counter;
            if (point_index % 20 == 0) {
                context->bullet_controller()->animation_file()->spawn(
                    "bullet", static_cast<std::int32_t>(parameters.color * 2u + 0xd4u),
                    point, 0.0f, -1, nullptr);
            }
        }
        ++current_point;
    }

    if (hit_count >= static_cast<std::int32_t>(parameters.count)) {
        flags = (flags & ~laser_flag::retirement_phase) | 2u;
    } else if (hit_count > 0) {
        cancel_segments(segment_mask, point_index);
    }
    return hit_count;
}

} // namespace th20
