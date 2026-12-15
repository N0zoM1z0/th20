// Conversion between Player fixed-point coordinates (1/128 pixel) and floats.
#include "Rectangle.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"

namespace th20 {
void IntPoint::assign_scaled(const Vector2& position) {
    x = static_cast<std::int32_t>(position.x * 128.0f);
    y = static_cast<std::int32_t>(position.y * 128.0f);
}
// Converts both fixed coordinates to floats and resets Z to 0.
void IntPoint::to_vector3(FVector& output) const {
    output.x = static_cast<float>(x) / 128.0f;
    output.y = static_cast<float>(y) / 128.0f;
    output.z = 0.0f;
}

} // namespace th20
