#pragma once

#include "EclRuntime.hpp"
#include "EnemySpawn.hpp"
#include "EnemyState.hpp"
#include <functional>

namespace th20 {

class AnimationFile;

struct EnemyFlags { std::uint32_t bits; };

// Native construction and initialization establish these subobjects.
// Destruction and the whole opcode dispatcher remain open.
struct Enemy : EclManager {
    EnemyFlags flags;
    IntrusiveLink<Enemy> controller_link;
    EnemyState state;
    EnemySpawn spawn_parameters;
    IntrusiveList<Enemy> children;
    IntrusiveLink<Enemy> parent_link;
    std::function<void(Enemy*)> callback;
    std::int32_t player_index;
    Context* context;

    Enemy() noexcept;
    EnemyHealth* health_value();
    bool reward_multiplier_enabled();
    bool hud_hidden();
    std::int32_t hud_flag5_clear();
    std::int32_t hud_flag0_clear();
    void set_flag08_bit5(std::uint32_t value);
    void set_damage_marker(std::uint32_t value);
    ~Enemy() override;
    Enemy* parent();
    bool bomb_drop_disabled();
    // Native +0x88 view; the 19-byte code head is shared with
    // Session::player_table and receives no duplicate physical byte credit.
    EnemyState& state_value();
    Vector3& position_ref();
    EnemyCounters& stone_counters();
    EnemyPattern& stone_pattern();
    std::int32_t targeting_disabled();
    std::int32_t execute_opcode() override;
    std::int32_t read_integer(std::int32_t index) override;
    std::int32_t* integer_destination(std::int32_t index) override;
    float read_float(std::int32_t index) override;
    float* float_destination(std::int32_t index) override;
    std::int32_t integer_argument(std::int32_t index);
    float float_argument(std::int32_t index);
    std::int32_t* integer_argument_destination(std::int32_t index);
    float* float_argument_destination(std::int32_t index);
    EnemyHandle identifier_value();
    std::int32_t integer_argument_value(std::int32_t index, std::int32_t value);
    float float_argument_value(std::int32_t index, float value);
    void select_context(std::int32_t index);
    void configure_phase(std::uint32_t index, std::int32_t life,
                         std::int32_t time, const char* name);
    void configure_timeout(std::uint32_t index, const char* name);
    void initialize(std::int32_t index, const char* name);
    int tick();
    int apply_spawn(const EnemySpawn& parameters);
    const char* check_life_phase();
    const char* check_timed_phase();
    // Complete defeat protocol; native resource/record interfaces remain separate.
    std::int32_t defeat();
    bool damage_marked();
    AnimationFile* animation_file(std::int32_t index);
    Animation* animation(std::int32_t index);
};

#if defined(_M_IX86)
static_assert(sizeof(Enemy) == 0x428);
static_assert(offsetof(Enemy, controller_link) == 0x74);
static_assert(offsetof(Enemy, state) == 0x88);
static_assert(offsetof(Enemy, spawn_parameters) == 0x378);
static_assert(offsetof(Enemy, children) == 0x3cc);
static_assert(offsetof(Enemy, parent_link) == 0x3e4);
static_assert(offsetof(Enemy, callback) == 0x3f8);
static_assert(offsetof(Enemy, player_index) == 0x420);
static_assert(offsetof(Enemy, context) == 0x424);
#endif

} // namespace th20
