#pragma once

#include <cstddef>

namespace th20 {

struct Angle;

// Three-float vector used for positions such as CardInf and general vector
// arithmetic.
struct FVector {
    float x;
    float y;
    float z;

    // Unchecked access to a coordinate by index; index must be in [0,2].
    float& operator[](int index);
    FVector() noexcept;
    FVector(float x, float y, float z);
    FVector(float x, float y);

    // Constant initialization that bypasses the runtime constructors.
    static constexpr FVector zero() noexcept { return FVector(ZeroInit{}); }
    FVector operator+(const FVector& other) const;
    FVector operator-(const FVector& other) const;
    FVector& operator-=(const FVector& other);
    FVector operator*(float factor) const;
    FVector operator/(float divisor) const;
    FVector& operator/=(float divisor);
    FVector& operator*=(float factor);
    FVector& operator*=(Angle direction);
    FVector& operator+=(const FVector& other);

private:
    struct ZeroInit {};
    explicit constexpr FVector(ZeroInit) noexcept : x(0.0f), y(0.0f), z(0.0f) {}
};

static_assert(sizeof(FVector) == 12);
static_assert(offsetof(FVector, x) == 0);
static_assert(offsetof(FVector, y) == 4);
static_assert(offsetof(FVector, z) == 8);

} // namespace th20
