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

struct Enemy;
struct Context;
struct EnemyMeshOwner;

struct EnemyAnimationLink {
    AnimationHandle handle;
    Vector3 offset;
    std::int32_t parent;
    EnemyAnimationLink();
    // Native 0x00450120 resolves the leading handle word and clears
    // Animation flag bit zero recursively when the pooled handle is live.
    void clear_flag0_recursively();
};

// The queued record owns the real shared metadata value through shared_ptr.
// Queue access/factory implementations remain open.
struct EnemyQueuedRecord {
    std::shared_ptr<ShotMetadata> owner;
    ShotParameters parameters;
    std::uint32_t field_30;
    Vector3 vector_34, vector_40;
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
        std::uint32_t word_00;
        struct {
            std::uint32_t bit_0:1, bit_1:1, bit_2:1, bit_3:1, bit_4:1, bit_5:1, bit_6:1,
                bit_7:1, bit_8:1, bit_9:1, bit_10:1, bit_11:1, bit_12:1, bit_13:1, upper:18;
        } fields_00;
    };
    union {
        std::uint32_t word_04;
        struct {
            std::uint32_t low:3, spawn_mirrored:1, middle:6, viewport_relative:1,
                bit_11:1, bit_12:1, bits_13_14:2, bit_15:1, upper:16;
        } fields_04;
    };
    union {
        std::uint32_t word_08;
        struct {
            std::uint32_t stone_player_index:2, bit_2:1, bit_3:1,
                damage_marked:1, bit_5:1, upper:26;
        } fields_08;
    };
};

// Actual 752-byte subobject at Enemy+88. Neutral scalar names retain unresolved
// roles. The update callback uses the observed single-inheritance member ABI.
struct EnemyState {
    EnemyHandle identifier, identifier_04;
    Enemy* entity;
    std::pmr::vector<EnemyAnimationLink> animations;
    std::int32_t field_1c, field_20, field_24, field_28, field_2c, field_30, field_34;
    float field_38, field_3c, field_40;
    std::int32_t field_44, field_48;
    float field_4c;
    std::int32_t field_50, field_54, field_58;
    Vector2 bounds_5c, bounds_64;
    Vector3 vector_6c;
    EnemyCounters counters;
    Timer timer_a8, timer_b8;
    Motion motion_c8, motion_110;
    std::pmr::vector<EnemyMovement> movements;
    std::pmr::forward_list<EnemyQueuedRecord> queued;
    Vector2 vector_170;
    EnemyBounds bounds_178;
    Identifier32 identifier_188;
    EnemyHealth health;
    EnemyPattern pattern;
    std::int32_t field_250, field_254, field_258, field_25c, field_260;
    std::int32_t field_264, field_268, field_26c, field_270;
    float field_274;
    std::int32_t field_278, field_27c, field_280, field_284;
    Timer timer_288, timer_298, timer_2a8;
    std::pmr::vector<EnemyPhase> phases;
    EnemyStateFlags flags;
    EnemyMeshOwner* mesh;
    using DamageCallback = int (EnemyState::*)(int);
    using CollisionCallback = void (EnemyState::*)();
    std::uint32_t field_2d8;
    DamageCallback damage_callback;
    int (EnemyState::*update_callback)();
    CollisionCallback collision_callback;
    std::uint32_t field_2e8;
    Context* context;

    EnemyState();
    ~EnemyState();
    int initialize();
    // Actual 4A8260 whole tick is retained as a private nonexact candidate.
    int tick();
    int advance_scripts();
    int update_damage();
    // Native callback-table targets used by Enemy ECL opcode 629.
    int clear_bullets_in_animation_rectangle();
    int clear_all_bullets_for_enemy_clear();
    void combine_movements();
    EnemyHandle identifier_value() const;
    bool is_spawn_mirrored() const;
    bool flag_04_bit_30();
    bool flag_00_bit_0();
    bool flag_00_bit_5();
    bool flag_04_bit_11();
    bool flag_04_bit_10();
    std::int32_t targeting_disabled();
    int update_movements();
    void update_mesh();
    Vector3& position_ref();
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
static_assert(offsetof(EnemyQueuedRecord, vector_34) == 0x34);
static_assert(offsetof(EnemyQueuedRecord, vector_40) == 0x40);
static_assert(sizeof(EnemyState) == 752);
static_assert(sizeof(decltype(EnemyState::update_callback)) == 4);
static_assert(offsetof(EnemyState, damage_callback) == 0x2dc);
static_assert(offsetof(EnemyState, update_callback) == 0x2e0);
static_assert(offsetof(EnemyState, collision_callback) == 0x2e4);
static_assert(offsetof(EnemyState, entity) == 8);
static_assert(offsetof(EnemyState, animations) == 0xc);
static_assert(offsetof(EnemyState, field_38) == 0x38);
static_assert(offsetof(EnemyState, counters) == 0x78);
static_assert(offsetof(EnemyState, motion_110) == 0x110);
static_assert(offsetof(EnemyState, movements) == 0x158);
static_assert(offsetof(EnemyState, queued) == 0x168);
static_assert(offsetof(EnemyState, bounds_178) == 0x178);
static_assert(offsetof(EnemyState, health) == 0x18c);
static_assert(offsetof(EnemyState, pattern) == 0x1a8);
static_assert(offsetof(EnemyState, phases) == 0x2b8);
static_assert(offsetof(EnemyState, flags) == 0x2c8);
static_assert(offsetof(EnemyState, context) == 0x2ec);
#endif

} // namespace th20
