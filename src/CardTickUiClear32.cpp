// Original CardInf HUD bit0 reset at 0x00487B90: real 32B whole exact,
// called by the 875B CardInf periodic update if the Timer reaches 60 frames
// while the CardInf+0x78 bit9 is clear. The large HUD owner is borrowed;
// no fabricated 0x3344-byte aggregate is allocated.
#include "NativeCardTickViews.hpp"
#include "StageResource.hpp"
#include <cstdint>
namespace th20 {
void BackGroundInf::deactivate() {
    state_flags.active = 0;
}
}
