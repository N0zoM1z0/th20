#include "LaserCurveInf.hpp"

namespace th20 {

void LaserCurvePathState::evaluate_at(
    Vector3& output, float& speed, float& direction,
    const Vector3& input, float input_speed, float input_direction,
    float time, std::int32_t step) {
    LaserCurvePathState* node = this;
    while (node != nullptr) {
        if (node->field_08 <= time && time < node->field_0c) {
            if (step == 0)
                node->evaluate(output, speed, direction, time);
            else
                node->evaluate_step(output, speed, direction, input,
                                    input_speed, input_direction, time);
            return;
        }
        node = node->next;
    }
}

} // namespace th20
