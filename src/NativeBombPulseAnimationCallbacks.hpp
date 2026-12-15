#pragma once
#include <cstdint>
namespace th20 {
class SprtInf;
struct FVector;
// The original entry callback constructs a stateless C++ delegate and
// invokes its member; no artificial storage or instruction bytes exist.
class NativeBombPulseAnimationDelegate {
public:
    std::int32_t update_478610(SprtInf* animation);
};
struct NativeAnimationPositionRelayView {
    void set_position_forward_450320(const FVector& position);
};
struct NativeAnimationPoolPositionView {
    void set_animation_position_4502f0(SprtInf* animation,const FVector& position);
};
}
