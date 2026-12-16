#include "Timer.hpp"

namespace th20 {
// Multiplies the signed integer current frame; no fractional clock
// scaling is involved.
std::int32_t Timer::operator*(std::int32_t factor) const {
    return current * factor;
}

bool Timer::operator!=(std::int32_t value) const {
    return current != value;
}
} // namespace th20
