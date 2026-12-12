#include "EnemyStateMovementOpcode.hpp"
#include "EnemyState.hpp"
#include "Context.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "Player.hpp"
#include "EclRuntime.hpp"
#include "Angle.hpp"

namespace th20 {
namespace {
constexpr float missing = -999999.0f;
EnemyMovement& movement(EnemyState& state, std::uint32_t index) {
    if (state.movements.size() <= index) state.movements.resize(index + 1);
    return state.movements[index];
}
} // namespace

bool execute_enemy_movement_opcode(EnemyState& state, std::int32_t opcode) {
    switch (opcode) {
    case 400: case 402: {
        auto& motion = movement(state, opcode == 400 ? state.field_44 : 1).motion;
        const float x = state.float_argument(0);
        const float y = state.float_argument(1);
        if (missing < x) motion.set_position_x(x);
        if (missing < y) motion.set_position_y(y);
        motion.select_linear();
        state.combine_movements();
        break;
    }
    case 444: case 446: {
        auto& motion = movement(state, opcode == 444 ? state.field_44 : 1).motion;
        const float speed = state.float_argument(0);
        if (missing < speed) motion.set_speed(speed);
        motion.select_linear();
        break;
    }
    case 445: case 447: {
        auto& record = movement(state, opcode == 445 ? state.field_44 : 1);
        auto& motion = record.motion;
        const float speed = state.float_argument(2);
        const float from = motion.value_18;
        if (state.integer_argument(0) < 1) {
            record.scalar_d8.stop();
            break;
        }
        const int mode = state.integer_argument(1);
        const float target = missing < speed ? speed : mode == 7 ? 0 : motion.value_18;
        record.scalar_d8.begin(state.integer_argument(0), mode, from, target);
        motion.select_linear();
        break;
    }
    case 420: case 422: {
        auto& motion = movement(state, opcode == 420 ? state.field_44 : 1).motion;
        const float angle = state.float_argument(0);
        const float speed = state.float_argument(1);
        const float radius = state.float_argument(2);
        const float radial_speed = state.float_argument(3);
        const float rotation = state.float_argument(4);
        const float axis_ratio = state.float_argument(5);
        if (!motion.is_orbit()) motion.set_motion_vector(motion.position_ref());
        if (missing < angle) motion.set_angle(angle);
        if (missing < speed) motion.set_speed(speed);
        if (missing < radius) motion.set_parameter_20(radius);
        if (missing < radial_speed) motion.set_parameter_24(radial_speed);
        if (missing < rotation) motion.angle_28 = normalize_angle(rotation);
        if (missing < axis_ratio) motion.value_2c = axis_ratio;
        motion.select_orbit();
        motion.select_elliptic();
        motion.update_position_from_state();
        state.combine_movements();
        break;
    }
    case 414: case 415: case 432: case 433: {
        auto& motion = movement(state, opcode == 414 || opcode == 432 ? 0 : 1).motion;
        auto* controller = state.context->enemy_controller();
        auto* target = opcode == 414 || opcode == 415 ? controller->selected(0) : controller->find(state.integer_argument(0));
        motion.set_position(target->position_ref());
        break;
    }
    case 416: case 417: {
        auto& motion = movement(state, opcode == 416 ? state.field_44 : 1).motion;
        motion.position_ref().x += state.float_argument(0);
        motion.position_ref().y += state.float_argument(1);
        motion.position_ref().z += state.float_argument(2);
        state.combine_movements();
        break;
    }
    case 418: case 419: {
        auto& motion = movement(state, opcode == 418 ? 0 : 1).motion;
        const float x = state.float_argument(0);
        const float y = state.float_argument(1);
        if (missing < x) motion.vector_38.x = x;
        if (missing < y) motion.vector_38.y = y;
        motion.update_position_from_state();
        state.combine_movements();
        break;
    }
    case 424:
        state.flags.word_04 = (state.flags.word_04 & ~8u) | ((static_cast<std::uint32_t>(state.integer_argument(0)) & 1u) << 3);
        break;
    case 427:
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(state.movements.size()) - 1; ++i) {
            state.position_ref() += state.movements[i + 1].motion.operator Vector3();
        }
        state.movements.resize(1);
        state.movements[0].motion.set_position({});
        state.movements[0].motion.set_motion_vector({});
        state.movements[0].motion.select_linear();
        break;
    case 448:
        state.field_44 = state.integer_argument(0);
        break;
    default:
        return false;
    }
    return true;
}

} // namespace th20
