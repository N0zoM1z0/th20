#include "SoundStream.hpp"
#include "EclDiagnostic.hpp"
#include <cstring>

namespace th20 {

// Native file reset reads the zero-initialized BSS word at 0x005C0004.
// Both direct PE references are reads; a separate producing owner is not established.
DWORD wave_file_base_offset = 0;

HRESULT WaveReader::open_file(const char* path, TrackFormat* track, DWORD flags) {
    mode = flags;
    memory_mode = FALSE;
    if (mode == 1) {
        if (!path)
            return E_INVALIDARG;
        ecl_diagnostic_hint("Streaming File Open %s\r\n", path);
        WCHAR wide_path[MAX_PATH + 1];
        std::memset(wide_path, 0, sizeof(wide_path));
        MultiByteToWideChar(932, 0, path, -1, wide_path, MAX_PATH);
        file = CreateFileW(wide_path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (file == INVALID_HANDLE_VALUE) {
            ecl_diagnostic_hint("error!\n");
            return E_FAIL;
        }
        format = track;
        filename = path;
        reset(false, 0);
        initial_size = chunk.cksize;
        loop_mode = 0;
    }
    return S_OK;
}

HRESULT WaveReader::read(BYTE* destination, DWORD count, DWORD* read_count) {
    if (memory_mode) {
        if (!current)
            return CO_E_NOTINITIALIZED;
        if (read_count)
            *read_count = 0;
        if (current + count > data + data_size)
            count = data_size - (current - data);
        std::memcpy(destination, current, count);
        current += count;
        if (read_count)
            *read_count = count;
        return S_OK;
    } else {
        if (!file)
            return CO_E_NOTINITIALIZED;
        if (!destination || !read_count)
            return E_INVALIDARG;
        DWORD request = count;
        if (request > chunk.cksize)
            request = chunk.cksize;
        chunk.cksize -= request;
        DWORD actual;
        ReadFile(file, destination, request, &actual, nullptr);
        if (read_count)
            *read_count = actual;
        return S_OK;
    }
}

HRESULT WaveReader::reset(bool loop, DWORD offset) {
    if (memory_mode) {
        current = data;
        if (static_cast<LONG>(format->total_bytes) > 0)
            data_size = format->total_bytes;
        if (loop && static_cast<LONG>(format->loop_start) > 0)
            current += format->loop_start;
    } else {
        if (file == INVALID_HANDLE_VALUE || !file)
            return CO_E_NOTINITIALIZED;
        [[maybe_unused]] DWORD position;
        if (loop && static_cast<LONG>(format->loop_start) > 0) {
            position = SetFilePointer(file, wave_file_base_offset + format->loop_start + format->file_offset, nullptr, FILE_BEGIN);
            chunk.cksize = format->total_bytes - format->loop_start;
        } else {
            if (offset >= format->total_bytes)
                offset -= format->total_bytes - format->loop_start;
            position = SetFilePointer(file, wave_file_base_offset + format->file_offset + offset, nullptr, FILE_BEGIN);
            chunk.cksize = format->total_bytes - offset;
        }
    }
    return S_OK;
}

HRESULT CSound::restore_buffer(IDirectSoundBuffer* buffer, BOOL* restored) {
    if (!buffer)
        return CO_E_NOTINITIALIZED;
    if (restored)
        *restored = FALSE;
    DWORD status;
    HRESULT result = buffer->GetStatus(&status);
    if (FAILED(result))
        return result;
    if (status & DSBSTATUS_BUFFERLOST) {
        do {
            result = buffer->Restore();
            if (result == DSERR_BUFFERLOST)
                Sleep(10);
            result = buffer->Restore();
        } while (result != DS_OK);
        if (restored)
            *restored = TRUE;
        return S_OK;
    } else {
        return S_FALSE;
    }
}

HRESULT CSound::fill_buffer(IDirectSoundBuffer* buffer, BOOL repeat, DWORD offset) {
    BYTE* data = nullptr;
    DWORD length = 0;
    DWORD actual = 0;
    if (!buffer)
        return CO_E_NOTINITIALIZED;
    HRESULT result = restore_buffer(buffer, nullptr);
    if (FAILED(result))
        return result;
    result = buffer->Lock(0, buffer_size, reinterpret_cast<void**>(&data), &length, nullptr, nullptr, 0);
    if (FAILED(result))
        return result;
    {
        wave->reset(false, offset);
    }
    result = wave->read(data, length, &actual);
    if (FAILED(result))
        return result;
    if (actual == 0) {
        std::memset(data, static_cast<BYTE>(wave->format->format.wBitsPerSample == 8 ? 128 : 0), length);
    } else if (actual < length) {
        if (repeat) {
            DWORD written = actual;
            while (written < length) {
                result = wave->reset(true, 0);
                if (FAILED(result))
                    return result;
                result = wave->read(data + written, length - written, &actual);
                if (FAILED(result))
                    return result;
                written += actual;
            }
        } else {
            std::memset(data + actual, static_cast<BYTE>(wave->format->format.wBitsPerSample == 8 ? 128 : 0), length - actual);
        }
    }
    buffer->Unlock(data, length, nullptr, 0);
    return S_OK;
}

HRESULT StreamingSound::reset(DWORD offset) {
    if (!buffers[0] || !wave)
        return CO_E_NOTINITIALIZED;
    last_play_position = 0;
    play_progress = 0;
    next_write_offset = 0;
    fill_silence = FALSE;
    field_98 = 0;
    BOOL restored;
    HRESULT result = restore_buffer(buffers[0], &restored);
    if (FAILED(result))
        return result;
    if (restored) {
        result = fill_buffer(buffers[0], FALSE, offset);
        if (FAILED(result))
            return result;
    }
    wave->reset(wave->loop_mode == 1, offset);
    return buffers[0]->SetCurrentPosition(0);
}

} // namespace th20
