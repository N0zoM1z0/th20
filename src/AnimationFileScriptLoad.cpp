// Direct SprtGroupInf VM script load (0x004383A0), distinct from the short
// bind_animation wrapper.
#include "AnimationProtocol.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include <cstring>

namespace th20 {
void SprtGroupInf::load_script(SprtInf* animation, std::int32_t script_index) {
    // scripts is the loaded script-pointer array and stage the atomic load
    // stage; both are checked in this order.
    if (scripts[script_index] == nullptr || stage) {
        // Zero the entire 0x5E4-byte SprtInf object.
        std::memset(animation, 0, sizeof(SprtInf));
    } else {
        animation->base.script_id = static_cast<std::uint16_t>(script_index);
        animation->base.script_file_id = id;
        animation->base.sprite_file_id = id;
        // render_bits: first clear the two flip_bits, then set the two mode
        // bits to 2 with a separate byte write.
        animation->base.flags.render_bits.flip_bits = false;
        animation->base.flags.render_bits.mode = anm_update_mode::first_update;
        animation->base.script_index = script_index;
        animation->base.instruction_offset = 0;
        animation->age = 0;
        animation->script_time = 0;
        animation->base.flags.visibility_bits.visible = 0;
        animation->update_callback = nullptr;
        current_animation_pool->update_animation(animation);

        current_animation_pool->script_load_count =
        current_animation_pool->script_load_count + 1;
        if (animation->base.flags.render_bits.mode == anm_update_mode::first_update)
            animation->base.flags.render_bits.mode = anm_update_mode::freezes_with_game;
    }
}
}
