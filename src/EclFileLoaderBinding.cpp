#include "EclFileLoader.hpp"
#include "Session.hpp"

namespace th20 {
void EclResourceInf::bind_player(std::int32_t index) {
    player_index = index;
    context = &session.context(player_index);
}
} // namespace th20
