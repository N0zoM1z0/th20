#pragma once

#include "AnimationHandle.hpp"
#include "BulletValues.hpp"
#include "EnemyCounters.hpp"
#include "EnemyHealth.hpp"
#include "EnemyMovement.hpp"
#include "EnemyPattern.hpp"
#include "Identifier32.hpp"
#include "EnemyHandle.hpp"
#include "ShotMetadata.hpp"
#include <cstddef>
#include <cstdint>
#include <forward_list>
#include <memory>
#include <memory_resource>
#include <utility>
#include <vector>

namespace th20 {

struct Context;
struct EnemyMeshOwner;

struct EnemyAnimationLink {
    SprtID handle;
    FVector offset;
    std::int32_t parent;
    EnemyAnimationLink();
};

// A queued shot record; it shares its metadata through shared_ptr.
struct EnemyQueuedRecord {
    std::shared_ptr<ShotMetadata> owner;
    ShotParameters parameters;
    std::uint32_t command_cursor;
    FVector offset, absolute_origin;
    EnemyQueuedRecord();
    EnemyQueuedRecord& operator=(const EnemyQueuedRecord& source);
};

// Phase configuration with two separately terminated 64-byte script names.
struct EnemyPhase {
    std::int32_t life = -1, time = -1;
    char script[64]{}, timeout_script[64]{};
};

struct EnemyBounds {
    float x, y, width, height;
    EnemyBounds();
};

struct EnemyStateFlags {
    union {
        std::uint32_t script_word;
        struct {
            std::uint32_t hurtbox_disabled:1, hitbox_disabled:1, survives_offscreen_x:1,
                survives_offscreen_y:1, invincible:1, intangible:1, unread_script_flag:1,
                immortal:1, always_cleared:1, grazeable:1, clear_exempt:1, bomb_defeats:1,
                rectangular_hitbox:1, no_damage_flash:1, :18;
        } script_bits;
    };
    union {
        std::uint32_t state_word;
        struct {
            std::uint32_t entered_screen:1, movement_limited:1, ticked_this_frame:1, spawn_mirrored:1,
                directional_animation:1, damaged_this_frame:1, exempt_from_clear:1, boss:1,
                phase_timed_out:1, marked_for_release:1, viewport_relative:1, untargetable:1,
                bomb_shield:1, bomb_shield_active:1, low_health_warning:1, periodic_flash:1,
                was_slowed:1, :1, excluded_from_enemy_count:1, :6, cleared_on_bomb_check:1,
                scripts_advanced_this_frame:1, survives_defeat_subroutine:1,
                counted_as_marked:1, :1, stone_enemy:1, :1;
        } state_bits;
    };
    union {
        std::uint32_t extra_state_word;
        struct {
            std::uint32_t stone_player_index:2, link_spawned_children:1, follow_parent:1,
                damage_marked:1, special_drop_forfeited:1, on_screen:1, :25;
        } extra_state_bits;
    };
};

// 752-byte enemy state, stored as EnemyInf::state. The update callback is a
// single-inheritance member function pointer.
struct EnemyState {
    EnemyHandle identifier, parent_identifier;
    EnemyInf* entity;
    std::pmr::vector<EnemyAnimationLink> animations;
    std::int32_t animation_file_index, main_animation_file, main_animation_script, base_animation_script, horizontal_direction, clear_group, animation_layer;
    float collision_rotation, slowdown, unread_float_after_slowdown;
    std::int32_t movement_slot, pending_damage;
    float bomb_damage_scale;
    std::int32_t difficulty, bomb_animation_script, saved_animation_script;
    Vector2 hurtbox_size, hitbox_size;
    FVector damage_source;
    EnemyCounters counters;
    Timer phase_timer, lifetime_timer;
    Motion previous_motion, combined_motion;
    std::pmr::vector<EnemyMovement> movements;
    std::pmr::forward_list<EnemyQueuedRecord> queued;
    Vector2 main_animation_extent;
    EnemyBounds movement_limit;
    Identifier32 spawn_identifier;
    EnemyHealth health;
    EnemyPattern pattern;
    std::int32_t defeat_sound, defeat_effect_script, defeat_effect_file, damage_flash_timer, unread_after_damage_flash;
    std::int32_t damage_sound, hit_feedback_amount, defeat_feedback_amount, boss_index;
    float shot_safe_distance_squared;
    std::int32_t defeat_reward, defeat_subroutine, section, section_credit;
    Timer invulnerable_timer, hitbox_disabled_timer, recent_damage_timer;
    std::pmr::vector<EnemyPhase> phases;
    EnemyStateFlags flags;
    EnemyMeshOwner* mesh;
    using DamageCallback = int (EnemyState::*)(int);
    using CollisionCallback = void (EnemyState::*)();
    std::uint32_t update_callback_mode;
    DamageCallback damage_callback;
    int (EnemyState::*update_callback)();
    CollisionCallback collision_callback;
    std::uint32_t view_index;
    Context* context;

