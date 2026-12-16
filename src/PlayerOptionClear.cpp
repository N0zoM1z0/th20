// Player option-handle interruption and retirement sweeps. The two index
// instantiations share one linker-folded body.
#include "GameplayProtocol.hpp"
#include "Player.hpp"
namespace th20 {
void __fastcall interrupt_handle_label2(const SprtID& handle);
void __fastcall interrupt_handle_label3(const SprtID& handle);

template<class T, unsigned Count>
T& PlayerValues<T,Count>::at(std::int32_t index) { return values[index]; }

} // namespace th20

using namespace th20;

void PlayerInf::clear_option_animations() {
    entity_flags.bits &= ~player_flag::options_suspended;
    for (std::int32_t i = 0; i < 10; ++i) {
        interrupt_handle_label2(options.at(i).body_animation);
        interrupt_handle_label2(options.at(i).full_power_animation);
    }
    for (std::int32_t i = 0; i < 12; ++i) {
        interrupt_handle_label2(secondary_options.at(i).body_animation);
        interrupt_handle_label2(secondary_options.at(i).full_power_animation);
    }
    option_suspend_frames = 0;
}

namespace th20 {
// Mode-3 option suspension: unlike the mode-2 clear_option_animations,
// this sets Player entity bit 1, interrupts both handles on all ten primary
// and twelve secondary options, and clears the option frame counter.
// No resource is deleted.
} // namespace th20

using namespace th20;

void PlayerInf::suspend_option_animations() {
    entity_flags.bits |= player_flag::options_suspended;
    for (std::int32_t i = 0; i < 10; ++i) {
        interrupt_handle_label3(options.at(i).body_animation);
        interrupt_handle_label3(options.at(i).full_power_animation);
    }
    for (std::int32_t i = 0; i < 12; ++i) {
        interrupt_handle_label3(secondary_options.at(i).body_animation);
        interrupt_handle_label3(secondary_options.at(i).full_power_animation);
    }
    option_suspend_frames = 0;
}
