#include "AnimationHandle.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {

SprtID::SprtID() noexcept : value(0) {}

// This four-byte value constructor shares code with the PackedColor constructor.
SprtID::SprtID(std::uint32_t input) : value(input) {}

void SprtID::operator=(std::uint32_t input) { value = input; }

SprtInf* SprtID::find_child(std::int32_t identifier, std::int32_t ordinal) {
    SprtInf* animation = resolve();
    SprtInf* result;
    if (animation) result = animation->find_child(identifier, ordinal);
    else result = nullptr;
    return result;
}

// Full resolve() runs (clearing a stale ID) and the result is tested for null.
bool SprtID::is_valid() {
    return resolve() != nullptr;
}

// Forwards the position to the SprtID position setter; this is a separate
// function, not an alias of the setter.
void SprtID::set_position_forward(const FVector& position) {
    set_position(position);
}

// Forwards a SprtID to the pool's two-argument handle/event interruption.
void SprtID::interrupt(std::int32_t event) {
    current_animation_pool->interrupt_handle(value, event);
}

void SprtID::interrupt_plus_7(std::int32_t event) { interrupt(event + 7); }
void SprtID::interrupt_from_label7(std::int32_t event) {
    // Calls the child-event traversal (0x0044F0D0), not
    // SprtID::interrupt (0x0044EF90).
    update_descendants_event(static_cast<std::int32_t>(static_cast<std::uint32_t>(event) + 7u));
}
} // namespace th20
