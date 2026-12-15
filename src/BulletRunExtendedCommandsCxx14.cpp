// Compile this translation unit with /std:c++14 /GL /EHs-c- and link the
// C++20 parent with /GL /LTCG. The helpers are ordinary C++ assignments;
// their C++14 evaluation order is imported into run_extended_commands by LTCG.
#include "FloatConstants.hpp"
#include "BulletExtendedCommands.hpp"

namespace th20 {

template<float FVector::*Coordinate, const float* Extent>
__forceinline void __fastcall set_default_screen_extent_cxx14(BulletExtendedCommands& commands) {
    commands.at(4).bounds_or_position.*Coordinate = *Extent;
}

template void __fastcall set_default_screen_extent_cxx14<
    &FVector::x, &constants::three_hundred_eighty_four>(BulletExtendedCommands&);
template void __fastcall set_default_screen_extent_cxx14<
    &FVector::y, &constants::four_hundred_forty_eight>(BulletExtendedCommands&);

} // namespace th20
