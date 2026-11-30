#pragma once

#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Infinite-family vtable 0x005712E8; the factory allocates 0x1338 bytes.
class LaserInfiniteInf : public Laser {
public:
    LaserInfiniteInf() noexcept = default;
    void point_at_distance(float distance, Vector3& output) override;
    std::int32_t slot_24() override;
    std::int32_t count_rectangle_hits(const Vector3& center, const Vector3& size,
                                      float direction, std::int32_t mode,
                                      std::int32_t argument, std::int32_t* overlap) override;
    std::int32_t cancel_polygon(const Vector3& center, float radius, float direction,
                               std::int32_t sides, std::int32_t mode, std::int32_t argument) override;
    std::int32_t cancel_segments(std::uint8_t* mask, std::int32_t count) override;
    std::int32_t cancel_ellipse(const Vector3& center, float axis_x, float axis_y,
                              float direction, std::int32_t mode, std::int32_t argument) override;
    std::int32_t cancel_star(const Vector3& center, float radius_a, float radius_b,
                           float direction, std::int32_t sides,
                           std::int32_t mode, std::int32_t argument) override;
    std::int32_t proximity(const Vector3& point, float radius) override;
    void slot_08() override;
    void set_position(const Vector3& value) override;
    std::int32_t check_player_collision(std::int32_t mode) override;
    std::int32_t build_hit_records(LaserRuntimeState* output) override;
    std::int32_t initialize_laser(const void* input) override;
    std::int32_t slot_18() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    void set_parameter_velocity(const Vector3& value);
    void set_angular_velocity(float value);
    std::int32_t cancel_rectangle(const Vector3& rectangle_center,
                                  const Vector3& rectangle_size,
                                  float rectangle_direction, std::int32_t mode,
                                  std::int32_t argument) override;
    std::int32_t cancel_circle(const Vector3& center, float radius,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;

    LaserType1Parameters parameters;
    std::uint32_t field_76c = 0;
    Animation animation_0;
    Animation animation_1;
};

#if defined(_M_IX86)
static_assert(sizeof(LaserInfiniteInf)==0x1338);
static_assert(offsetof(LaserInfiniteInf,parameters)==0x6f8);
static_assert(offsetof(LaserInfiniteInf,field_76c)==0x76c);
static_assert(offsetof(LaserInfiniteInf,animation_0)==0x770);
static_assert(offsetof(LaserInfiniteInf,animation_1)==0xd54);
#endif

} // namespace th20
