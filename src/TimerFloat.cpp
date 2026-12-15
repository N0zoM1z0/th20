#include "Timer.hpp"

namespace th20 {
// Original game clock initialization uses a native float, preserving its
// fractional value and truncating only the whole current/previous fields.

void Timer::set(float value) {
    if (!(flags & 1u)) {
        reset();
        set_mode(0);
        flags |= 1u;
    }
    current = static_cast<std::int32_t>(value);
    current_fraction = value;
    previous = static_cast<std::int32_t>(value - 1.0f);
}

void Timer::operator=(float value) { set(value); }
} // namespace th20
