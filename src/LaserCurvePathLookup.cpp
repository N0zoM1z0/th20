#include "LaserCurveInf.hpp"

namespace th20 {

void CurveEquationInf::evaluate_at(
    FVector& output, float& speed, float& direction,
    const FVector& input, float input_speed, float input_direction,
    float time, std::int32_t step) {
    CurveEquationInf* node = this;
    while (node != nullptr) {
        if (node->start_time <= time && time < node->end_time) {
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
