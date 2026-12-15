#pragma once
#include "AnimationFile.hpp"
#include "Enemy.hpp"
#include "EnemyHandle.hpp"
#include "TaskInfo.hpp"
#include <memory_resource>
#include <array>
#include <string>
#include <vector>
namespace th20 {
using EnemyHandles = std::array<EnemyHandle,16>;
// Native construction zeros this word; bit zero is independently writable.
// Its broader role remains unknown.
struct EnemyDataWord {
    union {
        std::uint32_t value;
        struct { std::uint32_t bit_0:1, upper:31; } bits;
    };
};
struct EnemyData {
    EnemyCounters counters;
    std::uint32_t field_30, field_34, field_38, field_3c, field_40;
    EnemyHandles handles;
    EnemyDataWord field_84;
    std::uint32_t field_88;
    Timer timer_8c;
    std::uint32_t field_9c, field_a0;
    EnemyData();
};
} // namespace th20

// Native global task class (RTTI: .?AVEnemyCtrlInf@@).
class EnemyCtrlInf : public th20::TaskInf {
public:
    th20::EnemyData data;
    std::pmr::vector<std::pmr::string> loaded_names;
    std::uint32_t field_c4, field_c8;
    std::int32_t field_cc;
    th20::Timer timer_d0;
    std::uint32_t field_e0;
    std::array<th20::SprtGroupInf*,8> animation_files;
    th20::SptResourceInf* loader;
    th20::IntrusiveList<::EnemyInf> enemies;
    std::uint32_t field_120, field_124;
    th20::Angle angle_128;
    std::int32_t player_index;
    th20::Context* context;
    EnemyCtrlInf() noexcept;
    ~EnemyCtrlInf() override;
    th20::SprtGroupInf* animation_file(std::int32_t index);
    th20::SprtGroupInf* set_animation_file(std::uint32_t index, th20::SprtGroupInf* file);
    // A checked handle slot resolves through player 0.
    std::uint32_t hud_disabled();
    ::EnemyInf* selected(std::uint32_t index);
    void set_selected(std::uint32_t index, ::EnemyInf* enemy);
    void set_field_84_bit_0(std::uint32_t input);
    void set_field_88(std::uint32_t value);
    ::EnemyInf* find(std::uint32_t identifier);
    bool has_identifier(std::uint32_t identifier);
    th20::EnemyHandle nearest_target(const th20::FVector& position, float radius);
    th20::IntrusiveList<::EnemyInf>& enemy_list();
    bool graze_reward_active();
    std::int32_t count() const;
    std::int32_t visible_enemy_count();
    ::EnemyInf* first_reward_target();
    std::int32_t data_field_38_value() const;
    std::int32_t data_field_3c_value() const;
    std::int32_t data_field_40_value() const;
    std::int32_t capacity() const;
    ::EnemyInf* create(const char* name, const th20::EnemySpawn& parameters, ::EnemyInf* parent);
    void notify_player_death();
    std::int32_t update();
    std::int32_t draw();
    std::int32_t initialize(std::int32_t index, const char* filename);
    void bind_player(std::int32_t index);
    void forget(::EnemyInf* enemy);
    void add_field_48(std::int32_t amount);
    void set_field_50(std::uint32_t value);
    void clear();
    void retire_for_transition();
    std::int32_t reset_for_stage(const char* filename);
    void clear_matching(std::int32_t field_30);
    void clear_variant_565();
    void clear_variant_573();
    void set_angle_128(float angle);
    th20::SptResourceInf* script_loader() const;
    std::uint32_t generation() const;
    std::uint32_t previous_generation() const;
    std::uint32_t advance_generation();
    void advance_477f40(std::int32_t delta);
};

namespace th20 {
// Actual process generation words; production initialization remains open.
extern std::uint32_t current_enemy_generation, previous_enemy_generation;
// Actual cdecl player/context lookup through the reconstructed process Session.
EnemyCtrlInf* enemy_controller(std::int32_t index);
EnemyCtrlInf* create_enemy_controller(std::int32_t index, const char* filename);
// Four process script words; original global initialization remains open.
extern std::int32_t enemy_script_globals[4];
#if defined(_M_IX86)
static_assert(sizeof(EnemyData)==0xa4);
static_assert(offsetof(EnemyData, handles)==0x44);
static_assert(offsetof(EnemyData, field_84)==0x84);
static_assert(sizeof(EnemyCtrlInf)==0x134);
static_assert(offsetof(EnemyCtrlInf,animation_files)==0xe4);
static_assert(offsetof(EnemyCtrlInf,context)==0x130);
static_assert(offsetof(EnemyCtrlInf,data) + offsetof(EnemyData,field_88) == 0x98);
#endif
}
