// Compound Vector2 operators. They modify the receiver but return a Vector2
// by value, unlike conventional reference-returning operators.
#include "Vector2.hpp"
namespace th20 {
Vector2 Vector2::operator*=(float factor) {
    x*=factor;
    y*=factor;
    return *this;
}
Vector2 Vector2::operator+=(const Vector2& other) {
    x+=other.x;
    y+=other.y;
    return *this;
}
} // namespace th20
