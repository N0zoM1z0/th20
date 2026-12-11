#pragma once

namespace th20 {
// Preserve the native right-to-left argument staging for the sprite rotation.
template<class Direction>
__forceinline void __fastcall bullet_draw_rotation(float& rotation, const Direction& direction);
}
