#include "PlayerStorage.hpp"
namespace th20 {
std::int32_t PlayerShot::initialize_no_target(std::int32_t) {
    handle_a0 = 0;
    return 0;
}
std::int32_t PlayerShot::update_acceleration_step() {
    if (field_9c == 1) motion.accelerate(0.3f);
    return 0;
}
std::int32_t PlayerShot::update_inactive_gate() {
    if (field_9c == 2) return 0;
    return 0;
}
} // namespace th20
