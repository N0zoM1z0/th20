#include "SoundStream.hpp"
#include "SoundDeviceOwner.hpp"
#include "DiagnosticAllocator.hpp"
#include "NativeCardClockViews.hpp"

namespace th20 {

HRESULT StreamingSound::recreate(TrackFormat* track) {
    playing = FALSE;
    DWORD index;
    if (buffers) {
        for (index = 0; index < buffer_count; ++index) {
            if (buffers && buffers[index]) {
                buffers[index]->Release();
            }
        }
        if (buffers) {
            process_allocator->release_array(buffers);
            buffers = nullptr;
        }
    }
    DSBPOSITIONNOTIFY* positions = nullptr;
    IDirectSoundNotify* notify = nullptr;
    buffers = process_allocator->allocate_array<IDirectSoundBuffer*>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:322 LPDIRECTSOUNDBUFFER", buffer_count);
    DSBUFFERDESC desc = description;
    desc.lpwfxFormat = &track->format;
    for (index = 0; index < buffer_count; ++index) {
        if (FAILED(manager->direct_sound->CreateSoundBuffer(&desc, &buffers[index], nullptr)))
            return E_FAIL;
        if (FAILED(buffers[index]->QueryInterface(IID_IDirectSoundNotify, reinterpret_cast<void**>(&notify))))
            return E_FAIL;
        if (!notify)
            continue;
        positions = process_allocator->allocate_array<DSBPOSITIONNOTIFY>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:336 DSBPOSITIONNOTIFY", 16);
        if (!positions)
            return E_OUTOFMEMORY;
        for (DWORD part = 0; part < 16; ++part) {
            positions[part].dwOffset = notify_size * part + notify_size - 1;
            positions[part].hEventNotify = notify_event;
        }
        if (FAILED(notify->SetNotificationPositions(16, positions))) {
            if (notify) {
                notify->Release();
                notify = nullptr;
            }
            if (positions) {
                TH20_RELEASE_ARRAY_AND_RESET(positions);
            }
            return E_FAIL;
        }
        if (notify) {
            notify->Release();
            notify = nullptr;
        }
        if (positions) {
            TH20_RELEASE_ARRAY_AND_RESET(positions);
        }
    }
    return S_OK;
}

double StreamingSound::elapsed_seconds() {
    double elapsed = native_card_window_time_5b6758.current_seconds_41cb10();
    elapsed -= start_time + accumulated_pause;
    double duration = static_cast<double>(static_cast<LONG>(wave->format->total_bytes));
    duration /= static_cast<double>(wave->format->format.nSamplesPerSec) / 8.0;
    duration /= wave->format->format.wBitsPerSample;
    duration /= wave->format->format.nChannels;
    double loop_length = static_cast<double>(static_cast<LONG>(wave->format->total_bytes)) -
                         static_cast<double>(static_cast<LONG>(wave->format->loop_start));
    loop_length /= static_cast<double>(wave->format->format.nSamplesPerSec);
    loop_length /= static_cast<double>(wave->format->format.wBitsPerSample) / 8.0;
    loop_length /= wave->format->format.nChannels;
    while (elapsed >= duration)
        elapsed -= loop_length;
    return elapsed;
}

void StreamingSound::seek_seconds(double seconds) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(12));
    buffers[0]->Stop();
    DWORD offset = static_cast<int>(wave->format->format.nSamplesPerSec * seconds);
    offset *= wave->format->format.wBitsPerSample / 8;
    offset *= wave->format->format.nChannels;
    offset -= wave->format->format.nBlockAlign;
    if (static_cast<LONG>(offset) < 0)
        offset = 0;
    recreate(wave->format);
    reset(offset);
    wave->initial_size = wave->chunk.cksize;
    fill_buffer(buffers[0], wave->format->total_bytes != 0, offset);
    play(priority, play_flags, offset);
    start_time -= seconds;
}

HRESULT StreamingSound::change_track(TrackFormat* track) {
    [[maybe_unused]] HRESULT result = S_OK;
    double elapsed = elapsed_seconds();
    wave->format = track;
    seek_seconds(elapsed);
    return S_OK;
}

} // namespace th20
