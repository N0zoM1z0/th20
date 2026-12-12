#include "EnemyState.hpp"
#include "Enemy.hpp"
#include "Context.hpp"
#include "EnemyController.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include <cstdint>

namespace th20 {


// Native case 14 / opcode 320 writes the per-link XY offset and zeros Z.
int execute_enemy_animation_link_offset_opcode(EnemyState& state) {
    const std::int32_t index = state.integer_argument(0);
    const float x = state.float_argument(1);
    auto& offset = state.animations[index].offset;
    offset.x = x;
    const float y = state.float_argument(2);
    offset.y = y;
    offset.z = 0.0f;
    return 0;
}

// Native case 15 / opcode 322 reads the parent operand before the link index.
int execute_enemy_animation_link_parent_opcode(EnemyState& state) {
    const std::int32_t parent = state.integer_argument(1);
    const std::int32_t index = state.integer_argument(0);
    state.animations[index].parent = parent;
    return 0;
}

// Native case 16 / opcode 323 stores the two integer state selectors.
int execute_enemy_animation_state_selectors_opcode(EnemyState& state) {
    state.field_258 = state.integer_argument(0);
    state.field_254 = state.integer_argument(1);
    return 0;
}

// Native case 25 aliases opcodes 44/73/344 and writes whether the identifier
// resolves to a live Enemy into integer destination zero.
int execute_enemy_has_selected_identifier_opcode(EnemyState& state) {
    auto* controller = state.context->enemy_controller();
    const std::int32_t identifier = state.integer_argument(1);
    const std::uint32_t exists = controller->find(identifier) != nullptr;
    *state.integer_argument_destination(0) = static_cast<std::int32_t>(exists);
    return 0;
}

} // namespace th20
