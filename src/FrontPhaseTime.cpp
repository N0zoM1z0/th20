#include "HudGauge.hpp"

namespace th20 {
void FrontInf::set_phase_time(std::int32_t seconds, std::int32_t hundredths) {
    field_1c4 = seconds > 99 ? 99 : seconds;
    field_1c8 = seconds > 99 ? 99 : hundredths;
}
}
