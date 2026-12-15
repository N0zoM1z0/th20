#include "EnemyState.hpp"

namespace th20 {

EnemyHealth& EnemyState::health_ref() {
    return health;
}

EnemyHandle EnemyState::identifier_value() const {
    return identifier;
}

bool EnemyState::is_spawn_mirrored() const {
    return flags.state_bits.spawn_mirrored ? 1 : 0;
}

} // namespace th20
