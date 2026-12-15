#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"
#include "Angle.hpp"
#include "Context.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include <cstring>

namespace th20 {

std::int32_t LaserLineInf::count_rectangle_hits(
    const FVector& center, const FVector& size, float direction,
    std::int32_t, std::int32_t argument, std::int32_t* enemy_overlap) {
    if (argument != 0 && cancel_protection_frames != 0) return 0;

    std::int32_t hit_count = 0;
    std::int32_t segment_count = 0;
    FVector sample_position;
    FVector half_size;
    FVector local_position;
    FVector step;
    FVector local_step;
    const FVector base_position_snapshot = this->position;
    float distance = 16.0f / 2.0f;
    // The native counting path retains its sampled mask without publishing it.
    std::uint8_t segment_mask[512];
    std::memset(segment_mask, 0, sizeof(segment_mask));

    local_position = this->position - center;
    local_position.z = 0.0f;
    rotate_xy(local_position, local_position, direction);
    polar(local_step, normalize_angle(angle + direction), 16.0f / 2.0f);
    local_step.z = 0.0f;
    half_size = size / 2.0f;
    local_position += local_step;
    local_step += local_step;
    polar(step, angle, 16.0f / 2.0f);
    step.z = 0.0f;
    sample_position = this->position + step;
    sample_position.z = 0.0f;
    step += step;

    while (16.0f / 2.0f + distance <= length) {
        if (*enemy_overlap == 0 && context->enemy_controller()->selected(0) != nullptr) {
            float enemy_height = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->height *
                0.75f;
            float enemy_width = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->width *
                0.75f;
            float enemy_y = context->enemy_controller()->selected(0)->position_ref().y;
            float enemy_x = context->enemy_controller()->selected(0)->position_ref().x;
            if (geometry::rectangle_circle(enemy_x, enemy_y, enemy_width, enemy_height,
                    0.0f, sample_position.x, sample_position.y,
                    16.0f / 2.0f)) {
                *enemy_overlap = 1;
            }
        }
        if (-half_size.x > local_position.x || local_position.x > half_size.x ||
            -half_size.y > local_position.y || local_position.y > half_size.y) {
            goto line_rectangle_hit_tail;
        }
        {
            segment_mask[segment_count] = 1;
            ++hit_count;
            std::int32_t weight = 15;
            if (speed >= 12.0f) {
                weight *= 3;
            } else if (speed >= 4.0f && speed < 12.0f) {
                weight = static_cast<std::int32_t>(weight *
                    ((speed - 4.0f) / 8.0f *
                     2.0f + 1.0f));
            }
            if (width >= 96.0f) {
                weight = static_cast<std::int32_t>(weight +
                    (96.0f - 16.0f) / 8e+01f *
                    3.0f + 1.0f);
            } else if (width >= 16.0f && width < 96.0f) {
                weight = static_cast<std::int32_t>(weight +
                    (width - 16.0f) / 8e+01f *
                    3.0f + 1.0f);
            }
            context->laser_controller()->hit_weight += weight;
        }
line_rectangle_hit_tail:
        sample_position += step;
        local_position += local_step;
        distance += 16.0f;
        ++segment_count;
    }
    return hit_count;
}
} // namespace th20
