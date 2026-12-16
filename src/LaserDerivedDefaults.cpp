#include "GameplayProtocol.hpp"
#include "LaserLineInf.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserBeamInf.hpp"
#include "LaserCurveInf.hpp"
#include "MotionMath.hpp"
#include "DiagnosticAllocator.hpp"
#include <cstring>

namespace th20 {

void LaserLineInf::point_at_distance(float distance, FVector& output) {
    polar(output, angle, distance);
    output += position;
}

void LaserInfiniteInf::point_at_distance(float distance, FVector& output) {
    polar(output, angle, distance);
    output += position;
}

void LaserBeamInf::point_at_distance(float distance, FVector& output) {
    polar(output, angle, distance);
    output += position;
}

void LaserCurveInf::point_at_distance(float distance, FVector& output) {
    polar(output, angle, distance);
    output += position;
}

std::int32_t LaserLineInf::release_resources() { return 0; }

std::int32_t LaserInfiniteInf::release_resources() { return 0; }

std::int32_t LaserBeamInf::release_resources() { return 0; }

LaserDataInf* LaserLineInf::clone() {
    LaserDataInf* copy = process_allocator->allocate_object<LaserLineInf>("D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.h:315 LaserLineInf");
    std::memcpy(copy, this, sizeof(LaserLineInf));
    return copy;
}

std::int32_t LaserBeamInf::erase(std::int32_t, std::int32_t argument) {
    if (argument == 0)
        flags = (flags & ~laser_flag::retirement_phase) | 2u;
    return 0;
}

} // namespace th20
