#include "StageResource.hpp"

namespace th20 {

// Original process-wide Background owner pointer at 0x005C069C.
StageResourceOwner* process_stage_resource = nullptr;
// The outgoing background is published by the secondary initialization path.
void* native_scene_task_5c06a0 = nullptr;

extern const float native_stage_cull_distance_56fa4c = 3100.0f;

// File-backed camera-motion constants (native Stage VM).
extern const float native_stage_period_512 = 512.0f;
extern const float native_stage_period_1024 = 1024.0f;
extern const float native_stage_period_2048 = 2048.0f;
extern const float native_stage_period_4800 = 4800.0f;
extern const float native_stage_period_2000 = 2000.0f;
extern const float native_stage_period_800 = 800.0f;
extern const float native_stage_offset_minus_10 = -10.0f;
extern const float native_stage_offset_minus_15 = -15.0f;
extern const float native_stage_offset_minus_20 = -20.0f;
extern const float native_stage_offset_minus_30 = -30.0f;
extern const float native_stage_offset_minus_40 = -40.0f;
extern const float native_stage_offset_minus_50 = -50.0f;
extern const float native_stage_offset_70 = 70.0f;
extern const float native_stage_offset_200 = 200.0f;
extern const float native_stage_offset_1200 = 1200.0f;
extern const float native_stage_offset_110 = 110.0f;
extern const float native_stage_offset_minus_512 = -512.0f;

} // namespace th20
