#include "PlayerRecord.hpp"

#include <algorithm>

namespace th20 {

// Graze progress is a signed counter with a saturating range of 0..100.
// The native addition wraps in its 32-bit storage before the clamp.
void PlayerRecord::add_bullet_graze(std::int32_t amount) {
    field_b4 = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(field_b4) + static_cast<std::uint32_t>(amount));
    field_b4 = std::clamp(field_b4, 0, 100);
}

std::int32_t PlayerRecord::bullet_graze_count() {
    field_b4 = std::clamp(field_b4, 0, 100);
    return field_b4;
}

void PlayerRecord::set_bullet_graze(std::int32_t value) {
    field_b4 = value;
    field_b4 = std::clamp(field_b4, 0, 100);
}

std::uint8_t PlayerRecord::graze_enabled() const {
    return field_b0;
}

} // namespace th20
