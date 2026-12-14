#include "StageResource.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Angle.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {
extern const float native_zero_56e0e8;
StageResourcePrimitiveHeader* __cdecl advance_stage_resource_primitive(
    StageResourcePrimitiveHeader* primitive, std::int32_t size);

std::int32_t __fastcall StageResourceOwner::update_objects() {
    for (std::int32_t object_index = 0; object_index < file->object_count;
         ++object_index) {
        StageResourceObjectRecord* object = objects[object_index].object;
        if (object->flags & StageResourceObjectRecord::has_active_animations_mask) {
            std::int32_t active_animations = 0;
            auto* primitive = reinterpret_cast<StageResourcePrimitiveHeader*>(
                reinterpret_cast<std::byte*>(object) + sizeof(*object));
            while (primitive->type >= 0) {
                Animation* animation = reinterpret_cast<Animation*>(
                    reinterpret_cast<std::uintptr_t>(primitive_animations) +
                    static_cast<std::intptr_t>(primitive->animation_index) *
                    static_cast<std::intptr_t>(sizeof(Animation)));
                current_animation_pool->update_animation(animation);
                if (animation->is_active())
                    ++active_animations;
                primitive = advance_stage_resource_primitive(primitive, primitive->size);
            }
            if (active_animations == 0)
                object->flags &= ~StageResourceObjectRecord::has_active_animations_mask;
        }
        if (object->parameters.rotation_y_velocity != native_zero_56e0e8 &&
            !state_flags.primary_rotation) {
            object->parameters.rotation_y = normalize_angle(
                object->parameters.rotation_y + object->parameters.rotation_y_velocity);
        }
    }
    return 0;
}

} // namespace th20
