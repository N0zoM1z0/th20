#include "EclProtocol.hpp"
#include "Enemy.hpp"
#include "Animation.hpp"
namespace th20 {
void EnemyState::change_animation() {
    auto* instruction = entity->current_instruction();
    const auto index = integer_argument(0);
    if (animations.size() < static_cast<std::size_t>(index + 1)) {
        auto& links = animations;
        links.resize(index + 1);
    }
    auto& links = animations;
    auto* animation = links[index].handle.resolve();
    if (!animation) return;
    switch (instruction->opcode) {
    case ecl_opcode::set_animation_rotation: animation->set_rotation(float_argument(1)); break;
    case ecl_opcode::set_animation_scale: animation->set_scale(float_argument(1), float_argument(2)); break;
    case ecl_opcode::set_animation_secondary_scale: animation->set_secondary_scale(float_argument(1), float_argument(2)); break;
    case ecl_opcode::interpolate_animation_scale:
        animation->interpolate_scale(integer_argument(1), integer_argument(2),
                                     float_argument(3), float_argument(4)); break;
    case ecl_opcode::set_animation_color:
        animation->set_color(integer_argument(1), integer_argument(2), integer_argument(3)); break;
    case ecl_opcode::interpolate_animation_color: {
        Color3 color;
        color.red = integer_argument(3);
        color.green = integer_argument(4);
        color.blue = integer_argument(5);
        animation->interpolate_color(integer_argument(1), integer_argument(2), color);
        break;
    }
    case ecl_opcode::set_animation_alpha: animation->set_alpha(integer_argument(1)); break;
    case ecl_opcode::interpolate_animation_alpha: animation->interpolate_alpha(integer_argument(1), integer_argument(2), integer_argument(3)); break;
    case ecl_opcode::set_animation_secondary_alpha: animation->set_secondary_alpha(integer_argument(1)); break;
    case ecl_opcode::interpolate_animation_secondary_alpha: animation->interpolate_secondary_alpha_to(integer_argument(1), integer_argument(2), integer_argument(3)); break;
    case ecl_opcode::interpolate_animation_position:
        animation->interpolate_position(integer_argument(1), integer_argument(2),
                                        animation->entity_position_ref(),
                                        {float_argument(3), float_argument(4), 0.0f});
        break;
    case ecl_opcode::set_animation_draw_layer: animation->set_layer(integer_argument(1)); break;
    case ecl_opcode::set_animation_blend_mode: animation->set_blend_mode(integer_argument(1)); break;
    }
}
}