    EnemyState();
    ~EnemyState();
    void select_context(std::int32_t index);
    int initialize();
    int tick();
    int advance_scripts();
    int update_damage();
    // Callback-table targets used by ECL opcode 629.
    int clear_bullets_in_animation_rectangle();
    int clear_all_bullets_for_enemy_clear();
    void combine_movements();
    EnemyHandle identifier_value() const;
    bool is_spawn_mirrored() const;
    bool is_stone_enemy();
    bool is_hurtbox_disabled();
    bool is_intangible();
    bool is_untargetable();
    bool is_viewport_relative();
    std::int32_t targeting_disabled();
    int update_movements();
    void update_mesh();
    FVector& position_ref();
    EnemyHealth& health_ref();
    // ECL opcode interpreter (0x0048C010).
    int execute_opcode();
    // Queued record/metadata selectors: shared_shot only ensures the record
    // exists, writable_shot copies shared metadata first. Both return raw
    // pointers, not a shared_ptr.
    std::pair<EnemyQueuedRecord*, ShotMetadata*> shared_shot(std::uint32_t index);
    std::pair<EnemyQueuedRecord*, ShotMetadata*> writable_shot(std::uint32_t index);
    void change_animation();
    int spawn_animation();
    int spawn_from_opcode();
    std::int32_t integer_argument_value(std::int32_t index, std::int32_t value);
    float float_argument_value(std::int32_t index, float value);
    std::int32_t integer_argument(std::int32_t index);
    float float_argument(std::int32_t index);
    std::int32_t* integer_argument_destination(std::int32_t index);
    float* float_argument_destination(std::int32_t index);
};

static_assert(sizeof(EnemyPhase) == 136);
static_assert(offsetof(EnemyPhase, script) == 8);
static_assert(offsetof(EnemyPhase, timeout_script) == 0x48);
static_assert(sizeof(EnemyBounds) == 16);
static_assert(sizeof(EnemyStateFlags) == 12);
static_assert(sizeof(EnemyAnimationLink) == 20);
#if defined(_M_IX86)
static_assert(sizeof(EnemyQueuedRecord) == 76);
static_assert(offsetof(EnemyQueuedRecord, parameters) == 8);
static_assert(offsetof(EnemyQueuedRecord, offset) == 0x34);
static_assert(offsetof(EnemyQueuedRecord, absolute_origin) == 0x40);
static_assert(sizeof(EnemyState) == 752);
static_assert(sizeof(decltype(EnemyState::update_callback)) == 4);
static_assert(offsetof(EnemyState, damage_callback) == 0x2dc);
static_assert(offsetof(EnemyState, update_callback) == 0x2e0);
static_assert(offsetof(EnemyState, collision_callback) == 0x2e4);
static_assert(offsetof(EnemyState, entity) == 8);
static_assert(offsetof(EnemyState, animations) == 0xc);
static_assert(offsetof(EnemyState, collision_rotation) == 0x38);
static_assert(offsetof(EnemyState, counters) == 0x78);
static_assert(offsetof(EnemyState, combined_motion) == 0x110);
static_assert(offsetof(EnemyState, movements) == 0x158);
static_assert(offsetof(EnemyState, queued) == 0x168);
static_assert(offsetof(EnemyState, movement_limit) == 0x178);
static_assert(offsetof(EnemyState, health) == 0x18c);
static_assert(offsetof(EnemyState, pattern) == 0x1a8);
static_assert(offsetof(EnemyState, phases) == 0x2b8);
static_assert(offsetof(EnemyState, flags) == 0x2c8);
static_assert(offsetof(EnemyState, context) == 0x2ec);
#endif

} // namespace th20
