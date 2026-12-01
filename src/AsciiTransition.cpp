#include "TextLine.hpp"
#include "AnimationFile.hpp"

namespace th20 {

AnimationFile* AsciiInf::current_animation_file() {
    return animation_file;
}

void AsciiInf::create_transition_animation(float width, float height) {
    Vector3 position(width * 2.0f, height * 2.0f, 0.0f);
    if (loading_handle == 0u) {
        AnimationFile* file = current_animation_file();
        loading_handle = file->spawn(nullptr, 17, position, 0.0f, -1, nullptr);
    }
}

} // namespace th20
