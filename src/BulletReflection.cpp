// Native complete Bullet vertical-boundary reflection and its actual
// typed controller/vector and command-slot interfaces. Original naming is
// inferred; full code and relocations are compared to the locked PE.
#include "FloatConstants.hpp"
#include "Bullet.hpp"
#include "MotionMath.hpp"
namespace th20 {
std::int32_t Bullet::reflect_at_y_limit() {
    float upper = context->bullet_controller()->reflection_bounds_ref().y <= 0.0f
        ? commands.at(4).bounds_or_position.y
        : context->bullet_controller()->reflection_bounds_ref().y;
    if (position.y >= constants::four_hundred_forty_eight/constants::two + upper/constants::two) {
        if (!(commands.at(4).mode_or_edges & 0x10)) {
            angle = -static_cast<float>(angle);
            position.y = (constants::four_hundred_forty_eight + upper) - position.y;
        }
        return 1;
    }
    return 0;
}
}

namespace th20 {
ExtendedCommand& BulletExtendedCommands::at(std::int32_t index) { return slots[index]; }
Vector2& BulletInf::reflection_bounds_ref() { return reflection_bounds; }
} // namespace th20

namespace th20 {
// The two complete horizontal edge checks use the same controller dimensions
// and original command index as vertical reflection, with separate full native
// float, angle and position flow (including original unordered comparisons).
int Bullet::reflect_at_right_x() {
    float limit = context->bullet_controller()->reflection_bounds_ref().x <= 0.0f
        ? commands.at(4).bounds_or_position.x
        : context->bullet_controller()->reflection_bounds_ref().x;
    if (position.x >= limit / constants::two) {
        if (!(commands.at(4).mode_or_edges & 0x10)) {
            angle = -static_cast<float>(angle) - constants::pi;
            angle = add_angles(static_cast<float>(angle), 0.0f);
            position.x = limit - position.x;
        }
        return 1;
    }
    return 0;
}
int Bullet::reflect_at_left_x() {
    float limit = context->bullet_controller()->reflection_bounds_ref().x <= 0.0f
        ? commands.at(4).bounds_or_position.x
        : context->bullet_controller()->reflection_bounds_ref().x;
    if (position.x < -limit / constants::two) {
        if (!(commands.at(4).mode_or_edges & 0x10)) {
            angle = -static_cast<float>(angle) - constants::pi;
            angle = add_angles(static_cast<float>(angle), 0.0f);
            position.x = -limit - position.x;
        }
        return 1;
    }
    return 0;
}
} // namespace th20

namespace th20 {
// Complementary full upper Y reflection: original 448-pixel frame offset,
// command-slot fallback and real unordered native floating boundary rules.
int Bullet::reflect_at_upper_y() {
    float upper = context->bullet_controller()->reflection_bounds_ref().y <= 0.0f
        ? commands.at(4).bounds_or_position.y
        : context->bullet_controller()->reflection_bounds_ref().y;
    if (position.y < constants::four_hundred_forty_eight/constants::two - upper/constants::two) {
        if (!(commands.at(4).mode_or_edges & 0x10)) {
            angle = -static_cast<float>(angle);
            position.y = (constants::four_hundred_forty_eight - upper) - position.y;
        }
        return 1;
    }
    return 0;
}
} // namespace th20
