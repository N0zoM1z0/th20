#include "BulletScreenBounds.hpp"
namespace th20 {
extern const float native_neg_384;
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_height_448_56d7c0;
extern const float native_two;
std::int32_t bullet_position_outside_screen(const Vector3& pos,
                                            float width, float height) {
    return ((pos.x + width <= native_neg_384 / native_two) ||
            (pos.x - width >= native_screen_rect_inner_width_384_56cda4 / native_two) ||
            (pos.y + height <= 0.0f) ||
            (native_screen_height_448_56d7c0 <= pos.y - height)) ? 1 : 0;
}
} // namespace th20
