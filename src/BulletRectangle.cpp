#include "BulletRectangle.hpp"

namespace th20 {
// These are independently identified original immutable PE float objects.

int bullet_outside_rectangle(const FVector& position, float radius_x,
                             float radius_y, float width, float height) {
    int outside;
    if (!(position.x + radius_x <= -width / 2.0f ||
          position.x - radius_x >= width / 2.0f ||
          position.y + radius_y <= 224.0f - height / 2.0f ||
          position.y - radius_y >= 224.0f + height / 2.0f))
        outside = 0;
    else
        outside = 1;
    return outside;
}
} // namespace th20
