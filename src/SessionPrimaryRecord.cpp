#include "Session.hpp"

namespace th20 {

std::int32_t PlayerRecord::field_08_value() { return field_08; }
std::int32_t PlayerRecord::field_0c_value() { return field_0c; }
std::int32_t Session::primary_profile_kind() {
    return contexts[0].player_record()->field_08_value();
}
std::int32_t Session::primary_character_index() {
    return contexts[0].player_record()->field_0c_value();
}

} // namespace th20
