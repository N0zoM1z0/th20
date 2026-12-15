#pragma once

#include "Timer.hpp"
#include "Angle.hpp"
#include "IntegerTriple.hpp"
#include "FogValue.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace th20 {

// Shared scalar, angle and component interpolation values. Padding is implicit.
template<class T> struct Interpolation {
    T start, end, tangent_start, tangent_end, current;
    Timer timer;
    std::int32_t duration, mode;

    Interpolation() noexcept(std::is_same_v<T, float>);
    // Advance positive durations, then sample; zero duration returns an endpoint.
    T sample();
    // Evaluate without advancing or clamping the timer. Only float/byte native
    // entries have been bound so far; other template emissions are unbound.
    T evaluate();
    bool pending();
    T& current_value();
    float factor() const;
    void stop();
    // Full signed duration, rather than a narrowed activity flag. Float/Vector2
    // physical heads are bound; other emissions remain unbound.
    std::int32_t duration_value() const;
    void set_duration(std::int32_t value);
    std::int32_t set_mode(std::int32_t value);
    void set_start(const T& value);
    void set_end(const T& value);
    // Native Bullet command paths update independent cubic interpolation
    // tangent values and restart the real Timer without altering duration.
    void set_tangent_start(const T& value);
    void set_tangent_end(const T& value);
    void reset_timer();
    void begin(std::int32_t duration, std::int32_t mode,
               const T& from, const T& to);
    // Like begin, with explicit tangents for the cubic modes; also restarts
    // the timer and sets current to from. Bound for FVector (0x0045D190).
    void begin_with_tangents(std::int32_t duration, std::int32_t mode,
                             const T& from, const T& to,
                             const T& tangent_first, const T& tangent_last);
};

using ByteInterpolation = Interpolation<std::uint8_t>;
using FloatInterpolation = Interpolation<float>;
using IntegerInterpolation = Interpolation<std::int32_t>;
using IntegerTripleInterpolation = Interpolation<IntegerTriple>;
using AngleInterpolation = Interpolation<Angle>;
using FogInterpolation = Interpolation<FogValue>;
using Vector2Interpolation = Interpolation<Vector2>;
using VectorInterpolation = Interpolation<FVector>;
static_assert(sizeof(ByteInterpolation) == 32);
static_assert(offsetof(ByteInterpolation, timer) == 8);
static_assert(sizeof(FloatInterpolation) == 44);
static_assert(sizeof(IntegerInterpolation) == 44);
static_assert(offsetof(IntegerInterpolation, timer) == 20);
static_assert(sizeof(IntegerTripleInterpolation) == 84);
static_assert(offsetof(IntegerTripleInterpolation, timer) == 60);
static_assert(sizeof(FogInterpolation) == 164);
static_assert(offsetof(FogInterpolation, timer) == 140);
static_assert(sizeof(AngleInterpolation) == 44);
static_assert(offsetof(AngleInterpolation, timer) == 20);
static_assert(offsetof(FloatInterpolation, timer) == 20);
static_assert(sizeof(Vector2Interpolation) == 64);
static_assert(offsetof(Vector2Interpolation, timer) == 40);
static_assert(offsetof(Vector2Interpolation, duration) == 56);
static_assert(offsetof(Vector2Interpolation, mode) == 60);
static_assert(sizeof(VectorInterpolation) == 84);
static_assert(offsetof(VectorInterpolation, timer) == 60);
static_assert(offsetof(VectorInterpolation, duration) == 76);
static_assert(offsetof(VectorInterpolation, mode) == 80);

extern template struct Interpolation<std::uint8_t>;
extern template struct Interpolation<float>;
extern template struct Interpolation<std::int32_t>;
extern template struct Interpolation<IntegerTriple>;
extern template struct Interpolation<Angle>;
extern template struct Interpolation<FogValue>;
extern template struct Interpolation<Vector2>;
extern template struct Interpolation<FVector>;

} // namespace th20
