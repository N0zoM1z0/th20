#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"
#include "Angle.hpp"
#include "Context.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include "LaserRectanglePolarCxx14.hpp"
#include <cstring>

namespace th20 {
extern const float native_sixteen;
extern const float native_two;
extern const float native_four, native_three, native_one;
extern const float native_eight_56d7bc;
extern const float native_card_y_edge_96_56fe7c;
extern const float native_laser_enemy_sprite_scale_571788;
extern const float native_laser_weight_speed_high_56f7a8;
extern const float native_eighty_56fa30;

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
    float distance = native_sixteen / native_two;
    // The native counting path retains its sampled mask without publishing it.
    std::uint8_t segment_mask[512];
    std::memset(segment_mask, 0, sizeof(segment_mask));

    local_position = this->position - center;
    local_position.z = 0.0f;
    rotate_xy(local_position, local_position, direction);
    set_rectangle_sample_step(local_step, angle, direction);
    local_step.z = 0.0f;
    half_size = size / native_two;
    local_position += local_step;
    local_step += local_step;
    polar(step, angle, native_sixteen / native_two);
    step.z = 0.0f;
    sample_position = this->position + step;
    sample_position.z = 0.0f;
    step += step;

    while (native_sixteen / native_two + distance <= field_74) {
        if (*enemy_overlap == 0 && context->enemy_controller()->selected(0) != nullptr) {
            float enemy_height = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->extent_48 *
                native_laser_enemy_sprite_scale_571788;
            float enemy_width = context->enemy_controller()->selected(0)->animation(0)->sprite_data()->extent_4c *
                native_laser_enemy_sprite_scale_571788;
            float enemy_y = context->enemy_controller()->selected(0)->position_ref().y;
            float enemy_x = context->enemy_controller()->selected(0)->position_ref().x;
            if (geometry::rectangle_circle(enemy_x, enemy_y, enemy_width, enemy_height,
                    0.0f, sample_position.x, sample_position.y,
                    native_sixteen / native_two)) {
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
                    ((field_7c - native_four) / native_eight_56d7bc *
                     native_two + native_one));
            }
            if (speed >= native_card_y_edge_96_56fe7c) {
                weight = static_cast<std::int32_t>(weight +
                    (native_card_y_edge_96_56fe7c - native_sixteen) / native_eighty_56fa30 *
                    native_three + native_one);
            } else if (speed >= native_sixteen && speed < native_card_y_edge_96_56fe7c) {
                weight = static_cast<std::int32_t>(weight +
                    (speed - native_sixteen) / native_eighty_56fa30 *
                    native_three + native_one);
            }
            context->laser_controller()->field_4c += weight;
        }
line_rectangle_hit_tail:
        sample_position += step;
        local_position += local_step;
        distance += native_sixteen;
        ++segment_count;
    }
    return hit_count;
}
} // namespace th20
