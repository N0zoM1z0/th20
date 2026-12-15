#pragma once

#include <cstddef>

namespace th20 {

// Two-float vector used by Bullet, Region and LaserSegment.
struct Vector2 {
    float x;
    float y;

    Vector2() noexcept;
    Vector2(float x, float y);

    // Constant initialization that bypasses the runtime constructors.
    static constexpr Vector2 zero() noexcept { return Vector2(ZeroInit{}); }
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(float factor) const;
    Vector2 operator/(float divisor) const;
    // These compound operators modify the receiver but return a Vector2
    // by value.
    Vector2 operator*=(float factor);
    Vector2 operator+=(const Vector2& other);

private:
    struct ZeroInit {};
    explicit constexpr Vector2(ZeroInit) noexcept : x(0.0f), y(0.0f) {}
};

static_assert(sizeof(Vector2) == 8);
static_assert(offsetof(Vector2, y) == 4);

} // namespace th20
