// Clear the background active bit (0x00487B90). Called by CardInf::update
// after 60 frames unless spell flag bit 9 is set.
#include "CardTick.hpp"
#include "StageResource.hpp"
#include <cstdint>
namespace th20 {
void BackGroundInf::deactivate() {
    state_flags.active = 0;
}
}
