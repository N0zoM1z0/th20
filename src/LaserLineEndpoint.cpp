#include "LaserLineInf.hpp"
#include "MotionMath.hpp"

namespace th20 {

void LaserLineInf::endpoint(Vector3& output) {
    polar(output, angle, field_74);
    output.z = 0.0f;
    output.x += position.x;
    output.y += position.y;
}

} // namespace th20
