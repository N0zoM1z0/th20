#include "FloatConstants.hpp"
#include "BulletWrapBounds.hpp"

namespace th20 {

std::int32_t bullet_wrap_outside(const FVector& position, float width, float height) {
    std::int32_t outside;
    if (!(position.x + width / constants::two <= constants::negative_three_hundred_eighty_four / constants::two ||
          position.x - width / constants::two >= constants::three_hundred_eighty_four / constants::two ||
          position.y + height / constants::two <= 0.0f ||
          position.y - height / constants::two >= constants::four_hundred_forty_eight)) {
        outside = 0;
    } else {
        outside = 1;
    }
    return outside;
}

std::int32_t bullet_wrap_outside_with_floor(const FVector& position,
                                            float width, float height) {
    std::int32_t outside;
    if (!(position.x + width / constants::two <= constants::negative_three_hundred_eighty_four / constants::two ||
          position.x - width / constants::two >= constants::three_hundred_eighty_four / constants::two ||
          position.y + height / constants::two <= constants::negative_sixty_four ||
          position.y - height / constants::two >= constants::four_hundred_forty_eight)) {
        outside = 0;
    } else {
        outside = 1;
    }
    return outside;
}
} // namespace th20
