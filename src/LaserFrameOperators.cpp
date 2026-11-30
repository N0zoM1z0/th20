#include "Angle.hpp"
#include "Animation.hpp"
#include "Timer.hpp"

namespace th20 {

Angle Angle::operator/(float divisor) const {
    return Angle(value / divisor);
}

void Timer::operator+=(float amount) {
    add(amount);
}

Angle& Angle::operator+=(const Angle& other) {
    value = normalize_angle(value + other.value);
    return *this;
}

float Animation::texture_v(std::int32_t corner) {
    return base.vectors_378[corner].y;
}

} // namespace th20
