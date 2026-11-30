#include "LaserCurveInf.hpp"
#include "AnimationFile.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"

namespace th20 {

extern const float native_screen_half_2_56c8d0;
extern const float native_16, native_four, native_three, native_one_56c8cc;
extern const float native_screen_duration_8_56d7bc;
extern const float native_card_y_edge_96_56fe7c;
extern const float native_laser_enemy_sprite_scale_571788;
extern const float native_laser_weight_speed_high_56f7a8;
extern const float native_laser_weight_width_span_56fa30;

std::int32_t LaserCurveInf::count_rectangle_hits(
    const Vector3& center, const Vector3& size, float direction,
    std::int32_t, std::int32_t argument, std::int32_t* enemy_overlap) {
    if (argument != 0 && field_6cc != 0) return 0;

    std::int32_t hit_count = 0;
    std::int32_t point_index = 0;
    Vector3 lower_corner;
    Vector3 half_size;
    Vector3 point;
    const Vector3 base_position_snapshot = this->position;
    half_size = size / native_screen_half_2_56c8d0;
    lower_corner = center - half_size;
    half_size = center + half_size;

    LaserCurvePathPoint* current_point = point_data;
    point_index = 0;
    for (; point_index < static_cast<std::int32_t>(parameters.count); ++point_index) {
        point = current_point->position;
        if (*enemy_overlap == 0) {
            float enemy_height = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->extent_48 *
                native_laser_enemy_sprite_scale_571788;
            float enemy_width = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->extent_4c *
                native_laser_enemy_sprite_scale_571788;
            float enemy_y = context->enemy_controller()->selected(0)->position_ref().y;
            float enemy_x = context->enemy_controller()->selected(0)->position_ref().x;
            if (geometry::rectangle_circle(enemy_x, enemy_y, enemy_width, enemy_height,
                    0.0f, point.x, point.y, native_16 / native_screen_half_2_56c8d0)) {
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
            if (field_7c >= native_laser_weight_speed_high_56f7a8) {
                weight *= 3;
            } else if (field_7c >= native_four && field_7c < native_laser_weight_speed_high_56f7a8) {
                weight = static_cast<std::int32_t>(weight *
                    ((field_7c - native_four) / native_screen_duration_8_56d7bc *
                     native_screen_half_2_56c8d0 + native_one_56c8cc));
            }
            if (speed >= native_card_y_edge_96_56fe7c) {
                weight = static_cast<std::int32_t>(weight +
                    (native_card_y_edge_96_56fe7c - native_16) / native_laser_weight_width_span_56fa30 *
                    native_three + native_one_56c8cc);
            } else if (speed >= native_16 && speed < native_card_y_edge_96_56fe7c) {
                weight = static_cast<std::int32_t>(weight +
                    (speed - native_16) / native_laser_weight_width_span_56fa30 *
                    native_three + native_one_56c8cc);
            }
            context->laser_controller()->field_4c += weight;
        }
curve_rectangle_hit_tail:
        ++current_point;
    }
    return hit_count;
}

} // namespace th20
