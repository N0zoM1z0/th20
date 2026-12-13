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
struct StoneEnemyController {
    IntrusiveList<StoneEnemyRecord> records;
    Timer timer_18, timer_28;
    FloatInterpolation scalar_38;
    Interpolation<std::uint8_t> scalar_64;
    FloatInterpolation scalar_84;
    std::uint8_t byte_b0 = 0;
    void add_record(std::int32_t enemy_handle, std::int32_t color);
    void update();
    void draw_announcement();
    StoneEnemyController() = default;
    ~StoneEnemyController();
    std::uint8_t byte_b0_value();
    std::int32_t dominant_stone_class();
};
extern StoneEnemyController* process_stone_enemies;
StoneEnemyController* stone_enemy_controller();
#if defined(_M_IX86)
static_assert(sizeof(StoneEnemyController)==0xb4);
static_assert(offsetof(StoneEnemyController,byte_b0)==0xb0);
#endif
struct Context;
using Weapon = ::StoneBaseInf;
struct PlayerOption;
class RenderMesh;
class WeaponStoneInfo : public TaskInfo {
public:
    Timer timer_10;
    AnimationHandle handle_20;
    AnimationFile* animation_file;
    Weapon* weapon_28;
    Weapon* weapon_2c;
    Weapon* weapon_30;
    Weapon* weapon_34;
    OverlayCounter counter;
    RenderMesh* mesh;
    Timer timer_44;
    std::int32_t phase;
    Vector3 position;
    Timer timer_64;
    float radius;
    std::uint8_t byte_78;
    std::int32_t view_index;
    Context* context;
    WeaponStoneInfo();
    std::int32_t initialize(std::int32_t index);
    void select_context(std::int32_t index);
    std::int32_t draw();
    void record_damage(const Vector3*,std::int32_t,std::int32_t);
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

    ~WeaponStoneInfo() override;
    std::int32_t retire_for_transition();
    std::int32_t reset_for_stage();
    void clear_field_78();
    void set_field_78();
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
WeaponStoneInfo* weapon_stone_info(std::int32_t index);
#if defined(_M_IX86)
static_assert(sizeof(WeaponStoneInfo)==0x84);
static_assert(offsetof(WeaponStoneInfo,phase)==0x54);
static_assert(offsetof(WeaponStoneInfo,context)==0x80);
#endif
}
