#include "LaserParameters.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserBeamInf.hpp"

namespace th20 {

void LaserDataInf::set_parameter_flag(std::uint32_t) {}
void LaserDataInf::set_angle(float value) { angle = value; }
void LaserDataInf::set_width(float value) { width = value; }
void LaserDataInf::set_speed(float value) { speed = value; }
void LaserDataInf::set_handle(std::uint32_t value) { handle = value; }

void LaserInfiniteInf::set_position(const FVector& value) {
    position = value;
    parameters.position = position;
}
void LaserInfiniteInf::set_velocity(const FVector& value) {
    parameters.velocity = value;
}
void LaserInfiniteInf::set_angular_velocity(float value) {
    parameters.angular_velocity = value;
}
void LaserBeamInf::set_parameter_flag(std::uint32_t value) {
    parameters.flag_fields.parameter_flag = value;
}

} // namespace th20
