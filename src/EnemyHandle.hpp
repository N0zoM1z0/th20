#pragma once
#include <cstdint>

class EnemyInf;
class EnemyID;
namespace th20 {
using Enemy = ::EnemyInf;
using EnemyHandle = ::EnemyID;
struct Vector3;
} // namespace th20
// Four-byte Enemy identifier, distinct from an animation handle. Resolution
// uses player 0's Controller and leaves stale identifiers intact.
class EnemyID {
public:
    std::uint32_t value;
    EnemyID() noexcept;
    explicit EnemyID(std::uint32_t input) noexcept;
    std::uint32_t get() const;
    void operator=(std::uint32_t input);
    EnemyInf* resolve();
    const th20::Vector3& position();
};
static_assert(sizeof(EnemyID) == 4);
