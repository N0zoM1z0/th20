#pragma once
#include <cstdint>
namespace th20 {
class SprtInf;
struct FVector;
// The original entry callback constructs a stateless C++ delegate and
// invokes its member; no artificial storage or instruction bytes exist.
class NativeBombPulseAnimationDelegate {
public:
    std::int32_t follow_spawn_position(SprtInf* animation);
};
}
