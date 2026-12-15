#pragma once
#include <cstdint>

namespace th20 {

// Four-byte identifier value. Its original name is unknown.
struct Identifier32 {
    std::uint32_t value;
    Identifier32();
    explicit Identifier32(std::uint32_t input);
    std::uint32_t get() const;
    void operator=(std::uint32_t input);
    int equals(const Identifier32& other) const;
    Identifier32 enable_damage_flag4();
};
static_assert(sizeof(Identifier32) == 4);

} // namespace th20
