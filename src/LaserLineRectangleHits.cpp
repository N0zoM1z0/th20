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
extern const float native_screen_top_16_56cd90;
extern const float native_screen_half_2_56c8d0;
extern const float native_four, native_three, native_one_56c8cc;
extern const float native_screen_duration_8_56d7bc;
extern const float native_card_y_edge_96_56fe7c;
extern const float native_laser_enemy_sprite_scale_571788;
extern const float native_laser_weight_speed_high_56f7a8;
extern const float native_laser_weight_width_span_56fa30;

std::int32_t LaserLineInf::count_rectangle_hits(
    const Vector3& center, const Vector3& size, float direction,
    std::int32_t, std::int32_t argument, std::int32_t* enemy_overlap) {
    if (argument != 0 && field_6cc != 0) return 0;

    std::int32_t hit_count = 0;
    std::int32_t segment_count = 0;
    Vector3 sample_position;
    Vector3 half_size;
    Vector3 local_position;
    Vector3 step;
    Vector3 local_step;
    const Vector3 base_position_snapshot = this->position;
    float distance = native_screen_top_16_56cd90 / native_screen_half_2_56c8d0;
    // The native counting path retains its sampled mask without publishing it.
    std::uint8_t segment_mask[512];
    std::memset(segment_mask, 0, sizeof(segment_mask));

    local_position = this->position - center;
    local_position.z = 0.0f;
    rotate_xy(local_position, local_position, direction);
    polar(local_step, normalize_angle(angle + direction),
          native_screen_top_16_56cd90 / native_screen_half_2_56c8d0);
    local_step.z = 0.0f;
    half_size = size / native_screen_half_2_56c8d0;
    local_position += local_step;
    local_step += local_step;
    polar(step, angle, native_screen_top_16_56cd90 / native_screen_half_2_56c8d0);
    step.z = 0.0f;
    sample_position = this->position + step;
    sample_position.z = 0.0f;
    step += step;

    while (native_screen_top_16_56cd90 / native_screen_half_2_56c8d0 + distance <= field_74) {
        if (*enemy_overlap == 0 && context->enemy_controller()->selected(0) != nullptr) {
            float enemy_height = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->extent_48 *
                native_laser_enemy_sprite_scale_571788;
            float enemy_width = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->extent_4c *
                native_laser_enemy_sprite_scale_571788;
            float enemy_y = context->enemy_controller()->selected(0)->position_ref().y;
            float enemy_x = context->enemy_controller()->selected(0)->position_ref().x;
            if (geometry::rectangle_circle(enemy_x, enemy_y, enemy_width, enemy_height,
                    0.0f, sample_position.x, sample_position.y,
                    native_screen_top_16_56cd90 / native_screen_half_2_56c8d0)) {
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
            if (field_7c >= native_laser_weight_speed_high_56f7a8) {
                weight *= 3;
            } else if (field_7c >= native_four && field_7c < native_laser_weight_speed_high_56f7a8) {
                weight = static_cast<std::int32_t>(weight *
                    ((field_7c - native_four) / native_screen_duration_8_56d7bc *
                     native_screen_half_2_56c8d0 + native_one_56c8cc));
            }
            if (speed >= native_card_y_edge_96_56fe7c) {
                weight = static_cast<std::int32_t>(weight +
                    (native_card_y_edge_96_56fe7c - native_screen_top_16_56cd90) / native_laser_weight_width_span_56fa30 *
                    native_three + native_one_56c8cc);
            } else if (speed >= native_screen_top_16_56cd90 && speed < native_card_y_edge_96_56fe7c) {
                weight = static_cast<std::int32_t>(weight +
                    (speed - native_screen_top_16_56cd90) / native_laser_weight_width_span_56fa30 *
                    native_three + native_one_56c8cc);
            }
            context->laser_controller()->field_4c += weight;
        }
line_rectangle_hit_tail:
        sample_position += step;
        local_position += local_step;
        distance += native_screen_top_16_56cd90;
        ++segment_count;
    }
    return hit_count;
}
} // namespace th20
