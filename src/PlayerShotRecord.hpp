#pragma once
#include <cstddef>
#include <cstdint>
namespace th20 {
struct PlayerShotRecord {
    std::int8_t interval, phase;
    std::int16_t damage;
    float offset_x, offset_y, width, height;
    float angle, angular_velocity, speed, acceleration;
    float wave_amplitude;
    std::int8_t anchor, kind;
    std::int16_t animation_script, sound;
    std::int16_t hit_effect_script;
    std::uint16_t unread_halfword;
    std::int8_t secondary_interval, secondary_phase;
    std::int32_t animation_end_frame, group;
    std::int32_t beam_lifetime;
    std::int32_t cancellation_frame;
    std::uint32_t unread_word;
    std::uint32_t initialize_callback, update_callback, auxiliary_callback, hit_callback;
    std::uint32_t reserved_after_callbacks[4];
    union { float hit_radius_growth; float launch_spread; };
    std::uint32_t reserved_tail[3];
};
static_assert(sizeof(PlayerShotRecord)==0x78);
static_assert(offsetof(PlayerShotRecord,hit_radius_growth)==0x68);
static_assert(offsetof(PlayerShotRecord,cancellation_frame)==0x40);
static_assert(offsetof(PlayerShotRecord,initialize_callback)==0x48);
}
