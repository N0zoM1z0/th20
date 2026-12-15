#include "PlayerRecord.hpp"
#include "PlayerStorage.hpp"
#include <algorithm>

namespace th20 {
std::int32_t PlayerRecord::enemy_damage_bonus() {
    enemy_damage_bonus_percent = std::clamp(enemy_damage_bonus_percent, 0, 100);
    return enemy_damage_bonus_percent;
}

std::int32_t PlayerFeedback::remaining_after(std::int32_t amount) const {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(current) +
                                     static_cast<std::uint32_t>(amount));
}

void PlayerFeedback::extend_enemy_hit_feedback(std::int32_t amount, std::int32_t limit) {
    if (static_cast<std::int32_t>(combo_count) > 0) {
        const auto& feedback = *this;
        if (feedback.remaining_after(amount) < limit) {
            *this += amount;
        } else {
            static_cast<Timer&>(*this) = limit;
        }
    }
}
}
