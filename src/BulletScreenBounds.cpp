#include "FloatConstants.hpp"
#include "BulletScreenBounds.hpp"
namespace th20 {
std::int32_t bullet_position_outside_screen(const FVector& pos,
                                            float width, float height) {
    return ((pos.x + width <= constants::negative_playfield_width / constants::two) ||
            (pos.x - width >= constants::playfield_width / constants::two) ||
            (pos.y + height <= 0.0f) ||
            (constants::playfield_height <= pos.y - height)) ? 1 : 0;
}
} // namespace th20
