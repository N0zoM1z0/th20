#pragma once
#include <cstdint>

namespace th20 {
struct Enemy;
struct Vector3;
// Four-byte Enemy identifier, distinct from an animation handle. Resolution
// uses player 0's Controller and leaves stale identifiers intact.
struct EnemyHandle {
    std::uint32_t value;
    EnemyHandle() noexcept;
    explicit EnemyHandle(std::uint32_t input) noexcept;
    std::uint32_t get() const;
    void operator=(std::uint32_t input);
    Enemy* resolve();
    const Vector3& position();
};
static_assert(sizeof(EnemyHandle) == 4);
} // namespace th20
