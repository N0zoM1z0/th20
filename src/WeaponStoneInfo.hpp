#pragma once
#include "TaskInfo.hpp"
#include "IntrusiveLink.hpp"
#include "Interpolation.hpp"
#include "Timer.hpp"
#include "AnimationFile.hpp"
#include "OverlayCounter.hpp"
class StoneEnemyInf;
class EnemyID;
class StoneBaseInf;
namespace th20 {
using StoneEnemyRecord = ::StoneEnemyInf;
class StoneEnemyCtrlInf {
public:
    IntrusiveList<StoneEnemyRecord> records;
    Timer appearance_timer, gauge_fill_timer;
    FloatInterpolation announcement_scale;
    Interpolation<std::uint8_t> announcement_alpha;
    FloatInterpolation gauge_drain;
    std::uint8_t stone_active = 0;
    void add_record(std::int32_t enemy_handle, std::int32_t color);
    void update();
    void draw_announcement();
    StoneEnemyCtrlInf();
    ~StoneEnemyCtrlInf();
    std::uint8_t stone_active_value();
    std::int32_t dominant_stone_class();
};
extern StoneEnemyCtrlInf* process_stone_enemies;
StoneEnemyCtrlInf* stone_enemy_controller();
#if defined(_M_IX86)
static_assert(sizeof(StoneEnemyCtrlInf)==0xb4);
static_assert(offsetof(StoneEnemyCtrlInf,stone_active)==0xb0);
#endif
struct Context;
using Weapon = ::StoneBaseInf;
struct PlayerOption;
class RenderMeshInf;
class WeaponStoneInf : public TaskInf {
public:
    Timer active_frames;
    SprtID aura;
    SprtGroupInf* animation_file;
    Weapon* main_stone;
    Weapon* focused_stone;
    Weapon* unfocused_stone;
    Weapon* passive_stone;
    OverlayCounter counter;
    RenderMeshInf* mesh;
    Timer progress_mesh_timer;
    std::int32_t phase;
    FVector position;
    Timer bullet_cancel_timer;
    float radius;
    std::uint8_t phase_shot_active;
    std::int32_t view_index;
    Context* context;
    WeaponStoneInf();
    std::int32_t initialize(std::int32_t index);
    void select_context(std::int32_t index);
    std::int32_t draw();
    void record_damage(const FVector*,std::int32_t,std::int32_t);
    void process_item_drop(std::int32_t amount);
    void complete_item_progress();
    void initialize_progress_effect();
    void initialize_phase_effect();
    void update_progress_mesh();
    std::int32_t update_main();
    std::int32_t shot_script_index();
    std::uint8_t beam_suppressed() const;
    void update_shot_activity(bool idle);
    void shoot(std::int32_t frame,std::int32_t secondary_frame,std::int32_t option_count);
    void configure_from_record(std::int32_t kind);
    void configure_main_weapon(std::int32_t character, std::int32_t choice);
    void configure_unfocused_weapon(std::int32_t character, std::int32_t choice);
    void configure_focused_weapon(std::int32_t character, std::int32_t choice);
    void configure_passive_weapon(std::int32_t character, std::int32_t choice);

    ~WeaponStoneInf() override;
    std::int32_t retire_for_transition();
    std::int32_t reset_for_stage();
    void clear_phase_shot_active();
    void set_phase_shot_active();
    void enable() override;
    void disable() override;
    bool phase_one();
    std::int32_t phase_value() const;
    void set_phase(std::int32_t value);
    Weapon* passive_weapon();
    bool main_phase_active();
    bool unfocused_shooting();
    bool focused_shooting();
    bool passive_active();
    std::int32_t option_script_variant();
    void initialize_option_pair(PlayerOption* option, std::int32_t index);
    const Vector2* focused_offset(std::int32_t count, std::int32_t index);
    const Vector2* unfocused_offset(std::int32_t count, std::int32_t index);
};
WeaponStoneInf* weapon_stone_info(std::int32_t index);
#if defined(_M_IX86)
static_assert(sizeof(WeaponStoneInf)==0x84);
static_assert(offsetof(WeaponStoneInf,phase)==0x54);
static_assert(offsetof(WeaponStoneInf,context)==0x80);
#endif
}
