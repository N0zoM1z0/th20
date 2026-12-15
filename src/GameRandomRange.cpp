#include "GameRandom.hpp"

namespace th20 {

// Random ranges built on the unit generators (strict floating point).
float GameRandom::range(float limit) {
    return unit() * limit;
}

float GameRandom::signed_range(float limit) {
    return signed_unit() * limit;
}

} // namespace th20
