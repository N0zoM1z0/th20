#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Cursor.hpp"
#include "IntegerTriple.hpp"

namespace th20 {
void Animation::interpolate_color(std::int32_t duration, std::int32_t mode,
                                 std::uint32_t from_color, std::uint32_t to_color) {
    IntegerTriple from(static_cast<std::uint8_t>((from_color >> 16) & 255u),
                       static_cast<std::uint8_t>((from_color >> 8) & 255u),
                       static_cast<std::uint8_t>(from_color & 255u));
    IntegerTriple to(static_cast<std::uint8_t>((to_color >> 16) & 255u),
                     static_cast<std::uint8_t>((to_color >> 8) & 255u),
                     static_cast<std::uint8_t>(to_color & 255u));
    auto& interpolation = base.interpolation_e0;
    interpolation.begin(duration, mode, from, to);
}
void AnimationHandle::set_packed_color(std::uint32_t color) {
    Animation* animation = resolve();
    if (animation) animation->set_packed_color(color);
}
AnimationHandle AnimationFile::spawn_flag4(const char* expected_stem, std::int32_t script,
                                          const Vector3& position, Animation** output) {
    return spawn(expected_stem, script, &position, 0.0f, -1, 4, output);
}
std::int32_t Cursor::operator=(std::int32_t value) {
    if (count != 0) {
        current = value >= count ? count - 1 : value < 0 ? 0 : value;
        while (is_excluded(current)) {
            ++current;
            if (current >= count) current = 0;
        }
    } else current = value;
    return current;
}
} // namespace th20
