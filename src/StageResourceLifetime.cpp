#include "StageResource.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticAllocator.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "RenderMesh.hpp"
#include "Session.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
extern void* native_scene_task_5c06a0;
extern StageResourcePrimitiveHeader* __cdecl advance_stage_resource_primitive(
    StageResourcePrimitiveHeader*, std::int32_t);
extern template void DiagnosticAllocator::release_referenced_object<RenderMesh>(RenderMesh* const&);

StageOverlayColor::StageOverlayColor() noexcept : packed(0) {}
StageResourceFlags::StageResourceFlags() noexcept
    : active(0), hide_on_fade(0), fading(0), hidden(0), primary_rotation(0) {}

StageBackgroundFogOwner::StageBackgroundFogOwner() noexcept
    : instruction_offset(0), camera_motion(0), owner(nullptr),
      scalars{.fields_before_cull_distance{}, .cull_distance_squared=0.0f,
              .mesh_addresses{0}, .mesh_half_height{}, .mesh_half_width{}, .mesh_color{}},
      mesh_mode(0), overlay() {}

StageBackgroundFogOwner::~StageBackgroundFogOwner() noexcept = default;

StageResourceOwner::StageResourceOwner() noexcept
    : primitive_animations(nullptr), file(nullptr), objects(nullptr), instances(nullptr),
      instructions(nullptr), animation_file_value(nullptr), render_counts{0,0,0},
      state_flags_bits(), stage_id(0), frame_count(0), original_data(nullptr),
      data_size(0), additional_draw(nullptr) {
    ecl_diagnostic_hint("initialize BackGroundInf\n");
}

StageResourceOwner::~StageResourceOwner() {
    ecl_diagnostic_hint("shutdown BackGroundInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    process_chain->remove(additional_draw);
    if (primitive_animations) {
        Animation* animation = primitive_animations;
        for (std::int32_t i = 0; i < file->animation_count; ++i) {
            animation->release_resources();
            ++animation;
        }
        TH20_RELEASE_BYTES_AND_RESET(primitive_animations);
    }
    for (std::int32_t i = 0; i < 8; ++i)
        script_state.animations[i].release_resources();
    if (file) {
        if (file) {
            process_allocator->release_bytes(const_cast<StageResourceFileHeader*>(file));
            file = nullptr;
        }
    }
    if (original_data) {
        if (original_data) {
            process_allocator->release_bytes(const_cast<std::byte*>(original_data));
            original_data = nullptr;
        }
    }
    original_data = nullptr;
    if (script_state.scalars.mesh_addresses[0]) {
        process_allocator->release_referenced_object(
            reinterpret_cast<RenderMesh* const&>(script_state.scalars.mesh_addresses[0]));
        script_state.scalars.mesh_addresses[0] = 0;
    }
    if (script_state.scalars.mesh_addresses[1]) {
        process_allocator->release_referenced_object(
            reinterpret_cast<RenderMesh* const&>(script_state.scalars.mesh_addresses[1]));
        script_state.scalars.mesh_addresses[1] = 0;
    }
    if (!session.flag0_value())
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430((stage_id & 1) + 3);
    if (process_stage_resource == this)
        process_stage_resource = nullptr;
    if (native_scene_task_5c06a0 == this)
        native_scene_task_5c06a0 = nullptr;
}

void StageResourceOwner::enable() {
    update_node->enable();
    draw_node->enable();
    additional_draw->enable();
    std::int32_t animation_index = 0;
    for (std::int32_t i = 0; i < file->object_count; ++i) {
        objects[i].object->flags = 1;
        auto* primitive = reinterpret_cast<StageResourcePrimitiveHeader*>(
            reinterpret_cast<std::byte*>(objects[i].object) + sizeof(StageResourceObjectRecord));
        while (primitive->type >= 0) {
            animation_file_value->bind_animation(&primitive_animations[animation_index], primitive->script_index);
            primitive->animation_index = static_cast<std::int16_t>(animation_index);
            ++animation_index;
            primitive = advance_stage_resource_primitive(primitive, primitive->size);
        }
    }
    script_state.instruction_offset = 0;
}
}
