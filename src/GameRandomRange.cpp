#include "GameRandom.hpp"

namespace th20 {

// Keep these strict-floating-point range operations independent of the
// gameplay systems that consume them.
float GameRandom::range(float limit) {
    return unit() * limit;
}

float GameRandom::signed_range(float limit) {
    return signed_unit() * limit;
}

} // namespace th20
