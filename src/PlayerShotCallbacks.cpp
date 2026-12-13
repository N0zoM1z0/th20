#include "PlayerStorage.hpp"

namespace th20 {
using ShotInitCallback = std::int32_t (PlayerShot::*)(std::int32_t);
using ShotUpdateCallback = std::int32_t (PlayerShot::*)();
using ShotHitCallback = std::int32_t (PlayerShot::*)(const Vector3&, const Vector2*, float, float);

// All nonzero entries in the native initializer/update/hit table prefixes
// have independently compared callback bodies. The trailing zero words
// between those prefixes do not establish their original array bounds.
extern const ShotInitCallback shot_init_callbacks[] = {
    nullptr,
    &PlayerShot::initialize_no_target,
    &PlayerShot::initialize_wave_angle,
    &PlayerShot::initialize_nearest_target,
    &PlayerShot::initialize_horizontal_target,
    &PlayerShot::initialize_random_five_degrees,
    &PlayerShot::initialize_nearest_random_five_degrees,
    &PlayerShot::initialize_targeted_sweep,
    &PlayerShot::initialize_zero_length_mode1,
    &PlayerShot::initialize_zero_length_mode1,
    &PlayerShot::initialize_random_four_degrees,
    &PlayerShot::initialize_record_angle_spread,
    &PlayerShot::initialize_vertical_target_spread,
    &PlayerShot::initialize_noop,
    &PlayerShot::initialize_option_pattern_angle,
    &PlayerShot::initialize_local_nearest_target,
    &PlayerShot::initialize_half_scaled_random_angle,
    &PlayerShot::initialize_player_aim_spread,
    &PlayerShot::initialize_noop,
    &PlayerShot::initialize_bottom_horizontal_jitter,
    &PlayerShot::initialize_retained_target,
    &PlayerShot::initialize_flag_114,
    &PlayerShot::initialize_retained_target_spread,
    &PlayerShot::initialize_fifth_scaled_random_angle,
    &PlayerShot::initialize_horizontal_jitter_scale,
    &PlayerShot::initialize_wandering,
    &PlayerShot::initialize_motion_biased_angle,
    &PlayerShot::initialize_zero_length_mode4,
    &PlayerShot::initialize_flag_114,
    &PlayerShot::initialize_random_ten_degree_advance,
    &PlayerShot::initialize_flag_114,
    &PlayerShot::initialize_quarter_scaled_random_angle,
};

// Only selector zero is observed in the supplied SHT records. The native
// address and full extent of the auxiliary table remain independently open.
extern const std::uint32_t shot_auxiliary_callbacks[] = {0};

extern const ShotUpdateCallback shot_update_callbacks[] = {
    nullptr,
    &PlayerShot::update_homing,
    &PlayerShot::update_acceleration_step,
    &PlayerShot::update_targeted_sweep,
    &PlayerShot::update_follow_beam,
    &PlayerShot::update_phase_beam,
    &PlayerShot::update_acceleration_step,
    &PlayerShot::update_inactive_gate,
    &PlayerShot::update_boundary_reflection,
    &PlayerShot::update_accelerating,
    &PlayerShot::update_short_decelerating,
    &PlayerShot::update_delayed_acceleration,
    &PlayerShot::update_wandering,
    &PlayerShot::update_growing_beam,
    &PlayerShot::update_accelerating,
    &PlayerShot::update_cancellation_strip,
    &PlayerShot::update_downward_steering,
};

extern const ShotHitCallback shot_hit_callbacks[] = {
    nullptr,
    &PlayerShot::hit_effect,
    &PlayerShot::hit_beam,
    &PlayerShot::hit_continuous,
    &PlayerShot::hit_explosion,
    &PlayerShot::hit_sound,
    &PlayerShot::hit_expanding_explosion,
    &PlayerShot::hit_visual,
    &PlayerShot::hit_growing_visual,
    &PlayerShot::hit_standard,
    &PlayerShot::hit_explosion,
};

extern constinit const Vector3 shot_origin = Vector3::zero();

#if defined(_M_IX86)
static_assert(sizeof(ShotInitCallback) == 4);
static_assert(sizeof(ShotUpdateCallback) == 4);
static_assert(sizeof(ShotHitCallback) == 4);
static_assert(sizeof(shot_init_callbacks) == 128);
static_assert(sizeof(shot_update_callbacks) == 68);
static_assert(sizeof(shot_hit_callbacks) == 44);
#endif

} // namespace th20
