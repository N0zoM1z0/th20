#include "PlayerRecord.hpp"

#include <algorithm>

namespace th20 {

// Graze progress is a signed counter with a saturating range of 0..100.
// The native addition wraps in its 32-bit storage before the clamp.
void PlayerRecord::add_bullet_graze(std::int32_t amount) {
    graze_passive_counter = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(graze_passive_counter) + static_cast<std::uint32_t>(amount));
    graze_passive_counter = std::clamp(graze_passive_counter, 0, 100);
}

std::int32_t PlayerRecord::bullet_graze_count() {
    graze_passive_counter = std::clamp(graze_passive_counter, 0, 100);
    return graze_passive_counter;
}

void PlayerRecord::set_bullet_graze(std::int32_t value) {
    graze_passive_counter = value;
    graze_passive_counter = std::clamp(graze_passive_counter, 0, 100);
}

std::uint8_t PlayerRecord::graze_enabled() const {
    return graze_passive_enabled;
}

} // namespace th20
