// Compile this translation unit with /std:c++14 /GL /EHs-c- and link the
// C++20 parent with /GL /LTCG. The helpers are ordinary C++ assignments;
// their C++14 evaluation order is imported into run_extended_commands by LTCG.
#include "BulletExtendedCommands.hpp"

namespace th20 {
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_height_448_56d7c0;

template<float Vector3::*Coordinate, const float* Extent>
__forceinline void __fastcall set_default_screen_extent_cxx14(BulletExtendedCommands& commands) {
    commands.at(4).vector_18.*Coordinate = *Extent;
}

template void __fastcall set_default_screen_extent_cxx14<
    &Vector3::x, &native_screen_rect_inner_width_384_56cda4>(BulletExtendedCommands&);
template void __fastcall set_default_screen_extent_cxx14<
    &Vector3::y, &native_screen_height_448_56d7c0>(BulletExtendedCommands&);

} // namespace th20
