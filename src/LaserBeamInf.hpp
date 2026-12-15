#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include "Animation.hpp"
#include "LaserParameters.hpp"

namespace th20 {

// Original type-3 LaserBeamInf: native factory allocates 0x1D30 bytes and
// installs vtable 0x00571374. Its trailing 0x800-byte lanes are real
// zero-initialized storage, not opaque padding.
class LaserBeamInf : public LaserDataInf {
public:
    LaserBeamInf() noexcept = default;
    void point_at_distance(float distance, FVector& output) override;
    std::int32_t release_resources() override;
    std::int32_t erase(std::int32_t mode, std::int32_t argument) override;
    void set_parameter_flag(std::uint32_t value) override;
    std::int32_t initialize_laser(const void* input) override;

    LaserType3Parameters parameters;
    SprtInf animation_0;
    float unread_scalar = 0.0f;
    float unread_length_samples[0x200]{};
    std::array<std::byte,0x800> unread_sample_storage{};
};

#if defined(_M_IX86)
static_assert(sizeof(LaserBeamInf)==0x1d30);
static_assert(offsetof(LaserBeamInf,parameters)==0x6f8);
static_assert(offsetof(LaserBeamInf,animation_0)==0x748);
static_assert(offsetof(LaserBeamInf,unread_scalar)==0xd2c);
static_assert(offsetof(LaserBeamInf,unread_length_samples)==0xd30);
static_assert(offsetof(LaserBeamInf,unread_sample_storage)==0x1530);
#endif

} // namespace th20
