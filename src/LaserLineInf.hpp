#pragma once

#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Concrete Line laser layout corroborated by its native constructor and
// vtable. The three Animation subobjects are real independently-owned
// subobjects, not a byte-array size surrogate.
class LaserLineInf : public Laser {
public:
    LaserLineInf() noexcept;
    void slot_08() override;
    std::int32_t check_player_collision(std::int32_t mode) override;
    std::int32_t build_hit_records(LaserRuntimeState* output) override;
    std::int32_t initialize_laser(const void* input) override;
    std::int32_t slot_18() override;
    std::int32_t update() override;
    std::int32_t draw() override;
    void endpoint(Vector3& output);
    std::int32_t cancel_rectangle(const Vector3& rectangle_center,
                                  const Vector3& rectangle_size,
                                  float rectangle_direction, std::int32_t mode,
                                  std::int32_t argument) override;
    std::int32_t cancel_circle(const Vector3& center, float radius,
                               std::int32_t mode, std::int32_t argument) override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;
    std::int32_t advance_command1() override;
    std::int32_t advance_command10() override;
    std::int32_t advance_command3() override;

    LaserType0Parameters parameters;
    Animation animation_0;
    Animation animation_1;
    Animation animation_2;
};

#if defined(_M_IX86)
static_assert(sizeof(LaserLineInf)==0x18f8);
static_assert(offsetof(LaserLineInf,parameters)==0x6f8);
static_assert(offsetof(LaserLineInf,animation_0)==0x74c);
static_assert(offsetof(LaserLineInf,animation_1)==0xd30);
static_assert(offsetof(LaserLineInf,animation_2)==0x1314);
#endif

} // namespace th20
