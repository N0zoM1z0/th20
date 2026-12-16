#include "BulletValues.hpp"

namespace th20 {

ExtendedCommand::ExtendedCommand()
    : timer(), speed(0), angle(0), bounds_or_position(), velocity_or_target(),
      duration_or_count(0), limit_or_mode(0), counter_or_edges(0), mode_or_edges(0) {}

BulletCommand::BulletCommand()
    : float_r(0), float_s(0), float_m(0), float_n(0),
      int_a(0), int_b(0), int_c(0), int_d(0),
      opcode(0), flags(0), script(nullptr) {}

} // namespace th20
