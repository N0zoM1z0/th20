#include "Enemy.hpp"

namespace th20 {

Animation* Enemy::animation(std::int32_t index) {
    return state.animations[index].handle.resolve();
}

} // namespace th20
