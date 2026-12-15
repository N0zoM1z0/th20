#pragma once

#include <cstddef>

namespace th20 {

struct Angle;

// REF-018: CardInf position and native vector arithmetic use three float lanes.
struct FVector {
    float x;
    float y;
    float z;

    // Native unchecked access returns a reference to the actual float subobject.
    // Requires index in [0,2]; byte addressing keeps the named coordinate storage.
    float& operator[](int index);
    FVector() noexcept;
    FVector(float x, float y, float z);
    FVector(float x, float y);

    // Constant initialization without changing the two native runtime constructors.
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
