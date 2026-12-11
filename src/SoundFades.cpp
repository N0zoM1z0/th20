#include "SoundStream.hpp"

namespace th20 {

std::int32_t CSound::update_duck_in() {
    if (fade_type == 3) {
        --fade_progress;
        if (fade_progress <= 0) {
            fade_type = 0;
            return 1;
        }
        int volume = 0 - fade_progress * 1000 / fade_total;
        set_volume(volume);
    }
    return 0;
}

std::int32_t CSound::update_fade_in() {
    if (fade_type == 2) {
        --fade_progress;
        if (fade_progress <= 0) {
            fade_type = 0;
            return 1;
        }
        int volume = 0 - fade_progress * 5000 / fade_total;
        set_volume(volume);
    }
    return 0;
}

std::int32_t CSound::update_duck_out() {
    if (fade_type == 4) {
        --fade_progress;
        if (fade_progress <= 0) {
            fade_type = 0;
            return 1;
        }
        int volume = fade_progress * 1000 / fade_total - 1000;
        set_volume(volume);
    }
    return 0;
}

std::int32_t CSound::update_fade_out() {
    if (fade_type == 1) {
        --fade_progress;
        if (fade_progress <= 0) {
            fade_type = 0;
            buffers[0]->Stop();
            return 1;
        }
        int volume = fade_progress * 5000 / fade_total - 5000;
        set_volume(volume);
    }
    return 0;
}

void SoundInf::update_streams() {
    if (stream) {
        stream->update_fade_out();
        stream->update_fade_in();
        stream->update_duck_out();
        stream->update_duck_in();
    }
}

} // namespace th20
