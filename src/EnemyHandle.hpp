#pragma once
#include <cstdint>

class EnemyInf;
class EnemyID;
namespace th20 {
using EnemyHandle = ::EnemyID;
struct FVector;
} // namespace th20
// Four-byte EnemyInf identifier, distinct from an animation handle. Resolution
// uses player 0's Controller and leaves stale identifiers intact.
class EnemyID {
public:
    std::uint32_t value;
    EnemyID() noexcept;
    explicit EnemyID(std::uint32_t input) noexcept;
    std::uint32_t get() const;
    void operator=(std::uint32_t input);
    EnemyInf* resolve();
    const th20::FVector& position();
};
static_assert(sizeof(EnemyID) == 4);
