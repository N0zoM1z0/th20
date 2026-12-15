#include "FloatConstants.hpp"
#include "LaserCurveInf.hpp"
#include "AnimationFile.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"

namespace th20 {


std::int32_t LaserCurveInf::count_rectangle_hits(
    const FVector& center, const FVector& size, float direction,
    std::int32_t, std::int32_t argument, std::int32_t* enemy_overlap) {
    if (argument != 0 && cancel_protection_frames != 0) return 0;

    std::int32_t hit_count = 0;
    std::int32_t point_index = 0;
    FVector lower_corner;
    FVector half_size;
    FVector point;
    const FVector base_position_snapshot = this->position;
    half_size = size / constants::two;
    lower_corner = center - half_size;
    half_size = center + half_size;

    LaserCurveVtxInf* current_point = point_data;
    point_index = 0;
    for (; point_index < static_cast<std::int32_t>(parameters.count); ++point_index) {
        point = current_point->position;
        if (*enemy_overlap == 0) {
            float enemy_height = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->height *
                constants::three_quarters;
            float enemy_width = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->width *
                constants::three_quarters;
            float enemy_y = context->enemy_controller()->selected(0)->position_ref().y;
            float enemy_x = context->enemy_controller()->selected(0)->position_ref().x;
            if (geometry::rectangle_circle(enemy_x, enemy_y, enemy_width, enemy_height,
                    0.0f, point.x, point.y, constants::sixteen / constants::two)) {
                *enemy_overlap = 1;
            }
        }
        if (!geometry::rotated_rectangle_point(
                center.x, center.y, size.x, size.y, direction, point.x, point.y)) {
            goto curve_rectangle_hit_tail;
        }
        {
            ++hit_count;
            std::int32_t weight = 15;
            if (speed >= constants::twelve) {
                weight *= 3;
            } else if (speed >= constants::four && speed < constants::twelve) {
                weight = static_cast<std::int32_t>(weight *
                    ((speed - constants::four) / constants::eight *
                     constants::two + constants::one));
            }
            if (width >= constants::ninety_six) {
                weight = static_cast<std::int32_t>(weight +
                    (constants::ninety_six - constants::sixteen) / constants::eighty *
                    constants::three + constants::one);
            } else if (width >= constants::sixteen && width < constants::ninety_six) {
                weight = static_cast<std::int32_t>(weight +
                    (width - constants::sixteen) / constants::eighty *
                    constants::three + constants::one);
            }
            context->laser_controller()->hit_weight += weight;
        }
curve_rectangle_hit_tail:
        ++current_point;
    }
    return hit_count;
}

} // namespace th20
