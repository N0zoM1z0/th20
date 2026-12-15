#pragma once

#include "EclRuntime.hpp"
#include "EnemySpawn.hpp"
#include "EnemyState.hpp"
#include <functional>

namespace th20 {

class SprtGroupInf;

struct EnemyFlags { std::uint32_t bits; };

// Native construction and initialization establish these subobjects.
// Destruction and the whole opcode dispatcher remain open.
} // namespace th20

class EnemyInf : public th20::SptInf {
public:
    th20::EnemyFlags flags;
    th20::IntrusiveLink<::EnemyInf> controller_link;
    th20::EnemyState state;
    th20::EnemySpawn spawn_parameters;
    th20::IntrusiveList<::EnemyInf> children;
    th20::IntrusiveLink<::EnemyInf> parent_link;
    std::function<std::int32_t(EnemyInf*)> callback;
    std::int32_t player_index;
    th20::Context* context;

    EnemyInf() noexcept;
    th20::EnemyHealth* health_value();
    bool reward_multiplier_enabled();
    bool hud_hidden();
    std::int32_t is_tangible();
    std::int32_t has_hurtbox();
    void set_special_drop_forfeited(std::uint32_t value);
    void set_damage_marker(std::uint32_t value);
    ~EnemyInf() override;
    ::EnemyInf* parent();
    bool bomb_drop_disabled();
    // Native +0x88 view; the 19-byte code head is shared with
    // Session::player_table and receives no duplicate physical byte credit.
    th20::EnemyState& state_value();
    th20::FVector& position_ref();
    th20::EnemyCounters& stone_counters();
    th20::EnemyPattern& stone_pattern();
    void set_defeat_callback(std::function<std::int32_t(EnemyInf*)> action);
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
    th20::EnemyHandle identifier_value();
    std::int32_t integer_argument_value(std::int32_t index, std::int32_t value);
    float float_argument_value(std::int32_t index, float value);
    void select_context(std::int32_t index);
    void configure_phase(std::uint32_t index, std::int32_t life,
                         std::int32_t time, const char* name);
    void configure_timeout(std::uint32_t index, const char* name);
    void initialize(std::int32_t index, const char* name);
    int tick();
    int apply_spawn(const th20::EnemySpawn& parameters);
    const char* check_life_phase();
    const char* check_timed_phase();
    // Complete defeat protocol; native resource/record interfaces remain separate.
    std::int32_t defeat();
    bool damage_marked();
    th20::SprtGroupInf* animation_file(std::int32_t index);
    th20::SprtInf* animation(std::int32_t index);
};

namespace th20 {

#if defined(_M_IX86)
static_assert(sizeof(EnemyInf) == 0x428);
static_assert(offsetof(EnemyInf, controller_link) == 0x74);
static_assert(offsetof(EnemyInf, state) == 0x88);
static_assert(offsetof(EnemyInf, spawn_parameters) == 0x378);
static_assert(offsetof(EnemyInf, children) == 0x3cc);
static_assert(offsetof(EnemyInf, parent_link) == 0x3e4);
static_assert(offsetof(EnemyInf, callback) == 0x3f8);
static_assert(offsetof(EnemyInf, player_index) == 0x420);
static_assert(offsetof(EnemyInf, context) == 0x424);
#endif

} // namespace th20
