#include "SystemProtocol.hpp"
#include "SoundStream.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include <cstring>

namespace th20 {

CWaveFile::CWaveFile() noexcept {
    format = nullptr;
    mmio_handle = nullptr;
    initial_size = 0;
    memory_mode = FALSE;
    std::memset(&chunk, 0, sizeof(chunk));
    std::memset(&riff_chunk, 0, sizeof(riff_chunk));
    // The original clears only the first 20 bytes of MMIOINFO.
    std::memset(&mmio_info, 0, sizeof(MMCKINFO));
    mode = sound_wave_source::memory;
    data = nullptr;
    current = nullptr;
    data_size = 0;
    file = nullptr;
    filename = nullptr;
    paused_offset = 0;
    loop_mode = 0;
}

CWaveFile::~CWaveFile() {
    close_file();
}

HRESULT CWaveFile::close_file() {
    if (mode == sound_wave_source::streaming_file) {
        ecl_diagnostic_hint("Streaming File Close \r\n");
        CloseHandle(file);
        file = INVALID_HANDLE_VALUE;
    }
    return S_OK;
}

HRESULT CWaveFile::open_memory(BYTE* bytes, ULONG size, TrackFormat* track, DWORD flags) {
    format = track;
    data_size = size;
    data = bytes;
    current = data;
    memory_mode = TRUE;
    if (flags != 1)
        return E_NOTIMPL;
    return S_OK;
}

CSound::CSound(IDirectSoundBuffer** source, DWORD size, DWORD count, CWaveFile* reader) {
    buffers = process_allocator->allocate_array<IDirectSoundBuffer*>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:278 LPDIRECTSOUNDBUFFER", count);
    DWORD index;
    for (index = 0; index < count; ++index)
        buffers[index] = source[index];
    buffer_size = size;
    buffer_count = count;
    wave = reader;
    fill_buffer(buffers[0], FALSE, 0);
    for (index = 0; index < count; ++index)
        buffers[index]->SetCurrentPosition(0);
    playing = FALSE;
    paused = FALSE;
}

CSound::~CSound() {
    for (DWORD index = 0; index < buffer_count; ++index) {
        if (buffers[index]) {
            buffers[index]->Release();
            buffers[index] = nullptr;
        }
    }
    if (buffers) {
        process_allocator->release_array(buffers);
        buffers = nullptr;
    }
    if (wave) {
        process_allocator->release_object(wave);
        wave = nullptr;
    }
}

HRESULT CSound::reset(DWORD) { return S_OK; }

HRESULT CSound::stop(std::int32_t close) {
    if (!buffers)
        return CO_E_NOTINITIALIZED;
    HRESULT result = S_OK;
    playing = FALSE;
    paused = FALSE;
    for (DWORD index = 0; index < buffer_count; ++index) {
        result |= buffers[index]->Stop();
        result |= buffers[index]->SetCurrentPosition(0);
    }
    fade_type = sound_fade_type::none;
    if (close)
        wave->close_file();
    return result;
}

CStreamingSound::CStreamingSound(IDirectSoundBuffer* buffer, DWORD size, CWaveFile* reader, DWORD notify)
    : CSound(&buffer, size, 1, reader) {
    notify_event = nullptr;
    fill_silence = FALSE;
    busy = FALSE;
    last_play_position = 0;
    play_progress = 0;
    next_write_offset = 0;
    end_reached = 0;
    notify_size = notify;
}

CStreamingSound::~CStreamingSound() = default;

template void DiagnosticAllocator::release_object<CWaveFile>(CWaveFile*);
template void DiagnosticAllocator::release_object<CStreamingSound>(CStreamingSound*);

} // namespace th20
