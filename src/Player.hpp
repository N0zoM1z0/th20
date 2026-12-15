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
    std::uint32_t unread_word_after_animation_file;
    th20::SprtGroupInf* shot_animation_file_value;
    th20::SprtInf animation;
    th20::SprtID focus_effect, unread_handle;
    th20::FVector position;
    th20::IntPoint fixed_position, unused_fixed_point, focus_toggle_position;
    th20::FVector death_position;
    th20::Timer state_timer, age, unused_timer;
    std::uint32_t last_move_x, last_move_y, input_direction, option_count;
    th20::PlayerValues<th20::PlayerOption,10> options;
    th20::PlayerValues<th20::PlayerOption,12> secondary_options;
    std::uint8_t focused;
    th20::Timer invulnerability_timer, unused_countdown, movement_mode_timer;
    th20::PlayerMotionParameters motion_parameters;
    th20::PlayerCollisionBounds collision_bounds;
    std::int32_t normal_speed, focused_speed, normal_diagonal_speed, focused_diagonal_speed;
    th20::FVector frame_velocity, last_input_velocity;
    th20::IntPoint fixed_frame_delta;
    std::uint32_t option_follow_percent, option_suspend_frames;
    float movement_scale;
    th20::FVector extra_motion;
    th20::PlayerValues<th20::IntPoint,33> position_history;
    std::uint32_t deathbomb_window;
    th20::PlayerShotData* shot_data;
    th20::FloatInterpolation interpolation;
    float collision_expansion, clock_scale;
    std::uint32_t unread_word_after_clock_scale;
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
    float item_attract_speed_value() const;
    float item_collect_radius_value() const;
    float item_attract_radius_value() const;
    float collection_line_y_value() const;
    void apply_player_hit();
    void set_invulnerability(std::int32_t frames);
    void set_deathbomb_window(std::uint32_t value);
    void record_bullet_graze(const th20::FVector& position, std::uint32_t bullet_color);
    std::int32_t collision_rectangle(const th20::FVector& bullet_position,
                                    const th20::Vector2& extents, std::int32_t mode);
    std::int32_t collision_rectangle_circle(const th20::FVector& position,
                                           float width, float height, float angle,
                                           std::int32_t mode);
    std::int32_t collision_circle(const th20::FVector& bullet_position,
                                  float bullet_radius, std::int32_t mode);
    std::uint32_t collision_expansion_enabled() const;
    void set_respawn_cancels_bullets(std::uint32_t value);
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
    th20::FVector& frame_velocity_ref();
    void set_position_xy(float x, float y);
    std::uint32_t entity_flag5() const;
    void set_entity_flag5(std::uint32_t value);
    float motion_scale_value() const;
    void set_extra_motion(const th20::FVector& value);
    std::int32_t active_option_count() const;
    void set_option_snap_frames(std::int32_t value);
    // Original complete Player movement bits and secondary option frame delay.
    void set_secondary_option_snap_frames(std::int32_t value);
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
    void set_movement_scale(float value);
    // Original 20B x87 getter at 0x004AAA40; real field +0x223C.
    float clock_scale_value() const;
    th20::FVector& position_ref();
    float direction_to(const th20::FVector& target);
    void set_bomb_invulnerability(std::int32_t frames);
    void mark_bomb_used();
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
static_assert(offsetof(Player,movement_scale)==0x20ec);
static_assert(offsetof(Player,shot_data)==0x2208);
static_assert(offsetof(Player,clock_scale)==0x223c);
static_assert(offsetof(Player,feedback)==0x2244);
static_assert(offsetof(Player,shots)==0x22b4);
static_assert(offsetof(Player,field_14850)==0x14850);
static_assert(offsetof(Player,context)==0x14858);

#endif
}
