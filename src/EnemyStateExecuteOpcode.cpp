// Reconstruction of the 41,967-byte EnemyState opcode interpreter.
// Case bodies are inline; their physical layout and frame are still nonexact.
#include "EnemyState.hpp"
#include "NativeScreenEffect.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"
#include "Enemy.hpp"
#include "GameController.hpp"
#include "Player.hpp"
#include "Angle.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include "Context.hpp"
#include "EnemyController.hpp"
#include "EclRuntime.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "WeaponStoneInfo.hpp"
#include "PlayerRecord.hpp"
#include "ClockScalar.hpp"
#include "HudGauge.hpp"
#include "AnimationFile.hpp"
#include "Card.hpp"
#include "CollisionGeometry.hpp"
#include "SoundInf.hpp"
#include "EffectParameters.hpp"
#include "FogValue.hpp"
#include "StageResource.hpp"
#include "DiagnosticAllocator.hpp"
#include "RenderMesh.hpp"
#include "Session.hpp"
#include "ItemRewardPopupQueue.hpp"
#include "ItemResourceOwners.hpp"
#include <iterator>

namespace std {
// The native MSVC STL keeps these two forwarding calls inside rvalue get.
template <>
__declspec(noinline) constexpr th20::EnemyQueuedRecord*&&
forward<th20::EnemyQueuedRecord*>(th20::EnemyQueuedRecord*& value) noexcept {
    return static_cast<th20::EnemyQueuedRecord*&&>(value);
}

template <>
__declspec(noinline) constexpr EtamaArgInf*&&
forward<EtamaArgInf*>(EtamaArgInf*& value) noexcept {
    return static_cast<EtamaArgInf*&&>(value);
}
}

