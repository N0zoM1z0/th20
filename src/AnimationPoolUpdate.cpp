// Renderer update wrapper (0x00435500) around the SprtInf::update VM.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
namespace th20 {
std::int32_t SprtCtrlInf::update_animation(SprtInf* animation) {
    return animation->update();
}
}
