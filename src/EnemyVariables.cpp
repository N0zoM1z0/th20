#include "EclProtocol.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
using namespace th20;

std::int32_t* EnemyInf::integer_destination(std::int32_t index) {
    switch (index) {
    case ecl_variable::int_var0: return reinterpret_cast<std::int32_t*>(&state.counters.script_integer_0);
    case ecl_variable::int_var1: return reinterpret_cast<std::int32_t*>(&state.counters.script_integer_1);
    case ecl_variable::int_var2: return reinterpret_cast<std::int32_t*>(&state.counters.script_integer_2);
    case ecl_variable::int_var3: return reinterpret_cast<std::int32_t*>(&state.counters.script_integer_3);
    case ecl_variable::miss_count: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.miss_count);
    case ecl_variable::bomb_count: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.bomb_count);
    case ecl_variable::capture_eligible: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.capture_eligible);
    case ecl_variable::boss0_int_var0: return context->enemy_controller()->selected(0) ? reinterpret_cast<std::int32_t*>(&context->enemy_controller()->selected(0)->state.counters.script_integer_0) : reinterpret_cast<std::int32_t*>(&state.counters.script_integer_0);
    case ecl_variable::boss0_int_var1: return context->enemy_controller()->selected(0) ? reinterpret_cast<std::int32_t*>(&context->enemy_controller()->selected(0)->state.counters.script_integer_1) : reinterpret_cast<std::int32_t*>(&state.counters.script_integer_1);
    case ecl_variable::boss0_int_var2: return context->enemy_controller()->selected(0) ? reinterpret_cast<std::int32_t*>(&context->enemy_controller()->selected(0)->state.counters.script_integer_2) : reinterpret_cast<std::int32_t*>(&state.counters.script_integer_2);
    case ecl_variable::boss0_int_var3: return context->enemy_controller()->selected(0) ? reinterpret_cast<std::int32_t*>(&context->enemy_controller()->selected(0)->state.counters.script_integer_3) : reinterpret_cast<std::int32_t*>(&state.counters.script_integer_3);
    case ecl_variable::shared_int_var0: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.counters.script_integer_0);
    case ecl_variable::shared_int_var1: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.counters.script_integer_1);
    case ecl_variable::shared_int_var2: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.counters.script_integer_2);
    case ecl_variable::shared_int_var3: return reinterpret_cast<std::int32_t*>(&context->enemy_controller()->data.counters.script_integer_3);
    case ecl_variable::global_int_var0: return &enemy_script_globals[0];
    case ecl_variable::global_int_var1: return &enemy_script_globals[1];
    case ecl_variable::global_int_var2: return &enemy_script_globals[2];
    case ecl_variable::global_int_var3: return &enemy_script_globals[3];
    default: return nullptr;
    }
}

float* EnemyInf::float_destination(std::int32_t index) {
    switch (index) {
    case ecl_variable::float_var0: return &state.counters.script_float_0;
    case ecl_variable::float_var1: return &state.counters.script_float_1;
    case ecl_variable::float_var2: return &state.counters.script_float_2;
    case ecl_variable::float_var3: return &state.counters.script_float_3;
    case ecl_variable::float_var4: return &state.counters.script_float_4;
    case ecl_variable::float_var5: return &state.counters.script_float_5;
    case ecl_variable::float_var6: return &state.counters.script_float_6;
    case ecl_variable::float_var7: return &state.counters.script_float_7;
    case ecl_variable::boss0_float_var0: return context->enemy_controller()->selected(0) ? &context->enemy_controller()->selected(0)->state.counters.script_float_0 : &state.counters.script_float_0;
    case ecl_variable::boss0_float_var1: return context->enemy_controller()->selected(0) ? &context->enemy_controller()->selected(0)->state.counters.script_float_1 : &state.counters.script_float_1;
    case ecl_variable::boss0_float_var2: return context->enemy_controller()->selected(0) ? &context->enemy_controller()->selected(0)->state.counters.script_float_2 : &state.counters.script_float_2;
    case ecl_variable::boss0_float_var3: return context->enemy_controller()->selected(0) ? &context->enemy_controller()->selected(0)->state.counters.script_float_3 : &state.counters.script_float_3;
    case ecl_variable::shared_float_var0: return &context->enemy_controller()->data.counters.script_float_0;
    case ecl_variable::shared_float_var1: return &context->enemy_controller()->data.counters.script_float_1;
    case ecl_variable::shared_float_var2: return &context->enemy_controller()->data.counters.script_float_2;
    case ecl_variable::shared_float_var3: return &context->enemy_controller()->data.counters.script_float_3;
    case ecl_variable::shared_float_var4: return &context->enemy_controller()->data.counters.script_float_4;
    case ecl_variable::shared_float_var5: return &context->enemy_controller()->data.counters.script_float_5;
    case ecl_variable::shared_float_var6: return &context->enemy_controller()->data.counters.script_float_6;
    case ecl_variable::shared_float_var7: return &context->enemy_controller()->data.counters.script_float_7;
    case ecl_variable::absolute_x: return &state.movements[0].motion.position_ref().x;
    case ecl_variable::absolute_y: return &state.movements[0].motion.position_ref().y;
    case ecl_variable::relative_x: return &state.movements[1].motion.position_ref().x;
    case ecl_variable::relative_y: return &state.movements[1].motion.position_ref().y;
    default: return nullptr;
    }
}

EnemyInf* EnemyCtrlInf::selected(std::uint32_t index) { return data.handles.at(index).resolve(); }

EnemyInf* EnemyID::resolve() {
    EnemyInf* result = nullptr;
    if (enemy_controller(0)) {
        auto* controller = enemy_controller(0);
        auto identifier = value;
        result = controller->find(identifier);
    }
    return result;
}
