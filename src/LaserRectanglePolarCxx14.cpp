#include "LaserRectanglePolarCxx14.hpp"
#include "MotionMath.hpp"
#include "Angle.hpp"

namespace th20 {
extern const float native_sixteen;
extern const float native_two;

template<class Vector>
__forceinline void __fastcall set_rectangle_sample_step(
    Vector& output, const float& angle, const float& direction) {
    polar(output, normalize_angle(angle + direction), native_sixteen / native_two);
}

template void __fastcall set_rectangle_sample_step<Vector3>(
    Vector3&, const float&, const float&);
}
