#include "StageResource.hpp"

namespace th20 {

// Original process-wide Background owner pointer at 0x005C069C.
StageResourceOwner* process_stage_resource = nullptr;
// The outgoing background is published by the secondary initialization path.
void* native_scene_task_5c06a0 = nullptr;

extern const float native_stage_cull_distance_56fa4c = 3100.0f;

} // namespace th20
