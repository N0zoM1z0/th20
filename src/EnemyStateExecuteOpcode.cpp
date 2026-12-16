// EnemyState ECL opcode interpreter.
#include "AnimationProtocol.hpp"
#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "EnemyState.hpp"
#include "ScreenInf.hpp"
#include "AnimationHandleEnableDrawing.hpp"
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
// The MSVC STL keeps these two forwarding calls inside rvalue get.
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
// Opcodes 625 and 626 index overlapping ranges of this null-callback table.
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

void TH20_FASTCALL mark_enemy_for_release(EnemyInf* enemy);

int EnemyState::execute_opcode() {
    // EclRuntime::tick only calls this with a live current runtime. The
    // instruction is read in place; it is not copied.
    const auto& instruction = *entity->current_instruction();
    std::int32_t first_operand;
    switch (instruction.opcode) {
    // The selected slot suppresses the otherwise shared spawn path.
    case ecl_opcode::spawn_enemy_relative_unless_boss: case ecl_opcode::spawn_enemy_absolute_unless_boss: case ecl_opcode::spawn_enemy_relative_mirrored_unless_boss: case ecl_opcode::spawn_enemy_absolute_mirrored_unless_boss: {
        auto* controller = context->enemy_controller();
        if (controller->selected(0))
            break;
        [[fallthrough]];
    }
    case ecl_opcode::spawn_enemy_relative: case ecl_opcode::spawn_enemy_absolute: case ecl_opcode::spawn_enemy_relative_mirrored: case ecl_opcode::spawn_enemy_absolute_mirrored: case ecl_opcode::spawn_enemy_relative_alias:
        spawn_from_opcode();
        break;
    case ecl_opcode::enable_child_parent_link:
        flags.extra_state_word |= enemy_extra_flag::link_spawned_children;
        break;
    case ecl_opcode::disable_child_parent_link:
        flags.extra_state_word &= ~enemy_extra_flag::link_spawned_children;
        break;
    case ecl_opcode::set_follow_parent:
        flags.extra_state_bits.follow_parent = static_cast<std::uint32_t>(integer_argument(0));
        break;
    // Opcode 302 stores integer argument zero as the ANM file index.
    case ecl_opcode::set_animation_file: {
        animation_file_index = integer_argument(0);
        break;
    }
    case ecl_opcode::set_movement_mirrored:
        flags.state_bits.spawn_mirrored = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case ecl_opcode::set_enemy_hud_disabled: {
        auto* owner = context->enemy_controller();
        const auto flags = static_cast<std::uint32_t>(integer_argument(0));
        owner->set_hud_disabled(flags);
        break;
    }
    case ecl_opcode::set_enemy_animation_layer:
        animation_layer = integer_argument(0);
        break;
    case ecl_opcode::set_damage_sound:
        damage_sound = integer_argument(0);
        break;
    case ecl_opcode::add_score_with_popup: {
        first_operand = integer_argument(0);
        session.add_score(static_cast<std::uint32_t>(first_operand));
        auto* queue = context->item_reward_popup_queue();
        auto& position = position_ref();
        queue->enqueue(&position, first_operand, 0xffffffffu);
        break;
    }
    // Opcode 303 creates an animation link.
    case ecl_opcode::create_animation:
        spawn_animation();
        break;
    case ecl_opcode::set_animation_offset: {
        first_operand = integer_argument(0);
        animations[first_operand].offset.x = float_argument(1);
        animations[first_operand].offset.y = float_argument(2);
        animations[first_operand].offset.z = 0.0f;
        break;
    }
    // The animation-setter family all goes through
    // EnemyState::change_animation (0x00496B90).
    case ecl_opcode::set_animation_rotation: case ecl_opcode::set_animation_color: case ecl_opcode::interpolate_animation_color: case ecl_opcode::set_animation_alpha: case ecl_opcode::interpolate_animation_alpha: case ecl_opcode::set_animation_scale: case ecl_opcode::interpolate_animation_scale:
    case ecl_opcode::set_animation_secondary_alpha: case ecl_opcode::interpolate_animation_secondary_alpha: case ecl_opcode::interpolate_animation_position: case ecl_opcode::set_animation_secondary_scale: case ecl_opcode::set_animation_draw_layer: case ecl_opcode::set_animation_blend_mode:
        change_animation();
        break;
    // Defeat may request a same-tick script exit instead of advancing.
    case ecl_opcode::defeat_enemy:
        if (entity->defeat())
            return 1;
        break;
    case ecl_opcode::set_defeat_effect:
        defeat_effect_file = integer_argument(0);
        defeat_effect_script = integer_argument(1);
        break;
    case ecl_opcode::play_defeat_effect: {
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
    case ecl_opcode::set_animation_parent: {
        const auto parent = integer_argument(1);
        animations[integer_argument(0)].parent = parent;
        break;
    }
    case ecl_opcode::show_stage_title:
        current_front->show_stage_title();
        break;
    case ecl_opcode::spawn_effect_at_offset: {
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
            const auto handle = file->spawn_front_at(
                nullptr, script, position, rotation, -1, nullptr).value;
            effects->publish_handle(handle);
        }
        break;
    }
    case ecl_opcode::spawn_front_effect_at_enemy: {
        auto* effects = context->effect_info();
        auto* controller = context->enemy_controller();
        const auto file_index = integer_argument(0);
        auto* file = controller->animation_file(file_index);
        auto& position = position_ref();
        const auto script = integer_argument(1);
        const auto handle = file->spawn_front_at(
            nullptr, script, position, 0.0f, -1, nullptr).value;
        effects->publish_handle(handle);
        break;
    }
    case ecl_opcode::spawn_effect_at_enemy: {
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
    case ecl_opcode::spawn_front_effect: {
        const auto file_index = integer_argument(0);
        auto* controller = context->enemy_controller();
        auto* file = controller->animation_file(file_index);
        const auto script = integer_argument(1);
        const SprtID handle = file->spawn_front(nullptr, script, -1, nullptr);
        {
            context->effect_info()->publish_handle(handle.value);
        }
        break;
    }
    case ecl_opcode::spawn_front_effect_prerun: {
        const auto file_index = integer_argument(0);
        auto* controller = context->enemy_controller();
        auto* file = controller->animation_file(file_index);
        const auto script = integer_argument(1);
        SprtID handle = file->spawn_front(nullptr, script, -1, nullptr);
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
    case ecl_opcode::spawn_front_effect_at_enemy_rotated: {
        SprtID handle;
        {
            auto* controller = context->enemy_controller();
            const auto file_index = integer_argument(0);
            auto* file = controller->animation_file(file_index);
            auto& position = position_ref();
            const auto script = integer_argument(1);
            handle = file->spawn_front_at(nullptr, script, position, 0.0f, -1, nullptr);
        }
        if (auto* animation = handle.resolve()) {
            animation->set_position(position_ref());
            animation->set_rotation(float_argument(2));
        }
        context->effect_info()->publish_handle(handle.value);
        break;
    }
    case ecl_opcode::spawn_builtin_effect: {
        auto* effects = context->effect_info();
        auto& position = position_ref();
        const auto kind = integer_argument(0);
        effects->spawn_effect_at_position(kind, position, nullptr);
        break;
    }
    case ecl_opcode::set_directional_animation: {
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
        animations[index].handle = file->spawn_front(nullptr, script, layer, nullptr);
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            main_animation_extent.x = animation->height();
            main_animation_extent.y = animation->width();
        }
        if (flags.script_bits.intangible)
            animations[index].handle.disable_drawing_recursively();
        if (index == 0) {
            flags.state_word |= enemy_state_flag::directional_animation;
            base_animation_script = script;
            horizontal_direction = 0;
            main_animation_script = script;
            main_animation_file = animation_file_index;
        }
        break;
    }
    case ecl_opcode::reset_directional_animation: {
        {
            animations[0].handle.retire();
        }
        auto* owner = context->enemy_controller();
        const auto file_index = animation_file_index;
        auto* file = owner->animation_file(file_index);
        const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
        const auto script = base_animation_script;
        animations[0].handle = file->spawn_front(nullptr, script, layer, nullptr);
        horizontal_direction = 0;
        main_animation_script = base_animation_script;
        main_animation_file = animation_file_index;
        flags.state_word &= ~enemy_state_flag::directional_animation;
        break;
    }
    case ecl_opcode::set_animation_base_variant_default: {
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
        animations[index].handle = file->spawn_front(nullptr, script, layer, nullptr);
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            main_animation_extent.x = animation->height();
            main_animation_extent.y = animation->width();
        }
        if (flags.script_bits.intangible)
            animations[index].handle.disable_drawing_recursively();
        break;
    }
    case ecl_opcode::set_animation_base_variant: {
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
            animations[index].handle = file->spawn_front(nullptr, script, layer, nullptr);
        } else {
            auto* owner = context->enemy_controller();
            const auto file_index = animation_file_index;
            auto* file = owner->animation_file(file_index);
            const auto layer = static_cast<std::int32_t>(static_cast<std::uint32_t>(animation_layer) + 7u);
            const auto script = base_animation_script;
            animations[index].handle = file->spawn_front(nullptr, script, layer, nullptr);
        }
        auto* animation = animations[index].handle.resolve();
        if (index == 0) {
            main_animation_extent.x = animation->height();
            main_animation_extent.y = animation->width();
        }
        if (flags.script_bits.intangible)
            animations[index].handle.disable_drawing_recursively();
        break;
    }
    case ecl_opcode::interrupt_animation: {
        const std::int32_t index = integer_argument(0);
        animations[index].handle.interrupt(static_cast<std::int16_t>(integer_argument(1)));
        break;
    }
    case ecl_opcode::merge_movement_slots: {
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(movements.size()) - 1; ++index) {
            // The loop evaluates the slot-zero access and re-reads the
            // position after adding each later movement.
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
    case ecl_opcode::select_movement_slot:
        movement_slot = integer_argument(0);
        break;
    case ecl_opcode::set_position: case ecl_opcode::set_position_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::set_position ? movement_slot : 1);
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
    case ecl_opcode::add_position: case ecl_opcode::add_position_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::add_position ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        motion.position_ref().x += float_argument(0);
        motion.position_ref().y += float_argument(1);
        motion.position_ref().z += float_argument(2);
        combine_movements();
        break;
    }
    case ecl_opcode::interpolate_position: case ecl_opcode::interpolate_position_secondary: case ecl_opcode::interpolate_position_relative: case ecl_opcode::interpolate_position_relative_secondary: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == ecl_opcode::interpolate_position || instruction.opcode == ecl_opcode::interpolate_position_relative ? movement_slot : 1);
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

        if (instruction.opcode == ecl_opcode::interpolate_position_relative || instruction.opcode == ecl_opcode::interpolate_position_relative_secondary) {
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
    case ecl_opcode::interpolate_position_per_axis: case ecl_opcode::interpolate_position_per_axis_secondary: case ecl_opcode::interpolate_position_relative_per_axis: case ecl_opcode::interpolate_position_relative_per_axis_secondary: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == ecl_opcode::interpolate_position_per_axis || instruction.opcode == ecl_opcode::interpolate_position_relative_per_axis ? movement_slot : 1);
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

        if (instruction.opcode == ecl_opcode::interpolate_position_relative_per_axis || instruction.opcode == ecl_opcode::interpolate_position_relative_per_axis_secondary) {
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
    case ecl_opcode::interpolate_position_bezier: case ecl_opcode::interpolate_position_bezier_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::interpolate_position_bezier ? movement_slot : 1);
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
        curve.set_mode(easing_mode::hermite);
        curve.set_start(motion.position_ref());
        const FVector endpoint(
            x > missing_motion_endpoint ? x : motion.position_x(),
            y > missing_motion_endpoint ? y : motion.position_y(), 0.0f);
        curve.set_end(endpoint);
        curve.reset_timer();
        motion.select_linear();
        break;
    }
    case ecl_opcode::set_velocity: case ecl_opcode::set_velocity_secondary: case ecl_opcode::set_velocity_unmirrored: case ecl_opcode::set_velocity_unmirrored_secondary: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == ecl_opcode::set_velocity || instruction.opcode == ecl_opcode::set_velocity_unmirrored ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        float angle = float_argument(0);
        const float speed = float_argument(1);
        if (angle > missing_motion_endpoint) {
            if (is_spawn_mirrored() && (instruction.opcode == ecl_opcode::set_velocity || instruction.opcode == ecl_opcode::set_velocity_secondary)) {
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
    case ecl_opcode::interpolate_velocity: case ecl_opcode::interpolate_velocity_secondary: case ecl_opcode::interpolate_velocity_unmirrored: case ecl_opcode::interpolate_velocity_unmirrored_secondary: {
        const auto slot = static_cast<std::uint32_t>(
            instruction.opcode == ecl_opcode::interpolate_velocity || instruction.opcode == ecl_opcode::interpolate_velocity_unmirrored ? movement_slot : 1);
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
        if (mode != easing_mode::constant_velocity) {
            target.x = target_angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == ecl_opcode::interpolate_velocity || instruction.opcode == ecl_opcode::interpolate_velocity_secondary)
                    ? normalize_angle(-normalize_angle(target_angle - constants::pi / constants::two)
                        + constants::pi / constants::two)
                    : target_angle)
                : static_cast<float>(motion.angle_ref());
            target.y = target_speed > missing_motion_endpoint ? target_speed : motion.speed();
        } else {
            target.x = target_angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == ecl_opcode::interpolate_velocity || instruction.opcode == ecl_opcode::interpolate_velocity_secondary)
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
    case ecl_opcode::set_angle: case ecl_opcode::set_angle_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::set_angle ? movement_slot : 1);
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
    case ecl_opcode::interpolate_angle: case ecl_opcode::interpolate_angle_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::interpolate_angle ? movement_slot : 1);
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
        if (mode != easing_mode::constant_velocity) {
            angle = angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == ecl_opcode::interpolate_angle || instruction.opcode == ecl_opcode::interpolate_angle_secondary)
                    ? normalize_angle(-normalize_angle(angle - constants::pi / constants::two)
                        + constants::pi / constants::two)
                    : angle)
                : static_cast<float>(motion.angle_ref());
        } else {
            angle = angle > missing_motion_endpoint
                ? (is_spawn_mirrored() && (instruction.opcode == ecl_opcode::interpolate_angle || instruction.opcode == ecl_opcode::interpolate_angle_secondary)
                    ? -angle : angle)
                : 0.0f;
        }
        const float start = static_cast<float>(motion.angle_ref());
        angle = angle_difference(angle, start) + start;
        heading.begin(integer_argument(0), mode, start, angle);
        motion.select_linear();
        break;
    }
    case ecl_opcode::set_speed: case ecl_opcode::set_speed_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::set_speed ? movement_slot : 1);
        if (slot >= movements.size())
            movements.resize(slot + 1);
        auto& motion = movements[slot].motion;
        const float speed = float_argument(0);
        if (speed > missing_motion_endpoint)
            motion.set_speed(speed);
        motion.select_linear();
        break;
    }
    case ecl_opcode::interpolate_speed: case ecl_opcode::interpolate_speed_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::interpolate_speed ? movement_slot : 1);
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
        if (mode != easing_mode::constant_velocity)
            target = target > missing_motion_endpoint ? target : motion.speed();
        else
            target = target > missing_motion_endpoint ? target : 0.0f;
        speed.begin(integer_argument(0), mode, start, target);
        motion.select_linear();
        break;
    }
    case ecl_opcode::set_orbit: case ecl_opcode::set_orbit_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::set_orbit ? movement_slot : 1);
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
    case ecl_opcode::interpolate_orbit: case ecl_opcode::interpolate_orbit_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::interpolate_orbit ? movement_slot : 1);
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
    case ecl_opcode::set_orbit_center: case ecl_opcode::set_orbit_center_secondary: {
        const auto slot = instruction.opcode == ecl_opcode::set_orbit_center ? 0u : 1u;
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
    case ecl_opcode::set_ellipse: case ecl_opcode::set_ellipse_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::set_ellipse ? movement_slot : 1);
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
    case ecl_opcode::interpolate_ellipse: case ecl_opcode::interpolate_ellipse_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::interpolate_ellipse ? movement_slot : 1);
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
    case ecl_opcode::move_random: case ecl_opcode::move_random_secondary: {
        const auto slot = static_cast<std::uint32_t>(instruction.opcode == ecl_opcode::move_random ? movement_slot : 1);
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
        // Both mode paths set the same heading and zero speed endpoint.
        if (mode != easing_mode::constant_velocity) {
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
        // The second mode write also targets the heading curve.
        heading.set_mode(mode);
        speed.set_tangent_start(0.0f);
        speed.set_tangent_end(0.0f);
        speed.set_start(start.y);
        speed.set_end(end.y);
        speed.reset_timer();
        motion.select_linear();
        break;
    }
    case ecl_opcode::move_to_boss: {
        if (movements.size() <= 0u)
            movements.resize(1);
        auto& motion = movements[0].motion;
        const auto& position = context->enemy_controller()->selected(0)->position_ref();
        motion.set_position(position);
        break;
    }
    case ecl_opcode::move_to_boss_secondary: {
        if (movements.size() <= 1)
            movements.resize(2);
        auto& motion = movements[1].motion;
        const auto& position = context->enemy_controller()->selected(0)->position_ref();
        motion.set_position(position);
        break;
    }
    case ecl_opcode::move_to_enemy: {
        if (movements.size() <= 0u)
            movements.resize(1);
        auto& motion = movements[0].motion;
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        const auto& position = controller->find(identifier)->position_ref();
        motion.set_position(position);
        break;
    }
    case ecl_opcode::move_to_enemy_secondary: {
        if (movements.size() <= 1)
            movements.resize(2);
        auto& motion = movements[1].motion;
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        const auto& position = controller->find(identifier)->position_ref();
        motion.set_position(position);
        break;
    }
    case ecl_opcode::set_movement_limit:
        flags.state_word |= enemy_state_flag::movement_limited;
        movement_limit.x = float_argument(0);
        movement_limit.y = float_argument(1);
        movement_limit.width = float_argument(2);
        movement_limit.height = float_argument(3);
        break;
    case ecl_opcode::clear_movement_limit:
        flags.state_word &= ~enemy_state_flag::movement_limited;
        break;
    case ecl_opcode::set_shot_safe_distance:
        shot_safe_distance_squared = float_argument(0);
        shot_safe_distance_squared *= shot_safe_distance_squared;
        break;
    case ecl_opcode::set_boss_gauge_marker: {
        const float numerator = float_argument(1);
        const auto value = integer_argument(2);
        const float fraction = numerator / static_cast<float>(health_ref().initial_health_value());
        const auto marker = integer_argument(0);
        const auto boss = boss_index;
        current_front->set_boss_gauge(boss, marker, fraction, value);
        break;
    }
    case ecl_opcode::set_update_callback:
        update_callback = enemy_clear_callbacks[integer_argument(0)];
        update_callback_mode = 0;
        break;
    case ecl_opcode::set_update_callback_mode_one:
        update_callback = enemy_clear_callbacks[integer_argument(0)];
        update_callback_mode = 1;
        break;
    case ecl_opcode::set_damage_callback:
        damage_callback = reinterpret_cast<EnemyState::DamageCallback>(enemy_callback_options[integer_argument(0)]);
        break;
    case ecl_opcode::set_collision_callback:
        collision_callback = (enemy_callback_options + 1)[integer_argument(0)];
        break;
    case ecl_opcode::run_clear_callback:
        (this->*enemy_clear_callbacks[integer_argument(0)])();
        break;
    case ecl_opcode::set_hurtbox_size:
        hurtbox_size.x = float_argument(0);
        hurtbox_size.y = float_argument(1);
        if (section_credit == 0) {
            section_credit = 1;
            auto* record = context->player_record();
            const auto delta = section_credit;
            record->add_phase_bonus_declared(delta);
        }
        break;
    case ecl_opcode::set_hitbox_size:
        hitbox_size.x = float_argument(0);
        hitbox_size.y = float_argument(1);
        break;
    case ecl_opcode::set_phase_bonus_credit:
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
    case ecl_opcode::award_phase_bonus:
        if (section_credit != 0 && section == session.clamped_chapter()) {
            auto* record = context->player_record();
            const auto delta = section_credit;
            record->add_phase_bonus_earned(delta);
            section_credit = 0;
        }
        break;
    case ecl_opcode::set_rectangular_hitbox:
        flags.script_bits.rectangular_hitbox = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case ecl_opcode::set_collision_rotation:
        collision_rotation = float_argument(0);
        break;
    case ecl_opcode::set_bomb_damage_scale:
        bomb_damage_scale = float_argument(0);
        break;
    case ecl_opcode::set_enemy_flags: {
        const auto bits = static_cast<std::uint32_t>(integer_argument(0));
        flags.script_bits.hurtbox_disabled |= (bits & enemy_script_flag::hurtbox_disabled) ? 1u : 0u;
        flags.script_bits.hitbox_disabled |= (bits & enemy_script_flag::hitbox_disabled) ? 1u : 0u;
        flags.script_bits.survives_offscreen_x |= (bits & enemy_script_flag::survives_offscreen_x) ? 1u : 0u;
        flags.script_bits.survives_offscreen_y |= (bits & enemy_script_flag::survives_offscreen_y) ? 1u : 0u;
        flags.script_bits.invincible |= (bits & enemy_script_flag::invincible) ? 1u : 0u;
        flags.script_bits.intangible |= (bits & enemy_script_flag::intangible) ? 1u : 0u;
        flags.script_bits.unread_script_flag |= (bits & enemy_script_flag::sets_unread_script_flag) ? 1u : 0u;
        flags.script_bits.immortal |= (bits & enemy_script_flag::immortal) ? 1u : 0u;
        flags.script_bits.always_cleared |= (bits & enemy_script_flag::always_cleared) ? 1u : 0u;
        flags.script_bits.grazeable |= (bits & enemy_script_flag::grazeable) ? 1u : 0u;
        flags.script_bits.clear_exempt |= (bits & enemy_script_flag::clear_exempt) ? 1u : 0u;
        flags.script_bits.bomb_defeats |= (bits & enemy_script_flag::bomb_defeats) ? 1u : 0u;
        flags.script_bits.rectangular_hitbox |= (bits & enemy_script_flag::rectangular_hitbox) ? 1u : 0u;
        flags.script_bits.no_damage_flash |= (bits & enemy_script_flag::no_damage_flash) ? 1u : 0u;
        if (flags.script_bits.intangible) {
            for (auto& link : animations)
                link.handle.disable_drawing_recursively();
        }
        break;
    }
    case ecl_opcode::clear_enemy_flags: {
        const auto bits = static_cast<std::uint32_t>(integer_argument(0));
        flags.script_bits.hurtbox_disabled &= (bits & enemy_script_flag::hurtbox_disabled) == 0 ? 1u : 0u;
        flags.script_bits.hitbox_disabled &= (bits & enemy_script_flag::hitbox_disabled) == 0 ? 1u : 0u;
        flags.script_bits.survives_offscreen_x &= (bits & enemy_script_flag::survives_offscreen_x) == 0 ? 1u : 0u;
        flags.script_bits.survives_offscreen_y &= (bits & enemy_script_flag::survives_offscreen_y) == 0 ? 1u : 0u;
        flags.script_bits.invincible &= (bits & enemy_script_flag::invincible) == 0 ? 1u : 0u;
        flags.script_bits.intangible &= (bits & enemy_script_flag::intangible) == 0 ? 1u : 0u;
        flags.script_bits.unread_script_flag &= (bits & enemy_script_flag::sets_unread_script_flag) == 0 ? 1u : 0u;
        flags.script_bits.immortal &= (bits & enemy_script_flag::immortal) == 0 ? 1u : 0u;
        flags.script_bits.always_cleared &= (bits & enemy_script_flag::always_cleared) == 0 ? 1u : 0u;
        flags.script_bits.grazeable &= (bits & enemy_script_flag::grazeable) == 0 ? 1u : 0u;
        flags.script_bits.clear_exempt &= (bits & enemy_script_flag::clear_exempt) == 0 ? 1u : 0u;
        flags.script_bits.bomb_defeats &= (bits & enemy_script_flag::bomb_defeats) == 0 ? 1u : 0u;
        flags.script_bits.rectangular_hitbox &= (bits & enemy_script_flag::rectangular_hitbox) == 0 ? 1u : 0u;
        flags.script_bits.no_damage_flash &= (bits & enemy_script_flag::no_damage_flash) == 0 ? 1u : 0u;
        if (!flags.script_bits.intangible) {
            for (auto& link : animations)
                link.handle.enable_drawing_recursively();
        }
        break;
    }
    case ecl_opcode::clear_item_drops:
        pattern.clear_counts();
        break;
    case ecl_opcode::set_item_drop_count: {
        const auto kind = static_cast<std::uint32_t>(integer_argument(0));
        pattern.set_count(kind, static_cast<std::uint32_t>(integer_argument(1)));
        break;
    }
    case ecl_opcode::set_bomb_item_drop_kind:
        pattern.set_bomb_kind(integer_argument(0));
        break;
    case ecl_opcode::set_extra_item_drop_count: {
        const auto kind = static_cast<std::uint32_t>(integer_argument(0));
        pattern.set_extra_count(kind, static_cast<std::uint32_t>(integer_argument(1)));
        break;
    }
    case ecl_opcode::set_item_drop_duration:
        pattern.set_duration(static_cast<std::uint32_t>(integer_argument(0)));
        break;
    case ecl_opcode::set_item_drop_area: {
        auto& receiver = pattern;
        const float y = float_argument(1);
        const float x = float_argument(0);
        receiver.set_radii(x, y);
        break;
    }
    case ecl_opcode::drop_items_unless_spell_practice:
        if (!session.is_spell_practice()) {
            auto& receiver = pattern;
            const bool bomb_mark = entity->bomb_drop_disabled();
            const auto& origin = position_ref();
            receiver.drop(origin, bomb_mark);
        }
        break;
    case ecl_opcode::drop_items: {
        auto& receiver = pattern;
        const bool bomb_mark = entity->bomb_drop_disabled();
        const auto& origin = position_ref();
        receiver.drop(origin, bomb_mark);
        break;
    }
    case ecl_opcode::set_main_item_drop: {
        const auto kind = integer_argument(0);
        pattern.set_base_kind(kind);
        break;
    }
    case ecl_opcode::set_max_health: {
        const auto new_health = static_cast<std::uint32_t>(integer_argument(0));
        health = new_health;
        health.set_initial(health.get_health());
        health.set_phase(health.get_health());
        if ((flags.state_word >> enemy_state_flag::boss_bit) & 1u)
            flags.state_word |= enemy_state_flag::low_health_warning;
        health.set_scaled_health(health.get_health());
        break;
    }
    case ecl_opcode::set_health:
        health = integer_argument(0);
        health.set_scaled_health(health.get_health());
        break;
    case ecl_opcode::set_boss: {
        const auto index = integer_argument(0);
        {
            auto* controller = context->enemy_controller();
            controller->set_hud_disabled(0);
        }
        if (index < 0) {
            if ((flags.state_word >> enemy_state_flag::boss_bit) & 1u) {
                auto* controller = context->enemy_controller();
                const auto previous = boss_index;
                controller->set_selected(static_cast<std::uint32_t>(previous), nullptr);
            }
            flags.state_word &= ~enemy_state_flag::boss;
        } else {
            flags.state_word |= enemy_state_flag::boss;
            auto* controller = context->enemy_controller();
            auto* enemy = entity;
            controller->set_selected(static_cast<std::uint32_t>(index), enemy);
            boss_index = index;
        }
        break;
    }
    case ecl_opcode::set_invulnerable_timer:
        invulnerable_timer = integer_argument(0);
        break;
    case ecl_opcode::set_hitbox_disabled_timer:
        hitbox_disabled_timer = integer_argument(0);
        break;
    case ecl_opcode::clear_enemies:
        context->enemy_controller()->clear();
        break;
    case ecl_opcode::clear_enemies_in_group: {
        auto* receiver = context->enemy_controller();
        const auto value = integer_argument(0);
        receiver->clear_matching(value);
        break;
    }
    case ecl_opcode::clear_enemies_without_defeat_scripts:
        context->enemy_controller()->clear_without_defeat_scripts();
        break;
    case ecl_opcode::clear_non_stone_enemies:
        context->enemy_controller()->clear_non_stone();
        break;
    // The difficulty selects the operand; out-of-range values use the last
    // one. Each arm resolves its destination after reading the value.
    case ecl_opcode::select_int_by_difficulty:
        switch (difficulty) {
        case difficulty::easy: {
            const auto value = integer_argument(1);
            *integer_argument_destination(0) = value;
            break;
        }
        case difficulty::normal: {
            const auto value = integer_argument(2);
            *integer_argument_destination(0) = value;
            break;
        }
        case difficulty::hard: {
            const auto value = integer_argument(3);
            *integer_argument_destination(0) = value;
            break;
        }
        case difficulty::lunatic: default: {
            const auto value = integer_argument(4);
            *integer_argument_destination(0) = value;
            break;
        }
        }
        break;
    case ecl_opcode::select_float_by_difficulty:
        switch (difficulty) {
        case difficulty::easy: {
            const auto value = float_argument(1);
            *float_argument_destination(0) = value;
            break;
        }
        case difficulty::normal: {
            const auto value = float_argument(2);
            *float_argument_destination(0) = value;
            break;
        }
        case difficulty::hard: {
            const auto value = float_argument(3);
            *float_argument_destination(0) = value;
            break;
        }
        case difficulty::lunatic: default: {
            const auto value = float_argument(4);
            *float_argument_destination(0) = value;
            break;
        }
        }
        break;
    case ecl_opcode::select_int_by_difficulty_eight:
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
    case ecl_opcode::select_float_by_difficulty_eight:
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
    case ecl_opcode::reset_shot: {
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
    case ecl_opcode::copy_shot: {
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
    case ecl_opcode::fire_shot: {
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
    case ecl_opcode::set_shot_sprite: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.type = static_cast<std::uint32_t>(integer_argument(1));
        record->parameters.color = static_cast<std::uint32_t>(integer_argument(2));
        break;
    }
    case ecl_opcode::set_shot_offset: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->offset.x = float_argument(1);
        record->offset.y = float_argument(2);
        break;
    }
    case ecl_opcode::set_shot_offset_polar: {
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
    case ecl_opcode::set_shot_radial_offset: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->radial_spawn_offset = float_argument(1);
        break;
    }
    case ecl_opcode::set_shot_origin: {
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
    case ecl_opcode::set_shot_angles: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.angle = normalize_angle(float_argument(1));
        record->parameters.angle_step = normalize_angle(float_argument(2));
        break;
    }
    case ecl_opcode::set_shot_speeds: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.speed = float_argument(1);
        record->parameters.speed_step = float_argument(2);
        break;
    }
    case ecl_opcode::set_shot_count: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = shared_shot(static_cast<std::uint32_t>(selector));
        record->parameters.count = static_cast<std::int16_t>(integer_argument(1));
        record->parameters.rows = static_cast<std::int16_t>(integer_argument(2));
        break;
    }
    case ecl_opcode::set_shot_spread_pattern: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->spread_pattern = static_cast<std::int16_t>(integer_argument(1));
        break;
    }
    case ecl_opcode::set_shot_sounds: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->sound = integer_argument(1);
        metadata->alternate_sound = integer_argument(2);
        break;
    }
    case ecl_opcode::set_shot_transform: case ecl_opcode::set_shot_transform_extended: case ecl_opcode::append_shot_transform: case ecl_opcode::append_shot_transform_extended: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        std::uint32_t operand = instruction.opcode == ecl_opcode::append_shot_transform || instruction.opcode == ecl_opcode::append_shot_transform_extended ? 1u : 2u;
        const std::uint32_t command_index = instruction.opcode == ecl_opcode::append_shot_transform || instruction.opcode == ecl_opcode::append_shot_transform_extended
            ? record->command_cursor
            : static_cast<std::uint32_t>(integer_argument(1));
        if (metadata->commands.size() < command_index + 1u)
            metadata->commands.resize(command_index + 1u);

        // Each successful operand read is stored before the next can throw.
        metadata->commands[command_index].flags = static_cast<std::uint32_t>(integer_argument(operand++));
        metadata->commands[command_index].opcode = static_cast<std::uint32_t>(integer_argument(operand++));
        metadata->commands[command_index].int_a = integer_argument(operand++);
        metadata->commands[command_index].int_b = integer_argument(operand++);
        if (instruction.opcode == ecl_opcode::set_shot_transform_extended || instruction.opcode == ecl_opcode::append_shot_transform_extended) {
            metadata->commands[command_index].int_c = integer_argument(operand++);
            metadata->commands[command_index].int_d = integer_argument(operand++);
        }
        metadata->commands[command_index].float_r = float_argument(static_cast<std::int32_t>(operand++));
        metadata->commands[command_index].float_s = float_argument(static_cast<std::int32_t>(operand++));
        if (instruction.opcode == ecl_opcode::set_shot_transform_extended || instruction.opcode == ecl_opcode::append_shot_transform_extended) {
            metadata->commands[command_index].float_m = float_argument(static_cast<std::int32_t>(operand++));
            metadata->commands[command_index].float_n = float_argument(static_cast<std::int32_t>(operand++));
        }

        // The cursor is owned by the queued record, not its shared metadata.
        if (instruction.opcode == ecl_opcode::append_shot_transform || instruction.opcode == ecl_opcode::append_shot_transform_extended)
            ++record->command_cursor;
        else
            record->command_cursor = command_index + 1u;
        break;
    }
    case ecl_opcode::rewind_shot_transform: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        record->command_cursor -= 1u;
        if (static_cast<std::int32_t>(record->command_cursor) < 0)
            record->command_cursor = 0;
        break;
    }
    case ecl_opcode::set_shot_transform_script: {
        const auto selector = integer_argument(0);
        const auto index = static_cast<std::uint32_t>(integer_argument(1));
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        if (metadata->commands.size() < index + 1u)
            metadata->commands.resize(index + 1u);
        metadata->commands[index].script = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[3]);
        break;
    }
    case ecl_opcode::set_laser_sizes: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        record->parameters.position.x = float_argument(1);
        record->parameters.position.y = float_argument(2);
        record->parameters.position.z = float_argument(3);
        metadata->laser_width = float_argument(4);
        break;
    }
    case ecl_opcode::set_laser_timing: {
        const auto selector = integer_argument(0);
        auto [record, metadata] = writable_shot(static_cast<std::uint32_t>(selector));
        metadata->laser_delay = static_cast<std::uint32_t>(integer_argument(1));
        metadata->laser_grow_time = static_cast<std::uint32_t>(integer_argument(2));
        metadata->laser_sustain_time = static_cast<std::uint32_t>(integer_argument(3));
        metadata->laser_shrink_time = static_cast<std::uint32_t>(integer_argument(4));
        metadata->laser_flags = static_cast<std::uint32_t>(integer_argument(5));
        break;
    }
    case ecl_opcode::reset_phase_timer:
        phase_timer = 0;
        break;
    case ecl_opcode::configure_phase: {
        const char* phase_name = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[4]);
        if (session.is_spell_practice() && ((flags.state_word >> enemy_state_flag::boss_bit) & 1u)) {
            if (boss_index == 0) {
                if (session.clamped_stage() == stage_number::extra &&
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
                if (session.clamped_stage() == stage_number::extra &&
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
    case ecl_opcode::set_phase_timeout_script: {
        const char* timeout_name = reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[2]);
        auto* receiver = entity;
        const auto index = integer_argument(0);
        receiver->configure_timeout(static_cast<std::uint32_t>(index), timeout_name);
        break;
    }
    // The defeat script name starts at packet word one, after its length.
    case ecl_opcode::set_defeat_subroutine: {
        defeat_subroutine = entity->loader_value()->subroutine_index(reinterpret_cast<const char*>(
            &reinterpret_cast<const std::int32_t*>(&instruction + 1)[1]));
        break;
    }
    case ecl_opcode::cancel_all_bullets_and_lasers:
        context->bullet_controller()->cancel_all(0);
        context->laser_controller()->cancel_all(1, 0);
        break;
    case ecl_opcode::play_sound: {
        const float x = position_ref().x;
        const auto id = integer_argument(0);
        process_sound.request_effect_at(id, x);
        break;
    }
    case ecl_opcode::screen_shake: {
        const auto third = static_cast<std::uint32_t>(integer_argument(2));
        const auto second = static_cast<std::uint32_t>(integer_argument(1));
        const auto first = static_cast<std::uint32_t>(integer_argument(0));
        screen_factory(screen_effect::shake, first, second, third, 0, 0, 0);
        break;
    }
    case ecl_opcode::start_dialogue: {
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
    case ecl_opcode::wait_for_dialogue:
        if (current_front->has_dialogue() && !current_front->dialogue_ready())
            return -1;
        break;
    case ecl_opcode::wait_for_bosses:
        if (context->enemy_controller()->selected(0) ||
            context->enemy_controller()->selected(1) ||
            context->enemy_controller()->selected(2))
            return -1;
        break;
    case ecl_opcode::set_spawn_mirrored:
        flags.state_bits.spawn_mirrored = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case ecl_opcode::start_spell_card: case ecl_opcode::start_spell_card_alias: case ecl_opcode::start_spell_card_by_difficulty: case ecl_opcode::start_spell_card_by_difficulty_minus_one: case ecl_opcode::start_spell_card_by_difficulty_minus_two: {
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
        case ecl_opcode::start_spell_card_by_difficulty:
            index += static_cast<std::uint32_t>(session.mode());
            break;
        case ecl_opcode::start_spell_card_by_difficulty_minus_one:
            index = index + static_cast<std::uint32_t>(session.mode()) - 1u;
            break;
        case ecl_opcode::start_spell_card_by_difficulty_minus_two:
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
    case ecl_opcode::set_spell_health_scaling:
        health.set_scaled_enabled(static_cast<std::uint32_t>(integer_argument(0)));
        break;
    case ecl_opcode::end_spell_card:
        context->card()->finish_spell();
        health.set_scaled_enabled(0);
        break;
    case ecl_opcode::freeze_spell_bonus:
        context->card()->freeze_bonus();
        break;
    case ecl_opcode::remove_spell_effect:
        context->card()->remove_spell_effect();
        break;
    case ecl_opcode::set_spell_info_at_bottom: {
        auto* receiver = context->card();
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        receiver->set_info_at_bottom(value);
        break;
    }
    case ecl_opcode::set_untargetable:
        flags.state_bits.untargetable = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case ecl_opcode::fire_line_laser: {
        LineLaserParameters laser;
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
        laser.flags |= line_laser_parameter_flag::set_on_creation;
        laser.initial_sound = metadata->sound;
        laser.motion_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.view_index = static_cast<std::int32_t>(view_index);

        (void)context->laser_controller()->create_laser(0, &laser);
    }
        break;
    case ecl_opcode::fire_infinite_laser: {
        InfiniteLaserParameters laser;
        // This case leaves the optional result destination unset.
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
        laser.flags |= infinite_laser_parameter_flag::child_segment_marker;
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
    case ecl_opcode::fire_beam_laser: {
        BeamLaserParameters laser;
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
    case ecl_opcode::fire_curve_laser: {
        CurveLaserParameters laser;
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
        laser.flags.word |= curve_laser_parameter_flag::set_on_creation;
        laser.sound = metadata->sound;
        laser.motion_sound = metadata->alternate_sound;
        laser.radial_offset = metadata->radial_spawn_offset;
        laser.view_index = static_cast<std::int32_t>(view_index);

        (void)context->laser_controller()->create_laser(2, &laser);
    }
        break;
    case ecl_opcode::erase_laser: {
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
    case ecl_opcode::set_laser_position: {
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
    case ecl_opcode::set_laser_velocity: {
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
    case ecl_opcode::set_laser_speed: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_speed(float_argument(1));
        break;
    }
    case ecl_opcode::set_laser_width: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_width(float_argument(1));
        break;
    }
    case ecl_opcode::set_laser_angle: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            laser->set_angle(float_argument(1));
        break;
    }
    case ecl_opcode::set_laser_angular_velocity: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle))
            static_cast<LaserInfiniteInf*>(laser)->set_angular_velocity(float_argument(1));
        break;
    }
    case ecl_opcode::set_laser_parameter_flag: {
        auto* controller = context->laser_controller();
        const auto handle = integer_argument(0);
        if (auto* laser = controller->find_laser(handle)) {
            // Capture the virtual call slot before reading operand 1.
            laser->set_parameter_flag(static_cast<std::uint32_t>(integer_argument(1)));
        }
        break;
    }
    case ecl_opcode::cancel_bullets_in_radius: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near(bullet_center, radius, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    case ecl_opcode::cancel_bullets_in_rectangle: {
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
    case ecl_opcode::cancel_bullets_in_radius_alias: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near(bullet_center, radius, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    case ecl_opcode::cancel_bullets_in_radius_limited: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near_limited(bullet_center, radius, 0, 99999, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    case ecl_opcode::cancel_bullets_in_radius_limited_alias: {
        const float radius = float_argument(0);
        auto* bullets = context->bullet_controller();
        auto& bullet_center = position_ref();
        bullets->cancel_near_limited(bullet_center, radius, 0, 99999, 0);
        auto* lasers = context->laser_controller();
        auto& laser_center = position_ref();
        lasers->cancel_near(laser_center, radius, 0, 1);
        break;
    }
    // Opcode 575 fetches player zero before reading the operand, then passes
    // the whole 32-bit word to its bit-10 setter.
    case ecl_opcode::set_player_respawn_cancels_bullets: {
        Player* receiver = player(0);
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        receiver->set_respawn_cancels_bullets(value);
        break;
    }
    // Opcode 524 reads its operand before loading the GameInf, then stores
    // the signed value in section and clears section_credit after the
    // setter returns.
    case ecl_opcode::set_chapter: {
        const auto value = integer_argument(0);
        current_game_controller->set_chapter(static_cast<std::uint32_t>(value));
        section = value;
        section_credit = 0;
        break;
    }
    case ecl_opcode::set_boss_icon_count: {
        const auto value = integer_argument(0);
        current_front->set_boss_icon_count(value);
        break;
    }
    case ecl_opcode::reset_all_lasers:
        context->laser_controller()->reset_all_lasers();
        break;
    case ecl_opcode::set_bomb_shield: {
        flags.state_bits.bomb_shield = static_cast<std::uint32_t>(integer_argument(0));
        bomb_animation_script = integer_argument(1);
        saved_animation_script = base_animation_script;
        flags.state_word &= ~enemy_state_flag::bomb_shield_active;
        flags.script_word &= ~enemy_script_flag::hurtbox_disabled;
        break;
    }
    case ecl_opcode::set_enemy_spawn_limit: {
        auto* owner = context->enemy_controller();
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        owner->set_spawn_limit(value);
        break;
    }
    case ecl_opcode::set_time_scale:
        default_timer_clock.set(float_argument(0));
        break;
    case ecl_opcode::angle_to_player: {
        const float delta_x = context->player()->position_ref().x - float_argument(1);
        const float delta_y = context->player()->position_ref().y - float_argument(2);
        const float angle = scalar_math::arctangent(delta_y, delta_x);
        *float_argument_destination(0) = angle;
        break;
    }
    case ecl_opcode::wait_frames_by_difficulty: {
        const auto first = integer_argument(0);
        const auto second = integer_argument(1);
        const auto third = integer_argument(2);
        const auto fourth = integer_argument(3);
        auto* receiver = entity;
        receiver->subtract_time(session.mode() == difficulty::easy ? static_cast<float>(first)
            : session.mode() == difficulty::normal ? static_cast<float>(second)
            : session.mode() == difficulty::hard ? static_cast<float>(third)
            : static_cast<float>(fourth));
        break;
    }
    case ecl_opcode::create_boss_render_mesh:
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
    case ecl_opcode::select_background_section: {
        const auto identifier = integer_argument(0);
        process_stage_resource->select_record(identifier);
        break;
    }
    case ecl_opcode::set_fog: {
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
    case ecl_opcode::set_periodic_flash:
        flags.state_bits.periodic_flash = static_cast<std::uint32_t>(integer_argument(0));
        break;
    case ecl_opcode::set_clear_group:
        clear_group = integer_argument(0);
        break;
    case ecl_opcode::enemy_identifier_exists: {
        auto* owner = context->enemy_controller();
        const auto identifier = static_cast<std::uint32_t>(integer_argument(1));
        const std::int32_t found = owner->has_identifier(identifier);
        *integer_argument_destination(0) = found;
        break;
    }
    case ecl_opcode::get_enemy_position: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(2);
        auto* target = controller->find(static_cast<std::uint32_t>(identifier));
        const auto x = target->position_ref().x;
        *float_argument_destination(0) = x;
        const auto y = target->position_ref().y;
        *float_argument_destination(1) = y;
        break;
    }
    case ecl_opcode::switch_other_bosses_to_phase: {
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
    case ecl_opcode::switch_enemy_script: {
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
    case ecl_opcode::enemy_exists: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(1);
        *integer_argument_destination(0) = controller->find(identifier) ? 1 : 0;
        break;
    }
    case ecl_opcode::get_enemy_position_or_self: {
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
    case ecl_opcode::set_bullet_reflection_bounds: {
        auto* owner = context->bullet_controller();
        const float y = float_argument(1);
        const float x = float_argument(0);
        owner->set_reflection_bounds(x, y);
        break;
    }
    case ecl_opcode::release_enemy: {
        auto* controller = context->enemy_controller();
        const auto identifier = integer_argument(0);
        if (auto* found = controller->find(identifier))
            mark_enemy_for_release(found);
        break;
    }
    case ecl_opcode::register_stone_enemy: {
        {
            auto* controller = stone_enemy_controller();
            const auto player_index = integer_argument(0);
            const auto raw_handle = identifier_value().value;
            const auto handle = static_cast<std::int32_t>(raw_handle);
            controller->add_record(handle, player_index);
        }
        flags.state_word |= enemy_state_flag::stone_enemy;
        flags.extra_state_bits.stone_player_index = static_cast<std::uint32_t>(integer_argument(0));
        break;
    }
    // Opcode 1002 reads its operand before loading the current Context's
    // EnemyCtrlInf, then stores the word at +0xE0.
    case ecl_opcode::set_enemy_shared_word: {
        const auto value = static_cast<std::uint32_t>(integer_argument(0));
        context->enemy_controller()->script_shared_word = value;
        break;
    }
    // Opcode 1003 writes the signed operand to EnemyState+0x278.
    case ecl_opcode::set_defeat_reward: {
        defeat_reward = integer_argument(0);
        break;
    }
    case ecl_opcode::wait_until_onscreen:
        if (((flags.extra_state_word >> enemy_extra_flag::on_screen_bit) & 1u) == 0)
            entity->subtract_time(constants::one);
        break;
    // Reserved 569 uses the same exit as an unassigned opcode.
    case ecl_opcode::reserved_enemy_opcode:
    default:
        break;
    }
    return 0;
}

} // namespace th20
