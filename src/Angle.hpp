#pragma once

namespace th20 {
struct FVector;
struct Vector2;

// Native reduction is bounded to 34 steps, including for infinite input.
float normalize_angle(float value);
float add_angles(float first, float second);

struct Angle {
    float value;

    Angle() noexcept;
    explicit Angle(float input);
    operator float() const;
    float& reference() { return value; }
    void to_vector(FVector& output, const FVector* offset, float length);
    Angle& operator=(float input);
    Angle& operator=(const Vector2& input);
    Angle& operator+=(float input);
    Angle& operator+=(const Angle& other);
    Angle& operator-=(float input);
    Angle& operator*=(float input);
    Angle operator+(float input) const;
    Angle operator-(float input) const;
    Angle operator+(const Angle& other) const;
    Angle operator*(float factor) const;
    Angle operator/(float divisor) const;
    Angle operator-(const Angle& other) const;
};

static_assert(sizeof(Angle) == 4);

} // namespace th20
