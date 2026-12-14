#include "StageResource.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Graphics.hpp"

namespace th20 {

std::int32_t __fastcall graphics_disable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);
std::int32_t __fastcall graphics_enable_depth_writes(Graphics*);

void StageBackgroundScriptState::draw_inline_animations_for_layer(std::int32_t layer) {
    for (std::int32_t index = 0; index < 8; ++index) {
        if (animations[index].sprite_data() != nullptr &&
            scalars.inline_animation_layers[index] == static_cast<std::uint32_t>(layer)) {
            process_graphics.set_clip_41dce0(3);
            graphics_disable_fog(&process_graphics);
            current_animation_pool->flush_draws();
            graphics_disable_depth_writes(&process_graphics);
            if (animations[index].sprite_data() != nullptr)
                animations[index].submit_draw();
            graphics_enable_depth_writes(&process_graphics);
            process_graphics.select_view_477520(3);
        }
    }
}

} // namespace th20
