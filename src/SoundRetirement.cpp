#include "SoundInf.hpp"

namespace th20 {
void SoundEffectChannel::stop() {
    was_playing = 0;
    if (buffer) {
        DWORD status;
        // The GetStatus HRESULT is stored first, then replaced by the playing bit.
        was_playing = buffer->GetStatus(&status);
        was_playing = status & DSBSTATUS_PLAYING;
        buffer->Stop();
    }
}

void SoundEffectChannel::resume() {
    if (buffer && was_playing) {
        buffer->Play(0, 0, definition->play_flags);
    }
}

void SoundInf::resume_channels() {
    for (std::int32_t index = 0; index < 90; ++index) {
        auto& channels = effects;
        channels[index].resume();
    }
}

void SoundInf::clear_queued_track() {
    queued_track[0] = '\0';
}

void SoundInf::clear_effect_requests() {
    auto& queue = requests;
    queue[0].id = -1;
    for (std::int32_t index = 0; index < 90; ++index) {
        auto& channels = effects;
        channels[index].stop();
    }
}
} // namespace th20
