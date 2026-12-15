#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
// Look up the sprite file (SprtInf+0x1C) through the renderer manager.
// The manager's layout is still unknown.
SprtGroupInf* SprtInf::animation_file() {
    return current_animation_pool->file_by_index(base.sprite_file_id);
}

// Sprites live in the 0x70-byte SprtGroupInf; each element is 0x58 bytes.
SprtDataInf* SprtGroupInf::sprite(std::int32_t index) {
    return &sprites[index];
}

// Current sprite: the index is stored at AnimationBase+0x20.
SprtDataInf* SprtInf::sprite_data() {
    SprtGroupInf* file = animation_file();
    const std::int32_t index = base.sprite_index;
    return file->sprite(index);
}

// Indexed sprite lookup used by geometry preparation.
SprtDataInf* SprtInf::sprite_data(std::int32_t index) {
    SprtGroupInf* file = animation_file();
    return file->sprite(index);
}
} // namespace th20
