#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <mutex>

namespace th20 {

// 22 recursive mutexes of 48 bytes each, followed by one tracked depth byte
// per mutex (depths_) and the enable byte (enabled_). Tracking requires matched
// enter/leave calls while the enabled state stays fixed. Slots are 0..21.
class LockRegistry {
public:
    static constexpr std::size_t count = 22;

    LockRegistry();
    std::recursive_mutex& slot(std::size_t index);
    void enter_tracked(std::size_t index);
    void leave_tracked(std::size_t index);
    void enable();
    void disable();
    bool enabled() const { return enabled_; }

private:
    std::array<std::recursive_mutex, count> locks_;
    std::array<std::uint8_t, count> depths_{};
    bool enabled_ = false;
};

// 0x005C0240.
extern LockRegistry process_locks;

static_assert(sizeof(void*) != 4 || sizeof(std::recursive_mutex) == 48);
static_assert(sizeof(void*) != 4 || sizeof(LockRegistry) == 0x438);

} // namespace th20
