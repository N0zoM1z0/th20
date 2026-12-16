#include "MenuProtocol.hpp"
#include "Timer.hpp"

namespace th20 {
// Float set: keeps the fractional value and truncates only the integer
// current/previous fields.

void Timer::set(float value) {
    if (!(flags & timer_flag::initialized)) {
        reset();
        set_mode(0);
        flags |= timer_flag::initialized;
    }
    current = static_cast<std::int32_t>(value);
    current_fraction = value;
    previous = static_cast<std::int32_t>(value - 1.0f);
}

void Timer::operator=(float value) { set(value); }
} // namespace th20
