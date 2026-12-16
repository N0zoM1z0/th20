#include "HudGauge.hpp"

namespace th20 {
void FrontInf::set_phase_time(std::int32_t seconds, std::int32_t hundredths) {
    timer_seconds = seconds > 99 ? 99 : seconds;
    timer_hundredths = seconds > 99 ? 99 : hundredths;
}
}
