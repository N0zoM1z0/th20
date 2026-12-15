#include "AnimationFile.hpp"

namespace th20 {

AnimationHandle SprtGroupInf::spawn_flag2_position(
    const char* expected_stem, std::int32_t script, const FVector& position,
    float rotation, std::int32_t layer, SprtInf** output) {
    return spawn(expected_stem, script, &position, rotation, layer, 2, output);
}

} // namespace th20
