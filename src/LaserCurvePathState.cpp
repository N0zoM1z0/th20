#include "LaserCurveInf.hpp"

namespace th20 {

extern const float native_curve_path_end_time = 3.4028234663852886e+38F;

LaserCurvePathState::LaserCurvePathState() noexcept
    : next(nullptr), previous(nullptr), field_08(0.0f), field_0c(0.0f), field_10(0),
      vector_14(), vector_20(), angle_2c(0.0f),
      field_30(0.0f), field_34(0.0f), field_38(0.0f) {}

} // namespace th20
