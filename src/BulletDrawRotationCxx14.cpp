#include "FloatConstants.hpp"
#include "BulletDrawRotationCxx14.hpp"
#include "Angle.hpp"

namespace th20 {

template<class Direction>
__forceinline void __fastcall bullet_draw_rotation(float& rotation, const Direction& direction) {
    rotation = add_angles(static_cast<float>(direction), constants::pi / constants::two);
}

template void __fastcall bullet_draw_rotation<Angle>(float&, const Angle&);
}
