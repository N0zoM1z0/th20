#include "Session.hpp"

namespace th20 {

std::int32_t PlayerRecord::character_value() { return character; }
std::int32_t Session::primary_profile_kind() {
    return contexts[0].player_record()->character_value();
}
std::int32_t Session::primary_character_index() {
    return contexts[0].player_record()->main_stone_value();
}

} // namespace th20
