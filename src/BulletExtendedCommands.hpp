#pragma once
#include "BulletValues.hpp"

namespace th20 {
struct BulletExtendedCommands {
    ExtendedCommand slots[14];
    BulletExtendedCommands() noexcept;
    ExtendedCommand& at(std::int32_t index);
};
// C++14 sequencing helpers; definitions live in a dedicated /GL translation unit.
template<float Vector3::*Coordinate, const float* Extent>
__forceinline void __fastcall set_default_screen_extent_cxx14(BulletExtendedCommands& commands);
} // namespace th20
