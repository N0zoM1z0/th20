// Complete native Player option-handle interruption/retirement sweep.
// The two index instantiations share one original linker-folded 23-byte body.
#include "Player.hpp"
namespace th20 {
void __fastcall cancel_animation_handle_mode2(const SprtID& handle);
void __fastcall cancel_animation_handle_mode3(const SprtID& handle);

template<class T, unsigned Count>
T& PlayerValues<T,Count>::at(std::int32_t index) { return values[index]; }

} // namespace th20

using namespace th20;

void PlayerInf::clear_option_animations() {
    entity_flags.bits &= ~2u;
    for (std::int32_t i = 0; i < 10; ++i) {
        cancel_animation_handle_mode2(options.at(i).body_animation);
        cancel_animation_handle_mode2(options.at(i).full_power_animation);
    }
    for (std::int32_t i = 0; i < 12; ++i) {
        cancel_animation_handle_mode2(secondary_options.at(i).body_animation);
        cancel_animation_handle_mode2(secondary_options.at(i).full_power_animation);
    }
    option_suspend_frames = 0;
}

namespace th20 {
// Whole original mode-3 option suspension: unlike the separate mode-2
// clear_option_animations, this sets Player entity bit 1, interrupts
// both handles on all ten primary and twelve secondary options, and
// clears the live option frame counter. No game resource is deleted.
} // namespace th20

using namespace th20;

void PlayerInf::suspend_option_animations() {
    entity_flags.bits |= 2u;
    for (std::int32_t i = 0; i < 10; ++i) {
        cancel_animation_handle_mode3(options.at(i).body_animation);
        cancel_animation_handle_mode3(options.at(i).full_power_animation);
    }
    for (std::int32_t i = 0; i < 12; ++i) {
        cancel_animation_handle_mode3(secondary_options.at(i).body_animation);
        cancel_animation_handle_mode3(secondary_options.at(i).full_power_animation);
    }
    option_suspend_frames = 0;
}
