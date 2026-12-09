#include "EnemyCounters.hpp"

namespace th20 {

EnemyCounters::EnemyCounters() {
    script_integer_0 = 0;
    script_integer_1 = 0;
    script_integer_2 = 0;
    script_integer_3 = 0;
    script_float_0 = 0.0f;
    script_float_1 = 0.0f;
    script_float_2 = 0.0f;
    script_float_3 = 0.0f;
    script_float_4 = 0.0f;
    script_float_5 = 0.0f;
    script_float_6 = 0.0f;
    script_float_7 = 0.0f;
}

void EnemyCounters::reset() {
    script_integer_3 = 0;
    script_integer_2 = 0;
    script_integer_1 = 0;
    script_integer_0 = 0;
    script_float_7 = 0.0f;
    script_float_6 = 0.0f;
    script_float_5 = 0.0f;
    script_float_4 = 0.0f;
    script_float_3 = 0.0f;
    script_float_2 = 0.0f;
    script_float_1 = 0.0f;
    script_float_0 = 0.0f;
}

} // namespace th20
