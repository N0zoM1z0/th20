// Bullet reflection at the playfield edges. The bounds come from the bullet
// controller, or from command slot 4 when the controller's are unset.
#include "MenuProtocol.hpp"
#include "FloatConstants.hpp"
#include "Bullet.hpp"
#include "MotionMath.hpp"
namespace th20 {
std::int32_t Bullet::reflect_at_y_limit() {
    float upper = context->bullet_controller()->reflection_bounds_ref().y <= 0.0f
        ? commands.at(4).bounds_or_position.y
        : context->bullet_controller()->reflection_bounds_ref().y;
    if (position.y >= constants::four_hundred_forty_eight/constants::two + upper/constants::two) {
        if (!(commands.at(4).mode_or_edges & boundary_edge::detect_only)) {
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
// Horizontal edges, using the same bounds as the vertical reflection.
int Bullet::reflect_at_right_x() {
    float limit = context->bullet_controller()->reflection_bounds_ref().x <= 0.0f
        ? commands.at(4).bounds_or_position.x
        : context->bullet_controller()->reflection_bounds_ref().x;
    if (position.x >= limit / constants::two) {
        if (!(commands.at(4).mode_or_edges & boundary_edge::detect_only)) {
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
        if (!(commands.at(4).mode_or_edges & boundary_edge::detect_only)) {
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
// Upper edge, measured from the 448-pixel playfield height.
int Bullet::reflect_at_upper_y() {
    float upper = context->bullet_controller()->reflection_bounds_ref().y <= 0.0f
        ? commands.at(4).bounds_or_position.y
        : context->bullet_controller()->reflection_bounds_ref().y;
    if (position.y < constants::four_hundred_forty_eight/constants::two - upper/constants::two) {
        if (!(commands.at(4).mode_or_edges & boundary_edge::detect_only)) {
            angle = -static_cast<float>(angle);
            position.y = (constants::four_hundred_forty_eight - upper) - position.y;
        }
        return 1;
    }
    return 0;
}
} // namespace th20
