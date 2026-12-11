#include "SoundStream.hpp"
#include "NativeCardClockViews.hpp"
#include "EclDiagnostic.hpp"
#include <cstdlib>

namespace th20 {

// Both settings are written from the configuration at 0x004E0FC0.
std::int32_t music_volume;
std::int32_t effect_volume;

TrackFormat* WaveReader::get_format() const {
    return format;
}

DWORD WaveReader::saved_position() const {
    return paused_offset;
}

DWORD WaveReader::file_position() {
    return SetFilePointer(file, 0, nullptr, FILE_CURRENT);
}

HRESULT WaveReader::reopen(TrackFormat* track, DWORD offset) {
    if (memory_mode)
        return E_FAIL;
    if (file == INVALID_HANDLE_VALUE)
        open_file(filename, track, 1);
    if (file == INVALID_HANDLE_VALUE)
        return E_FAIL;
    loop_mode = 0;
    format = track;
    ecl_diagnostic_hint("%s %d %d\n", track->name, track->loop_start, track->total_bytes);
    reset(false, offset);
    initial_size = chunk.cksize;
    return S_OK;
}

WaveReader* CSound::get_wave() const {
    return wave;
}

IDirectSoundBuffer* CSound::get_buffer(DWORD index) {
    if (!buffers)
        return nullptr;
    if (index >= buffer_count)
        return nullptr;
    return buffers[index];
}

IDirectSoundBuffer* CSound::get_free_buffer() {
    if (!buffers)
        return nullptr;
    DWORD index;
    for (index = 0; index < buffer_count; ++index) {
        if (buffers[index]) {
            DWORD status = 0;
            buffers[index]->GetStatus(&status);
            if (!(status & DSBSTATUS_PLAYING))
                break;
        }
    }
    if (index != buffer_count)
        return buffers[index];
    else
        return buffers[std::rand() % buffer_count];
}

HRESULT CSound::reset_positions() {
    if (!buffers)
        return CO_E_NOTINITIALIZED;
    HRESULT result = S_OK;
    for (DWORD index = 0; index < buffer_count; ++index) {
        result |= buffers[index]->SetCurrentPosition(0);
    }
    return result;
}

void CSound::fade_out(float seconds) {
    fade_type = 1;
    int frames = static_cast<int>(seconds * 60.0f);
    fade_progress = frames;
    fade_total = frames;
}

void SoundInf::fade_out(float seconds) {
    if (stream)
        stream->fade_out(seconds);
}

HRESULT CSound::reopen(TrackFormat* track, DWORD offset) {
    return wave->reopen(track, offset);
}

HRESULT CSound::pause() {
    if (!buffers)
        return CO_E_NOTINITIALIZED;
    HRESULT result = S_OK;
    if (!playing) {
        paused = FALSE;
        return CO_E_NOTINITIALIZED;
    }
    playing = FALSE;
    paused = TRUE;
    result |= buffers[0]->Stop();
    pause_time = native_card_window_time_5b6758.current_seconds_41cb10();
    wave->paused_offset = wave->file_position() - wave->format->file_offset;
    wave->close_file();
    return result;
}

HRESULT CSound::resume() {
    if (!buffers)
        return CO_E_NOTINITIALIZED;
    if (!paused)
        return CO_E_NOTINITIALIZED;
    paused = FALSE;
    reopen(wave->get_format(), wave->saved_position());
    IDirectSoundBuffer* buffer = buffers[0];
    playing = TRUE;
    const double now = native_card_window_time_5b6758.current_seconds_41cb10();
    accumulated_pause = now - pause_time + accumulated_pause;
    return buffer->Play(0, priority, play_flags);
}

HRESULT CSound::set_volume(std::int32_t volume) {
    float scale = static_cast<float>(music_volume) / 100.0f;
    if (music_volume) {
        scale = 1.0f - scale;
        scale *= scale;
        scale = 1.0f - scale;
        return buffers[0]->SetVolume(static_cast<int>((volume + 5000) * scale) - 5000);
    } else {
        return buffers[0]->SetVolume(DSBVOLUME_MIN);
    }
}

HRESULT CSound::play(DWORD new_priority, DWORD flags, DWORD offset) {
    if (!buffers)
        return CO_E_NOTINITIALIZED;
    IDirectSoundBuffer* buffer = get_free_buffer();
    if (!buffer)
        return E_FAIL;
    BOOL restored;
    HRESULT result = restore_buffer(buffer, &restored);
    if (FAILED(result))
        return result;
    if (restored) {
        result = fill_buffer(buffer, FALSE, offset);
        if (FAILED(result))
            return result;
        reset_positions();
    }
    fade_type = 0;
    fade_progress = 0;
    fade_total = 0;
    set_volume(0);
    playing = TRUE;
    priority = new_priority;
    play_flags = flags;
    field_30 = 0;
    start_time = native_card_window_time_5b6758.current_seconds_41cb10();
    field_50 = 0;
    accumulated_pause = 0;
    pause_time = 0;
    return buffer->Play(0, new_priority, flags);
}

void SoundEffectChannel::play(std::int32_t value) {
    if (!buffer)
        return;
    buffer->Stop();
    buffer->SetCurrentPosition(0);
    buffer->SetPan(value);
    pan = value;
    float scale = static_cast<float>(effect_volume) / 100.0f;
    if (effect_volume) {
        scale = 1.0f - scale;
        scale = scale * scale * scale;
        scale = 1.0f - scale;
        buffer->SetVolume(static_cast<int>((definition->volume + 5000) * scale) - 5000);
    } else {
        buffer->SetVolume(DSBVOLUME_MIN);
    }
    buffer->Play(0, 0, definition->play_flags);
}

} // namespace th20
