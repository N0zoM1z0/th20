#include "StageResource.hpp"
#include "Graphics.hpp"
#include "Session.hpp"
#include "DiagnosticLog.hpp"
#include "TaskInfo.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
extern void* native_scene_task_5c06a0;
extern const float native_stage_cull_distance_56fa4c;

std::int32_t __cdecl stage_background_early_callback(void*);
std::int32_t __cdecl stage_background_late_callback(void*);

std::int32_t __cdecl stage_background_update_callback(void* owner) {
    return static_cast<StageResourceOwner*>(owner)->update();
}

std::int32_t StageResourceOwner::initialize_background(const char* filename, std::int32_t index) {
    if (index == 0)
        process_stage_resource = this;
    else
        native_scene_task_5c06a0 = this;
    stage_id = session.clamped_field_1f4();
    if (load_background(filename) != 0) {
        report_log_error(&diagnostic_log, "ステージデータが読み込めません。データが壊れています\r\n");
        return -1;
    }

    script_state.owner = this;
    script_state.camera = process_graphics.viewports[3];
    script_state.camera.vector_00 = Vector3(0.0f, 0.0f, -600.0f);
    script_state.camera.vector_0c = Vector3(0.0f, 300.0f, 600.0f);
    script_state.camera.vector_18 = Vector3(0.0f, 1.0f, 0.0f);
    script_state.camera.vector_3c = Vector3(0.0f, 0.0f, 0.0f);
    script_state.camera.vector_48 = Vector3(0.0f, 0.0f, 0.0f);
    script_state.scalars.cull_distance_squared =
        native_stage_cull_distance_56fa4c * native_stage_cull_distance_56fa4c;

    reinterpret_cast<TaskInfo*>(this)->update_node = register_update_disabled(
        index + 0x16, stage_background_update_callback, this);
    reinterpret_cast<TaskInfo*>(this)->draw_node = register_draw_disabled(
        index + 3, stage_background_early_callback, this);
    additional_draw = register_draw_disabled(index + 6, stage_background_late_callback, this);

    frame_count = 0;
    script_state.timer = 0;
    script_state.direction_interpolation.stop();
    script_state.position_interpolation.stop();
    state_flags |= 1u;
    return 0;
}
} // namespace th20
