// Compile this translation unit with /std:c++14 /GL /EHs-c- and link the
// C++20 parent with /GL /LTCG. The helpers are ordinary C++ assignments;
// their C++14 evaluation order is imported into run_extended_commands by LTCG.
#include "Bullet.hpp"

namespace th20 {
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_height_448_56d7c0;

__forceinline void Bullet::set_default_screen_width_cxx14() noexcept {
    BulletExtendedCommands& default_commands = commands;
    default_commands.at(4).vector_18.x = native_screen_rect_inner_width_384_56cda4;
}

__forceinline void Bullet::set_default_screen_height_cxx14() noexcept {
    BulletExtendedCommands& default_commands = commands;
    default_commands.at(4).vector_18.y = native_screen_height_448_56d7c0;
}

// Retain the force-inline bodies in this TU's LTCG IR. /OPT:REF removes this
// anchor from the final image; it is not a runtime call site.
__declspec(noinline) void bullet_extended_commands_cxx14_anchor(Bullet& bullet) noexcept {
    bullet.set_default_screen_width_cxx14();
    bullet.set_default_screen_height_cxx14();
}
} // namespace th20
