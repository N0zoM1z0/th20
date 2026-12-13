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
// EXACT-076: real native Option, Feedback and Shot storage protocols. Names
// containing offsets describe observed storage with unresolved gameplay roles.
// The enclosing 0x1485c Player and its untouched +0x14850 region remain open.

// Native Player+14 word: only bit 10 has an established script setter.
struct PlayerWordFlags {
    union {
        std::uint32_t bits;
        struct { std::uint32_t lower:10, bit_10:1, upper:21; } fields;
        struct { std::uint32_t low5:5, bit_5:1, high26:26; } flag5_view;
        struct { std::uint32_t bit0:1, remaining:31; } bit0_view;
        struct { std::uint32_t low3:3, reduced_scale:1, high28:28; } shot_scale_view;
        struct { std::uint32_t low1:1, focused:1, high30:30; } focus_view;
        // Native bits 6..7 store the current two-bit Player movement mode.
        struct { std::uint32_t low6:6, mode:2, high24:24; } mode_6_view;
        struct { std::uint32_t low2:2, mode:4, high26:26; } shot_target_view;
    };
};
static_assert(sizeof(PlayerWordFlags) == 4);
struct PlayerOptionState { std::uint32_t flags; std::uint8_t focused; };
struct PlayerOption {
    std::uint32_t state;
    Vector3 position, previous_position, vectors_1c[7];
    IntPoint fixed_position, previous_fixed_position, offsets[7];
    IntPoint point_b8,point_c0;
    Vector3 vector_c8;
    // Native motion assigns radians and rotates through this Angle value.
    Angle direction_d4;
    float field_d8;
    AnimationHandle handle_dc,handle_e0;
    Timer timer_e4;
    std::uint32_t field_f4,field_f8,field_fc;
    PlayerOptionState state_100;
    std::uint32_t field_108,field_10c;
    float field_110;
    AnimationHandle handle_114;
    std::uint32_t field_118;
    // Native ECX-receiver callbacks in the per-option frame method.
    // These are single-inheritance 4-byte *member* function pointers,
    // not integer addresses or free-function pointers.
    void (PlayerOption::*field_11c)();
    void (PlayerOption::*field_120)();
    std::int32_t player_index;
    Context* context;
    PlayerOption() noexcept;
    void select_context(std::int32_t view);
    Vector3& previous_position_ref();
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
    static_assert(sizeof(decltype(field_11c)) == 4);
    static_assert(sizeof(decltype(field_120)) == 4);
#endif
};
struct PlayerFeedback : Timer {
    Timer timer_10,timer_20;
    std::uint32_t field_30,field_34,field_38,field_3c;
    Vector3 vector_40;
    AnimationHandle handle_4c;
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
    Vector3 normal_extent,focus_extent;
    PlayerCollisionBounds();
};
struct PlayerMotionParameters {
    float field_00,field_04,field_08,field_0c,field_10;
    PlayerMotionParameters() noexcept;
};
struct PlayerShotController;
struct PlayerShotRecord;
struct PlayerShotData;
class AnimationFile;
struct PlayerShotMotionParameters {
    std::array<float,2> values;
    std::array<std::uint32_t,6> words_08;
};
static_assert(sizeof(PlayerShotMotionParameters)==0x20);
static_assert(offsetof(PlayerShotMotionParameters,words_08)==8);
class PlayerShot {
public:
    IntrusiveLink<PlayerShot> link;
    std::uint32_t state_14 = 0;
    AnimationHandle handle_18;
    Timer timer_1c,timer_2c;
    PlayerWordFlags flags_3c{};
    int (PlayerShot::*field_40)(std::int32_t) = nullptr;
    int (PlayerShot::*field_44)() = nullptr;
    std::uint32_t field_48 = 0;
    std::int32_t (PlayerShot::*field_4c)(const Vector3&, const Vector2*, float, float) = nullptr;
    Motion motion;
    Angle angle_98;
    std::uint32_t field_9c = 0;
    EnemyHandle handle_a0;
    std::int32_t field_a4 = 1, field_a8 = 0, field_ac = 0;
    Vector2 extent;
    PlayerShotMotionParameters parameters_b8{};
    std::uint32_t record_index = 0;
    DamageHandle damage{0};
    std::array<std::uint32_t,8> words_e0{};
    Vector3 vector_100;
    AnimationFile* field_10c = nullptr;
    PlayerOption* field_110 = nullptr;
    std::int8_t byte_114 = 0;
    std::int32_t player_index = 0;
    PlayerShotController* owner = nullptr;
    Context* context = nullptr;
    PlayerShot() = default;
    std::int32_t initialize(std::int32_t packed_record, std::int32_t frame,
        const Vector3& position, PlayerOption* option, std::int32_t index);
    std::int32_t update_cancellation_strip();
    std::int32_t update_boundary_reflection();
    std::int32_t update_accelerating();
    std::int32_t update_short_decelerating();
    std::int32_t update_downward_steering();
    std::int32_t update_delayed_acceleration();
    std::int32_t update_wandering();
    std::int32_t initialize_wandering(std::int32_t frame);
    std::int32_t update_growing_beam();
    std::int32_t hit_effect(const Vector3&,const Vector2*,float,float);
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
    std::int32_t initialize_flag_114(std::int32_t);
    std::int32_t initialize_motion_biased_angle(std::int32_t);
    std::int32_t initialize_half_scaled_random_angle(std::int32_t);
    std::int32_t initialize_fifth_scaled_random_angle(std::int32_t);
    std::int32_t initialize_player_aim_spread(std::int32_t);
    std::int32_t initialize_option_pattern_angle(std::int32_t);
    std::int32_t initialize_local_nearest_target(std::int32_t);
    std::int32_t initialize_targeted_sweep(std::int32_t);
    std::int32_t initialize_zero_length_mode1(std::int32_t);
    std::int32_t initialize_zero_length_mode4(std::int32_t);
    std::int32_t initialize_random_five_degrees(std::int32_t);
    std::int32_t initialize_nearest_random_five_degrees(std::int32_t);
    std::int32_t initialize_random_four_degrees(std::int32_t);
    std::int32_t initialize_record_angle_spread(std::int32_t);
    std::int32_t update_acceleration_step();
    std::int32_t update_inactive_gate();
    std::int32_t hit_standard(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_sound(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_beam(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_continuous(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_explosion(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_expanding_explosion(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_visual(const Vector3&, const Vector2*, float, float);
    std::int32_t hit_growing_visual(const Vector3&, const Vector2*, float, float);
    std::int32_t update_homing();
    std::int32_t update_targeted_sweep();
    Timer& secondary_timer_ref();
    void set_secondary_timer(std::int32_t value);
    void advance_secondary_timer(std::int32_t amount);
    Timer& timer_ref();
    std::int32_t update_follow_beam();
    std::int32_t update_phase_beam();
    AnimationHandle animation_handle();
    void initialize_storage(std::int32_t index);
    void select_player(std::int32_t index);
    std::int32_t update();
    // Native original 0x00506AF0 retirement, resolved separately from the
    // calling PlayerShotController reset; full 166-byte original now
    // reconstructed separately, with ownership and damage retirement.
    void retire();
    bool heap_owned() const;
};
// Native 0x4f41d0 constructs exactly 256 typed Shot objects at stride 0x124.
// Its full nonthrowing EH protocol establishes the array owner's contract;
// child construction retains its separately observed potentially throwing ABI.
// The original class/template spelling is unknown.
struct PlayerShotPool {
    PlayerShot slots[256];
    PlayerShotPool() noexcept;
    PlayerShot* begin();
    PlayerShot* end();
};
struct PlayerShotController {
    PlayerShotPool pool;
    Timer timer_12400,timer_12410,timer_12420;
    IntrusiveList<PlayerShot> active,free;
    std::uint32_t field_12460,field_12464;
    // Native counters are filled as uint32_t; the parallel slots store Shots.
    std::array<std::uint32_t,30> counters_12468;
    std::array<PlayerShot*,30> counters_124e0;
    PlayerShotData* field_12558;
    PlayerWordFlags flags_1255c;
    Angle angle_12560;
    float field_12564;
    Timer timer_12568;
    std::uint32_t field_12578;
    std::uint8_t byte_1257c;
    Timer timer_12580;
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
    void set_group_shot(std::int32_t index, PlayerShot* shot);
    bool reduced_shot_scale();
    void set_reduced_shot_scale(std::uint32_t value);
    std::int32_t update();
    std::int32_t fire_at_position(std::int32_t script, std::int32_t frame,
                                  std::int32_t secondary_frame, const Vector3& position);
    // Native 32-byte wrapper for the owner +0x12400 Timer assignment.
    void reset_timer_12400(std::int32_t value);
    void reset_all();
    PlayerShot* acquire();
    std::int32_t fire(std::int32_t frame, std::int32_t secondary_frame, std::int32_t script);
    std::int32_t emit_record(std::int32_t packed_record, std::int32_t frame,
        const Vector3& position, PlayerOption* option);
    PlayerShot* group_shot(std::int32_t group);
    std::uint32_t group_count(std::int32_t group, std::uint32_t);
    void advance_identifier();
    // Return a native non-heap Shot to the original free intrusive list.
    void return_to_free(PlayerShot* shot);
    void set_flag0(std::uint32_t flag);
    PlayerShot* find(std::int32_t identifier);
    std::uint32_t flag0_value() const;
    std::uint32_t emitted_shot_this_frame() const;
    // Native callers pass three stack words. The final word is ignored.
    void set_group_count(std::int32_t group,std::uint32_t count,std::uint32_t);
};
// No explicit padding fields: byte flags and pointers use native alignment.
static_assert(sizeof(PlayerOptionState)==8);
#if defined(_M_IX86)
static_assert(sizeof(PlayerOption)==0x12c);
static_assert(offsetof(PlayerOption,direction_d4)==0xd4);
static_assert(offsetof(PlayerOption,state_100)==0x100);
static_assert(offsetof(PlayerOption,context)==0x128);
static_assert(sizeof(PlayerFeedback)==0x5c);
static_assert(sizeof(PlayerCollisionBounds)==0x20);
static_assert(sizeof(PlayerMotionParameters)==0x14);
static_assert(sizeof(PlayerShot)==0x124);
static_assert(offsetof(PlayerShot,damage)==0xdc);
static_assert(offsetof(PlayerShot,context)==0x120);
static_assert(sizeof(PlayerShotController)==0x12598);
static_assert(offsetof(PlayerShotController,active)==0x12430);
static_assert(offsetof(PlayerShotController,counters_12468)==0x12468);
static_assert(offsetof(PlayerShotController,context)==0x12594);
#endif
}
