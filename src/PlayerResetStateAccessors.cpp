// Player and Session state accessors used by the Player reset.
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "Session.hpp"
#include <algorithm>
namespace th20 {
std::int32_t PlayerTable::clamped_second_player_enabled() {
    second_player_enabled = std::clamp(second_player_enabled, 0, 1);
    return second_player_enabled;
}
std::uint32_t Session::stage_restart_value() const { return flags.bits & session_flag::stage_restart; }
} // namespace th20

using namespace th20;

void PlayerInf::clear_bomb_used() { entity_flags.bits &= ~player_flag::bomb_used; }
