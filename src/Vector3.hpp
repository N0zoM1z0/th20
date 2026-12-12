#pragma once

#include <cstddef>

namespace th20 {

struct Angle;

// REF-018: Card position and native vector arithmetic use three float lanes.
struct Vector3 {
    float x;
    float y;
    float z;

    // Native unchecked access returns a reference to the actual float subobject.
    // Requires index in [0,2]; byte addressing keeps the named coordinate storage.
    float& operator[](int index);
    Vector3() noexcept;
    Vector3(float x, float y, float z);
    Vector3(float x, float y);

    // Constant initialization without changing the two native runtime constructors.
    static constexpr Vector3 zero() noexcept { return Vector3(ZeroInit{}); }
    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3& operator-=(const Vector3& other);
    Vector3 operator*(float factor) const;
    Vector3 operator/(float divisor) const;
    Vector3& operator/=(float divisor);
    Vector3& operator*=(float factor);
    Vector3& operator*=(Angle direction);
    Vector3& operator+=(const Vector3& other);

private:
    struct ZeroInit {};
    explicit constexpr Vector3(ZeroInit) noexcept : x(0.0f), y(0.0f), z(0.0f) {}
};

static_assert(sizeof(Vector3) == 12);
static_assert(offsetof(Vector3, x) == 0);
static_assert(offsetof(Vector3, y) == 4);
static_assert(offsetof(Vector3, z) == 8);

} // namespace th20
