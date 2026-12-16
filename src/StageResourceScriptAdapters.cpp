#include "StageScriptProtocol.hpp"
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "StageResourceScriptAdapters.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Graphics.hpp"
#include "RenderMesh.hpp"
#include <bit>
#include <cstdint>

namespace th20 {

void stage_vm_assign_animation(StageBackgroundScriptState& state,
                               std::int32_t index, std::int32_t script) {
    SprtInf& animation = state.animations[index];
    animation.release_resources();
    state.owner->animation_file_value->bind_animation(&animation, script);
}

void stage_vm_stop_animation(SprtInf& animation) {
    animation.stop();
}

void stage_vm_reset_meshes(StageBackgroundScriptState& state) {
    for (std::int32_t index = 0; index < 2; ++index) {
        auto* mesh = state.scalars.meshes[index];
        process_allocator->release_object(mesh);
        state.scalars.meshes[index] = nullptr;
        state.scalars.mesh_half_height[index] = 112.0f;
        state.scalars.mesh_half_width[index] = 192.0f;
        state.scalars.mesh_color[index] = 0xffffffffu;
        state.mesh_phase_x[index].value = 0.0f;
        state.mesh_phase_y[index].value = 0.0f;
        state.mesh_timers[index] = 0;
        current_animation_pool->select_view(index);
        if (constants::zero < 112.0f) {
            auto* created = process_allocator->allocate_object<
                RenderMeshInf, std::int32_t, std::int32_t, std::int32_t, std::int32_t>(
                    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\effect.cpp:430 SprtID",
                    17, state.mesh_mode == std_distortion_mesh::wave_band ? 7 : 17, 0, index);
            state.scalars.meshes[index] = created;
        }
    }
}

void stage_vm_interrupt_animations(BackGroundInf& owner, std::uint32_t event) {
    owner.interrupt_animations(static_cast<std::int32_t>(event));
}

void stage_vm_set_clear_color(std::uint32_t color) {
    process_graphics.clear_color = color;
}

void stage_vm_set_primary_rotation_flag(std::uint32_t value) {
    process_stage_resource->set_primary_rotation_flag(value);
}

} // namespace th20
