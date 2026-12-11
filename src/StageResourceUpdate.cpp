#include "StageResource.hpp"
#include "Graphics.hpp"

namespace th20 {
void normalize_vector3_45cf10(Vector3& output, const Vector3& input);

std::int32_t __fastcall StageResourceOwner::update() {
    if ((state_flags >> 3) & 1u)
        return 1;
    if (((state_flags >> 2) & 1u) && static_cast<std::int32_t>(fade_timer) >= 60)
        return 1;

    for (std::int32_t index = 0; index < 3; ++index) {
        script_state.camera.points[index].x = 0.0f;
        script_state.camera.points[index].y = 0.0f;
    }
    script_state.camera.final_vector = Vector3(0.0f, 0.0f, 0.0f);
    const Vector3 camera_target = script_state.camera.vector_0c + script_state.camera.vector_48;
    normalize_vector3_45cf10(script_state.camera.vector_24, camera_target);
    script_state.overlay_color = 0x00808080u;

    if (!((state_flags >> 2) & 1u) || static_cast<std::int32_t>(fade_timer) < 30) {
        update_objects();
        script_state.execute_script();
    }

    process_graphics.viewports[3] = script_state.camera;
    for (std::int32_t index = 0; index < 8; ++index)
        script_state.animations[index].update();
    script_state.update_meshes();
    ++frame_count;
    return 1;
}

} // namespace th20
