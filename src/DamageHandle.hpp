#pragma once
#include <cstdint>
namespace th20 {
class HitInf;
struct FVector;
struct DamageHandle {
    std::uint32_t value;
    DamageHandle();
    explicit DamageHandle(std::uint32_t initial);
    std::uint32_t get() const;
    void operator=(std::uint32_t input);
    int equals(const DamageHandle& other) const;
    DamageHandle enable_damage_flag4();
    HitInf* resolve();
    void retire();
    void set_position(const FVector& position);
};
static_assert(sizeof(DamageHandle)==4);
}
