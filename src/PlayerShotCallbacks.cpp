#include "PlayerStorage.hpp"

namespace th20 {
using ShotInitCallback = std::int32_t (ShotInf::*)(std::int32_t);
using ShotUpdateCallback = std::int32_t (ShotInf::*)();
using ShotHitCallback = std::int32_t (ShotInf::*)(const FVector&, const Vector2*, float, float);

// All nonzero entries in the native initializer/update/hit table prefixes
// have independently compared callback bodies. The trailing zero words
// between those prefixes do not establish their original array bounds.
extern const ShotInitCallback shot_init_callbacks[] = {
    nullptr,
    &ShotInf::initialize_no_target,
    &ShotInf::initialize_wave_angle,
    &ShotInf::initialize_nearest_target,
    &ShotInf::initialize_horizontal_target,
    &ShotInf::initialize_random_five_degrees,
    &ShotInf::initialize_nearest_random_five_degrees,
    &ShotInf::initialize_targeted_sweep,
    &ShotInf::initialize_zero_length_mode1,
    &ShotInf::initialize_zero_length_mode1,
    &ShotInf::initialize_random_four_degrees,
    &ShotInf::initialize_record_angle_spread,
    &ShotInf::initialize_vertical_target_spread,
    &ShotInf::initialize_noop,
    &ShotInf::initialize_option_pattern_angle,
    &ShotInf::initialize_local_nearest_target,
    &ShotInf::initialize_half_scaled_random_angle,
    &ShotInf::initialize_player_aim_spread,
    &ShotInf::initialize_noop,
    &ShotInf::initialize_bottom_horizontal_jitter,
    &ShotInf::initialize_retained_target,
    &ShotInf::initialize_flag_114,
    &ShotInf::initialize_retained_target_spread,
    &ShotInf::initialize_fifth_scaled_random_angle,
    &ShotInf::initialize_horizontal_jitter_scale,
    &ShotInf::initialize_wandering,
    &ShotInf::initialize_motion_biased_angle,
    &ShotInf::initialize_zero_length_mode4,
    &ShotInf::initialize_flag_114,
    &ShotInf::initialize_random_ten_degree_advance,
    &ShotInf::initialize_flag_114,
    &ShotInf::initialize_quarter_scaled_random_angle,
};

// Only selector zero is observed in the supplied SHT records. The native
// address and full extent of the auxiliary table remain independently open.
extern const std::uint32_t shot_auxiliary_callbacks[] = {0};

extern const ShotUpdateCallback shot_update_callbacks[] = {
    nullptr,
    &ShotInf::update_homing,
    &ShotInf::update_acceleration_step,
    &ShotInf::update_targeted_sweep,
    &ShotInf::update_follow_beam,
    &ShotInf::update_phase_beam,
    &ShotInf::update_acceleration_step,
    &ShotInf::update_inactive_gate,
    &ShotInf::update_boundary_reflection,
    &ShotInf::update_accelerating,
    &ShotInf::update_short_decelerating,
    &ShotInf::update_delayed_acceleration,
    &ShotInf::update_wandering,
    &ShotInf::update_growing_beam,
    &ShotInf::update_accelerating,
    &ShotInf::update_cancellation_strip,
    &ShotInf::update_downward_steering,
};

extern const ShotHitCallback shot_hit_callbacks[] = {
    nullptr,
    &ShotInf::hit_effect,
    &ShotInf::hit_beam,
    &ShotInf::hit_continuous,
    &ShotInf::hit_explosion,
    &ShotInf::hit_sound,
    &ShotInf::hit_expanding_explosion,
    &ShotInf::hit_visual,
    &ShotInf::hit_growing_visual,
    &ShotInf::hit_standard,
    &ShotInf::hit_explosion,
};

extern constinit const FVector shot_origin = FVector::zero();

#if defined(_M_IX86)
static_assert(sizeof(ShotInitCallback) == 4);
static_assert(sizeof(ShotUpdateCallback) == 4);
static_assert(sizeof(ShotHitCallback) == 4);
static_assert(sizeof(shot_init_callbacks) == 128);
static_assert(sizeof(shot_update_callbacks) == 68);
static_assert(sizeof(shot_hit_callbacks) == 44);
#endif

} // namespace th20
