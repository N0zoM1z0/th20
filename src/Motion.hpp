#pragma once

#include "Angle.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

// The low four bits select motion mode; bit 5 freezes both native updates.
struct MotionFlags {
    union {
        std::uint32_t bits;
        struct {
            std::uint32_t mode : 4;
            std::uint32_t spin : 1;
            std::uint32_t frozen : 1;
            std::uint32_t reserved : 26;
        } fields;
    };
};

// Shared by native BombBaseInf, Damage and EnemyInf. Unknown scalar roles retain offsets.
struct Motion {
    FVector position, velocity;
    float move_speed;
    Angle angle;
    float radius, radial_rate;
    Angle ellipse_rotation;
    float ellipse_aspect;
    Angle wave_phase;
    float damping;
    FVector mode_vector;
    MotionFlags flags;

    Motion();
    Motion& operator=(const FVector& input);
    FVector& position_ref();
    // Returns a copy of the current position.
    operator FVector() const;
    void set_position(const FVector& input);
    void add_position(const FVector& input);
    float position_x() const;
    float position_y() const;
    float motion_x() const;
    float motion_y() const;
    float motion_heading() const;
    void set_position_x(float value);
    void add_position_x(float value);
    void set_position_y(float value);
    Angle& angle_ref();
    void advance_angle(float amount) noexcept;
    void accelerate(float amount);
    void set_angle(float value) noexcept;
    void set_speed(float value);
    float speed() const;
    float orbit_radius() const;
    float radial_speed() const;
    float ellipse_ratio() const;
    float ellipse_angle() const noexcept;
    void set_ellipse_angle(float value) noexcept;
    void set_ellipse_ratio(float value);
    void select_linear();
    void select_orbit();
    void select_elliptic();
    int is_orbit() const;
    int is_elliptic() const;
    int is_wave() const;
    void set_orbit_radius(float value);
    void add_orbit_radius(float delta);
    void set_radial_speed(float value);
    void set_frozen(std::uint32_t value);
    void clear();
    FVector& motion_vector();
    void set_motion_x(float value);
    void set_motion_y(float value);
    void set_motion_z(float value);
    void set_motion_vector(const FVector& value);
    void snap_position();
    void update_velocity();
    void update_position();
    void update_position_from_state();
    void update();
    int outside_bounds(float x, float y, float width, float height) const;
};

static_assert(sizeof(MotionFlags) == 4);
static_assert(sizeof(Motion) == 72);
static_assert(offsetof(Motion, velocity) == 0x0c);
static_assert(offsetof(Motion, angle) == 0x1c);
static_assert(offsetof(Motion, ellipse_rotation) == 0x28);
static_assert(offsetof(Motion, wave_phase) == 0x30);
static_assert(offsetof(Motion, mode_vector) == 0x38);
static_assert(offsetof(Motion, flags) == 0x44);

} // namespace th20
