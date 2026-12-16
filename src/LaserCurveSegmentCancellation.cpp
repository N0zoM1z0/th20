#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include <cstdint>
#include <cstring>

namespace th20 {

std::int32_t LaserCurveInf::cancel_segments(std::uint8_t* segment_mask,
                                          std::int32_t segment_count) {
    std::int32_t cursor = 0;
    std::int32_t span_length;
    while (cursor < static_cast<std::int32_t>(parameters.count) && segment_mask[cursor] != 0)
        ++cursor;
    if (cursor != 0) {
        span_length = 0;
        for (std::int32_t read = cursor; read < static_cast<std::int32_t>(parameters.count);
             ++read, ++span_length) {
            segment_mask[span_length] = segment_mask[read];
        }
        if (trail_mode != laser_trail_mode::path_samples) {
            span_length = 0;
            for (std::int32_t read = cursor; read < static_cast<std::int32_t>(parameters.count);
                 ++read, ++span_length) {
                point_data[span_length] = point_data[read];
            }
        }
        path_time -= cursor;
        parameters.count -= cursor;
        if (static_cast<std::int32_t>(parameters.count) < 4) {
            flags = (flags & ~laser_flag::retirement_phase) | 2u;
            return 1;
        }
        cursor = 0;
    }
    while (cursor < static_cast<std::int32_t>(parameters.count) && segment_mask[cursor] == 0)
        ++cursor;
    std::int32_t retained_count = cursor;
    while (cursor < static_cast<std::int32_t>(parameters.count)) {
        while (cursor < static_cast<std::int32_t>(parameters.count) && segment_mask[cursor] != 0)
            ++cursor;
        if (cursor >= segment_count)
            break;
        span_length = 0;
        std::int32_t run_start = cursor;
        while (cursor < static_cast<std::int32_t>(parameters.count) && segment_mask[cursor] == 0) {
            ++cursor;
            ++span_length;
        }
        if (trail_mode == laser_trail_mode::path_samples && span_length >= 4) {
            CurveLaserParameters split_parameters(parameters);
            split_parameters.path = &path_state;
            split_parameters.count = span_length;
            split_parameters.time = path_time.fraction() - static_cast<float>(run_start);
            split_parameters.sound = -1;
            split_parameters.split_marker = 999;
            context->laser_controller()->create_laser(2, &split_parameters);
        }
    }
    if (retained_count >= 4) {
        parameters.count = retained_count;
        unread_split_marker = 9999;
    } else {
        flags = (flags & ~laser_flag::retirement_phase) | 2u;
    }
    return 0;
}

std::int32_t LaserCurveInf::cancel_ellipse(
    const FVector& center, float axis_x, float axis_y, float direction,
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
        if (geometry::ellipse_point(point.x, point.y, center.x, center.y,
                                    axis_x, axis_y, direction)) {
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

std::int32_t LaserCurveInf::cancel_star(
    const FVector& center, float radius_a, float radius_b, float direction,
    std::int32_t sides,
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
        if (geometry::star_point(point.x, point.y, center.x, center.y,
                                 radius_a, radius_b, direction, sides)) {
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
