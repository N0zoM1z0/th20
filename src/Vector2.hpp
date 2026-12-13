#pragma once

#include <cstddef>

namespace th20 {

// Actual two-float value constructed in Bullet, Region and LaserSegment.
struct Vector2 {
    float x;
    float y;

    Vector2() noexcept;
    Vector2(float x, float y);

    // Constant initialization leaves both native runtime constructors intact.
    static constexpr Vector2 zero() noexcept { return Vector2(ZeroInit{}); }
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(float factor) const;
    Vector2 operator/(float divisor) const;
    // Original game operators mutate the receiver but return a Vector2
    // by value: hidden output pointer and native thiscall RET 8.
    Vector2 operator*=(float factor);
    Vector2 operator+=(const Vector2& other);

private:
    struct ZeroInit {};
    explicit constexpr Vector2(ZeroInit) noexcept : x(0.0f), y(0.0f) {}
};

static_assert(sizeof(Vector2) == 8);
static_assert(offsetof(Vector2, y) == 4);

} // namespace th20
