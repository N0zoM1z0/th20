// Full native Player/Session state accessors in the Player reset call chain.
// Original std::clamp is proven by its actual codegen and one native call.
#include "Player.hpp"
#include "Session.hpp"
#include <algorithm>
namespace th20 {
std::int32_t PlayerTable::clamped_second_player_enabled() {
    second_player_enabled = std::clamp(second_player_enabled, 0, 1);
    return second_player_enabled;
}
std::uint32_t Session::flag0_value() const { return flags.bits & 1u; }
} // namespace th20

using namespace th20;

void PlayerInf::clear_entity_flag2() { entity_flags.bits &= ~4u; }
