#include "GameplayProtocol.hpp"
#include "PlayerStorage.hpp"
namespace th20 {
std::int32_t ShotInf::initialize_no_target(std::int32_t) {
    target = 0;
    return 0;
}
std::int32_t ShotInf::update_acceleration_step() {
    if (state == player_shot_state::active) motion.accelerate(0.3f);
    return 0;
}
std::int32_t ShotInf::update_inactive_gate() {
    if (state == player_shot_state::expiring) return 0;
    return 0;
}
} // namespace th20
