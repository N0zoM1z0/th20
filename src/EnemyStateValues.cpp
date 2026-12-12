#include "EnemyState.hpp"

namespace th20 {

EnemyHandle EnemyState::identifier_value() const {
    return identifier;
}

bool EnemyState::is_spawn_mirrored() const {
    return flags.fields_04.spawn_mirrored ? 1 : 0;
}

} // namespace th20
