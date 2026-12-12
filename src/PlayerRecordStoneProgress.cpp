#include "PlayerRecord.hpp"
#include <algorithm>

namespace th20 {
std::int32_t PlayerRecord::clamped_field_4c() {
    field_4c=std::clamp(field_4c,0,500);
    return field_4c;
}
std::int32_t PlayerRecord::clamped_field_50() {
    field_50=std::clamp(field_50,100,500);
    return field_50;
}
std::int32_t PlayerRecord::clamped_field_54() {
    field_54 = std::clamp(field_54, 1, 100);
    return field_54;
}
std::int32_t PlayerRecord::stone_gauge_limit() {
    return 5000;
}
void PlayerRecord::add_field_4c_clamped(std::int32_t amount) {
    field_4c+=amount;
    field_4c=std::clamp(field_4c,0,500);
}
std::uint8_t PlayerRecord::field_a4_value() { return field_a4; }
}
