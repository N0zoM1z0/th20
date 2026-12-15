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

// The queued record owns the real shared metadata value through shared_ptr.
// Queue access/factory implementations remain open.
struct EnemyQueuedRecord {
    std::shared_ptr<ShotMetadata> owner;
    ShotParameters parameters;
    std::uint32_t command_cursor;
    FVector offset, absolute_origin;
    EnemyQueuedRecord();
    EnemyQueuedRecord& operator=(const EnemyQueuedRecord& source);
};

// Native phase configuration writes two independently terminated 64-byte names.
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
                rectangular_hitbox:1, no_damage_flash:1, upper:18;
        } script_bits;
    };
    union {
        std::uint32_t state_word;
        struct {
            std::uint32_t low:3, spawn_mirrored:1, middle:6, viewport_relative:1,
                untargetable:1, bomb_shield:1, shield_and_warning_bits:2, periodic_flash:1, upper:16;
        } state_bits;
    };
    union {
        std::uint32_t extra_state_word;
        struct {
            std::uint32_t stone_player_index:2, link_spawned_children:1, follow_parent:1,
                damage_marked:1, special_drop_forfeited:1, upper:26;
        } extra_state_bits;
    };
};

// Actual 752-byte subobject at EnemyInf+88. Neutral scalar names retain unresolved
// roles. The update callback uses the observed single-inheritance member ABI.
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
    // Native callback-table targets used by EnemyInf ECL opcode 629.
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
    // Partial natural-C++ entry for the 41,967B 0x48C010 opcode boss.
    // Movement 400-448 and independently reconstructed opcode families are
    // wired; the remaining inline switch cases are still an open frontier.
    int execute_opcode();
    // Original 305B ensure-only and 396B COW queued record/metadata pair
    // selectors. They return raw record and value pointers, NOT a shared_ptr.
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
