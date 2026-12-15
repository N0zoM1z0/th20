#include "LaserParameters.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserBeamInf.hpp"

namespace th20 {

void LaserDataInf::set_parameter_flag(std::uint32_t) {}
void LaserDataInf::set_angle(float value) { angle = value; }
void LaserDataInf::set_speed(float value) { speed = value; }
void LaserDataInf::set_field_7c(float value) { field_7c = value; }
void LaserDataInf::set_parameter_vector_704(const FVector& value) {
    *reinterpret_cast<FVector*>(reinterpret_cast<std::byte*>(this) + 0x704) = value;
}
void LaserDataInf::set_parameter_field_714(float value) {
    *reinterpret_cast<float*>(reinterpret_cast<std::byte*>(this) + 0x714) = value;
}
void LaserDataInf::set_handle(std::uint32_t value) { handle = value; }

void LaserInfiniteInf::set_position(const FVector& value) {
    position = value;
    parameters.position = position;
}
void LaserInfiniteInf::set_parameter_velocity(const FVector& value) {
    parameters.velocity = value;
}
void LaserInfiniteInf::set_angular_velocity(float value) {
    parameters.angular_velocity = value;
}
void LaserBeamInf::set_parameter_flag(std::uint32_t value) {
    parameters.flag_fields.bit_0 = value;
}

} // namespace th20
