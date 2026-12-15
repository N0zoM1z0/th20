#include "LaserCurveInf.hpp"

namespace th20 {

CurveEquationInf::CurveEquationInf() noexcept
    : next(nullptr), previous(nullptr), start_time(0.0f), end_time(0.0f), equation(0),
      unit_direction(), origin(), start_angle(0.0f),
      initial_speed(0.0f), speed_change(0.0f), angle_operand(0.0f) {}

} // namespace th20
