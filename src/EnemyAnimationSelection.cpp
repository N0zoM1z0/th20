#include "Enemy.hpp"

using namespace th20;

SprtInf* EnemyInf::animation(std::int32_t index) {
    return state.animations[index].handle.resolve();
}
