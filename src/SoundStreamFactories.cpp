#include "SoundDeviceOwner.hpp"
#include "SoundStream.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include <cstring>

namespace th20 {

template WaveReader* DiagnosticAllocator::allocate_object<WaveReader>(const char*);
template StreamingSound* DiagnosticAllocator::allocate_object<StreamingSound, IDirectSoundBuffer*, DWORD, WaveReader*, DWORD>(
    const char*, IDirectSoundBuffer*, DWORD, WaveReader*, DWORD);
template DSBPOSITIONNOTIFY* DiagnosticAllocator::allocate_array<DSBPOSITIONNOTIFY>(const char*, std::int32_t);
template void DiagnosticAllocator::release_object<DSBPOSITIONNOTIFY>(DSBPOSITIONNOTIFY*);

HRESULT SoundDeviceOwner::create_memory_stream(StreamingSound** output, BYTE* data,
        ULONG size, TrackFormat* track, DWORD flags, GUID algorithm,
        DWORD count, DWORD stride, HANDLE event) {
    ecl_diagnostic_hint("StreamingSound Create \r\n");
    if (!direct_sound)
        return CO_E_NOTINITIALIZED;
    IDirectSoundBuffer* buffer = nullptr;
    WaveReader* reader = nullptr;
    DSBPOSITIONNOTIFY* positions = nullptr;
    reader = process_allocator->allocate_object<WaveReader>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:209 CWaveFile");
    reader->open_memory(data, size, track, 0);
    DWORD buffer_bytes = stride * count;
    DSBUFFERDESC desc;
    std::memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = flags | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_GLOBALFOCUS |
                   DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLVOLUME | DSBCAPS_LOCSOFTWARE;
    desc.dwBufferBytes = buffer_bytes;
    desc.guid3DAlgorithm = algorithm;
    desc.lpwfxFormat = &reader->format->format;
    HRESULT result = direct_sound->CreateSoundBuffer(&desc, &buffer, nullptr);
    if (FAILED(result))
        return E_FAIL;
    IDirectSoundNotify* notify = nullptr;
    result = buffer->QueryInterface(IID_IDirectSoundNotify, reinterpret_cast<void**>(&notify));
    if (FAILED(result))
        return E_FAIL;
    if (!notify)
        return E_FAIL;
    positions = process_allocator->allocate_array<DSBPOSITIONNOTIFY>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:237 DSBPOSITIONNOTIFY", count);
    if (!positions)
        return E_OUTOFMEMORY;
    for (DWORD index = 0; index < count; ++index) {
        positions[index].dwOffset = stride * index + stride - 1;
        positions[index].hEventNotify = event;
    }
    result = notify->SetNotificationPositions(count, positions);
    if (FAILED(result)) {
        if (notify) {
            notify->Release();
            notify = nullptr;
        }
        if (positions) {
            process_allocator->release_object(positions);
            positions = nullptr;
        }
        return E_FAIL;
    }
    if (notify) {
        notify->Release();
        notify = nullptr;
    }
    if (positions) {
        process_allocator->release_object(positions);
        positions = nullptr;
    }
    *output = process_allocator->allocate_object<StreamingSound>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:256 CStreamingSound",
        buffer, buffer_bytes, reader, stride);
    (*output)->description = desc;
    (*output)->manager = this;
    (*output)->notify_event = event;
    (*output)->busy = FALSE;
    ecl_diagnostic_hint("Success \r\n");
    return S_OK;
}

HRESULT SoundDeviceOwner::create_file_stream(StreamingSound** output, const char* path,
        DWORD flags, GUID algorithm, DWORD count, DWORD stride, HANDLE event, TrackFormat* track) {
    if (!direct_sound)
        return CO_E_NOTINITIALIZED;
    IDirectSoundBuffer* buffer = nullptr;
    WaveReader* reader = nullptr;
    DSBPOSITIONNOTIFY* positions = nullptr;
    reader = process_allocator->allocate_object<WaveReader>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:119 CWaveFile");
    if (reader->open_file(path, track, 1) != S_OK) {
        process_allocator->release_object(reader);
        reader = nullptr;
        return E_FAIL;
    }
    DWORD buffer_bytes = stride * count;
    DSBUFFERDESC desc;
    std::memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = flags | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_GLOBALFOCUS |
                   DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLVOLUME | DSBCAPS_LOCSOFTWARE;
    desc.dwBufferBytes = buffer_bytes;
    desc.guid3DAlgorithm = algorithm;
    desc.lpwfxFormat = &reader->format->format;
    IDirectSoundNotify* notify = nullptr;
    HRESULT result = direct_sound->CreateSoundBuffer(&desc, &buffer, nullptr);
    if (FAILED(result))
        return E_FAIL;
    if (!buffer)
        return E_FAIL;
    result = buffer->QueryInterface(IID_IDirectSoundNotify, reinterpret_cast<void**>(&notify));
    if (FAILED(result))
        return E_FAIL;
    if (!notify)
        return E_FAIL;
    positions = process_allocator->allocate_array<DSBPOSITIONNOTIFY>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:154 DSBPOSITIONNOTIFY", count);
    if (!positions)
        return E_OUTOFMEMORY;
    for (DWORD index = 0; index < count; ++index) {
        positions[index].dwOffset = stride * index + stride - 1;
        positions[index].hEventNotify = event;
    }
    result = notify->SetNotificationPositions(count, positions);
    if (FAILED(result)) {
        if (notify) {
            notify->Release();
            notify = nullptr;
        }
        if (positions) {
            process_allocator->release_object(positions);
            positions = nullptr;
        }
        return E_FAIL;
    }
    if (notify) {
        notify->Release();
        notify = nullptr;
    }
    if (positions) {
        process_allocator->release_object(positions);
        positions = nullptr;
    }
    *output = process_allocator->allocate_object<StreamingSound>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\zwave.cpp:173 CStreamingSound",
        buffer, buffer_bytes, reader, stride);
    (*output)->description = desc;
    (*output)->manager = this;
    (*output)->notify_event = event;
    (*output)->busy = FALSE;
    return S_OK;
}

} // namespace th20
