// Animation setters and handle helpers used by bullet collision.
// cancel_animation_handle forwards to the non-const interrupt member.
#include "Animation.hpp"
#include "AnimationHandle.hpp"

namespace th20 {

void SprtInf::set_collision_color_mode(std::uint8_t value) {
    base.flags.script_bits.color_mode = value;
}

void SprtInf::set_base_position(const FVector& value) {
    base.position = value;
}

void SprtInf::set_tint_channels(std::uint8_t red, std::uint8_t green,
                                  std::uint8_t blue, std::uint8_t alpha) {
    base.secondary_color_channels.red = red;
    base.secondary_color_channels.green = green;
    base.secondary_color_channels.blue = blue;
    base.secondary_color_channels.alpha = alpha;
}

// Clears the handle value only.
void __fastcall clear_animation_handle_value(SprtID& handle) {
    handle.value = 0u;
}
void __fastcall cancel_animation_handle(const SprtID& handle) {
    const_cast<SprtID&>(handle).interrupt(1);
}
void __fastcall cancel_animation_handle_mode2(const SprtID& handle) {
    const_cast<SprtID&>(handle).interrupt(2);
}
void __fastcall cancel_animation_handle_mode3(const SprtID& handle) {
    const_cast<SprtID&>(handle).interrupt(3);
}
void __fastcall interrupt_animation_mode3(SprtInf* animation) {
    animation->interrupt(3);
}
} // namespace th20
