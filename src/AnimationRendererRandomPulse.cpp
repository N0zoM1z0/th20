// Advances the random engine under lock slot 10 and returns the low byte.
// The original is compiled without a C++ exception unwind frame.
#include "GameRandom.hpp"
#include "LockRegistry.hpp"
#include <mutex>
namespace th20 {
std::uint8_t GameRandom::random_byte() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(10));
    last=engine();
    return static_cast<std::uint8_t>(last);
}
}
