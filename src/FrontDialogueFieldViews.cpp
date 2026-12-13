#include "HudGauge.hpp"
#include "SoundInf.hpp"

namespace th20 {

char* SoundInf::queued_track_name() {
    return queued_track;
}

AnimationFile* FrontInf::message_animation_file() {
    return message_file;
}

} // namespace th20
