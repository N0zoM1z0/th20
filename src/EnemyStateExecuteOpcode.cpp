// Reconstruction of the 41,967-byte EnemyState opcode interpreter.
// Case bodies are inline; their physical layout and frame are still nonexact.
#include "FloatConstants.hpp"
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
#include "LaserInfiniteInf.hpp"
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

extern const FVector enemy_position_zero_tangent;
extern const Vector2 enemy_orbit_zero_tangent;

namespace {
constexpr double missing_motion_endpoint = -999999.0;

using EnemyUpdateCallback = int (EnemyState::*)();
const EnemyUpdateCallback enemy_clear_callbacks[] = {
    nullptr,
    &EnemyState::clear_bullets_in_animation_rectangle,
    &EnemyState::clear_all_bullets_for_enemy_clear,
};
// Opcodes 625 and 626 index overlapping views of this native null-callback span.
const EnemyState::CollisionCallback enemy_callback_options[7]{};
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
static_assert(offsetof(EnemyQueuedRecord, command_cursor) == 0x30);
static_assert(offsetof(ShotParameters, speed_step) == 0x20);
static_assert(offsetof(ShotMetadata, alternate_sound) == 0x40);
#endif

void TH20_FASTCALL set_enemy_state_flag_04_bit_9(EnemyInf* enemy);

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
        flags.extra_state_word |= 4u;
        break;
    case 342:
        flags.extra_state_word &= ~4u;
        break;
    case 343:
        flags.extra_state_bits.follow_parent = static_cast<std::uint32_t>(integer_argument(0));
        break;
    // Native switch case 1 is the scalar field setter: opcode 302 consumes
    // integer argument zero and stores it in EnemyState::field_1c.
    case 302: {
        animation_file_index = integer_argument(0);
        break;
    }
    case 424:
        flags.state_bits.spawn_mirrored = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 623: {
        auto* owner = context->enemy_controller();
        const auto flags = static_cast<std::uint32_t>(integer_argument(0));
        owner->set_hud_disabled(flags);
        break;
    }
    case 546:
        animation_layer = integer_argument(0);
        break;
    case 547:
        damage_sound = integer_argument(0);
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
        defeat_effect_file = integer_argument(0);
        defeat_effect_script = integer_argument(1);
        break;
    case 555: {
        if (defeat_sound >= 0) {
            const float x = combined_motion.position_x();
            const auto sound = defeat_sound;
            process_sound.request_effect_at(sound, x);
        }

        if (defeat_effect_script >= 0) {
            const float distance = geometry::squared_distance_xy(damage_source, position_ref());
            float direction;
            if (constants::one_fifth *
                    constants::one_fifth > distance)
                direction = constants::negative_pi / constants::two;
            else
                direction = geometry::direction_xy(damage_source, position_ref());

            auto* owner = context->enemy_controller();
            const auto file_index = defeat_effect_file;
            auto* file = owner->animation_file(file_index);
            auto& position = position_ref();
            const auto script = defeat_effect_script;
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
        FVector position(x, y, 0.0f);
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
        const SprtID handle = file->spawn_flag2(nullptr, script, -1, nullptr);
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
        SprtID handle = file->spawn_flag2(nullptr, script, -1, nullptr);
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
        SprtID handle;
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
        const auto file_index = animation_file_index;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
        animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            main_animation_extent.x = animation->height();
            main_animation_extent.y = animation->width();
        }
        if (flags.script_bits.intangible)
            animations[index].handle.clear_flag0_recursively();
        if (index == 0) {
            flags.state_word |= 0x10u;
            base_animation_script = script;
            horizontal_direction = 0;
            main_animation_script = script;
            main_animation_file = animation_file_index;
        }
        break;
    }
    case 318: {
        {
            animations[0].handle.retire();
        }
        auto* owner = context->enemy_controller();
        const auto file_index = animation_file_index;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
        const auto script = base_animation_script;
        animations[0].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        horizontal_direction = 0;
        main_animation_script = base_animation_script;
        main_animation_file = animation_file_index;
        flags.state_word &= ~0x10u;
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
        const auto file_index = animation_file_index;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
        const auto script = static_cast<std::int32_t>(static_cast<std::uint32_t>(base_animation_script) + 5u);
        animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            main_animation_extent.x = animation->height();
            main_animation_extent.y = animation->width();
        }
        if (flags.script_bits.intangible)
            animations[index].handle.clear_flag0_recursively();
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
            const auto file_index = animation_file_index;
            auto* file = owner->animation_file(file_index);
            const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
            const auto script = static_cast<std::int32_t>(static_cast<std::uint32_t>(base_animation_script) +
                static_cast<std::uint32_t>(selector) + 5u);
            animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        } else {
            auto* owner = context->enemy_controller();
            const auto file_index = animation_file_index;
            auto* file = owner->animation_file(file_index);
            const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
            const auto script = base_animation_script;
            animations[index].handle = file->spawn_flag2(nullptr, script, layer, nullptr);
        }
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            main_animation_extent.x = animation->height();
            main_animation_extent.y = animation->width();
        }
        if (flags.script_bits.intangible)
            animations[index].handle.clear_flag0_recursively();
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
            (static_cast<void>(movements[0]),
                position_ref() += movements[index + 1].motion,
                static_cast<void>(position_ref()));
        }
        movements.resize(1);
        movements[0].motion.set_position(enemy_position_zero_tangent);
        movements[0].motion.set_motion_vector(enemy_position_zero_tangent);
        movements[0].motion.select_linear();
        break;
    }
    case 448:
        movement_slot = integer_argument(0);
        break;
    case 400: case 402: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 400 ? movement_slot : 1);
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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 416 ? movement_slot : 1);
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
            instruction.opcode == 401 || instruction.opcode == 436 ? movement_slot : 1);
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
        const FVector endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case 434: case 435: case 438: case 439: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == 434 || instruction.opcode == 438 ? movement_slot : 1);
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
        const FVector endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case 425: case 426: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 425 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& curve = movements[slot].position;
        const float x = float_argument(3);
        const float y = float_argument(4);
        FVector start_tangent, end_tangent;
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
        const FVector endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case 404: case 406: case 428: case 430: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == 404 || instruction.opcode == 428 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        float angle = float_argument(0);
        const float speed = float_argument(1);
        if (angle > missing_motion_endpoint) {
            if (is_spawn_mirrored() && (instruction.opcode == 404 || instruction.opcode == 406)) {
                angle = normalize_angle(-normalize_angle(angle - constants::pi / constants::two)
                    + constants::pi / constants::two);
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
            instruction.opcode == 405 || instruction.opcode == 429 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& heading = movements[slot].angle_interpolation;
        auto& speed = movements[slot].speed_interpolation;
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
                    ? normalize_angle(-normalize_angle(target_angle - constants::pi / constants::two)
                        + constants::pi / constants::two)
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
        if (scalar_math::absolute(start.x - target.x) >= constants::pi) {
            if (target.x > start.x)
                start.x = constants::pi * constants::two + start.x;
            else
                target.x = constants::pi * constants::two + target.x;
        }

        const int duration = integer_argument(0);
        heading.begin(duration, mode, start.x, target.x);
        speed.begin(duration, mode, start.y, target.y);
        motion.select_linear();
        break;
    }
    case 440: case 442: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 440 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        float angle = float_argument(0);
        if (is_spawn_mirrored()) {
            angle = normalize_angle(-normalize_angle(angle - constants::pi / constants::two)
                + constants::pi / constants::two);
        }
        motion.set_angle(angle);
        motion.select_linear();
        break;
    }
    case 441: case 443: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 441 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& heading = movements[slot].angle_interpolation;
        float angle = float_argument(2);
        if (integer_argument(0) <= 0) {
            heading.stop();
            break;
        }

        const int mode = integer_argument(1);
        if (mode != 7) {
            angle = angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == 441 || instruction.opcode == 443)
                    ? normalize_angle(-normalize_angle(angle - constants::pi / constants::two)
                        + constants::pi / constants::two)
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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 444 ? movement_slot : 1);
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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 445 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& speed = movements[slot].speed_interpolation;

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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 408 ? movement_slot : 1);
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
            motion.set_orbit_radius(radius);
        if (radial_speed > missing_motion_endpoint)
            motion.set_radial_speed(radial_speed);
        motion.select_orbit();
        motion.update_position_from_state();
        combine_movements();
        break;
    }
    case 409: case 411: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 409 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& speed = movements[slot].speed_interpolation;
        auto& orbit = movements[slot].orbit_interpolation;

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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 420 ? movement_slot : 1);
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
            motion.set_orbit_radius(radius);
        if (radial_speed > missing_motion_endpoint)
            motion.set_radial_speed(radial_speed);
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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 421 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& speed = movements[slot].speed_interpolation;
        auto& orbit = movements[slot].orbit_interpolation;
        auto& ellipse = movements[slot].ellipse_interpolation;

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
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == 412 ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        auto& heading = movements[slot].angle_interpolation;
        auto& speed = movements[slot].speed_interpolation;

        Vector2 end;
        float angle;
        if (position_ref().x < movement_limit.x - movement_limit.width / constants::four) {
            angle = script_random.radians() / constants::three;
        } else if (position_ref().x > movement_limit.width / constants::four + movement_limit.x) {
            angle = normalize_angle(script_random.radians() / constants::three + constants::pi);
        } else if (position_ref().x < context->player()->position_ref().x) {
            angle = script_random.radians() / constants::four;
            if (script_random.next_word() % 3 == 0)
                angle += constants::pi;
        } else {
            angle = script_random.radians() / constants::four;
            if (script_random.next_word() % 3 != 0)
                angle += constants::pi;
        }

        if (position_ref().y < movement_limit.y - movement_limit.height / constants::four)
            angle = scalar_math::absolute(angle);
        else if (position_ref().y > movement_limit.height / constants::four + movement_limit.y)
            angle = -scalar_math::absolute(angle);
        if (scalar_math::absolute(constants::pi / constants::two + angle) < 0.05f) {
            if (angle < constants::negative_pi / constants::two)
                angle = constants::negative_pi / constants::two - 0.05f;
            else
                angle = constants::negative_pi / constants::two + 0.05f;
        } else if (static_cast<double>(scalar_math::absolute(angle - constants::pi / constants::two)) < 0.05) {
            if (angle < constants::pi / constants::two)
                angle = constants::pi / constants::two - 0.05f;
            else
                angle = constants::pi / constants::two + 0.05f;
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
        flags.state_word |= 2u;
        movement_limit.x = float_argument(0);
        movement_limit.y = float_argument(1);
        movement_limit.width = float_argument(2);
        movement_limit.height = float_argument(3);
        break;
    case 505:
        flags.state_word &= ~2u;
        break;
    case 526:
        shot_safe_distance_squared = float_argument(0);
        shot_safe_distance_squared *= shot_safe_distance_squared;
        break;
    case 527: {
        const float numerator = float_argument(1);
        const auto value = integer_argument(2);
        const float fraction = numerator / static_cast<float>(health_ref().initial_health_value());
        const auto marker = integer_argument(0);
        const auto boss = boss_index;
        current_front->set_boss_gauge(boss, marker, fraction, value);
        break;
    }
    case 624:
        update_callback = enemy_clear_callbacks[integer_argument(0)];
        update_callback_mode = 0;
        break;
    case 631:
        update_callback = enemy_clear_callbacks[integer_argument(0)];
        update_callback_mode = 1;
        break;
    case 625:
        damage_callback = reinterpret_cast<EnemyState::DamageCallback>(enemy_callback_options[integer_argument(0)]);
        break;
    case 626:
        collision_callback = (enemy_callback_options + 1)[integer_argument(0)];
        break;
    case 629:
        (this->*enemy_clear_callbacks[integer_argument(0)])();
        break;
    case 500:
        hurtbox_size.x = float_argument(0);
        hurtbox_size.y = float_argument(1);
        if (section_credit == 0) {
            section_credit = 1;
            auto* record = context->player_record();
            const auto delta = section_credit;
            record->add_phase_bonus_declared(delta);
        }
        break;
    case 501:
        hitbox_size.x = float_argument(0);
        hitbox_size.y = float_argument(1);
        break;
    case 563:
        if (section_credit == 0) {
            section_credit = integer_argument(0);
            if (section_credit > 0) {
                auto* record = context->player_record();
                const auto delta = section_credit;
                record->add_phase_bonus_declared(delta);
            }
        } else if (section_credit == 1) {
            section_credit = integer_argument(0);
            auto* record = context->player_record();
            const auto delta = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(section_credit) - 1u);
            record->add_phase_bonus_declared(delta);
        }
        break;
    case 564:
        if (section_credit != 0 && section == session.clamped_chapter()) {
            auto* record = context->player_record();
            const auto delta = section_credit;
            record->add_phase_bonus_earned(delta);
            section_credit = 0;
        }
        break;
    case 557:
        flags.script_bits.rectangular_hitbox = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 558:
        collision_rotation = float_argument(0);
        break;
    case 559:
        bomb_damage_scale = float_argument(0);
        break;
    case 502: {
        const auto bits = static_cast<std::uint32_t>(integer_argument(0));
        flags.script_bits.hurtbox_disabled |= (bits & 1u) ? 1u : 0u;
        flags.script_bits.hitbox_disabled |= (bits & 2u) ? 1u : 0u;
        flags.script_bits.survives_offscreen_x |= (bits & 4u) ? 1u : 0u;
        flags.script_bits.survives_offscreen_y |= (bits & 8u) ? 1u : 0u;
        flags.script_bits.invincible |= (bits & 0x10u) ? 1u : 0u;
        flags.script_bits.intangible |= (bits & 0x20u) ? 1u : 0u;
        flags.script_bits.unread_script_flag |= (bits & 0x40u) ? 1u : 0u;
        flags.script_bits.immortal |= (bits & 0x80u) ? 1u : 0u;
        flags.script_bits.always_cleared |= (bits & 0x100u) ? 1u : 0u;
        flags.script_bits.grazeable |= (bits & 0x200u) ? 1u : 0u;
        flags.script_bits.clear_exempt |= (bits & 0x400u) ? 1u : 0u;
        flags.script_bits.bomb_defeats |= (bits & 0x800u) ? 1u : 0u;
        flags.script_bits.rectangular_hitbox |= (bits & 0x1000u) ? 1u : 0u;
        flags.script_bits.no_damage_flash |= (bits & 0x2000u) ? 1u : 0u;
        if (flags.script_bits.intangible) {
            for (auto& link : animations)
                link.handle.clear_flag0_recursively();
        }
        break;
    }
    case 503: {
        const auto bits = static_cast<std::uint32_t>(integer_argument(0));
        flags.script_bits.hurtbox_disabled &= (bits & 1u) == 0 ? 1u : 0u;
        flags.script_bits.hitbox_disabled &= (bits & 2u) == 0 ? 1u : 0u;
        flags.script_bits.survives_offscreen_x &= (bits & 4u) == 0 ? 1u : 0u;
        flags.script_bits.survives_offscreen_y &= (bits & 8u) == 0 ? 1u : 0u;
        flags.script_bits.invincible &= (bits & 0x10u) == 0 ? 1u : 0u;
        flags.script_bits.intangible &= (bits & 0x20u) == 0 ? 1u : 0u;
        flags.script_bits.unread_script_flag &= (bits & 0x40u) == 0 ? 1u : 0u;
        flags.script_bits.immortal &= (bits & 0x80u) == 0 ? 1u : 0u;
        flags.script_bits.always_cleared &= (bits & 0x100u) == 0 ? 1u : 0u;
        flags.script_bits.grazeable &= (bits & 0x200u) == 0 ? 1u : 0u;
        flags.script_bits.clear_exempt &= (bits & 0x400u) == 0 ? 1u : 0u;
        flags.script_bits.bomb_defeats &= (bits & 0x800u) == 0 ? 1u : 0u;
        flags.script_bits.rectangular_hitbox &= (bits & 0x1000u) == 0 ? 1u : 0u;
        flags.script_bits.no_damage_flash &= (bits & 0x2000u) == 0 ? 1u : 0u;
        if (!flags.script_bits.intangible) {
            for (auto& link : animations)
                link.handle.set_flag0_recursively();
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
        if (!session.is_spell_practice()) {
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
        if ((flags.state_word >> 7) & 1u)
            flags.state_word |= 0x4000u;
        health.set_scaled_health(health.get_health());
        break;
    }
    case 566:
        health = integer_argument(0);
        health.set_scaled_health(health.get_health());
        break;
    case 512: {
        const auto index = integer_argument(0);
        {
            auto* controller = context->enemy_controller();
            controller->set_hud_disabled(0);
        }
        if (index < 0) {
            if ((flags.state_word >> 7) & 1u) {
                auto* controller = context->enemy_controller();
                const auto previous = boss_index;
                controller->set_selected(static_cast<std::uint32_t>(previous), nullptr);
            }
            flags.state_word &= ~0x80u;
        } else {
            flags.state_word |= 0x80u;
            auto* controller = context->enemy_controller();
            auto* enemy = entity;
            controller->set_selected(static_cast<std::uint32_t>(index), enemy);
            boss_index = index;
        }
        break;
    }
    case 515:
        invulnerable_timer = integer_argument(0);
        break;
    case 535:
        hitbox_disabled_timer = integer_argument(0);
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
        context->enemy_controller()->clear_without_defeat_scripts();
        break;
    case 573:
        context->enemy_controller()->clear_non_stone();
        break;
    // difficulty selects the operand, but out-of-range selectors use the
    // last operand. Each arm resolves its destination after reading the value.
    case 529:
        switch (difficulty) {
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
        switch (difficulty) {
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
        switch (difficulty) {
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
        switch (difficulty) {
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

        record->offset.x = 0.0f;
        record->offset.y = 0.0f;
        // The reset leaves offset.z at +0x3C untouched.
        record->absolute_origin.x = 0.0f;
        record->absolute_origin.y = 0.0f;
        record->absolute_origin.z = 0.0f;
        record->command_cursor = 0;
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
        if (record->absolute_origin.z > 0.9f) {
            record->parameters.position = record->absolute_origin + record->offset;
            record->parameters.position.z = 0.0f;
        } else {
            record->parameters.position = combined_motion.position_ref() + record->offset;
        }

        // The third lookup observes any Context change made during firing.
        context->bullet_controller()->set_safe_distance_squared(shot_safe_distance_squared);
        context->bullet_controller()->fire(record->parameters, record->owner);
        context->bullet_controller()->set_safe_distance_squared(0.0f);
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
        record->offset.x = float_argument(1);
        record->offset.y = float_argument(2);
        break;
    }
    case 618: {
        const auto selector = integer_argument(0);
        const float direction = float_argument(1);
        const float length = float_argument(2);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        FVector offset;
        polar(offset, direction, length);
        record->offset.x = offset.x;
        record->offset.y = offset.y;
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
        record->absolute_origin.x = float_argument(1);
        record->absolute_origin.y = float_argument(2);
        if (record->absolute_origin.x < constants::negative_nine_hundred_ninety)
            record->absolute_origin.z = 0.0f;
        else
            record->absolute_origin.z = constants::one;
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
            ? record->command_cursor
            : static_cast<std::uint32_t>(integer_argument(1));
        if (metadata->commands.size() < command_index + 1u)
            metadata->commands.resize(command_index + 1u);

        // Each successful operand read is stored before the next can throw.
        metadata->commands[command_index].flags = static_cast<std::uint32_t>(integer_argument(operand++));
        metadata->commands[command_index].opcode = static_cast<std::uint32_t>(integer_argument(operand++));
        metadata->commands[command_index].int_a = integer_argument(operand++);
        metadata->commands[command_index].int_b = integer_argument(operand++);
        if (instruction.opcode == 610 || instruction.opcode == 612) {
            metadata->commands[command_index].int_c = integer_argument(operand++);
            metadata->commands[command_index].int_d = integer_argument(operand++);
        }
        metadata->commands[command_index].float_r = float_argument(static_cast<std::int32_t>(operand++));
        metadata->commands[command_index].float_s = float_argument(static_cast<std::int32_t>(operand++));
        if (instruction.opcode == 610 || instruction.opcode == 612) {
            metadata->commands[command_index].float_m = float_argument(static_cast<std::int32_t>(operand++));
            metadata->commands[command_index].float_n = float_argument(static_cast<std::int32_t>(operand++));
        }

        // The cursor is owned by the queued record, not its shared metadata.
        if (instruction.opcode == 611 || instruction.opcode == 612)
            ++record->command_cursor;
        else
            record->command_cursor = command_index + 1u;
        break;
    }
    case 633: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        record->command_cursor -= 1u;
        if (static_cast<std::int32_t>(record->command_cursor) < 0)
            record->command_cursor = 0;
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
        metadata->laser_width = float_argument(4);
        break;
    }
    case 701: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->laser_delay = static_cast<std::uint32_t>(integer_argument(1));
        metadata->laser_grow_time = static_cast<std::uint32_t>(integer_argument(2));
        metadata->laser_sustain_time = static_cast<std::uint32_t>(integer_argument(3));
        metadata->laser_shrink_time = static_cast<std::uint32_t>(integer_argument(4));
        metadata->laser_flags = static_cast<std::uint32_t>(integer_argument(5));
        break;
    }
    case 513:
        phase_timer = 0;
        break;
    case 514: {
        const char* phase_name = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[4]);
        if (session.is_spell_practice() && ((flags.state_word >> 7) & 1u)) {
            if (boss_index == 0) {
                if (session.clamped_stage() == 7 &&
                    session.clamped_chapter() < 41) {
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
                if (session.clamped_stage() == 7 &&
                    session.clamped_chapter() < 41) {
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
        defeat_subroutine = entity->loader_value()->subroutine_index(reinterpret_cast<const char*>(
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
        screen_factory(1, first, second, third, 0, 0, 0);
        break;
    }
    case 518: {
        {
            const auto command = integer_argument(0);
            current_front->set_dialogue_command(command);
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
        flags.state_bits.spawn_mirrored = static_cast<std::uint32_t>(integer_argument(0));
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

        // Operand reads can retarget Context, so keep the selected CardInf.
        auto* receiver = context->card();
        const auto arg_3 = integer_argument(2);
        const auto duration = integer_argument(1);
        receiver->Start(static_cast<std::int32_t>(index), decoded, duration, arg_3);
        health.set_scaled_enabled(1);
        health.set_scaled_health(health.get_health());
        phase_timer = 0;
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
        context->card()->freeze_bonus();
        break;
    case 537:
        context->card()->remove_spell_effect();
        break;
    case 561: {
        auto* receiver = context->card();
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        receiver->set_info_at_bottom(value);
        break;
    }
    case 538:
        flags.state_bits.untargetable = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 702: {
        LaserType0Parameters laser;
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));

        laser.commands = metadata->commands;
        if (record->absolute_origin.z > 0.9f) {
            laser.position = record->absolute_origin + record->offset;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->offset;
        }
        laser.type = record->parameters.type;
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.speed = record->parameters.speed;
        laser.initial_length = record->parameters.position.x;
        laser.length = record->parameters.position.y;
        laser.length_limit = record->parameters.position.z;
        laser.width = metadata->laser_width;
        laser.flags = metadata->laser_flags;
        laser.flags |= 1u;
        laser.initial_sound = metadata->sound;
        laser.motion_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.view_index = static_cast<std::int32_t>(view_index);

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
        if (record->absolute_origin.z > 0.9f) {
            laser.position = record->absolute_origin + record->offset;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->offset;
        }
        laser.type = record->parameters.type;
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.growth_speed = record->parameters.speed;
        laser.length = record->parameters.position.x;
        laser.length_limit = record->parameters.position.y;
        laser.width = metadata->laser_width;
        laser.delay = static_cast<std::int32_t>(metadata->laser_delay);
        laser.grow_time = static_cast<std::int32_t>(metadata->laser_grow_time);
        laser.sustain_time = static_cast<std::int32_t>(metadata->laser_sustain_time);
        laser.shrink_time = static_cast<std::int32_t>(metadata->laser_shrink_time);
        laser.flags = metadata->laser_flags;
        laser.flags |= 2u;
        laser.sound = metadata->sound;
        laser.alternate_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        // Read the handle before loading the current LaserInf.
        laser.handle = static_cast<std::uint32_t>(integer_argument(1));
        laser.view_index = static_cast<std::int32_t>(view_index);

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
        if (record->absolute_origin.z > 0.9f) {
            laser.position = record->absolute_origin + record->offset;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->offset;
        }
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.delay = metadata->laser_delay;
        laser.width = metadata->laser_width;
        laser.length = record->parameters.position.z;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.handle = static_cast<std::uint32_t>(integer_argument(1));
        laser.view_index = static_cast<std::int32_t>(view_index);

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
        if (record->absolute_origin.z > 0.9f) {
            laser.position = record->absolute_origin + record->offset;
            laser.position.z = 0.0f;
        } else {
            laser.position = position_ref() + record->offset;
        }
        laser.type = record->parameters.type;
        laser.color = record->parameters.color;
        laser.angle = normalize_angle(record->parameters.angle);
        laser.speed = record->parameters.speed;
        laser.width = metadata->laser_width;
        laser.count = metadata->laser_delay;
        laser.flags.word |= 1u;
        laser.sound = metadata->sound;
        laser.motion_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.view_index = static_cast<std::int32_t>(view_index);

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
        FVector position;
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
        FVector value;
        value.x = float_argument(1);
        value.y = float_argument(2);
        if (laser != nullptr) {
            value.z = 0.0f;
            static_cast<LaserInfiniteInf*>(laser)->set_velocity(value);
        }
        break;
    }
    case 706: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_speed(float_argument(1));
        break;
    }
    case 707: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_width(float_argument(1));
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
            static_cast<LaserInfiniteInf*>(laser)->set_angular_velocity(float_argument(1));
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
        FVector dimensions;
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
        receiver->set_respawn_cancels_bullets(value);
        break;
    }
    // Native case 74 / opcode 524 reads its operand before loading the
    // published GameInf owner, then preserves the full signed value
    // in section and clears section_credit after the GameInf setter returns.
    case 524: {
        const auto value = integer_argument(0);
        current_game_controller->set_chapter(static_cast<std::uint32_t>(value));
        section = value;
        section_credit = 0;
        break;
    }
    case 534: {
        const auto value = integer_argument(0);
        current_front->set_boss_icon_count(value);
        break;
    }
    case 539:
        context->laser_controller()->reset_all_lasers();
        break;
    case 540: {
        flags.state_bits.bomb_shield = static_cast<std::uint32_t>(integer_argument(0));
        bomb_animation_script = integer_argument(1);
        saved_animation_script = base_animation_script;
        flags.state_word &= ~0x2000u;
        flags.script_word &= ~1u;
        break;
    }
    case 553: {
        auto* owner = context->enemy_controller();
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        owner->set_spawn_limit(value);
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
        mesh->current_radius = constants::sixteen;
        mesh->color = static_cast<std::uint32_t>(integer_argument(1));
        mesh->phase_x = 0.0f;
        mesh->phase_y = 0.0f;
        if (mesh->radius > constants::zero) {
            mesh->mesh = process_allocator->allocate_object<RenderMeshInf>(
                enemy_render_mesh_diagnostic,
                17, 17, 0, static_cast<std::int32_t>(view_index));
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
        flags.state_bits.periodic_flash = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case 544:
        clear_group = integer_argument(0);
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
            if (slot == boss_index || !target)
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
        owner->set_reflection_bounds(x, y);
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
        flags.state_word |= 0x40000000u;
        flags.extra_state_bits.stone_player_index = static_cast<std::uint32_t>(integer_argument(0));
        break;
    }
    // Native opcode 1002 reads its operand before loading the current
    // Context's EnemyCtrlInf, then stores the complete word at +0xE0.
    case 1002: {
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        context->enemy_controller()->script_shared_word = value;
        break;
    }
    // Native opcode 1003 writes the full signed operand to EnemyState+0x278.
    case 1003: {
        defeat_reward = integer_argument(0);
        break;
    }
    case 574:
        if (((flags.extra_state_word >> 6) & 1u) == 0)
            entity->subtract_time(constants::one);
        break;
    // Reserved 569 uses the same exit as an unassigned opcode.
    case 569:
    default:
        break;
    }
    return 0;
}

} // namespace th20
