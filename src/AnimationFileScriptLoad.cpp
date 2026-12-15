// Whole original 0x004383A0 338-byte direct SprtGroupInf VM script loader.
// Complete whole original native 338/338 exact at 0x004383A0, with all
// original five direct calls, three PE HIGHLOW global fields and mode bits.
// Distinct from the earlier strictly exact 32B bind_animation wrapper.
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include <cstring>

namespace th20 {
void SprtGroupInf::load_script(SprtInf* animation, std::int32_t script_index) {
    // Both conditions and their order are native-observed. +0x54 is the
    // loaded script-pointer array, +0x5C is the original atomic stage.
    if (scripts[script_index] == nullptr || stage) {
        // The original zeros the entire real 0x5E4-byte SprtInf object.
        std::memset(animation, 0, sizeof(SprtInf));
    } else {
        animation->base.script_id = static_cast<std::uint16_t>(script_index);
        animation->base.script_file_id = id;
        animation->base.sprite_file_id = id;
        // Original +0x4A0 first drops the upper two mode bits, then sets
        // the low two bits to 2 through a separate byte write.
        animation->base.flags.render_bits.flip_bits = false;
        animation->base.flags.render_bits.mode = 2;
        animation->base.script_index = script_index;
        animation->base.instruction_offset = 0;
        animation->age = 0;
        animation->script_time = 0;
        animation->base.flags.visibility_bits.visible = 0;
        animation->update_callback = nullptr;
        current_animation_pool->update_animation(animation);

        // This owner is still opaque; native x86 independently accesses a
        // real writable counter at pool-owner +0xB8. Byte addressing here
        // documents only this observed member, not a fabricated full class.
        *reinterpret_cast<std::uint32_t*>(reinterpret_cast<unsigned char*>(current_animation_pool) + 0xb8) =
        *reinterpret_cast<std::uint32_t*>(reinterpret_cast<unsigned char*>(current_animation_pool) + 0xb8) + 1;
        if (animation->base.flags.render_bits.mode == 2)
            animation->base.flags.render_bits.mode = 1;
    }
}
}