namespace th20 {

extern const float native_one, native_two, native_three, native_four, native_pi_56e0f0;
extern const float native_progress_mesh_alpha_fade_span_02_56fbf8;
extern const float native_negative_pi_56e0f8, native_screen_half_2_56c8d0;
extern const float native_screen_top_16_56cd90, native_zero_56e0e8;
extern const float native_speed_override_threshold;
extern const Vector3 enemy_position_zero_tangent;
extern const Vector2 enemy_orbit_zero_tangent;

namespace {
constexpr double missing_motion_endpoint = -999999.0;

using EnemyUpdateCallback = int (EnemyState::*)();
const EnemyUpdateCallback enemy_clear_callbacks[] = {
    nullptr,
    &EnemyState::clear_bullets_in_animation_rectangle,
    &EnemyState::clear_all_bullets_for_enemy_clear,
};
// Opcodes 625 and 626 index overlapping word views of this zero span.
const std::uint32_t enemy_callback_options[7]{};
const char enemy_midboss_death_script[] = "MBossDead";
const char enemy_boss_death_script[] = "BossDead";
const char enemy_boss_timeout_script[] = "BossEscapeSpell";
const char enemy_midboss_b_death_script[] = "MBossBDead";
alignas(4) const char enemy_boss_mesh_diagnostic[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ecl.cpp:2387 EnemyDataInf::BossRenderInf";
alignas(4) const char enemy_render_mesh_diagnostic[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ecl.cpp:2395 RenderMeshInf";
}

#if defined(_M_IX86) || defined(__i386__)
static_assert(offsetof(EnemyQueuedRecord, field_30) == 0x30);
static_assert(offsetof(ShotParameters, speed_step) == 0x20);
static_assert(offsetof(ShotMetadata, alternate_sound) == 0x40);
#endif

void TH20_FASTCALL set_enemy_state_flag_04_bit_9(Enemy* enemy);

int EnemyState::execute_opcode() {
    // EclRuntime::tick enters this virtual owner only with a live current
    // runtime. The original packet, including any trailing payload, remains
    // borrowed; no instruction or operand copy is introduced here.
    const auto& instruction = *entity->current_instruction();
    std::int32_t first_operand;
    switch (instruction.opcode) {
    // The selected slot suppresses the otherwise shared spawn path.
    case 309: case 310: case 311: case 312: {
        auto* controller = context->enemy_controller();
        if (controller->selected(0))
            break;
        [[fallthrough]];
    }
    case 300: case 301: case 304: case 305: case 321:
        spawn_from_opcode();
        break;
    case 341:
        flags.word_08 |= 4u;
        break;
    case 342:
        flags.word_08 &= ~4u;
        break;
    case 343: {
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        flags.word_08 = ((value & 1u) << 3) | (flags.word_08 & ~8u);
        break;
    }
    // Native switch case 1 is the scalar field setter: opcode 302 consumes
    // integer argument zero and stores it in EnemyState::field_1c.
    case 302: {
        field_1c = integer_argument(0);
        break;
    }
    case 424:
        flags.fields_04.spawn_mirrored = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 623: {
        auto* owner = context->enemy_controller();
        const auto flags = static_cast<std::uint32_t>(integer_argument(0));
        owner->set_field_84_bit_0(flags);
        break;
    }
    case 546:
        field_34 = integer_argument(0);
        break;
    case 547:
        field_264 = integer_argument(0);
        break;
    case 630: {
        first_operand = integer_argument(0);
        session.add_score(static_cast<std::uint32_t>(first_operand));
        auto* queue = context->item_reward_popup_queue();
        auto& position = position_ref();
        queue->enqueue(&position, first_operand, 0xffffffffu);
        break;
    }
    // Native case 2 is the complete animation-link creation operation.
    case 303:
        spawn_animation();
        break;
    case 320: {
        first_operand = integer_argument(0);
        animations[first_operand].offset.x = float_argument(1);
        animations[first_operand].offset.y = float_argument(2);
        animations[first_operand].offset.z = 0.0f;
        break;
    }
    // Native switch case 0x0d funnels this complete animation-setter family
    // through EnemyState::change_animation (the original 0x00496B90 owner).
    case 319: case 325: case 326: case 327: case 328: case 329: case 330:
    case 331: case 332: case 333: case 335: case 336: case 337:
        change_animation();
        break;
    // Defeat may request a same-tick script exit instead of advancing.
    case 560:
        if (entity->defeat())
            return 1;
        break;
    case 323:
        field_258 = integer_argument(0);
        field_254 = integer_argument(1);
        break;
    case 555: {
        if (field_250 >= 0) {
            const float x = motion_110.position_x();
            const auto sound = field_250;
            process_sound.request_effect_at(sound, x);
        }

        if (field_254 >= 0) {
            const float distance = geometry::squared_distance_xy(vector_6c, position_ref());
            float direction;
            if (native_progress_mesh_alpha_fade_span_02_56fbf8 *
                    native_progress_mesh_alpha_fade_span_02_56fbf8 > distance)
                direction = native_negative_pi_56e0f8 / native_screen_half_2_56c8d0;
            else
                direction = geometry::direction_xy(vector_6c, position_ref());

            auto* owner = context->enemy_controller();
            const auto file_index = field_258;
            auto* file = owner->animation_file(file_index);
            auto& position = position_ref();
            const auto script = field_254;
            (void)file->spawn(nullptr, script, position, direction, 3, nullptr);
        }
        break;
    }
    case 322: {
        const auto parent = integer_argument(1);
        animations[integer_argument(0)].parent = parent;
        break;
    }
    case 548:
        current_front->show_stage_title();
        break;
    case 338: {
        const float y = float_argument(3);
        const float x = float_argument(2);
        Vector3 position(x, y, 0.0f);
        position += position_ref();
        {
            auto* effects = context->effect_info();
            auto* controller = context->enemy_controller();
            const auto file_index = integer_argument(0);
            auto* file = controller->animation_file(file_index);
            const float rotation = float_argument(4);
            const auto script = integer_argument(1);
            const auto handle = file->spawn_flag2_position(
                nullptr, script, position, rotation, -1, nullptr).value;
            effects->publish_handle(handle);
        }
        break;
    }
    case 307: {
        auto* effects = context->effect_info();
        auto* controller = context->enemy_controller();
        const auto file_index = integer_argument(0);
        auto* file = controller->animation_file(file_index);
        auto& position = position_ref();
        const auto script = integer_argument(1);
        const auto handle = file->spawn_flag2_position(
            nullptr, script, position, 0.0f, -1, nullptr).value;
        effects->publish_handle(handle);
        break;
    }
    case 314: {
        auto* effects = context->effect_info();
        auto* controller = context->enemy_controller();
        const auto file_index = integer_argument(0);
        auto* file = controller->animation_file(file_index);
        auto& position = position_ref();
        const auto script = integer_argument(1);
        const auto handle = file->spawn(
            nullptr, script, position, 0.0f, -1, nullptr).value;
        effects->publish_handle(handle);
        break;
    }
    case 308: {
        const auto file_index = integer_argument(0);
        auto* controller = context->enemy_controller();
        auto* file = controller->animation_file(file_index);
        const auto script = integer_argument(1);
        const AnimationHandle handle = file->spawn_flag2(nullptr, script, -1, nullptr);
        {
            context->effect_info()->publish_handle(handle.value);
        }
        break;
    }
    case 339: {
        const auto file_index = integer_argument(0);
        auto* controller = context->enemy_controller();
        auto* file = controller->animation_file(file_index);
        const auto script = integer_argument(1);
        AnimationHandle handle = file->spawn_flag2(nullptr, script, -1, nullptr);
        {
            auto* effects = context->effect_info();
            const auto value = handle.value;
            effects->publish_handle(value);
        }
        auto* animation = handle.resolve();
        for (std::int32_t iteration = 0; iteration < integer_argument(2); ++iteration)
            animation->update();
        break;
    }
    case 315: {
        AnimationHandle handle;
        {
            auto* controller = context->enemy_controller();
            const auto file_index = integer_argument(0);
            auto* file = controller->animation_file(file_index);
            auto& position = position_ref();
            const auto script = integer_argument(1);
            handle = file->spawn_flag2_position(nullptr, script, position, 0.0f, -1, nullptr);
        }
        if (auto* animation = handle.resolve()) {
            animation->set_position(position_ref());
            animation->set_rotation(float_argument(2));
        }
        context->effect_info()->publish_handle(handle.value);
        break;
    }
    case 334: {
        auto* effects = context->effect_info();
        auto& position = position_ref();
        const auto kind = integer_argument(0);
        effects->spawn_effect_at_position(kind, position, nullptr);
        break;
    }
    case 306: {
        const auto index = integer_argument(0);
        const auto script = integer_argument(1);
        {
            if (animations.size() < static_cast<std::uint32_t>(index) + 1u)
                animations.resize(static_cast<std::uint32_t>(index) + 1u);
            animations[index].handle.retire();
        }
        auto* owner = context->enemy_controller();
        const auto file_index = field_1c;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_34) + 7u);
        animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            vector_170.x = animation->height();
            vector_170.y = animation->width();
        }
        if (flags.fields_00.bit_5)
            animations[index].clear_flag0_recursively();
        if (index == 0) {
            flags.word_04 |= 0x10u;
            field_28 = script;
            field_2c = 0;
            field_24 = script;
            field_20 = field_1c;
        }
        break;
    }
    case 318: {
        {
            animations[0].handle.retire();
        }
        auto* owner = context->enemy_controller();
        const auto file_index = field_1c;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_34) + 7u);
        const auto script = field_28;
        animations[0].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        field_2c = 0;
        field_24 = field_28;
        field_20 = field_1c;
        flags.word_04 &= ~0x10u;
        break;
    }
    case 313: {
        const auto index = integer_argument(0);
        {
            if (animations.size() < static_cast<std::uint32_t>(index) + 1u)
                animations.resize(static_cast<std::uint32_t>(index) + 1u);
            animations[index].handle.retire();
        }
        auto* owner = context->enemy_controller();
        const auto file_index = field_1c;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_34) + 7u);
        const auto script = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_28) + 5u);
        animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            vector_170.x = animation->height();
            vector_170.y = animation->width();
        }
        if (flags.fields_00.bit_5)
            animations[index].clear_flag0_recursively();
        break;
    }
    case 316: {
        const auto index = integer_argument(0);
        const auto selector = integer_argument(1);
        if (animations.size() < static_cast<std::uint32_t>(index) + 1u)
            animations.resize(static_cast<std::uint32_t>(index) + 1u);
        animations[index].handle.retire();
        if (selector >= 0) {
            auto* owner = context->enemy_controller();
            const auto file_index = field_1c;
            auto* file = owner->animation_file(file_index);
            const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_34) + 7u);
            const auto script = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_28) +
                static_cast<std::uint32_t>(selector) + 5u);
            animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        } else {
            auto* owner = context->enemy_controller();
            const auto file_index = field_1c;
            auto* file = owner->animation_file(file_index);
            const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(field_34) + 7u);
            const auto script = field_28;
            animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        }
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            vector_170.x = animation->height();
            vector_170.y = animation->width();
        }
        if (flags.fields_00.bit_5)
            animations[index].clear_flag0_recursively();
        break;
    }
    case 317: {
        const std::int32_t index = integer_argument(0);
        animations[index].handle.interrupt(static_cast<std::int16_t>(integer_argument(1)));
        break;
    }
    case 427: {
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(movements.size()) - 1; ++index) {
            // The native loop evaluates the slot-zero access and reacquires
            // the position after adding each subsequent movement.
            static_cast<void>(movements[0]);
            const auto offset = static_cast<Vector3>(movements[index + 1].motion);
            position_ref() += offset;
            static_cast<void>(position_ref());
        }
        movements.resize(1);
        movements[0].motion.set_position(enemy_position_zero_tangent);
        movements[0].motion.set_motion_vector(enemy_position_zero_tangent);
        movements[0].motion.select_linear();
        break;
    }
    case 448:
        field_44 = integer_argument(0);
        break;
    case 400: case 402: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 400 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        const float x = float_argument(0);
        const float y = float_argument(1);
        if (x > missing_motion_endpoint)
            motion.set_position_x(x);
        if (y > missing_motion_endpoint)
            motion.set_position_y(y);
        motion.select_linear();
        combine_movements();
        break;
    }
    case 416: case 417: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 416 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        motion.position_ref().x += float_argument(0);
        motion.position_ref().y += float_argument(1);
        motion.position_ref().z += float_argument(2);
        combine_movements();
        break;
    }
    case 401: case 403: case 436: case 437: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == 401 || instruction.opcode == 436 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& curve = movements[slot].position;
        float x = float_argument(2);
        float y = float_argument(3);
        if (integer_argument(0) <= 0) {
            curve.stop();
            break;
        }

        if (instruction.opcode == 436 || instruction.opcode == 437) {
            if (!is_spawn_mirrored())
                x = motion.position_x() + x;
            else
                x = motion.position_x() - x;
            y = motion.position_y() + y;
        }
        curve.set_duration(integer_argument(0));
        curve.set_tangent_start(enemy_position_zero_tangent);
        curve.set_tangent_end(enemy_position_zero_tangent);
        curve.set_mode(integer_argument(1));
        curve.set_start(motion.position_ref());
        const Vector3 endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case 434: case 435: case 438: case 439: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == 434 || instruction.opcode == 438 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& curve = movements[slot].position;
        float x = float_argument(3);
        float y = float_argument(4);
        if (integer_argument(0) <= 0) {
            curve.stop();
            break;
        }

        if (instruction.opcode == 438 || instruction.opcode == 439) {
            if (!is_spawn_mirrored())
                x = motion.position_x() + x;
            else
                x = motion.position_x() - x;
            y = motion.position_y() + y;
        }
        curve.set_duration(integer_argument(0));
        curve.set_tangent_start(enemy_position_zero_tangent);
        curve.set_tangent_end(enemy_position_zero_tangent);
        curve.set_axis_mode(0, integer_argument(1));
        curve.set_axis_mode(1, integer_argument(2));
        curve.set_start(motion.position_ref());
        const Vector3 endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case 425: case 426: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 425 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& curve = movements[slot].position;
        const float x = float_argument(3);
        const float y = float_argument(4);
        Vector3 start_tangent, end_tangent;
        start_tangent.x = float_argument(1);
        start_tangent.y = float_argument(2);
        start_tangent.z = 0.0f;
        end_tangent.x = float_argument(5);
        end_tangent.y = float_argument(6);
        end_tangent.z = 0.0f;

        curve.set_duration(integer_argument(0));
        curve.set_tangent_start(start_tangent);
        curve.set_tangent_end(end_tangent);
        curve.set_mode(8);
        curve.set_start(motion.position_ref());
        const Vector3 endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case 404: case 406: case 428: case 430: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == 404 || instruction.opcode == 428 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        float angle = float_argument(0);
        const float speed = float_argument(1);
        if (angle > missing_motion_endpoint) {
            if (is_spawn_mirrored() && (instruction.opcode == 404 || instruction.opcode == 406)) {
                angle = normalize_angle(-normalize_angle(angle - native_pi_56e0f0 / native_two)
                    + native_pi_56e0f0 / native_two);
            }
            motion.set_angle(angle);
        }
        if (speed > missing_motion_endpoint)
            motion.set_speed(speed);
        motion.select_linear();
        break;
    }
    case 405: case 407: case 429: case 431: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == 405 || instruction.opcode == 429 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& heading = movements[slot].scalar_ac;
        auto& speed = movements[slot].scalar_d8;
        const float target_angle = float_argument(2);
        const float target_speed = float_argument(3);
        Vector2 target;
        if (integer_argument(0) <= 0) {
            heading.stop();
            speed.stop();
            break;
        }

        const int mode = integer_argument(1);
        if (mode != 7) {
            target.x = target_angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == 405 || instruction.opcode == 407)
                    ? normalize_angle(-normalize_angle(target_angle - native_pi_56e0f0 / native_two)
                        + native_pi_56e0f0 / native_two)
                    : target_angle)
                : static_cast<float>(motion.angle_ref());
            target.y = target_speed > missing_motion_endpoint ? target_speed : motion.speed();
        } else {
            target.x = target_angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == 405 || instruction.opcode == 407)
                    ? -target_angle : target_angle)
                : 0.0f;
            target.y = target_speed > missing_motion_endpoint ? target_speed : 0.0f;
        }

        const float current_speed = motion.speed();
        const float current_angle = motion.angle_ref();
        Vector2 start(current_angle, current_speed);
        if (scalar_math::absolute(start.x - target.x) >= native_pi_56e0f0) {
            if (target.x > start.x)
                start.x = native_pi_56e0f0 * native_two + start.x;
            else
                target.x = native_pi_56e0f0 * native_two + target.x;
        }

        const int duration = integer_argument(0);
        heading.begin(duration, mode, start.x, target.x);
        speed.begin(duration, mode, start.y, target.y);
        motion.select_linear();
        break;
    }
    case 440: case 442: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 440 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        float angle = float_argument(0);
        if (is_spawn_mirrored()) {
            angle = normalize_angle(-normalize_angle(angle - native_pi_56e0f0 / native_two)
                + native_pi_56e0f0 / native_two);
        }
        motion.set_angle(angle);
        motion.select_linear();
        break;
    }
    case 441: case 443: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 441 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& heading = movements[slot].scalar_ac;
        float angle = float_argument(2);
        if (integer_argument(0) <= 0) {
            heading.stop();
            break;
        }

        const int mode = integer_argument(1);
        if (mode != 7) {
            angle = angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == 441 || instruction.opcode == 443)
                    ? normalize_angle(-normalize_angle(angle - native_pi_56e0f0 / native_two)
                        + native_pi_56e0f0 / native_two)
                    : angle)
                : static_cast<float>(motion.angle_ref());
        } else {
            angle = angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == 441 || instruction.opcode == 443)
                    ? -angle : angle)
                : 0.0f;
        }
        const float start = static_cast<float>(motion.angle_ref());
        angle = angle_difference(angle, start) + start;
        heading.begin(integer_argument(0), mode, start, angle);
        motion.select_linear();
        break;
    }
    case 444: case 446: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 444 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        const float speed = float_argument(0);
        if (speed > missing_motion_endpoint)
            motion.set_speed(speed);
        motion.select_linear();
        break;
    }
    case 445: case 447: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 445 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& speed = movements[slot].scalar_d8;

        float target = float_argument(2);
        const float start = motion.speed();
        if (integer_argument(0) <= 0) {
            speed.stop();
            break;
        }
        const int mode = integer_argument(1);
        if (mode != 7)
            target = target > missing_motion_endpoint ? target : motion.speed();
        else
            target = target > missing_motion_endpoint ? target : 0.0f;
        speed.begin(integer_argument(0), mode, start, target);
        motion.select_linear();
        break;
    }
    case 408: case 410: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 408 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        const float angle = float_argument(0);
        const float speed = float_argument(1);
        const float radius = float_argument(2);
        const float radial_speed = float_argument(3);
        if (!motion.is_orbit())
            motion.set_motion_vector(motion.position_ref());
        if (angle > missing_motion_endpoint)
            motion.set_angle(angle);
        if (speed > missing_motion_endpoint)
            motion.set_speed(speed);
        if (radius > missing_motion_endpoint)
            motion.set_parameter_20(radius);
        if (radial_speed > missing_motion_endpoint)
            motion.set_parameter_24(radial_speed);
        motion.select_orbit();
        motion.update_position_from_state();
        combine_movements();
        break;
    }
    case 409: case 411: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 409 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& speed = movements[slot].scalar_d8;
        auto& orbit = movements[slot].vector_104;

        const float angular_speed = float_argument(2);
        const float radius = float_argument(3);
        const float radial_speed = float_argument(4);
        const Vector2 speed_end(0.0f, angular_speed > missing_motion_endpoint ? angular_speed : motion.speed());
        const Vector2 speed_start(0.0f, motion.speed());
        const Vector2 orbit_end(
            radius > missing_motion_endpoint ? radius : motion.orbit_radius(),
            radial_speed > missing_motion_endpoint ? radial_speed : motion.radial_speed());
        const Vector2 orbit_start(motion.orbit_radius(), motion.radial_speed());

        const int duration = integer_argument(0);
        const int mode = integer_argument(1);
        if (duration <= 0) {
            speed.stop();
            orbit.stop();
            break;
        }

        speed.set_duration(duration);
        speed.set_tangent_start(0.0f);
        speed.set_tangent_end(0.0f);
        speed.set_mode(mode);
        speed.set_start(speed_start.y);
        speed.set_end(speed_end.y);
        speed.reset_timer();

        orbit.set_duration(duration);
        orbit.set_tangent_start(enemy_orbit_zero_tangent);
        orbit.set_tangent_end(enemy_orbit_zero_tangent);
        orbit.set_mode(mode);
        orbit.set_start(orbit_start);
        orbit.set_end(orbit_end);
        orbit.reset_timer();

        motion.select_orbit();
        motion.update_position_from_state();
        combine_movements();
        break;
    }
    case 418: case 419: {
        const auto slot = instruction.opcode == 418 ? 0u : 1u;
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        const float x = float_argument(0);
        const float y = float_argument(1);
        if (x > missing_motion_endpoint)
            motion.set_motion_x(x);
        if (y > missing_motion_endpoint)
            motion.set_motion_y(y);
        motion.update_position_from_state();
        combine_movements();
        break;
    }
    case 420: case 422: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 420 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        const float angle = float_argument(0);
        const float speed = float_argument(1);
        const float radius = float_argument(2);
        const float radial_speed = float_argument(3);
        const float rotation = float_argument(4);
        const float axis_ratio = float_argument(5);
        if (!motion.is_orbit())
            motion.set_motion_vector(motion.position_ref());
        if (angle > missing_motion_endpoint)
            motion.set_angle(angle);
        if (speed > missing_motion_endpoint)
            motion.set_speed(speed);
        if (radius > missing_motion_endpoint)
            motion.set_parameter_20(radius);
        if (radial_speed > missing_motion_endpoint)
            motion.set_parameter_24(radial_speed);
        if (rotation > missing_motion_endpoint)
            motion.set_ellipse_angle(rotation);
        if (axis_ratio > missing_motion_endpoint)
            motion.set_ellipse_ratio(axis_ratio);
        motion.select_orbit();
        motion.select_elliptic();
        motion.update_position_from_state();
        combine_movements();
        break;
    }
    case 421: case 423: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 421 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& speed = movements[slot].scalar_d8;
        auto& orbit = movements[slot].vector_104;
        auto& ellipse = movements[slot].vector_144;

        const float angular_speed = float_argument(2);
        const float radius = float_argument(3);
        const float radial_speed = float_argument(4);
        const float rotation = float_argument(5);
        const float axis_ratio = float_argument(6);
        const Vector2 speed_end(0.0f, angular_speed > missing_motion_endpoint ? angular_speed : motion.speed());
        const Vector2 speed_start(0.0f, motion.speed());
        const Vector2 orbit_end(
            radius > missing_motion_endpoint ? radius : motion.orbit_radius(),
            radial_speed > missing_motion_endpoint ? radial_speed : motion.radial_speed());
        const Vector2 orbit_start(motion.orbit_radius(), motion.radial_speed());
        const Vector2 ellipse_end(
            rotation > missing_motion_endpoint ? rotation : motion.ellipse_angle(),
            axis_ratio > missing_motion_endpoint ? axis_ratio : motion.ellipse_ratio());
        const Vector2 ellipse_start(motion.ellipse_angle(), motion.ellipse_ratio());

        const int duration = integer_argument(0);
        const int mode = integer_argument(1);
        if (duration <= 0) {
            speed.stop();
            orbit.stop();
            ellipse.stop();
            break;
        }

        speed.set_duration(duration);
        speed.set_tangent_start(0.0f);
        speed.set_tangent_end(0.0f);
        speed.set_mode(mode);
        speed.set_start(speed_start.y);
        speed.set_end(speed_end.y);
        speed.reset_timer();

        orbit.set_duration(duration);
        orbit.set_tangent_start(enemy_orbit_zero_tangent);
        orbit.set_tangent_end(enemy_orbit_zero_tangent);
        orbit.set_mode(mode);
        orbit.set_start(orbit_start);
        orbit.set_end(orbit_end);
        orbit.reset_timer();

        ellipse.set_duration(duration);
        ellipse.set_tangent_start(enemy_orbit_zero_tangent);
        ellipse.set_tangent_end(enemy_orbit_zero_tangent);
        ellipse.set_mode(mode);
        ellipse.set_start(ellipse_start);
        ellipse.set_end(ellipse_end);
        ellipse.reset_timer();

        motion.set_motion_vector(motion.position_ref());
        motion.select_orbit();
        motion.select_elliptic();
        motion.update_position_from_state();
        combine_movements();
        break;
    }
    case 412: case 413: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 412 ? field_44 : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& heading = movements[slot].scalar_ac;
        auto& speed = movements[slot].scalar_d8;

        Vector2 end;
        float angle;
        if (position_ref().x < bounds_178.x - bounds_178.width / native_four) {
            angle = script_random.radians() / native_three;
        } else if (position_ref().x > bounds_178.width / native_four + bounds_178.x) {
            angle = normalize_angle(script_random.radians() / native_three + native_pi_56e0f0);
        } else if (position_ref().x < context->player()->position_ref().x) {
            angle = script_random.radians() / native_four;
            if (script_random.next_word() % 3 == 0)
                angle += native_pi_56e0f0;
        } else {
            angle = script_random.radians() / native_four;
            if (script_random.next_word() % 3 != 0)
                angle += native_pi_56e0f0;
        }

        if (position_ref().y < bounds_178.y - bounds_178.height / native_four)
            angle = scalar_math::absolute(angle);
        else if (position_ref().y > bounds_178.height / native_four + bounds_178.y)
            angle = -scalar_math::absolute(angle);
        if (scalar_math::absolute(native_pi_56e0f0 / native_two + angle) < 0.05f) {
            if (angle < native_negative_pi_56e0f8 / native_two)
                angle = native_negative_pi_56e0f8 / native_two - 0.05f;
            else
                angle = native_negative_pi_56e0f8 / native_two + 0.05f;
        } else if (static_cast<double>(scalar_math::absolute(angle - native_pi_56e0f0 / native_two)) < 0.05) {
            if (angle < native_pi_56e0f0 / native_two)
                angle = native_pi_56e0f0 / native_two - 0.05f;
            else
                angle = native_pi_56e0f0 / native_two + 0.05f;
        }

        const int mode = integer_argument(1);
        // The native random-heading case retains separate mode paths even
        // though both use the same heading and zero speed endpoint.
        if (mode != 7) {
            end.x = angle;
            end.y = 0.0f;
        } else {
            end.x = angle;
            end.y = 0.0f;
        }
        const Vector2 start(angle, float_argument(2));
        heading.set_duration(integer_argument(0));
        heading.set_mode(mode);
        heading.set_tangent_start(0.0f);
        heading.set_tangent_end(0.0f);
        heading.set_start(start.x);
        heading.set_end(end.x);
        heading.reset_timer();

        speed.set_duration(integer_argument(0));
        // The native second mode write still targets the heading curve.
        heading.set_mode(mode);
        speed.set_tangent_start(0.0f);
        speed.set_tangent_end(0.0f);
        speed.set_start(start.y);
        speed.set_end(end.y);
        speed.reset_timer();
        motion.select_linear();
        break;
    }
    case 414: {
        if (movements.size() <= 0u)
            movements.resize(1);
        auto& motion = movements[0].motion;
        const auto& position = context->enemy_controller()->selected(0)->position_ref();
        motion.set_position(position);
        break;
    }
    case 415: {
        if (movements.size() <= 1)
            movements.resize(2);
        auto& motion = movements[1].motion;
        const auto& position = context->enemy_controller()->selected(0)->position_ref();
        motion.set_position(position);
        break;
    }
    case 432: {
        if (movements.size() <= 0u)
            movements.resize(1);
        auto& motion = movements[0].motion;
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        const auto& position = controller->find(identifier)->position_ref();
        motion.set_position(position);
        break;
    }
    case 433: {
        if (movements.size() <= 1)
            movements.resize(2);
        auto& motion = movements[1].motion;
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        const auto& position = controller->find(identifier)->position_ref();
        motion.set_position(position);
        break;
    }
    case 504:
        flags.word_04 |= 2u;
        bounds_178.x = float_argument(0);
        bounds_178.y = float_argument(1);
        bounds_178.width = float_argument(2);
        bounds_178.height = float_argument(3);
        break;
    case 505:
        flags.word_04 &= ~2u;
        break;
    case 526:
        field_274 = float_argument(0);
        field_274 *= field_274;
        break;
    case 527: {
        const float numerator = float_argument(1);
        const auto value = integer_argument(2);
        const float fraction = numerator / static_cast<float>(health_ref().initial_health_value());
        const auto marker = integer_argument(0);
        const auto boss = field_270;
        current_front->set_boss_gauge(boss, marker, fraction, value);
        break;
    }
    case 624:
        update_callback = enemy_clear_callbacks[integer_argument(0)];
        field_2d8 = 0;
        break;
    case 631:
        update_callback = enemy_clear_callbacks[integer_argument(0)];
        field_2d8 = 1;
        break;
    case 625:
        field_2dc = enemy_callback_options[integer_argument(0)];
        break;
    case 626:
        field_2e4 = (enemy_callback_options + 1)[integer_argument(0)];
        break;
    case 629:
        (this->*enemy_clear_callbacks[integer_argument(0)])();
        break;
    case 500:
        bounds_5c.x = float_argument(0);
        bounds_5c.y = float_argument(1);
        if (field_284 == 0) {
            field_284 = 1;
            auto* record = context->player_record();
            const auto delta = field_284;
            record->add_field_dc(delta);
        }
        break;
    case 501:
        bounds_64.x = float_argument(0);
        bounds_64.y = float_argument(1);
        break;
    case 563:
        if (field_284 == 0) {
            field_284 = integer_argument(0);
            if (field_284 > 0) {
                auto* record = context->player_record();
                const auto delta = field_284;
                record->add_field_dc(delta);
            }
        } else if (field_284 == 1) {
            field_284 = integer_argument(0);
            auto* record = context->player_record();
            const auto delta = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(field_284) - 1u);
            record->add_field_dc(delta);
        }
        break;
    case 564:
        if (field_284 != 0 && field_280 == session.clamped_field_1fc()) {
            auto* record = context->player_record();
            const auto delta = field_284;
            record->add_field_e0(delta);
            field_284 = 0;
        }
        break;
    case 557:
        flags.fields_00.bit_12 = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 558:
        field_38 = float_argument(0);
        break;
    case 559:
        field_4c = float_argument(0);
        break;
    case 502: {
        const auto bits = static_cast<std::uint32_t>(integer_argument(0));
        flags.fields_00.bit_0 |= (bits & 1u) ? 1u : 0u;
        flags.fields_00.bit_1 |= (bits & 2u) ? 1u : 0u;
        flags.fields_00.bit_2 |= (bits & 4u) ? 1u : 0u;
        flags.fields_00.bit_3 |= (bits & 8u) ? 1u : 0u;
        flags.fields_00.bit_4 |= (bits & 0x10u) ? 1u : 0u;
        flags.fields_00.bit_5 |= (bits & 0x20u) ? 1u : 0u;
        flags.fields_00.bit_6 |= (bits & 0x40u) ? 1u : 0u;
        flags.fields_00.bit_7 |= (bits & 0x80u) ? 1u : 0u;
        flags.fields_00.bit_8 |= (bits & 0x100u) ? 1u : 0u;
        flags.fields_00.bit_9 |= (bits & 0x200u) ? 1u : 0u;
        flags.fields_00.bit_10 |= (bits & 0x400u) ? 1u : 0u;
        flags.fields_00.bit_11 |= (bits & 0x800u) ? 1u : 0u;
        flags.fields_00.bit_12 |= (bits & 0x1000u) ? 1u : 0u;
        flags.fields_00.bit_13 |= (bits & 0x2000u) ? 1u : 0u;
        if (flags.fields_00.bit_5) {
            for (auto& link : animations)
                link.clear_flag0_recursively();
        }
        break;
    }
    case 503: {
        const auto bits = static_cast<std::uint32_t>(integer_argument(0));
        flags.fields_00.bit_0 &= (bits & 1u) == 0 ? 1u : 0u;
        flags.fields_00.bit_1 &= (bits & 2u) == 0 ? 1u : 0u;
        flags.fields_00.bit_2 &= (bits & 4u) == 0 ? 1u : 0u;
        flags.fields_00.bit_3 &= (bits & 8u) == 0 ? 1u : 0u;
        flags.fields_00.bit_4 &= (bits & 0x10u) == 0 ? 1u : 0u;
        flags.fields_00.bit_5 &= (bits & 0x20u) == 0 ? 1u : 0u;
        flags.fields_00.bit_6 &= (bits & 0x40u) == 0 ? 1u : 0u;
        flags.fields_00.bit_7 &= (bits & 0x80u) == 0 ? 1u : 0u;
        flags.fields_00.bit_8 &= (bits & 0x100u) == 0 ? 1u : 0u;
        flags.fields_00.bit_9 &= (bits & 0x200u) == 0 ? 1u : 0u;
        flags.fields_00.bit_10 &= (bits & 0x400u) == 0 ? 1u : 0u;
        flags.fields_00.bit_11 &= (bits & 0x800u) == 0 ? 1u : 0u;
        flags.fields_00.bit_12 &= (bits & 0x1000u) == 0 ? 1u : 0u;
        flags.fields_00.bit_13 &= (bits & 0x2000u) == 0 ? 1u : 0u;
        if (!flags.fields_00.bit_5) {
            for (auto& link : animations)
                set_animation_handle_flag0_recursively(&link.handle);
        }
        break;
    }
    case 506:
        pattern.clear_counts();
        break;
    case 507: {
        const auto kind = static_cast<std::uint32_t>(integer_argument(0));
        pattern.set_count(kind, static_cast<std::uint32_t>(integer_argument(1)));
        break;
    }
    case 572:
        pattern.set_bomb_kind(integer_argument(0));
        break;
    case 567: {
        const auto kind = static_cast<std::uint32_t>(integer_argument(0));
        pattern.set_extra_count(kind, static_cast<std::uint32_t>(integer_argument(1)));
        break;
    }
    case 568:
        pattern.set_duration(static_cast<std::uint32_t>(integer_argument(0)));
        break;
    case 508: {
        auto& receiver = pattern;
        const float y = float_argument(1);
        const float x = float_argument(0);
        receiver.set_radii(x, y);
        break;
    }
    case 509:
        if (!session.field_70_is_two()) {
            auto& receiver = pattern;
            const bool bomb_mark = entity->bomb_drop_disabled();
            const auto& origin = position_ref();
            receiver.drop(origin, bomb_mark);
        }
        break;
    case 556: {
        auto& receiver = pattern;
        const bool bomb_mark = entity->bomb_drop_disabled();
        const auto& origin = position_ref();
        receiver.drop(origin, bomb_mark);
        break;
    }
    case 510: {
        const auto kind = integer_argument(0);
        pattern.set_base_kind(kind);
        break;
    }
    case 511: {
        const auto new_health = static_cast<std::uint32_t>(integer_argument(0));
        health = new_health;
        health.set_initial(health.get_health());
        health.set_phase(health.get_health());
        if ((flags.word_04 >> 7) & 1u)
            flags.word_04 |= 0x4000u;
        health.set_scaled_health(health.get_health());
        break;
    }
    case 566:
        health = integer_argument(0);
        health.set_scaled_health(health.get_health());
        break;
    case 512: {
        const auto index = integer_argument(0);
        auto* controller = context->enemy_controller();
        controller->set_field_84_bit_0(0);
        if (index < 0) {
            if ((flags.word_04 >> 7) & 1u) {
                controller = context->enemy_controller();
                const auto previous = field_270;
                controller->set_selected(static_cast<std::uint32_t>(previous), nullptr);
            }
            flags.word_04 &= ~0x80u;
        } else {
            flags.word_04 |= 0x80u;
            controller = context->enemy_controller();
            auto* enemy = entity;
            controller->set_selected(static_cast<std::uint32_t>(index), enemy);
            field_270 = index;
        }
        break;
    }
    case 515:
        timer_288 = integer_argument(0);
        break;
    case 535:
        timer_298 = integer_argument(0);
        break;
    case 525:
        context->enemy_controller()->clear();
        break;
    case 545: {
        auto* receiver = context->enemy_controller();
        const auto value = integer_argument(0);
        receiver->clear_matching(value);
        break;
    }
    case 565:
        context->enemy_controller()->clear_variant_565();
        break;
    case 573:
        context->enemy_controller()->clear_variant_573();
        break;
    // field_50 selects the operand, but out-of-range selectors use the
    // last operand. Each arm resolves its destination after reading the value.
    case 529:
        switch (field_50) {
        case 0: {
            const auto value = integer_argument(1);
            *integer_argument_destination(0) = value;
            break;
        }
        case 1: {
            const auto value = integer_argument(2);
            *integer_argument_destination(0) = value;
            break;
        }
        case 2: {
            const auto value = integer_argument(3);
            *integer_argument_destination(0) = value;
            break;
        }
        case 3: default: {
            const auto value = integer_argument(4);
            *integer_argument_destination(0) = value;
            break;
        }
        }
        break;
    case 530:
        switch (field_50) {
        case 0: {
            const auto value = float_argument(1);
            *float_argument_destination(0) = value;
            break;
        }
        case 1: {
            const auto value = float_argument(2);
            *float_argument_destination(0) = value;
            break;
        }
        case 2: {
            const auto value = float_argument(3);
            *float_argument_destination(0) = value;
            break;
        }
        case 3: default: {
            const auto value = float_argument(4);
            *float_argument_destination(0) = value;
            break;
        }
        }
        break;
    case 570:
        switch (field_50) {
        case 0: {
            const auto value = integer_argument(1);
            *integer_argument_destination(0) = value;
            break;
        }
        case 1: {
            const auto value = integer_argument(2);
            *integer_argument_destination(0) = value;
            break;
        }
        case 2: {
            const auto value = integer_argument(3);
            *integer_argument_destination(0) = value;
            break;
        }
        case 3: {
            const auto value = integer_argument(4);
            *integer_argument_destination(0) = value;
            break;
        }
        case 4: {
            const auto value = integer_argument(5);
            *integer_argument_destination(0) = value;
            break;
        }
        case 5: {
            const auto value = integer_argument(6);
            *integer_argument_destination(0) = value;
            break;
        }
        case 6: {
            const auto value = integer_argument(7);
            *integer_argument_destination(0) = value;
            break;
        }
        case 7: default: {
            const auto value = integer_argument(8);
            *integer_argument_destination(0) = value;
            break;
        }
        }
        break;
    case 571:
        switch (field_50) {
        case 0: {
            const auto value = float_argument(1);
            *float_argument_destination(0) = value;
            break;
        }
        case 1: {
            const auto value = float_argument(2);
            *float_argument_destination(0) = value;
            break;
        }
        case 2: {
            const auto value = float_argument(3);
            *float_argument_destination(0) = value;
            break;
        }
        case 3: {
            const auto value = float_argument(4);
            *float_argument_destination(0) = value;
            break;
        }
        case 4: {
            const auto value = float_argument(5);
            *float_argument_destination(0) = value;
            break;
        }
        case 5: {
            const auto value = float_argument(6);
            *float_argument_destination(0) = value;
            break;
        }
        case 6: {
            const auto value = float_argument(7);
            *float_argument_destination(0) = value;
            break;
        }
        case 7: default: {
            const auto value = float_argument(8);
            *float_argument_destination(0) = value;
            break;
        }
        }
        break;
    case 600: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        record->parameters = ShotParameters{};
        *metadata = ShotMetadata{};

        record->vector_34.x = 0.0f;
        record->vector_34.y = 0.0f;
        // The reset leaves vector_34.z at +0x3C untouched.
        record->vector_40.x = 0.0f;
        record->vector_40.y = 0.0f;
        record->vector_40.z = 0.0f;
        record->field_30 = 0;
        break;
    }
    case 614: {
        const auto destination_index = static_cast<std::uint32_t>(integer_argument(0));
        const auto source_index = static_cast<std::uint32_t>(integer_argument(1));
        if (static_cast<std::uint32_t>(std::distance(queued.begin(), queued.end())) < destination_index + 1u)
            queued.resize(destination_index + 1u);
        if (static_cast<std::uint32_t>(std::distance(queued.begin(), queued.end())) < source_index + 1u)
            queued.resize(source_index + 1u);

        auto cursor = queued.begin();
        std::advance(cursor, destination_index);
        const auto destination = cursor;
        cursor = queued.begin();
        std::advance(cursor, source_index);
        *destination = *cursor;
        break;
    }
    case 601: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        if (record->vector_40.z > 0.9f) {
            record->parameters.position = record->vector_40 + record->vector_34;
            record->parameters.position.z = 0.0f;
        } else {
            record->parameters.position = motion_110.position_ref() + record->vector_34;
        }

        // The third lookup observes any Context change made during firing.
        context->bullet_controller()->set_scalar_48(field_274);
        context->bullet_controller()->fire(record->parameters, record->owner);
        context->bullet_controller()->set_scalar_48(0.0f);
        break;
    }
    case 602: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.type = static_cast<std::uint32_t>(integer_argument(1));
        record->parameters.color = static_cast<std::uint32_t>(integer_argument(2));
        break;
    }
    case 603: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->vector_34.x = float_argument(1);
        record->vector_34.y = float_argument(2);
        break;
    }
    case 618: {
        const auto selector = integer_argument(0);
        const float direction = float_argument(1);
        const float length = float_argument(2);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        Vector3 offset;
        polar(offset, direction, length);
        record->vector_34.x = offset.x;
        record->vector_34.y = offset.y;
        break;
    }
    case 619: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->radial_spawn_offset = float_argument(1);
        break;
    }
    case 620: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->vector_40.x = float_argument(1);
        record->vector_40.y = float_argument(2);
        if (record->vector_40.x < native_speed_override_threshold)
            record->vector_40.z = 0.0f;
        else
            record->vector_40.z = native_one;
        break;
    }
    case 604: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.angle = normalize_angle(float_argument(1));
        record->parameters.angle_step = normalize_angle(float_argument(2));
        break;
    }
    case 605: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.speed = float_argument(1);
        record->parameters.speed_step = float_argument(2);
        break;
    }
    case 606: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.count = static_cast<std::int16_t>(integer_argument(1));
        record->parameters.rows = static_cast<std::int16_t>(integer_argument(2));
        break;
    }
    case 607: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->spread_pattern = static_cast<std::int16_t>(integer_argument(1));
        break;
    }
    case 608: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->sound = integer_argument(1);
        metadata->alternate_sound = integer_argument(2);
        break;
    }
    case 609: case 610: case 611: case 612: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        std::uint32_t operand = instruction.opcode == 611 || instruction.opcode == 612 ? 1u : 2u;
        const std::uint32_t command_index = instruction.opcode == 611 || instruction.opcode == 612
            ? record->field_30
            : static_cast<std::uint32_t>(integer_argument(1));
        if (metadata->commands.size() < command_index + 1u)
            metadata->commands.resize(command_index + 1u);

        // Each successful operand read is stored before the next can throw.
        metadata->commands[command_index].flags = static_cast<std::uint32_t>(integer_argument(operand++));
        metadata->commands[command_index].opcode = static_cast<std::uint32_t>(integer_argument(operand++));
        metadata->commands[command_index].operand_10 = integer_argument(operand++);
        metadata->commands[command_index].operand_14 = integer_argument(operand++);
        if (instruction.opcode == 610 || instruction.opcode == 612) {
            metadata->commands[command_index].operand_18 = integer_argument(operand++);
            metadata->commands[command_index].operand_1c = integer_argument(operand++);
        }
        metadata->commands[command_index].operand_00 = float_argument(static_cast<std::int32_t>(operand++));
        metadata->commands[command_index].operand_04 = float_argument(static_cast<std::int32_t>(operand++));
        if (instruction.opcode == 610 || instruction.opcode == 612) {
            metadata->commands[command_index].operand_08 = float_argument(static_cast<std::int32_t>(operand++));
            metadata->commands[command_index].operand_0c = float_argument(static_cast<std::int32_t>(operand++));
        }

        // The cursor is owned by the queued record, not its shared metadata.
        if (instruction.opcode == 611 || instruction.opcode == 612)
            ++record->field_30;
        else
            record->field_30 = command_index + 1u;
        break;
    }
    case 633: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        record->field_30 -= 1u;
        if (static_cast<std::int32_t>(record->field_30) < 0)
            record->field_30 = 0;
        break;
    }
    case 632: {
        const auto selector = integer_argument(0);
        const auto index = static_cast<std::uint32_t>(integer_argument(1));
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        if (metadata->commands.size() < index + 1u)
            metadata->commands.resize(index + 1u);
        metadata->commands[index].script = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[3]);
        break;
    }
    case 700: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        record->parameters.position.x = float_argument(1);
        record->parameters.position.y = float_argument(2);
        record->parameters.position.z = float_argument(3);
        metadata->field_14 = float_argument(4);
        break;
    }
    case 701: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->field_24 = static_cast<std::uint32_t>(integer_argument(1));
        metadata->field_28 = static_cast<std::uint32_t>(integer_argument(2));
        metadata->field_2c = static_cast<std::uint32_t>(integer_argument(3));
        metadata->field_30 = static_cast<std::uint32_t>(integer_argument(4));
        metadata->field_34 = static_cast<std::uint32_t>(integer_argument(5));
        break;
    }
    case 513:
        timer_a8 = 0;
        break;
    case 514: {
        const char* phase_name = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[4]);
        if (session.field_70_is_two() && ((flags.word_04 >> 7) & 1u)) {
            if (field_270 == 0) {
                if (session.clamped_field_1f4() == 7 &&
                    session.clamped_field_1fc() < 41) {
                    auto* receiver = entity;
                    const auto time = integer_argument(2);
                    const auto index = integer_argument(0);
                    receiver->configure_phase(static_cast<std::uint32_t>(index),
                                              0, time, enemy_midboss_death_script);
                } else {
                    auto* receiver = entity;
                    const auto time = integer_argument(2);
                    const auto index = integer_argument(0);
                    receiver->configure_phase(static_cast<std::uint32_t>(index),
                                              0, time, enemy_boss_death_script);
                }

                auto* receiver = entity;
                const auto timeout_index = integer_argument(0);
                receiver->configure_timeout(static_cast<std::uint32_t>(timeout_index),
                                            enemy_boss_timeout_script);
            } else {
                if (session.clamped_field_1f4() == 7 &&
                    session.clamped_field_1fc() < 41) {
                    auto* receiver = entity;
                    const auto time = integer_argument(2);
                    const auto index = integer_argument(0);
                    receiver->configure_phase(static_cast<std::uint32_t>(index),
                                              0, time, enemy_midboss_b_death_script);
                } else {
                    auto* receiver = entity;
                    const auto time = integer_argument(2);
                    const auto index = integer_argument(0);
                    receiver->configure_phase(static_cast<std::uint32_t>(index),
                                              0, time, enemy_boss_death_script);
                }

                auto* receiver = entity;
                const auto timeout_index = integer_argument(0);
                receiver->configure_timeout(static_cast<std::uint32_t>(timeout_index),
                                            enemy_boss_timeout_script);
            }
        } else {
            const auto life = integer_argument(1);
            auto* receiver = entity;
            const auto time = integer_argument(2);
            const auto index = integer_argument(0);
            receiver->configure_phase(static_cast<std::uint32_t>(index), life,
                                      time, phase_name);
        }
        break;
    }
    case 521: {
        const char* timeout_name = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[2]);
        auto* receiver = entity;
        const auto index = integer_argument(0);
        receiver->configure_timeout(static_cast<std::uint32_t>(index), timeout_name);
        break;
    }
    // The defeat script name starts at packet word one, after its length.
    case 550: {
        field_27c = entity->loader_value()->subroutine_index(reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[1]));
        break;
    }
    case 613:
        context->bullet_controller()->cancel_all(0);
        context->laser_controller()->cancel_all(1, 0);
        break;
    case 516: {
        const float x = position_ref().x;
        const auto id = integer_argument(0);
        process_sound.request_effect_at(id, x);
        break;
    }
    case 517: {
        const auto third = static_cast<std::uint32_t>(integer_argument(2));
        const auto second = static_cast<std::uint32_t>(integer_argument(1));
        const auto first = static_cast<std::uint32_t>(integer_argument(0));
        screen_factory_4250f0(1, first, second, third, 0, 0, 0);
        break;
    }
    case 518: {
        {
            const auto command = integer_argument(0);
            current_front->set_dialogue_command_4b9740(command);
        }
        auto* bullets = context->bullet_controller();
        bullets->cancel_all(0);
        auto* lasers = context->laser_controller();
        lasers->cancel_all(0, 0);
        context->enemy_controller()->clear();
        break;
    }
    case 519:
        if (current_front->has_dialogue() && !current_front->dialogue_ready())
            return -1;
        break;
    case 520:
        if (context->enemy_controller()->selected(0) ||
            context->enemy_controller()->selected(1) ||
            context->enemy_controller()->selected(2))
            return -1;
        break;
    case 552:
        flags.fields_04.spawn_mirrored = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 522: case 528: case 531: case 532: case 533: {
        char decoded[128]{};
        const auto* input = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[4]);
        std::uint8_t key = 0x77;
        std::uint8_t step = 7;
        for (std::int32_t i = 0; i < reinterpret_cast<const std::int32_t*>(&instruction + 1)[3]; ++i) {
            decoded[i] = static_cast<char>(*input ^ key);
            ++input;
            key = static_cast<std::uint8_t>(key + step);
            step += 0x10u;
        }

        auto index = static_cast<std::uint32_t>(integer_argument(0));
        switch (instruction.opcode) {
        case 531:
            index += static_cast<std::uint32_t>(session.mode());
            break;
        case 532:
            index = index + static_cast<std::uint32_t>(session.mode()) - 1u;
            break;
        case 533:
            index = index + static_cast<std::uint32_t>(session.mode()) - 2u;
            break;
        }

        // Operand reads can retarget Context, so keep the selected Card.
        auto* receiver = context->card();
        const auto arg_3 = integer_argument(2);
        const auto duration = integer_argument(1);
        receiver->start_spell(static_cast<std::int32_t>(index), decoded, duration, arg_3);
        health.set_scaled_enabled(1);
        health.set_scaled_health(health.get_health());
        timer_a8 = 0;
        break;
    }
    case 562:
        health.set_scaled_enabled(static_cast<std::uint32_t>(integer_argument(0)));
        break;
    case 523:
        context->card()->finish_spell();
        health.set_scaled_enabled(0);
        break;
    case 536:
        context->card()->request_flag_3();
        break;
    case 537:
        context->card()->request_flag_4();
        break;
    case 561: {
        auto* receiver = context->card();
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        receiver->set_flag_8(value);
        break;
    }
    case 538:
        flags.fields_04.bit_11 = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 702: {
        LaserType0Parameters laser;
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));

        laser.commands = metadata->commands;
        if (record->vector_40.z > 0.9f) {
            laser.position = record->vector_40 + record->vector_34;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->vector_34;
        }
        laser.type = record->parameters.type;
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.speed = record->parameters.speed;
        laser.initial_length = record->parameters.position.x;
        laser.length = record->parameters.position.y;
        laser.length_limit = record->parameters.position.z;
        laser.width = metadata->field_14;
        laser.flags = metadata->field_34;
        laser.flags |= 1u;
        laser.initial_sound = metadata->sound;
        laser.motion_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.view_index = static_cast<std::int32_t>(field_2e8);

        (void)context->laser_controller()->create_laser(0, &laser);
    }
        break;
    case 703: {
        LaserType1Parameters laser;
        // The native case leaves the optional factory result destination unset.
        std::int32_t* handle_destination = nullptr;
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));

        laser.commands = metadata->commands;
        if (record->vector_40.z > 0.9f) {
            laser.position = record->vector_40 + record->vector_34;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->vector_34;
        }
        laser.type = record->parameters.type;
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.growth_speed = record->parameters.speed;
        laser.length = record->parameters.position.x;
        laser.length_limit = record->parameters.position.y;
        laser.width = metadata->field_14;
        laser.delay = static_cast<std::int32_t>(metadata->field_24);
        laser.grow_time = static_cast<std::int32_t>(metadata->field_28);
        laser.sustain_time = static_cast<std::int32_t>(metadata->field_2c);
        laser.shrink_time = static_cast<std::int32_t>(metadata->field_30);
        laser.flags = metadata->field_34;
        laser.flags |= 2u;
        laser.sound = metadata->sound;
        laser.alternate_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        // Read the handle before loading the current LaserController.
        laser.handle = static_cast<std::uint32_t>(integer_argument(1));
        laser.view_index = static_cast<std::int32_t>(field_2e8);

        const auto created_handle = context->laser_controller()->create_laser(1, &laser);
        if (handle_destination)
            *handle_destination = created_handle;
    }
        break;
    case 713: {
        LaserType3Parameters laser;
        std::int32_t* handle_destination = nullptr;
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));

        laser.commands = metadata->commands;
        if (record->vector_40.z > 0.9f) {
            laser.position = record->vector_40 + record->vector_34;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->vector_34;
        }
        laser.field_2c = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.field_34 = metadata->field_24;
        laser.field_24 = metadata->field_14;
        laser.field_20 = record->parameters.position.z;
        laser.field_30 = metadata->radial_spawn_offset;
        laser.handle = static_cast<std::uint32_t>(integer_argument(1));
        laser.view_index = static_cast<std::int32_t>(field_2e8);

        const auto created_handle = context->laser_controller()->create_laser(3, &laser);
        if (handle_destination)
            *handle_destination = created_handle;
    }
        break;
    case 711: {
        LaserType2Parameters laser;
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));

        laser.commands = metadata->commands;
        if (record->vector_40.z > 0.9f) {
            laser.position = record->vector_40 + record->vector_34;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->vector_34;
        }
        laser.type = record->parameters.type;
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.speed = record->parameters.speed;
        laser.width = metadata->field_14;
        laser.count = metadata->field_24;
        laser.flags.word |= 1u;
        laser.sound = metadata->sound;
        laser.motion_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.view_index = static_cast<std::int32_t>(field_2e8);

        (void)context->laser_controller()->create_laser(2, &laser);
    }
        break;
    case 710: {
    erase_next_laser:
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        auto* laser = controller->find_laser(handle);
        if (laser != nullptr) {
            (void)laser->erase(0, 0);
            laser->set_handle(0);
            // Reload the controller and operand until the lookup misses.
            goto erase_next_laser;
        }
        break;
    }
    case 704: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        auto* laser = controller->find_laser(handle);
        Vector3 position;
        position.x = float_argument(1);
        position.y = float_argument(2);
        if (laser != nullptr) {
            position.z = 0.0f;
            laser->set_position(position);
        }
        break;
    }
    case 705: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        auto* laser = controller->find_laser(handle);
        Vector3 value;
        value.x = float_argument(1);
        value.y = float_argument(2);
        if (laser != nullptr) {
            value.z = 0.0f;
            laser->set_parameter_vector_704(value);
        }
        break;
    }
    case 706: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_field_7c(float_argument(1));
        break;
    }
    case 707: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_speed(float_argument(1));
        break;
    }
    case 708: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_angle(float_argument(1));
        break;
    }
    case 709: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_parameter_field_714(float_argument(1));
        break;
    }
    case 714: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle)) {
            // Capture the virtual call slot before reading operand 1.
            laser->set_parameter_flag(static_cast<std::uint32_t>(integer_argument(1)));
        }
        break;
    }
    case 615: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near(bullet_center, radius, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    case 712: {
        Vector3 dimensions;
        dimensions.x = float_argument(0);
        dimensions.y = float_argument(1);
        auto* animation = animations[0].handle.resolve();
        auto* bullets = context->bullet_controller();
        const float direction = animation->rotation_z_value();
        auto& center = position_ref();
        (void)bullets->cancel_in_rectangle(center, dimensions, direction, 1, 0);
        break;
    }
    case 616: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near(bullet_center, radius, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    case 627: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near_limited(bullet_center, radius, 0, 99999, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    case 628: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near_limited(bullet_center, radius, 0, 99999, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    // Native case 120 / opcode 575 captures Player zero before reading the
    // operand, then invokes the bit-10 setter on that saved receiver. The
    // setter consumes the complete 32-bit word.
    case 575: {
        Player* receiver = player(0);
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        receiver->set_entity_flag_10(value);
        break;
    }
    // Native case 74 / opcode 524 reads its operand before loading the
    // published GameController owner, then preserves the full signed value
    // in field_280 and clears field_284 after the GameInf setter returns.
    case 524: {
        const auto value = integer_argument(0);
        current_game_controller->set_field_34(static_cast<std::uint32_t>(value));
        field_280 = value;
        field_284 = 0;
        break;
    }
    case 534: {
        const auto value = integer_argument(0);
        current_front->set_field_180(value);
        break;
    }
    case 539:
        context->laser_controller()->reset_all_lasers();
        break;
    case 540: {
        flags.fields_04.bit_12 = static_cast<std::uint32_t>(integer_argument(0));
        field_54 = integer_argument(1);
        field_58 = field_28;
        flags.word_04 &= ~0x2000u;
        flags.word_00 &= ~1u;
        break;
    }
    case 553: {
        auto* owner = context->enemy_controller();
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        owner->set_field_88(value);
        break;
    }
    case 541:
        default_timer_clock.set(float_argument(0));
        break;
    case 617: {
        const float delta_x = context->player()->position_ref().x - float_argument(1);
        const float delta_y = context->player()->position_ref().y - float_argument(2);
        const float angle = scalar_math::arctangent(delta_y, delta_x);
        *float_argument_destination(0) = angle;
        break;
    }
    case 542: {
        const auto first = integer_argument(0);
        const auto second = integer_argument(1);
        const auto third = integer_argument(2);
        const auto fourth = integer_argument(3);
        auto* receiver = entity;
        receiver->subtract_time(session.mode() == 0 ? static_cast<float>(first)
            : session.mode() == 1 ? static_cast<float>(second)
            : session.mode() == 2 ? static_cast<float>(third)
            : static_cast<float>(fourth));
        break;
    }
    case 621:
        process_allocator->release_object(mesh);
        mesh = nullptr;
        mesh = process_allocator->allocate_object<EnemyMeshOwner>(
            enemy_boss_mesh_diagnostic);

        mesh->mesh = nullptr;
        mesh->radius = float_argument(0);
        mesh->current_radius = native_screen_top_16_56cd90;
        mesh->color = static_cast<std::uint32_t>(integer_argument(1));
        mesh->phase_x = 0.0f;
        mesh->phase_y = 0.0f;
        if (mesh->radius > native_zero_56e0e8) {
            mesh->mesh = process_allocator->allocate_object<RenderMesh>(
                enemy_render_mesh_diagnostic,
                17, 17, 0, static_cast<std::int32_t>(field_2e8));
        }
        break;
    case 622: {
        const auto identifier = integer_argument(0);
        process_stage_resource->select_record(identifier);
        break;
    }
    case 551: {
        PackedColor color;
        const auto first = integer_argument(0);
        const auto second = integer_argument(1);
        color = static_cast<std::uint32_t>(integer_argument(2));
        const float far_distance = float_argument(4);
        const float near_distance = float_argument(3);
        FogValue value(near_distance, far_distance,
            static_cast<float>(color.channels.blue), static_cast<float>(color.channels.green),
            static_cast<float>(color.channels.red), static_cast<float>(color.channels.alpha));
        process_stage_resource->set_fog(first, second, value);
        break;
    }
    case 543:
        flags.fields_04.bit_15 = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 544:
        field_30 = integer_argument(0);
        break;
    case 549: {
        auto* owner = context->enemy_controller();
        const auto identifier = static_cast<std::uint32_t>(integer_argument(1));
        const std::int32_t found = owner->has_identifier(identifier);
        *integer_argument_destination(0) = found;
        break;
    }
    case 801: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(2);
        auto* target = controller->find(static_cast<std::uint32_t>(identifier));
        const auto x = target->position_ref().x;
        *float_argument_destination(0) = x;
        const auto y = target->position_ref().y;
        *float_argument_destination(1) = y;
        break;
    }
    case 802: {
        const auto phase_index = static_cast<std::uint32_t>(integer_argument(0));
        for (std::int32_t slot = 0; slot < 3; ++slot) {
            auto* controller = context->enemy_controller();
            auto* target = controller->selected(static_cast<std::uint32_t>(slot));
            if (slot == field_270 || !target)
                continue;
            if (target->state_value().phases[phase_index].life >= 0) {
                if (static_cast<const char*>(target->state_value().phases[phase_index].script)) {
                    target->terminate_async();
                    target->reset();
                    target->select(target->state_value().phases[phase_index].script);
                }
            }
        }
        break;
    }
    case 800: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        auto* target = controller->find(static_cast<std::uint32_t>(identifier));
        const auto* script = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[2]);
        if (target) {
            target->terminate_async();
            target->reset();
            target->select(script);
        }
        break;
    }
    case 344: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(1);
        *integer_argument_destination(0) = controller->find(identifier) ? 1 : 0;
        break;
    }
    case 324: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(2);
        if (auto* enemy = controller->find(identifier)) {
            *float_argument_destination(0) = enemy->position_ref().x;
            *float_argument_destination(1) = enemy->position_ref().y;
        } else {
            *float_argument_destination(0) = position_ref().x;
            *float_argument_destination(1) = position_ref().y;
        }
        break;
    }
    case 554: {
        auto* owner = context->bullet_controller();
        const float y = float_argument(1);
        const float x = float_argument(0);
        owner->set_vector_4c(x, y);
        break;
    }
    case 340: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        if (auto* found = controller->find(identifier))
            set_enemy_state_flag_04_bit_9(found);
        break;
    }
    case 1001: {
        {
            auto* controller = stone_enemy_controller();
            const auto player_index = integer_argument(0);
            const auto raw_handle = identifier_value().value;
            const auto handle = static_cast<std::int32_t>(raw_handle);
            controller->add_record(handle, player_index);
        }
        flags.word_04 |= 0x40000000u;
        const auto selection = static_cast<std::uint32_t>(integer_argument(0));
        flags.word_08 = (selection & 3u) | (flags.word_08 & ~3u);
        break;
    }
    // Native opcode 1002 reads its operand before loading the current
    // Context's EnemyController, then stores the complete word at +0xE0.
    case 1002: {
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        context->enemy_controller()->field_e0 = value;
        break;
    }
    // Native opcode 1003 writes the full signed operand to EnemyState+0x278.
    case 1003: {
        field_278 = integer_argument(0);
        break;
    }
    case 574:
        if (((flags.word_08 >> 6) & 1u) == 0)
            entity->subtract_time(native_one);
        break;
    // Reserved 569 uses the same exit as an unassigned opcode.
    case 569:
    default:
        break;
    }
    return 0;
}

} // namespace th20
