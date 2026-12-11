// Natural-C++ reconstruction of the original 12,140-byte Bullet
// command interpreter. All 34 native opcode values and both nested
// dispatchers are represented. The pinned MSVC 19.44 full-context LTCG
// candidate matches the complete parent after relocation replay;
// canonical Factory acceptance remains pending worker registration.
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "AnimationCallback.hpp"
#include "EnemyController.hpp"
#include "EnemySpawn.hpp"
#include "Bullet.hpp"
#include "DebugAllocator.hpp"
#include "ShotMetadata.hpp"
#include <memory>
#include <utility>
#include "BulletAimSelector.hpp"
#include "BulletStyle.hpp"
#include "Player.hpp"
#include "GameRandom.hpp"
#include "LaserParameters.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"
#include <cstdint>

// Preserve the original legacy MSVC shared_ptr rvalue-forwarding call.
// Its concrete specialization is defined by ShotSharedPtrMoveLegacy.cpp.
namespace std {
template <>
shared_ptr<EtamaArgInf>&& move<shared_ptr<EtamaArgInf>&>(
    shared_ptr<EtamaArgInf>& other) noexcept;
}

namespace th20 {
namespace {
// Raw script opcode values, including the three shared reserved entries.
// Names describe the recovered operations rather than original identifiers.
enum class BulletOpcode : std::uint32_t {
    end = 0,
    enter_spawn_animation = 1,
    add_velocity = 2,
    add_speed_and_angle = 3,
    repeat_speed_angle = 4,
    reserved_5 = 5,
    reflect_boundary = 6,
    set_collision_cooldown = 7,
    set_edge_lifetime = 8,
    replace_style_or_script = 9,
    cancel_self = 10,
    play_sound = 11,
    wrap_screen = 12,
    spawn_shot = 13,
    reserved_14 = 14,
    set_script_parameter = 15,
    repeat_from_index = 16,
    interpolate_position = 17,
    set_velocity = 18,
    configure_translation = 19,
    set_blend_mode = 20,
    approach_target_speed = 21,
    configure_scale_interpolation = 22,
    save_motion_state = 23,
    spawn_enemy = 24,
    set_draw_group = 25,
    freeze_wait = 26,
    create_laser = 27,
    reserved_28 = 28,
    set_collision_radius = 29,
    timed_wait = 30,
    home_velocity = 31,
    scale_speed_over_time = 32,
    set_graze_visual_suppression = 33,
};

// The fourteen ExtendedCommand slots are distinct runtime state records,
// not opcode indices. Their names follow the corresponding physics consumers.
namespace command_slot {
constexpr std::int32_t initial_speed_transition = 0;
constexpr std::int32_t velocity_delta = 1;
constexpr std::int32_t speed_angle_delta = 2;
constexpr std::int32_t repeated_speed_angle = 3;
constexpr std::int32_t boundary_reflection = 4;
constexpr std::int32_t timed_wait = 5;
constexpr std::int32_t screen_wrap = 6;
constexpr std::int32_t homing_velocity = 7;
constexpr std::int32_t position_interpolation = 8;
constexpr std::int32_t translation = 9;
constexpr std::int32_t target_speed_delta = 10;
constexpr std::int32_t edge_lifetime = 11;
constexpr std::int32_t saved_motion = 12;
constexpr std::int32_t freeze_wait = 13;
} // namespace command_slot

// The renderer consumes Animation's byte_01 as its blend-state selector.
// The Bullet command exposes only these three of the renderer's modes.
enum class BulletBlendMode : std::uint32_t {
    alpha = 0,
    additive = 1,
    reverse_subtract = 2,
};

// Setup modes also select the subsequent angle update in advance_command3.
// Modes 0/5 add to the current heading, 1/6 re-aim at the player each
// time, and 2/3/4 use an absolute angle. Mode 7 has its own randomized
// speed setup and no angle assignment in that later switch. Keep the two
// native random setup cases and the shared setup for modes 1/4 distinct.
enum class BulletAimMode : std::int32_t {
    relative_to_heading = 0,
    relative_to_player = 1,
    absolute_from_saved_position = 2,
    absolute_from_saved_heading = 3,
    absolute_selected = 4,
    random_relative_to_heading = 5,
    random_relative_to_player = 6,
    explicit_or_player_aim_with_random_speed = 7,
};
static_assert(sizeof(BulletAimMode) == sizeof(std::int32_t));

// Values select the cancel-script source and circular collision flag policy
// used when opcode 9 changes a Bullet's style.
enum class BulletCancelBehavior : std::uint32_t {
    color_index_pair = 0,
    per_color_script = 1,
    no_cancel_script = 2,
    fixed_script_12 = 3,
    fixed_script_08 = 4,
    fixed_script_0e = 5,
    color_entry_script = 6,
    fixed_script_107 = 7,
    fixed_script_10a = 8,
    fixed_script_10d = 9,
    fixed_script_116 = 10,
};
static_assert(sizeof(BulletCancelBehavior) == sizeof(std::uint32_t));

enum class LaserCreationKind : std::uint32_t {
    line = 0,
    infinite = 1,
};
static_assert(sizeof(LaserCreationKind) == sizeof(std::uint32_t));

// Active command bits are consumed by Bullet::update_physics and its
// individual state updates. Opcodes 8 and 33 do not block sequencing;
// bit 33 suppresses the graze visual response in process_collision.
constexpr std::uint32_t initial_speed_transition_active = 1u << 0;
constexpr std::uint32_t velocity_delta_active = 1u << 2;
constexpr std::uint32_t angle_speed_delta_active = 1u << 3;
constexpr std::uint32_t repeated_speed_angle_active = 1u << 4;
constexpr std::uint32_t boundary_reflection_active = 1u << 6;
constexpr std::uint32_t edge_lifetime_active = 1u << 8;
constexpr std::uint32_t screen_wrap_active = 1u << 12;
constexpr std::uint32_t position_interpolation_active = 1u << 17;
constexpr std::uint32_t translation_active = 1u << 19;
constexpr std::uint32_t target_speed_delta_active = 1u << 21;
constexpr std::uint32_t scale_interpolation_active = 1u << 22;
constexpr std::uint32_t freeze_wait_active = 1u << 26;
constexpr std::uint32_t timed_wait_active = 1u << 30;
constexpr std::uint32_t homing_velocity_active = 1u << 31;
constexpr std::uint64_t suppress_graze_visuals = std::uint64_t{1} << 33;
constexpr std::uint64_t nonblocking_command_flags =
    std::uint64_t{edge_lifetime_active} | suppress_graze_visuals;
static_assert(nonblocking_command_flags == 0x200000100ull);

// These receiver flags select the collision shape and whether its size is
// multiplied by Bullet::scale. They are separate from the command flags.
constexpr std::uint32_t circular_collision = 1u << 4;
constexpr std::uint32_t scaled_collision = 1u << 6;

// The sequencer's limit is independent of the vector's allocated size.
constexpr std::int32_t max_extended_command_records = 24;

// A reflection command can supply a private rectangle rather than the
// original playfield dimensions. Position interpolation encodes the mode
// in the low byte and a relative endpoint in the next bit.
constexpr std::uint32_t reflection_use_command_extents = 0x20u;
constexpr std::uint32_t interpolation_mode_mask = 0xffu;
constexpr std::uint32_t interpolation_relative_endpoint = 0x100u;

// The immediate velocity command encodes player-relative angles around
// 999.0f. Keep the native literal here rather than substituting the separate
// selector global used by the repeated-speed/angle command.
constexpr float immediate_player_angle_threshold = 990.0f;
constexpr float immediate_player_angle_origin = 999.0f;

// Opcode 9 reuses bit 15 in two different operands for distinct actions.
constexpr std::uint32_t opcode9_enemy_animation_script_flag = 0x8000u;
constexpr std::uint32_t opcode9_interrupt_animation_mode2_flag = 0x8000u;
constexpr std::int32_t opcode9_payload_mask = 0x7fff;

// Opcode 27 Type-1 packs its low-byte flags, command cursor and
// cancel-after-create bit into one operand word.
constexpr std::uint32_t opcode27_type1_flags_mask = 0x000000ffu;
constexpr std::uint32_t opcode27_type1_command_index_mask = 0x0000ff00u;
constexpr std::uint32_t opcode27_type1_cancel_after_create_mask = 0x00010000u;
static_assert((opcode27_type1_flags_mask & opcode27_type1_command_index_mask) == 0);
static_assert((opcode27_type1_flags_mask & opcode27_type1_cancel_after_create_mask) == 0);
static_assert((opcode27_type1_command_index_mask & opcode27_type1_cancel_after_create_mask) == 0);
// This bit is copied to child Type-0 flag bit 0 when Infinite segments split.
constexpr std::uint32_t laser_type1_child_segment_flag = 0x2u;
// Type-0 bit 0 is the destination for the Infinite Type-1 child-segment bit.
constexpr std::uint32_t laser_type0_flag_bit_0 = 0x1u;
}

extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_screen_height_448_56d7c0;
extern const float native_selector_min;
extern const float native_990;
extern const float native_minus_990;
extern const float native_selector_player_lo;
extern const float native_selector_player_hi;
extern GameRandom script_random;
extern const Vector3 native_zero_position;
extern std::int32_t bullet_cancel_scripts_by_color[8];
void __fastcall interrupt_animation_mode2(Animation* animation);
void __fastcall set_animation_flag_byte_01_zero(Animation* animation);
void __fastcall set_animation_flag_byte_01_one(Animation* animation);
void __fastcall set_animation_flag_byte_01_two(Animation* animation);
void Bullet::run_extended_commands() {
    for (;;) {
        if (static_cast<std::int32_t>(extended_command_index) >= max_extended_command_records)
            return;
        if (extended_command_index >= metadata.get()->commands.size())
            return;

        const BulletCommand* command = &metadata.get()->commands[extended_command_index];
        const BulletOpcode opcode = static_cast<BulletOpcode>(command->opcode);
        if (opcode == BulletOpcode::end)
            return;
        if (command->flags == 0) {
            const std::uint64_t blocking_flags = command_flags.bits &
                ~((std::uint64_t{1} << command->opcode) | nonblocking_command_flags);
            if (blocking_flags != 0)
                return;
        }

        switch (opcode) {
        case BulletOpcode::enter_spawn_animation:
            animation->interrupt(static_cast<std::int16_t>(command->operand_10) + 7);
            state = 2;
            position -= velocity * 4.0f;
            ++extended_command_index;
            continue;
        // Opcode zero is terminated by the guard above. Keep its original
        // table destination and body for the native dispatcher layout.
        case BulletOpcode::end:
            command_flags.words.low |= initial_speed_transition_active;
            commands.at(command_slot::initial_speed_transition).timer = 0;
            commands.at(command_slot::initial_speed_transition).vector_24.z = 0.0f;
            break;
        case BulletOpcode::add_velocity: {
            command_flags.words.low |= velocity_delta_active;
            commands.at(command_slot::velocity_delta).scalar_10 = command->operand_00;
            const float aim_deviation = command->operand_08;
            const float aim_direction_code = command->operand_04;
            const float current_angle = static_cast<float>(angle);
            const std::int32_t aim_view_index = view_index;
            const float target_angle = select_bullet_aim(
                aim_view_index, current_angle, position,
                aim_direction_code, aim_deviation);
            commands.at(command_slot::velocity_delta).scalar_14 = target_angle;
            commands.at(command_slot::velocity_delta).timer = 0;
            commands.at(command_slot::velocity_delta).word_30 = command->operand_10_word;
            const float polar_length = commands.at(command_slot::velocity_delta).scalar_10;
            const float polar_angle = commands.at(command_slot::velocity_delta).scalar_14;
            Vector3& polar_vector = commands.at(command_slot::velocity_delta).vector_24;
            polar(polar_vector, polar_angle, polar_length);
            if (extended_command_index != 0 && sound_effect_index >= 0)
                process_sound.request_effect(sound_effect_index, 0);
            break;
        }
        case BulletOpcode::scale_speed_over_time: {
            command_flags.words.low |= velocity_delta_active;
            const float step = (command->operand_00 * speed - speed) /
                static_cast<float>(command->operand_10);
            commands.at(command_slot::velocity_delta).scalar_10 = step;
            const float aim_deviation = command->operand_08;
            const float aim_direction_code = command->operand_04;
            const float current_angle = static_cast<float>(angle);
            const std::int32_t aim_view_index = view_index;
            const float target_angle = select_bullet_aim(
                aim_view_index, current_angle, position,
                aim_direction_code, aim_deviation);
            commands.at(command_slot::velocity_delta).scalar_14 = target_angle;
            commands.at(command_slot::velocity_delta).timer = 0;
            commands.at(command_slot::velocity_delta).word_30 = command->operand_10_word;
            const float polar_length = commands.at(command_slot::velocity_delta).scalar_10;
            const float polar_angle = commands.at(command_slot::velocity_delta).scalar_14;
            Vector3& polar_vector = commands.at(command_slot::velocity_delta).vector_24;
            polar(polar_vector, polar_angle, polar_length);
            if (extended_command_index != 0 && sound_effect_index >= 0)
                process_sound.request_effect(sound_effect_index, 0);
            break;
        }
        case BulletOpcode::approach_target_speed: {
            command_flags.words.low |= target_speed_delta_active;
            const float step = (command->operand_00 - speed) /
                static_cast<float>(command->operand_10);
            commands.at(command_slot::target_speed_delta).scalar_10 = step;
            const float aim_deviation = command->operand_08;
            const float aim_direction_code = command->operand_04;
            const float current_angle = static_cast<float>(angle);
            const std::int32_t aim_view_index = view_index;
            const float target_angle = select_bullet_aim(
                aim_view_index, current_angle, position,
                aim_direction_code, aim_deviation);
            commands.at(command_slot::target_speed_delta).scalar_14 = target_angle;
            commands.at(command_slot::target_speed_delta).timer = 0;
            commands.at(command_slot::target_speed_delta).word_30 = command->operand_10_word;
            const float polar_length = commands.at(command_slot::target_speed_delta).scalar_10;
            const float polar_angle = commands.at(command_slot::target_speed_delta).scalar_14;
            Vector3& polar_vector = commands.at(command_slot::target_speed_delta).vector_24;
            polar(polar_vector, polar_angle, polar_length);
            if (extended_command_index != 0 && sound_effect_index >= 0)
                process_sound.request_effect(sound_effect_index, 0);
            break;
        }
        case BulletOpcode::add_speed_and_angle:
            command_flags.words.low |= angle_speed_delta_active;
            commands.at(command_slot::speed_angle_delta).scalar_10 = command->operand_00;
            commands.at(command_slot::speed_angle_delta).scalar_14 = command->operand_04;
            commands.at(command_slot::speed_angle_delta).timer = 0;
            commands.at(command_slot::speed_angle_delta).word_30 = command->operand_10_word;
            if (extended_command_index != 0 && sound_effect_index >= 0)
                process_sound.request_effect(sound_effect_index, 0);
            break;
        case BulletOpcode::repeat_speed_angle: {
            command_flags.words.low |= repeated_speed_angle_active;
            float selected_speed;
            if (command->operand_04 > native_selector_min)
                selected_speed = command->operand_04;
            else
                selected_speed = speed;
            commands.at(command_slot::repeated_speed_angle).scalar_10 = selected_speed;
            float aim_deviation = command->operand_08;
            float aim_direction_code = command->operand_00;
            const float current_angle = static_cast<float>(angle);
            std::int32_t aim_view_index = view_index;
            const float target_angle = select_bullet_aim(
                aim_view_index, current_angle, position,
                aim_direction_code, aim_deviation);
            switch (static_cast<BulletAimMode>(command->operand_18)) {
            case BulletAimMode::relative_to_heading:
                commands.at(command_slot::repeated_speed_angle).scalar_14 = target_angle;
                break;
            case BulletAimMode::absolute_from_saved_position: {
                const float player_angle = context->player()->direction_to(
                    commands.at(command_slot::saved_motion).vector_18);
                const float adjusted_angle = normalize_angle(player_angle + target_angle);
                commands.at(command_slot::repeated_speed_angle).scalar_14 = adjusted_angle;
                break;
            }
            case BulletAimMode::absolute_from_saved_heading:
                commands.at(command_slot::repeated_speed_angle).scalar_14 = normalize_angle(
                    target_angle + commands.at(command_slot::saved_motion).scalar_14);
                break;
            case BulletAimMode::relative_to_player:
            case BulletAimMode::absolute_selected:
                commands.at(command_slot::repeated_speed_angle).scalar_14 = target_angle;
                break;
            case BulletAimMode::random_relative_to_player:
                commands.at(command_slot::repeated_speed_angle).scalar_14 =
                    script_random.signed_unit() * command->operand_00;
                break;
            case BulletAimMode::random_relative_to_heading:
                commands.at(command_slot::repeated_speed_angle).scalar_14 =
                    script_random.signed_unit() * command->operand_00;
                break;
            case BulletAimMode::explicit_or_player_aim_with_random_speed: {
                float target_angle;
                if (command->operand_00 <= native_selector_min) {
                    target_angle = static_cast<float>(angle);
                } else {
                    float selected_angle;
                    if (command->operand_00 >= native_990)
                        selected_angle = context->player()->direction_to(position);
                    else
                        selected_angle = command->operand_00;
                    target_angle = selected_angle;
                }
                commands.at(command_slot::repeated_speed_angle).scalar_14 = target_angle;
                commands.at(command_slot::repeated_speed_angle).scalar_10 =
                    script_random.signed_unit() * command->operand_04 + speed;
                break;
            }
            }

            commands.at(command_slot::repeated_speed_angle).timer = 0;
            commands.at(command_slot::repeated_speed_angle).word_30 = command->operand_10_word;
            commands.at(command_slot::repeated_speed_angle).word_34 = command->operand_14_word;
            commands.at(command_slot::repeated_speed_angle).word_38 = 0;
            commands.at(command_slot::repeated_speed_angle).word_3c = command->operand_18_word;
            break;
        }
        case BulletOpcode::reflect_boundary: {
            command_flags.words.low |= boundary_reflection_active;
            commands.at(command_slot::boundary_reflection).scalar_10 = command->operand_00;
            if ((command->operand_14_word & reflection_use_command_extents) != 0) {
                commands.at(command_slot::boundary_reflection).vector_18.x = command->operand_04;
                commands.at(command_slot::boundary_reflection).vector_18.y = command->operand_08;
            } else {
                {
                    BulletExtendedCommands& default_commands = commands;
                    set_default_screen_extent_cxx14<&Vector3::x, &native_screen_rect_inner_width_384_56cda4>(default_commands);
                }
                {
                    BulletExtendedCommands& default_commands = commands;
                    set_default_screen_extent_cxx14<&Vector3::y, &native_screen_height_448_56d7c0>(default_commands);
                }
            }
            commands.at(command_slot::boundary_reflection).word_34 = command->operand_10_word;
            commands.at(command_slot::boundary_reflection).word_30 = 0;
            commands.at(command_slot::boundary_reflection).word_3c = command->operand_14_word;
            break;
        }
        case BulletOpcode::wrap_screen:
            command_flags.words.low |= screen_wrap_active;
            commands.at(command_slot::screen_wrap).word_34 = command->operand_10_word;
            commands.at(command_slot::screen_wrap).word_30 = 0;
            commands.at(command_slot::screen_wrap).word_38 = command->operand_14_word;
            break;
        case BulletOpcode::timed_wait: {
            if (command->operand_10 > 0) {
                command_flags.words.low |= timed_wait_active;
                commands.at(command_slot::timed_wait).timer = command->operand_10;
            } else {
                ++extended_command_index;
                continue;
            }
            break;
        }
        case BulletOpcode::freeze_wait: {
            if (command->operand_10 > 0) {
                command_flags.words.low |= freeze_wait_active;
                commands.at(command_slot::freeze_wait).timer = command->operand_10;
            } else {
                ++extended_command_index;
                continue;
            }
            break;
        }
        case BulletOpcode::set_edge_lifetime:
            command_flags.words.low |= edge_lifetime_active;
            commands.at(command_slot::edge_lifetime).timer =
                command->operand_10;
            commands.at(command_slot::edge_lifetime).word_30 = command->operand_14_word;
            ++extended_command_index;
            continue;
        case BulletOpcode::replace_style_or_script: {
            if ((command->operand_10_word & opcode9_enemy_animation_script_flag) != 0) {
                animation->reset();
                EnemyController* controller = context->enemy_controller();
                const std::int32_t enemy_type =
                    static_cast<std::int32_t>(command->operand_10_word & opcode9_payload_mask);
                auto* animation_file =
                    controller->animation_file(enemy_type);
                const std::int32_t enemy_script =
                    static_cast<std::int32_t>(command->operand_14_word & opcode9_payload_mask);
                Animation* const script_animation = animation;
                animation_file->load_script(script_animation, enemy_script);
                animation->base.flags.bits_0b.viewport_placement_mode = 1;
            } else {
                bullet_type = static_cast<std::int16_t>(command->operand_10_word);
                bullet_color_index = static_cast<std::int16_t>(command->operand_14) & opcode9_payload_mask;
                const float radius = bullet_radius(command->operand_10);
                size.y = radius;
                size.x = radius;
                draw_group = bullet_styles[bullet_type].draw_group;

                animation->reset();
                animation->set_field_5e0(bullet_animation_script);
                animation->user_data = this;
                context->bullet_controller()->file->load_script(
                    animation, type_to_script(command->operand_10));
                flags.bits |= circular_collision;
                animation->base.flags.bits_0b.viewport_placement_mode = 1;
                animation_handle.retire();
                if (bullet_styles[command->operand_10].child_script != 0) {
                    AnimationFile* const file = context->bullet_controller()->file;
                    const std::uint32_t child_script =
                        bullet_styles[command->operand_10].child_script;
                    animation_handle = file->spawn(
                        nullptr, static_cast<std::int32_t>(child_script),
                        position, 0.0f, -1, nullptr);
                }

                switch (static_cast<BulletCancelBehavior>(bullet_styles[bullet_type].cancel_type)) {
                case BulletCancelBehavior::color_index_pair:
                    cancel_script = static_cast<std::int32_t>(bullet_color_index) * 2 + 6;
                    break;
                case BulletCancelBehavior::per_color_script:
                    cancel_script = bullet_color_index < 8 ? bullet_cancel_scripts_by_color[bullet_color_index] : 0;
                    break;
                case BulletCancelBehavior::no_cancel_script:
                    cancel_script = -1;
                    flags.bits |= circular_collision;
                    break;
                case BulletCancelBehavior::fixed_script_12:
                    cancel_script = 0x12;
                    break;
                case BulletCancelBehavior::fixed_script_08:
                    cancel_script = 8;
                    break;
                case BulletCancelBehavior::fixed_script_0e:
                    cancel_script = 0x0e;
                    break;
                case BulletCancelBehavior::color_entry_script:
                    cancel_script = bullet_color_index < 16
                        ? static_cast<std::int32_t>(bullet_styles[bullet_type].colors[bullet_color_index].words[3])
                        : 0;
                    flags.bits |= circular_collision;
                    break;
                case BulletCancelBehavior::fixed_script_107:
                    cancel_script = 0x107;
                    flags.bits |= circular_collision;
                    break;
                case BulletCancelBehavior::fixed_script_10a:
                    cancel_script = 0x10a;
                    flags.bits |= circular_collision;
                    break;
                case BulletCancelBehavior::fixed_script_10d:
                    cancel_script = 0x10d;
                    flags.bits |= circular_collision;
                    break;
                case BulletCancelBehavior::fixed_script_116:
                    cancel_script = 0x116;
                    flags.bits |= circular_collision;
                    break;
                }
                if ((command->operand_14_word & opcode9_interrupt_animation_mode2_flag) != 0)
                    interrupt_animation_mode2(animation);
            }
            ++extended_command_index;
            continue;
        }
        case BulletOpcode::cancel_self:
            if (command->operand_10 == 1)
                cancel_script = -1;
            cancel(0);
            break;
        case BulletOpcode::play_sound:
            process_sound.request_effect_at(
                command->operand_10, position.x);
            ++extended_command_index;
            continue;
        case BulletOpcode::spawn_shot: {
            // This opcode consumes two adjacent 44-byte records. The first
            // supplies spread/count/aim data; the second contributes operand
            // 0x0C to aim selection, then type/color/cancel after cursor advance.
            {
                DebugAllocator<ShotMetadata> shot_metadata_allocator{};
                auto spawned_shot_metadata_owner =
                    std::allocate_shared<ShotMetadata>(shot_metadata_allocator);
                ShotMetadata* spawned_shot_metadata = spawned_shot_metadata_owner.get();
                ShotParameters shot_parameters;
                shot_parameters.position = position;
                spawned_shot_metadata->spread_pattern = static_cast<std::int16_t>(command->operand_10_word);
                spawned_shot_metadata->initial_command_index = command->operand_14_word;
                shot_parameters.count = static_cast<std::int16_t>(command->operand_18_word);
                shot_parameters.rows = static_cast<std::int16_t>(command->operand_1c_word);
                shot_parameters.angle = select_bullet_aim(
                    view_index, static_cast<float>(angle), position,
                    command->operand_00, command[1].operand_0c);
                shot_parameters.angle_step = command->operand_04;
                shot_parameters.speed = native_selector_min >= command->operand_08
                    ? speed : command->operand_08;
                shot_parameters.speed_step = command->operand_0c;
                command += 1;
                ++extended_command_index;
                shot_parameters.type = command->operand_10_word;
                shot_parameters.color = command->operand_14_word;
                const std::uint32_t cancel_after_fire = command->operand_18_word;
                // Copy only the command program. The new metadata keeps its
                // constructor sound defaults (21 / 38): fire() plays sound,
                // while BulletEmitter assigns alternate_sound to each Bullet.
                spawned_shot_metadata->commands = metadata.get()->commands;
                context->bullet_controller()->fire(
                    shot_parameters, std::move(spawned_shot_metadata_owner));
                ++extended_command_index;
                if (cancel_after_fire != 0) {
                    cancel(0);
                    continue;
                }
            }
            continue;
        }
        case BulletOpcode::create_laser: {
            switch (static_cast<LaserCreationKind>(command->operand_10_word)) {
            case LaserCreationKind::line: {
                {
                    LaserType0Parameters line_laser_parameters;
                    line_laser_parameters.commands = metadata.get()->commands;
                    line_laser_parameters.position = position;
                    line_laser_parameters.type = command->operand_14_word;
                    line_laser_parameters.color = command->operand_18_word;
                    const std::uint32_t cancel_after_create = command->operand_1c_word;
                    const float aim_deviation = command[1].operand_0c;
                    const float aim_direction_code = command->operand_00;
                    line_laser_parameters.angle = select_bullet_aim(
                        view_index, static_cast<float>(angle), position,
                        aim_direction_code, aim_deviation);
                    line_laser_parameters.speed = native_selector_min >= command->operand_04
                        ? speed : command->operand_04;
                    line_laser_parameters.initial_length = command->operand_08;
                    line_laser_parameters.length = command->operand_0c;
                    // The next record carries initial/motion sounds, target
                    // length, width, radial offset and the child command index.
                    command += 1;
                    ++extended_command_index;
                    line_laser_parameters.flags |= laser_type0_flag_bit_0;
                    line_laser_parameters.initial_sound = command->operand_10_word;
                    line_laser_parameters.motion_sound = command->operand_14_word;
                    line_laser_parameters.length_limit = command->operand_00;
                    line_laser_parameters.width = command->operand_04;
                    line_laser_parameters.radial_offset = command->operand_08;
                    line_laser_parameters.command_index = command->operand_18_word;
                    context->laser_controller()->create_laser(0, &line_laser_parameters);
                    ++extended_command_index;
                    if (cancel_after_create != 0) {
                        cancel(0);
                        continue;
                    }
                }
                break;
            }
            case LaserCreationKind::infinite: {
                {
                    LaserType1Parameters infinite_laser_parameters;
                    infinite_laser_parameters.commands = metadata.get()->commands;
                    // Packed bit 0 makes the Infinite laser follow the selected enemy.
                    infinite_laser_parameters.flags = command->operand_1c_word & opcode27_type1_flags_mask;
                    // Bit 1 is forwarded to Type-0 bit 0 when segments split.
                    infinite_laser_parameters.flags |= laser_type1_child_segment_flag;
                    infinite_laser_parameters.position = position;
                    infinite_laser_parameters.type = command->operand_14_word;
                    infinite_laser_parameters.color = command->operand_18_word;
                    const std::int32_t cancel_after_create =
                        static_cast<std::int32_t>(command->operand_1c_word & opcode27_type1_cancel_after_create_mask) >> 16;
                    infinite_laser_parameters.command_index = static_cast<std::int32_t>(command->operand_1c_word & opcode27_type1_command_index_mask) >> 8;
                    float target_angle;
                    if (native_selector_min >= command->operand_00) {
                        target_angle = static_cast<float>(angle);
                    } else {
                        float selected_angle;
                        if (command->operand_00 >= native_selector_player_lo &&
                            command->operand_00 < native_selector_player_hi)
                            selected_angle = context->player()->direction_to(position);
                        else
                            selected_angle = command->operand_00;
                        target_angle = selected_angle;
                    }
                    infinite_laser_parameters.angle = target_angle;
                    infinite_laser_parameters.growth_speed = native_selector_min >= command->operand_04
                        ? speed : command->operand_04;
                    infinite_laser_parameters.length = command->operand_08;
                    infinite_laser_parameters.length_limit = command->operand_0c;
                    // The continuation record supplies the four phase timers
                    // and the Infinite laser's width/radial offset.
                    command += 1;
                    ++extended_command_index;
                    infinite_laser_parameters.sound = 0x12;
                    infinite_laser_parameters.alternate_sound = -1;
                    infinite_laser_parameters.delay = static_cast<std::int32_t>(command->operand_10_word);
                    infinite_laser_parameters.grow_time = static_cast<std::int32_t>(command->operand_14_word);
                    infinite_laser_parameters.sustain_time = static_cast<std::int32_t>(command->operand_18_word);
                    infinite_laser_parameters.shrink_time = static_cast<std::int32_t>(command->operand_1c_word);
                    infinite_laser_parameters.width = command->operand_00;
                    infinite_laser_parameters.radial_offset = command->operand_04;
                    context->laser_controller()->create_laser(1, &infinite_laser_parameters);
                    ++extended_command_index;
                    if (cancel_after_create != 0) {
                        cancel(0);
                        continue;
                    }
                }
                break;
            }
            default:
                // The native default edge returns to the command-loop head
                // without advancing the cursor; preserve this retry behavior.
                break;
            }
            continue;
        }
        case BulletOpcode::set_script_parameter:
            script_parameter = command->operand_10_word;
            ++extended_command_index;
            continue;
        case BulletOpcode::repeat_from_index: {
            if (command->operand_14 <= 0) {
                extended_command_index = command->operand_10_word;
            } else if (command_loop_remaining == 0) {
                command_loop_remaining = command->operand_14;
                extended_command_index = command->operand_10_word;
            } else if (command_loop_remaining == 1) {
                command_loop_remaining = 0;
                break;
            } else {
                --command_loop_remaining;
                extended_command_index = command->operand_10_word;
            }
            continue;
        }
        case BulletOpcode::set_collision_cooldown:
            collision_cooldown = static_cast<std::int32_t>(command->operand_10_word);
            break;
        case BulletOpcode::home_velocity:
            command_flags.words.low |= homing_velocity_active;
            commands.at(command_slot::homing_velocity).scalar_10 = command->operand_00;
            commands.at(command_slot::homing_velocity).scalar_14 = command->operand_04;
            commands.at(command_slot::homing_velocity).vector_24.x = command->operand_08;
            commands.at(command_slot::homing_velocity).timer = 0;
            commands.at(command_slot::homing_velocity).word_30 = command->operand_10_word;
            break;
        case BulletOpcode::interpolate_position: {
            command_flags.words.low |= position_interpolation_active;
            commands.at(command_slot::position_interpolation).vector_24.x = command->operand_00;
            commands.at(command_slot::position_interpolation).vector_24.y = command->operand_04;
            if ((command->operand_14_word & interpolation_relative_endpoint) != 0)
                commands.at(command_slot::position_interpolation).vector_24 += position;
            commands.at(command_slot::position_interpolation).scalar_10 = speed;
            commands.at(command_slot::position_interpolation).vector_24.z = 0.0f;
            commands.at(command_slot::position_interpolation).word_30 = command->operand_10_word;
            commands.at(command_slot::position_interpolation).word_34 = command->operand_14_word & interpolation_mode_mask;
            commands.at(command_slot::position_interpolation).timer = 0;
            interpolation_420.set_start(position);
            interpolation_420.set_end(commands.at(command_slot::position_interpolation).vector_24);
            interpolation_420.set_tangent_start(native_zero_position);
            interpolation_420.set_tangent_end(native_zero_position);
            interpolation_420.set_duration(
                static_cast<std::int32_t>(command->operand_10_word));
            interpolation_420.set_mode(
                static_cast<std::int32_t>(command->operand_14_word & interpolation_mode_mask));
            interpolation_420.reset_timer();
            break;
        }
        case BulletOpcode::set_velocity: {
            if (command->operand_00 >= immediate_player_angle_threshold) {
                angle = add_angles(
                    context->player()->direction_to(position),
                    command->operand_00 - immediate_player_angle_origin);
            } else if (command->operand_00 >= native_minus_990) {
                angle = command->operand_00;
            }
            if (command->operand_04 >= native_minus_990)
                speed = command->operand_04;
            polar(velocity, static_cast<float>(angle), speed);
            ++extended_command_index;
            continue;
        }
        case BulletOpcode::configure_translation:
            command_flags.words.low &= ~translation_active;
            polar(commands.at(command_slot::translation).vector_24, command->operand_00, command->operand_04);
            commands.at(command_slot::translation).vector_24.z = 0.0f;
            commands.at(command_slot::translation).scalar_14 = command->operand_00;
            commands.at(command_slot::translation).scalar_10 = command->operand_04;
            commands.at(command_slot::translation).word_30 = command->operand_10_word;
            commands.at(command_slot::translation).timer = 0;
            break;
        case BulletOpcode::set_blend_mode:
            if (command->operand_10_word == static_cast<std::uint32_t>(BulletBlendMode::reverse_subtract))
                set_animation_flag_byte_01_two(animation);
            else if (command->operand_10_word == static_cast<std::uint32_t>(BulletBlendMode::additive))
                set_animation_flag_byte_01_one(animation);
            else
                set_animation_flag_byte_01_zero(animation);
            ++extended_command_index;
            continue;
        case BulletOpcode::configure_scale_interpolation:
            command_flags.words.low &= ~scale_interpolation_active;
            interpolation_474.set_start(command->operand_00);
            interpolation_474.set_end(command->operand_04);
            interpolation_474.set_tangent_start(0.0f);
            interpolation_474.set_tangent_end(0.0f);
            interpolation_474.set_duration(
                static_cast<std::int32_t>(command->operand_10_word));
            interpolation_474.set_mode(
                static_cast<std::int32_t>(command->operand_14_word));
            interpolation_474.reset_timer();
            flags.bits |= scaled_collision;
            ++extended_command_index;
            continue;
            // Preserve the native switch-exit edge emitted by /Od even though
            // the preceding continue makes this break unreachable at runtime.
            break;
        case BulletOpcode::save_motion_state: {
            commands.at(command_slot::saved_motion).vector_18 = position;
            commands.at(command_slot::saved_motion).scalar_14 = static_cast<float>(angle);
            commands.at(command_slot::saved_motion).scalar_10 = speed;
            ++extended_command_index;
            continue;
        }
        case BulletOpcode::spawn_enemy: {
            EnemySpawn parameters;
            parameters.position = position;
            parameters.health = 10000;
            parameters.identifier = 0;
            parameters.base_pattern_kind = 0;
            parameters.script_variables.script_integer_0 = command->operand_10_word;
            parameters.script_variables.script_integer_1 = command->operand_14_word;
            parameters.script_variables.script_integer_2 = command->operand_18_word;
            parameters.script_variables.script_integer_3 = command->operand_1c_word;
            parameters.script_variables.script_float_0 = command->operand_00;
            parameters.script_variables.script_float_1 = command->operand_04;
            parameters.script_variables.script_float_2 = command->operand_08;
            parameters.script_variables.script_float_3 = command->operand_0c;
            context->enemy_controller()->create(command->script, parameters, nullptr);
            break;
        }
        case BulletOpcode::set_draw_group:
            draw_group = command->operand_10_word;
            ++extended_command_index;
            continue;
        case BulletOpcode::set_collision_radius: {
            if (command->operand_00 < 0.0f) {
                const float radius = bullet_radius(bullet_type);
                size.y = radius;
                size.x = radius;
            } else {
                size.y = command->operand_00;
                size.x = size.y;
            }
            break;
        }
        case BulletOpcode::set_graze_visual_suppression:
            // The one-bit view preserves every other flag and truncates the
            // raw operand to its low bit, matching the native bit-33 update.
            command_flags.fields.high_bit_1 = command->operand_10_word;
            [[fallthrough]];
        case BulletOpcode::reserved_5:
        case BulletOpcode::reserved_14:
        case BulletOpcode::reserved_28:
            break;
        }
        // Keep the primary switch without a default: the native unsigned
        // range-check edge joins this shared increment tail directly.
        ++extended_command_index;
    }
}
} // namespace th20
