#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"

namespace th20 {
// Original SprtInf+0x1C file identity goes through the real Renderer
// manager interface. The owner layout remains unknown: use its true ABI.
SprtGroupInf* SprtInf::animation_file() {
    return current_animation_pool->file_by_index(base.field_1c);
}

// Native SprtDataInf storage belongs to the existing 0x70-byte SprtGroupInf;
// the original sprite element is 0x58 bytes, not a fabricated prefix.
SprtDataInf* SprtGroupInf::sprite(std::int32_t index) {
    return &sprites[index];
}

// Complete typed native SprtInf sprite lookup. The original script/sprite
// selector lives in AnimationBase+0x20 and uses the real file lookup above.
SprtDataInf* SprtInf::sprite_data() {
    SprtGroupInf* file = animation_file();
    const std::int32_t index = base.field_20;
    return file->sprite(index);
}

// Native indexed sprite lookup used by SprtInf's geometry preparation.
SprtDataInf* SprtInf::sprite_data(std::int32_t index) {
    SprtGroupInf* file = animation_file();
    return file->sprite(index);
}
} // namespace th20
