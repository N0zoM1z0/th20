// Original PlayerRecord clamp bounds and signed option-count division.
// Each complete method returns the native updated and/or derived integer.
#include "PlayerRecord.hpp"
#include <algorithm>
namespace th20 {
std::int32_t PlayerRecord::clamped_option_units() {
    power = std::clamp(power,0,400);
    return power;
}
std::int32_t PlayerRecord::clamped_option_cap() {
    max_power = std::clamp(max_power,400,400);
    return max_power;
}
std::int32_t PlayerRecord::available_option_count() {
    return clamped_option_units() / starting_power();
}
} // namespace th20
