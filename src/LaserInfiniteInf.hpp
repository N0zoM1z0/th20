#pragma once

#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Infinite-family vtable 0x005712E8; the factory allocates 0x1338 bytes.
class LaserInfiniteInf : public LaserDataInf {
public:
    LaserInfiniteInf() noexcept = default;
    void point_at_distance(float distance, FVector& output) override;
    std::int32_t release_resources() override;
    std::int32_t count_rectangle_hits(const FVector& center, const FVector& size,
                                      float direction, std::int32_t mode,
                                      std::int32_t argument, std::int32_t* overlap) override;
    std::int32_t cancel_polygon(const FVector& center, float radius, float direction,
                               std::int32_t sides, std::int32_t mode, std::int32_t argument) override;
    std::int32_t cancel_segments(std::uint8_t* mask, std::int32_t count) override;
    std::int32_t cancel_ellipse(const FVector& center, float axis_x, float axis_y,
                              float direction, std::int32_t mode, std::int32_t argument) override;
    std::int32_t cancel_star(const FVector& center, float radius_a, float radius_b,
                           float direction, std::int32_t sides,
                           std::int32_t mode, std::int32_t argument) override;
    std::int32_t proximity(const FVector& point, float radius) override;
    void run_commands() override;
    void set_position(const FVector& value) override;
    std::int32_t check_player_collision(std::int32_t mode) override;
    std::int32_t build_hit_records(LaserHitDataInf* output) override;
    std::int32_t initialize_laser(const void* input) override;
    std::int32_t advance() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    void set_velocity(const FVector& value);
    void set_angular_velocity(float value);
    std::int32_t cancel_rectangle(const FVector& rectangle_center,
                                  const FVector& rectangle_size,
                                  float rectangle_direction, std::int32_t mode,
                                  std::int32_t argument) override;
    std::int32_t cancel_circle(const FVector& center, float radius,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;

    InfiniteLaserParameters parameters;
    std::uint32_t unread_reset_word = 0;
    SprtInf body_animation;
    SprtInf origin_animation;
};

#if defined(_M_IX86)
static_assert(sizeof(LaserInfiniteInf)==0x1338);
static_assert(offsetof(LaserInfiniteInf,parameters)==0x6f8);
static_assert(offsetof(LaserInfiniteInf,unread_reset_word)==0x76c);
static_assert(offsetof(LaserInfiniteInf,body_animation)==0x770);
static_assert(offsetof(LaserInfiniteInf,origin_animation)==0xd54);
#endif

} // namespace th20
