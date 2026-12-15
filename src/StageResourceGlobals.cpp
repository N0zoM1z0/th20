#include "FloatConstants.hpp"
#include "StageResource.hpp"

namespace th20 {

// Original process-wide Background owner pointer at 0x005C069C.
BackGroundInf* process_stage_resource = nullptr;
// The outgoing background is published by the secondary initialization path.
void* secondary_stage_background = nullptr;


// File-backed camera-motion constants (native Stage VM).

} // namespace th20
