#include "FloatConstants.hpp"
#include "BulletScreenBounds.hpp"
namespace th20 {
std::int32_t bullet_position_outside_screen(const FVector& pos,
                                            float width, float height) {
    return ((pos.x + width <= constants::negative_three_hundred_eighty_four / constants::two) ||
            (pos.x - width >= constants::three_hundred_eighty_four / constants::two) ||
            (pos.y + height <= 0.0f) ||
            (constants::four_hundred_forty_eight <= pos.y - height)) ? 1 : 0;
}
} // namespace th20
