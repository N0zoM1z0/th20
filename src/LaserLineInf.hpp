#pragma once

#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Concrete Line laser layout corroborated by its native constructor and
// vtable. The three SprtInf subobjects are real independently-owned
// subobjects, not a byte-array size surrogate.
class LaserLineInf : public LaserDataInf {
public:
    LaserLineInf() noexcept = default;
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
    std::int32_t reflect_at_bounds() override;
    LaserDataInf* clone() override;
    void run_commands() override;
    std::int32_t check_player_collision(std::int32_t mode) override;
    std::int32_t build_hit_records(LaserHitDataInf* output) override;
    std::int32_t initialize_laser(const void* input) override;
    std::int32_t advance() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    void endpoint(FVector& output);
    std::int32_t cancel_rectangle(const FVector& rectangle_center,
                                  const FVector& rectangle_size,
                                  float rectangle_direction, std::int32_t mode,
                                  std::int32_t argument) override;
    std::int32_t cancel_circle(const FVector& center, float radius,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;
    std::int32_t advance_command1() override;
    std::int32_t advance_command10() override;
    std::int32_t advance_command3() override;

    LaserType0Parameters parameters;
    SprtInf animation_0;
    SprtInf animation_1;
    SprtInf animation_2;
};

#if defined(_M_IX86)
static_assert(sizeof(LaserLineInf)==0x18f8);
static_assert(offsetof(LaserLineInf,parameters)==0x6f8);
static_assert(offsetof(LaserLineInf,animation_0)==0x74c);
static_assert(offsetof(LaserLineInf,animation_1)==0xd30);
static_assert(offsetof(LaserLineInf,animation_2)==0x1314);
#endif

} // namespace th20
