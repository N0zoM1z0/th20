#pragma once

namespace th20 {
// Sprite rotation for drawing; arguments are evaluated right to left.
template<class Direction>
__forceinline void __fastcall bullet_draw_rotation(float& rotation, const Direction& direction);
}
