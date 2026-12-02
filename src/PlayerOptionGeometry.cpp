#include "Angle.hpp"
#include "Rectangle.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
namespace th20 {
float vector_direction(const Vector2& input) {
    return scalar_math::arctangent(input.y,input.x);
}
Angle& Angle::operator=(const Vector2& input) {
    value=vector_direction(input);
    return *this;
}
Vector2 IntPoint::to_vector2() const {
    Vector2 result;
    result.x=static_cast<float>(x)/128.0f;
    result.y=static_cast<float>(y)/128.0f;
    return result;
}
Vector3& Vector3::operator*=(Angle direction) {
    Vector3 result;
    rotate_xy(result,*this,static_cast<float>(direction));
    *this=result;
    return *this;
}
}
