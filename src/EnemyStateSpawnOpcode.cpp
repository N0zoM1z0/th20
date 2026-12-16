#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
#include "DiagnosticAllocator.hpp"
#include "EnemySpawn.hpp"

namespace th20 {
union EclOperand { std::int32_t integer; float real; };

// Instruction operands follow the fixed 16-byte header. Operand zero stores
// the padded script-name byte count; the script name begins at operand one,
// and default values follow the padded name payload.
#define SPAWN_INTEGER(ins, index) (reinterpret_cast<std::int32_t*>((ins) + 1)[index])
// The identity cast makes MSVC reserve the outgoing float slot before the
// operand load at both call sites.
#define SPAWN_FLOAT(ins, index) static_cast<float>(reinterpret_cast<EclOperand*>((ins) + 1)[index].real)

int EnemyState::spawn_from_opcode() {
    if (context->enemy_controller()->count() >= context->enemy_controller()->capacity())
        return 0;
    auto* instruction = entity->current_instruction();
    auto words = (SPAWN_INTEGER(instruction, 0) + 4) / 4;
    EnemySpawn parameters;
    parameters.position.x = float_argument_value(1, SPAWN_FLOAT(instruction, words));
    parameters.position.y = float_argument_value(2, SPAWN_FLOAT(instruction, words + 1));
    if (instruction->opcode == ecl_opcode::spawn_enemy_relative || instruction->opcode == ecl_opcode::spawn_enemy_relative_unless_boss ||
        instruction->opcode == ecl_opcode::spawn_enemy_relative_alias || instruction->opcode == ecl_opcode::spawn_enemy_relative_mirrored_unless_boss || instruction->opcode == ecl_opcode::spawn_enemy_relative_mirrored) {
        parameters.position.x = combined_motion.position_x() + parameters.position.x;
        parameters.position.y = combined_motion.position_y() + parameters.position.y;
    }
    if (instruction->opcode == ecl_opcode::spawn_enemy_relative_mirrored_unless_boss || instruction->opcode == ecl_opcode::spawn_enemy_relative_mirrored ||
        instruction->opcode == ecl_opcode::spawn_enemy_absolute_mirrored_unless_boss || instruction->opcode == ecl_opcode::spawn_enemy_absolute_mirrored)
        parameters.mirrored = 1;
    if ((flags.state_word >> enemy_state_flag::spawn_mirrored_bit) & 1) {
        parameters.position.x *= -1.0f;
        parameters.mirrored ^= 1;
    }
    parameters.health = integer_argument_value(3, SPAWN_INTEGER(instruction, words + 2));
    parameters.identifier = integer_argument_value(4, SPAWN_INTEGER(instruction, words + 3));
    parameters.base_pattern_kind = integer_argument_value(5, SPAWN_INTEGER(instruction, words + 4));
    parameters.script_variables = counters;
    auto& enemy = *entity;
    parameters.parent_identifier = enemy.identifier_value();
    auto& controller = *context->enemy_controller();
    controller.create(reinterpret_cast<const char*>(&SPAWN_INTEGER(instruction, 1)),
                      parameters, ((flags.extra_state_word >> enemy_extra_flag::link_spawned_children_bit) & 1) ? entity : nullptr);
    return 0;
}

#undef SPAWN_INTEGER
#undef SPAWN_FLOAT


} // namespace th20
