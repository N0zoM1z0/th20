#pragma once
#include "Animation.hpp"
#include "PlayerStorage.hpp"
#include "TaskInfo.hpp"

namespace th20 {
class SprtGroupInf;
// Complete native Player storage. +18 has a floating-angle consumer;
// +1484c has the same floating-zero producer but its role/tag remain unknown.
template<class T, unsigned Count> struct PlayerValues {
    T values[Count];
    PlayerValues() noexcept;
    T* begin();
    T& at(std::int32_t index);
    T* end();
    std::uint32_t size() const;
};
template<class T, unsigned Count>
PlayerValues<T,Count>::PlayerValues() noexcept {}
struct PlayerShotData;
} // namespace th20

// Native global task owner (RTTI: .?AVPlayerInf@@).
class PlayerInf : public th20::TaskInf {
public:
    std::int32_t state;
    th20::PlayerWordFlags entity_flags;
    th20::Angle direction;
    th20::SprtGroupInf* animation_file;
    std::uint32_t field_20;
    th20::SprtGroupInf* shot_animation_file_value;
    th20::SprtInf animation;
    th20::SprtID handle_60c, handle_610;
    th20::FVector position;
    th20::IntPoint fixed_position, point_628, point_630;
    th20::FVector vector_638;
    th20::Timer timer_644, timer_654, timer_664;
    std::uint32_t field_674, field_678, field_67c, field_680;
    th20::PlayerValues<th20::PlayerOption,10> options;
    th20::PlayerValues<th20::PlayerOption,12> secondary_options;
    std::uint8_t focused;
    th20::Timer timer_2050, timer_2060, timer_2070;
    th20::PlayerMotionParameters motion_parameters;
    th20::PlayerCollisionBounds collision_bounds;
    std::int32_t speed_20b4, speed_20b8, speed_20bc, speed_20c0;
    th20::FVector vector_20c4, vector_20d0;
    th20::IntPoint point_20dc;
    std::uint32_t field_20e4, field_20e8;
    float field_20ec;
    th20::FVector vector_20f0;
    th20::PlayerValues<th20::IntPoint,33> points_20fc;
    std::uint32_t field_2204;
    th20::PlayerShotData* shot_data;
    th20::FloatInterpolation interpolation;
    float collision_expansion, clock_scale;
    std::uint32_t field_2240;
    th20::PlayerFeedback feedback;
    std::uint32_t animation_scripts[5];
    th20::PlayerShotController shots;
    th20::Angle value_1484c;
    std::uint32_t field_14850;
    std::int32_t view_index;
    th20::Context* context;
    th20::IntPoint& option_previous_fixed(std::int32_t index);
    float option_angle(std::int32_t index);
    PlayerInf() noexcept;
    std::int32_t initialize(std::int32_t view);
    void select_context(std::int32_t view);
    void retain_shot_animation_file(th20::SprtGroupInf* file);
    th20::SprtGroupInf* animation_file_ref() const;
    std::int32_t draw();
    std::int32_t frame_changed();
    th20::PlayerShotRecord* shot_record(std::int32_t packed_record);
    th20::ShotInf* find_shot(std::int32_t identifier);
    ~PlayerInf() override;
    void enable() override;
    th20::PlayerShotData* shot_data_value();
    std::int32_t load_shot_data(th20::PlayerShotData** output,const char* path);
    bool focused_mode();
    std::int32_t shot_enabled();
    std::int32_t state_value() const;
    float motion_parameter_00_value() const;
    float motion_parameter_04_value() const;
    float motion_parameter_08_value() const;
    float motion_parameter_10_value() const;
    void apply_player_hit();
    void set_invulnerability(std::int32_t frames);
    void set_field_2204(std::uint32_t value);
    void record_bullet_graze(const th20::FVector& position, std::uint32_t bullet_color);
    std::int32_t collision_rectangle(const th20::FVector& bullet_position,
                                    const th20::Vector2& extents, std::int32_t mode);
    std::int32_t collision_rectangle_circle(const th20::FVector& position,
                                           float width, float height, float angle,
                                           std::int32_t mode);
    std::int32_t collision_circle(const th20::FVector& bullet_position,
                                  float bullet_radius, std::int32_t mode);
    std::uint32_t collision_expansion_enabled() const;
    void set_entity_flag_10(std::uint32_t value);
    std::int32_t damage_limit();
    th20::PlayerFeedback* feedback_value();
    th20::PlayerOption* option(std::int32_t index);
    th20::PlayerOption* shot_option(std::int32_t index);
    th20::SprtGroupInf* shot_animation_file() const;
    th20::PlayerShotController* shot_controller();
    void clear_option_animations();
    // Separate whole native 237B mode-3 sweep: sets entity flag bit 1.
    void suspend_option_animations();
    void reset_initial_state();
    void rebuild_option_animations(std::int32_t mode);
    // Native original 1,081-byte Player frame child, one 300-byte option.
    std::int32_t update_option_frame(th20::PlayerOption* option);
    // Complete native 555-byte motion/clamp routine; exact C++14 unit.
    void apply_move_delta(std::int32_t x, std::int32_t y);
    // Complete native 3111-byte main frame; exact C++20 unit.
    std::int32_t update_main_frame();
    std::int32_t update_state_frame();
    void set_state_value(std::int32_t value);
    void enter_death_state();
    void revive_after_bomb();
    float direction_from(const th20::FVector& target);
    th20::FVector& vector_20c4_ref();
    void set_position_xy(float x, float y);
    std::uint32_t entity_flag5() const;
    void set_entity_flag5(std::uint32_t value);
    float motion_scale_value() const;
    void set_extra_motion(const th20::FVector& value);
    std::int32_t active_option_count() const;
    void set_option_field_fc(std::int32_t value);
    // Original complete Player movement bits and secondary option frame delay.
    void set_secondary_option_field_fc(std::int32_t value);
    std::uint32_t movement_mode() const;
    std::uint32_t set_movement_mode(std::uint32_t mode);
    void enter_special_state();
    void clear_entity_flag2();
    th20::IntPoint& fixed_position_ref();
    void restore_replay_position(const th20::IntPoint& value);
    bool restore_replay_focus(bool value);
    void reset_position_history();
    void set_clock_scale(float value);
    // Original 29B Player+0x20EC float setter at 0x00479080.
    void set_field_20ec(float value);
    // Original 20B x87 getter at 0x004AAA40; real field +0x223C.
    float clock_scale_value() const;
    th20::FVector& position_ref();
    float direction_to(const th20::FVector& target);
    void set_invulnerability_479060(std::int32_t frames);
    void mark_bomb_used_4790a0();
};

namespace th20 {
Player* create_player(std::int32_t view);
Player* player(std::int32_t index);
#if defined(_M_IX86)
static_assert(sizeof(Player)==0x1485c);
static_assert(offsetof(Player,entity_flags)==0x14);
static_assert(offsetof(Player,animation)==0x28);
static_assert(offsetof(Player,options)==0x684);
static_assert(offsetof(Player,secondary_options)==0x123c);
static_assert(offsetof(Player,focused)==0x204c);
static_assert(offsetof(Player,motion_parameters)==0x2080);
static_assert(offsetof(Player,collision_bounds)==0x2094);
static_assert(offsetof(Player,field_20ec)==0x20ec);
static_assert(offsetof(Player,shot_data)==0x2208);
static_assert(offsetof(Player,clock_scale)==0x223c);
static_assert(offsetof(Player,feedback)==0x2244);
static_assert(offsetof(Player,shots)==0x22b4);
static_assert(offsetof(Player,field_14850)==0x14850);
static_assert(offsetof(Player,context)==0x14858);

#endif
}
