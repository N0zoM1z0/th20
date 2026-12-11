#include "BulletDrawRotationCxx14.hpp"
#include "Angle.hpp"

namespace th20 {
extern const float native_pi;
extern const float native_two;

template<class Direction>
__forceinline void __fastcall bullet_draw_rotation(float& rotation, const Direction& direction) {
    rotation = add_angles(static_cast<float>(direction), native_pi / native_two);
}

template void __fastcall bullet_draw_rotation<Angle>(float&, const Angle&);
}
