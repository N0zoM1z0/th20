// Original Player option fixed-coordinate scaling: native 128.0f and
// two separately truncated x/y lanes, not a generic integer conversion.
#include "Rectangle.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"

namespace th20 {
void IntPoint::assign_scaled(const Vector2& position) {
    x = static_cast<std::int32_t>(position.x * 128.0f);
    y = static_cast<std::int32_t>(position.y * 128.0f);
}
// Entire original 70-byte /Od member: both signed fixed coordinates
// become floats divided by original 128.0f; Z is reset to 0.
void IntPoint::to_vector3(FVector& output) const {
    output.x = static_cast<float>(x) / 128.0f;
    output.y = static_cast<float>(y) / 128.0f;
    output.z = 0.0f;
}

} // namespace th20
