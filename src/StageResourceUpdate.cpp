#include "SystemProtocol.hpp"
#include "StageResource.hpp"
#include "Graphics.hpp"

namespace th20 {
void normalize_vector3(FVector& output, const FVector& input);

std::int32_t __fastcall BackGroundInf::update() {
    if (state_flags.hidden)
        return chain_action::continue_chain;
    if (state_flags.fading && static_cast<std::int32_t>(fade_timer) >= 60)
        return chain_action::continue_chain;

    for (std::int32_t index = 0; index < 3; ++index) {
        script_state.camera.points[index].x = 0.0f;
        script_state.camera.points[index].y = 0.0f;
    }
    script_state.camera.final_vector = FVector(0.0f, 0.0f, 0.0f);
    const FVector camera_target = script_state.camera.facing + script_state.camera.facing_offset;
    normalize_vector3(script_state.camera.view_direction, camera_target);
    script_state.overlay.value = 0x00808080u;

    if (!state_flags.fading || static_cast<std::int32_t>(fade_timer) < 30) {
        update_objects();
        script_state.execute_script();
    }

    process_graphics.viewports[3] = script_state.camera;
    for (std::int32_t index = 0; index < 8; ++index)
        script_state.animations[index].update();
    script_state.update_meshes();
    ++frame_count;
    return chain_action::continue_chain;
}

} // namespace th20
