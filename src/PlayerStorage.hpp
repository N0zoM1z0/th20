#pragma once
#include "AnimationHandle.hpp"
#include "DamageHandle.hpp"
#include "EnemyHandle.hpp"
#include "Context.hpp"
#include "Identifier32.hpp"
#include "IntrusiveLink.hpp"
#include "Motion.hpp"
#include "Rectangle.hpp"
#include "Timer.hpp"
#include "Vector2.hpp"
#include <array>

namespace th20 {
// Option, feedback and shot storage. Names containing offsets describe
// fields whose gameplay role is unknown.

// Player+14 flag word: only bit 10 has a known script setter.
struct PlayerWordFlags {
    union {
        std::uint32_t bits;
        struct { std::uint32_t lower:10, respawn_cancels_bullets:1, upper:21; } fields;
        struct { std::uint32_t lower:5, clock_accelerated:1, upper:26; } clock_accelerated_view;
        struct { std::uint32_t marker:1, upper:31; } marker_view;
        struct { std::uint32_t lower:3, reduced_scale:1, upper:28; } shot_scale_view;
        struct { std::uint32_t lower:1, focused:1, upper:30; } focus_view;
        // Bits 6..7 store the two-bit Player movement mode.
        struct { std::uint32_t lower:6, mode:2, upper:24; } movement_mode_view;
        struct { std::uint32_t lower:2, mode:4, upper:26; } shot_target_view;
    };
};
static_assert(sizeof(PlayerWordFlags) == 4);
struct PlayerOptionState { std::uint32_t flags; std::uint8_t focused; };
struct PlayerOption {
    std::uint32_t state;
    FVector position, previous_position, unused_float_offsets[7];
    IntPoint fixed_position, previous_fixed_position, offsets[7];
    IntPoint unused_point,second_unused_point;
    FVector unused_vector;
    // Orbit angle in radians.
    Angle orbit_angle;
    float unread_float_after_orbit;
    SprtID body_animation,full_power_animation;
    Timer motion_timer;
    std::uint32_t unread_word_after_motion_timer,option_index,snap_frames;
    PlayerOptionState focus_state;
    std::uint32_t unread_cleared_on_rebuild,unread_cleared_on_spawn;
    float unread_float_after_focus_state;
    SprtID unused_handle;
    std::uint32_t unread_word_after_unused_handle;
    // Motion callbacks called with the option in ECX. These are
    // single-inheritance member function pointers.
    void (PlayerOption::*focused_motion)();
    void (PlayerOption::*unfocused_motion)();
    std::int32_t player_index;
    Context* context;
    PlayerOption() noexcept;
    void select_context(std::int32_t view);
    FVector& previous_position_ref();
    IntPoint& previous_fixed_ref();
    std::uint32_t slot_index() const;
    void update_yellow_marisa2_motion();
    void update_yellow_reimu2_motion();
    void update_green_first_motion();
    void default_option_motion();
    void update_blue_reimu_motion();
    void update_blue_marisa_motion();
    void set_orbit_angle(float angle);
#if defined(_M_IX86)
    static_assert(sizeof(decltype(focused_motion)) == 4);
    static_assert(sizeof(decltype(unfocused_motion)) == 4);
#endif
};
struct PlayerFeedback : Timer {
    Timer combo_display_timer,never_started_countdown;
    std::uint32_t latest_combo,displayed_combo,combo_count,max_combo;
    FVector unused_vector;
    SprtID combo_gauge;
    std::uint8_t enabled;
    std::int32_t player_index;
    Context* context;
    PlayerFeedback();
    ~PlayerFeedback();
    void initialize(std::int32_t view);
    void select_context(std::int32_t view);
    void update();
    void operator+=(std::int32_t amount);
    void record_hit(std::int32_t value);
    void extend_enemy_hit_feedback(std::int32_t amount, std::int32_t limit);
    std::int32_t remaining_after(std::int32_t amount) const;
    void draw();
    std::int32_t combo_active();
    std::int32_t count_value();
};
struct PlayerCollisionBounds {
    float normal_radius,focus_radius;
    FVector normal_extent,focus_extent;
    PlayerCollisionBounds();
};
struct PlayerMotionParameters {
    float item_attract_speed,item_collect_radius,item_attract_radius,unread_second_attract_radius,collection_line_y;
    PlayerMotionParameters() noexcept;
};
struct PlayerShotController;
struct PlayerShotRecord;
struct PlayerShotData;
class SprtGroupInf;
struct PlayerShotMotionParameters {
    std::array<float,2> values;
    std::array<std::uint32_t,6> unused_words;
};
static_assert(sizeof(PlayerShotMotionParameters)==0x20);
static_assert(offsetof(PlayerShotMotionParameters,unused_words)==8);
class ShotInf {
public:
    IntrusiveLink<ShotInf> link;
    std::uint32_t identifier = 0;
    SprtID animation;
    Timer age,secondary_timer;
    PlayerWordFlags flags{};
    int (ShotInf::*initialize_callback)(std::int32_t) = nullptr;
    int (ShotInf::*update_callback)() = nullptr;
    std::uint32_t auxiliary_callback = 0;
    std::int32_t (ShotInf::*hit_callback)(const FVector&, const Vector2*, float, float) = nullptr;
    Motion motion;
    Angle beam_record_angle;
    std::uint32_t state = 0;
    EnemyHandle target;
    std::int32_t hit_this_frame = 1, contact_active = 0, damage_amount = 0;
    Vector2 extent;
    PlayerShotMotionParameters motion_parameters{};
    std::uint32_t record_index = 0;
    DamageHandle damage{0};
    std::array<std::uint32_t,8> reserved_words{};
    FVector sweep_target_position;
    SprtGroupInf* animation_file = nullptr;
    PlayerOption* source_option = nullptr;
    std::int8_t piercing = 0;
    std::int32_t player_index = 0;
    PlayerShotController* owner = nullptr;
    Context* context = nullptr;
    ShotInf() = default;
    std::int32_t initialize(std::int32_t packed_record, std::int32_t frame,
        const FVector& position, PlayerOption* option, std::int32_t index);
    std::int32_t update_cancellation_strip();
    std::int32_t update_boundary_reflection();
    std::int32_t update_accelerating();
    std::int32_t update_short_decelerating();
    std::int32_t update_downward_steering();
    std::int32_t update_delayed_acceleration();
    std::int32_t update_wandering();
    std::int32_t initialize_wandering(std::int32_t frame);
    std::int32_t update_growing_beam();
    std::int32_t hit_effect(const FVector&,const Vector2*,float,float);
    std::int32_t finish_hit();
    std::int32_t initialize_no_target(std::int32_t);
    std::int32_t initialize_nearest_target(std::int32_t);
    std::int32_t initialize_wave_angle(std::int32_t);
    std::int32_t initialize_horizontal_target(std::int32_t);
    std::int32_t initialize_vertical_target_spread(std::int32_t);
    std::int32_t initialize_noop(std::int32_t);
    std::int32_t initialize_random_ten_degree_advance(std::int32_t);
    std::int32_t initialize_quarter_scaled_random_angle(std::int32_t);
    std::int32_t initialize_horizontal_jitter_scale(std::int32_t);
    std::int32_t initialize_bottom_horizontal_jitter(std::int32_t);
    std::int32_t initialize_retained_target(std::int32_t);
    std::int32_t initialize_retained_target_spread(std::int32_t);
    std::int32_t initialize_piercing(std::int32_t);
    std::int32_t initialize_motion_biased_angle(std::int32_t);
    std::int32_t initialize_half_scaled_random_angle(std::int32_t);
    std::int32_t initialize_fifth_scaled_random_angle(std::int32_t);
    std::int32_t initialize_player_aim_spread(std::int32_t);
    std::int32_t initialize_option_pattern_angle(std::int32_t);
    std::int32_t initialize_local_nearest_target(std::int32_t);
    std::int32_t initialize_targeted_sweep(std::int32_t);
    std::int32_t initialize_beam_hit_each_frame(std::int32_t);
    std::int32_t initialize_beam_hit_every_fourth_frame(std::int32_t);
    std::int32_t initialize_random_five_degrees(std::int32_t);
    std::int32_t initialize_nearest_random_five_degrees(std::int32_t);
    std::int32_t initialize_random_four_degrees(std::int32_t);
    std::int32_t initialize_record_angle_spread(std::int32_t);
    std::int32_t update_acceleration_step();
    std::int32_t update_inactive_gate();
    std::int32_t hit_standard(const FVector&, const Vector2*, float, float);
    std::int32_t hit_sound(const FVector&, const Vector2*, float, float);
    std::int32_t hit_beam(const FVector&, const Vector2*, float, float);
    std::int32_t hit_continuous(const FVector&, const Vector2*, float, float);
    std::int32_t hit_explosion(const FVector&, const Vector2*, float, float);
    std::int32_t hit_expanding_explosion(const FVector&, const Vector2*, float, float);
    std::int32_t hit_visual(const FVector&, const Vector2*, float, float);
    std::int32_t hit_growing_visual(const FVector&, const Vector2*, float, float);
    std::int32_t update_homing();
    std::int32_t update_targeted_sweep();
    Timer& secondary_timer_ref();
    void set_secondary_timer(std::int32_t value);
    void advance_secondary_timer(std::int32_t amount);
    Timer& timer_ref();
    std::int32_t update_follow_beam();
    std::int32_t update_phase_beam();
    SprtID animation_handle();
    void initialize_storage(std::int32_t index);
    void select_player(std::int32_t index);
    std::int32_t update();
    // Shot retirement (0x00506AF0): retires the animation, releases the
    // damage region and frees heap-owned shots.
    void retire();
    bool heap_owned() const;
};
// Pool of 256 shots at stride 0x124, constructed at 0x004F41D0. The
// original class name is unknown.
struct PlayerShotPool {
    ShotInf slots[256];
    PlayerShotPool() noexcept;
    ShotInf* begin();
    ShotInf* end();
};
struct PlayerShotController {
    PlayerShotPool pool;
    Timer main_shot_timer,secondary_shot_timer,startup_timer;
    IntrusiveList<ShotInf> active,free;
    std::uint32_t last_shot_identifier,active_shot_count;
    // Per-group shot counts, parallel to group_shots.
    std::array<std::uint32_t,30> group_shot_counts;
    std::array<ShotInf*,30> group_shots;
    PlayerShotData* shot_data;
    PlayerWordFlags shot_flags;
    Angle fire_angle;
    float spread;
    Timer unread_timer;
    std::uint32_t unread_shot_state;
    std::uint8_t unread_shot_byte;
    Timer pattern_timer;
    std::int32_t player_index;
    Context* context;
    PlayerShotController();
    void initialize(std::int32_t index);
    void select_context(std::int32_t index);
    std::int32_t update_frame();
    std::int32_t shot_frame() const;
    std::int32_t pattern_frame() const;
    float angle_value() const;
    float spread_factor() const;
    void set_group_shot(std::int32_t index, ShotInf* shot);
    bool reduced_shot_scale();
    void set_reduced_shot_scale(std::uint32_t value);
    std::int32_t update();
    std::int32_t fire_at_position(std::int32_t script, std::int32_t frame,
                                  std::int32_t secondary_frame, const FVector& position);
    // Assigns the Timer at +0x12400.
    void set_shot_frame(std::int32_t value);
    void reset_all();
    ShotInf* acquire();
    std::int32_t fire(std::int32_t frame, std::int32_t secondary_frame, std::int32_t script);
    std::int32_t emit_record(std::int32_t packed_record, std::int32_t frame,
        const FVector& position, PlayerOption* option);
    ShotInf* group_shot(std::int32_t group);
    std::uint32_t group_count(std::int32_t group, std::uint32_t);
    void advance_identifier();
    // Returns a pool-owned shot to the free list.
    void return_to_free(ShotInf* shot);
    void set_options_rebuilt(std::uint32_t flag);
    ShotInf* find(std::int32_t identifier);
    std::uint32_t options_rebuilt() const;
    std::uint32_t emitted_shot_this_frame() const;
    // Callers pass three stack words; the last is ignored.
    void set_group_count(std::int32_t group,std::uint32_t count,std::uint32_t);
};
static_assert(sizeof(PlayerOptionState)==8);
#if defined(_M_IX86)
static_assert(sizeof(PlayerOption)==0x12c);
static_assert(offsetof(PlayerOption,orbit_angle)==0xd4);
static_assert(offsetof(PlayerOption,focus_state)==0x100);
static_assert(offsetof(PlayerOption,context)==0x128);
static_assert(sizeof(PlayerFeedback)==0x5c);
static_assert(sizeof(PlayerCollisionBounds)==0x20);
static_assert(sizeof(PlayerMotionParameters)==0x14);
static_assert(sizeof(ShotInf)==0x124);
static_assert(offsetof(ShotInf,damage)==0xdc);
static_assert(offsetof(ShotInf,context)==0x120);
static_assert(sizeof(PlayerShotController)==0x12598);
static_assert(offsetof(PlayerShotController,active)==0x12430);
static_assert(offsetof(PlayerShotController,group_shot_counts)==0x12468);
static_assert(offsetof(PlayerShotController,context)==0x12594);
#endif
}
