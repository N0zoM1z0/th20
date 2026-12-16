#include "FloatConstants.hpp"
#include "StageResource.hpp"

namespace th20 {

// Process-wide background owner (0x005C069C).
BackGroundInf* process_stage_resource = nullptr;
// The outgoing background, set by the secondary initialization path.
void* secondary_stage_background = nullptr;

} // namespace th20
