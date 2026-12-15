#include "SoundStream.hpp"
#include "SoundDeviceOwner.hpp"
#include "Graphics.hpp"
#include "LockRegistry.hpp"
#include "SecureCrt.hpp"
#include "EclDiagnostic.hpp"
#include <cstring>

namespace th20 {

HRESULT CStreamingSound::handle_notification(BOOL repeat) {
    BYTE* first = nullptr;
    void* second = nullptr;
    if (!buffers || !wave)
        return CO_E_NOTINITIALIZED;
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(12));
    DWORD current, play_cursor, write_cursor;
    HRESULT result;
    buffers[0]->GetCurrentPosition(&play_cursor, &write_cursor);
    if ((next_write_offset >= write_cursor - notify_size && next_write_offset < write_cursor) ||
        (static_cast<LONG>(write_cursor - notify_size) < 0 && next_write_offset >= buffer_size - notify_size)) {
        ecl_diagnostic_hint("Stream Skip\n");
        result = CO_E_NOTINITIALIZED;
        goto done;
    }
    {
        BOOL restored;
        result = restore_buffer(buffers[0], &restored);
        if (FAILED(result)) {
            ecl_diagnostic_hint("error : RestoreBuffer in HandleWaveStreamNotification\r\n");
            goto done;
        }
        if (restored) {
            result = fill_buffer(buffers[0], FALSE, 0);
            if (FAILED(result))
                ecl_diagnostic_hint("error : FillBufferWithSound in HandleWaveStreamNotification\r\n");
            goto done;
        }
        DWORD length, second_length;
        result = buffers[0]->Lock(next_write_offset, notify_size, reinterpret_cast<void**>(&first), &length,
                                   &second, &second_length, 0);
        if (FAILED(result)) {
            ecl_diagnostic_hint("error : Buffer->Lock in HandleWaveStreamNotification\r\n");
            goto done;
        }
        if (second)
            return E_UNEXPECTED;
        DWORD actual;
        if (!end_reached) {
            result = wave->read(first, length, &actual);
            if (FAILED(result)) {
                ecl_diagnostic_hint("error : m_pWaveFile->Read in HandleWaveStreamNotification\r\n");
                goto done;
            }
        } else {
            std::memset(first, static_cast<BYTE>(wave->format->format.wBitsPerSample == 8 ? 128 : 0), length);
            actual = length;
        }
        if (actual < length) {
            wave->loop_mode = 1;
            if (!repeat) {
                std::memset(first + actual, static_cast<BYTE>(wave->format->format.wBitsPerSample == 8 ? 128 : 0), length - actual);
                end_reached = 1;
            } else {
                DWORD written = actual;
                while (written < length) {
                    result = wave->reset(true, 0);
                    if (FAILED(result)) {
                        ecl_diagnostic_hint("error : m_pWaveFile->ResetFile in HandleWaveStreamNotification\r\n");
                        goto done;
                    }
                    result = wave->read(first + written, length - written, &actual);
                    if (FAILED(result)) {
                        ecl_diagnostic_hint("error : m_pWaveFile->Read(+) in HandleWaveStreamNotification\r\n");
                        goto done;
                    }
                    written += actual;
                }
            }
        }
        {
            buffers[0]->Unlock(first, length, nullptr, 0);
        }
        result = buffers[0]->GetCurrentPosition(&current, nullptr);
        if (FAILED(result)) {
            ecl_diagnostic_hint("error : m_apDSBuffer[0]->GetCurrentPosition in HandleWaveStreamNotification\r\n");
            goto done;
        }
        LONG advance;
        if (current < last_play_position)
            advance = buffer_size - last_play_position + current;
        else
            advance = current - last_play_position;
        play_progress += advance;
        last_play_position = current;
        next_write_offset += length;
        next_write_offset = next_write_offset % buffer_size;
        result = S_OK;
    }
done:
    return result;
}

DWORD WINAPI sound_notification_thread(void*) {
    BOOL done = FALSE;
    // Native worker initializes this flag and retains the notification HRESULT.
    struct NotificationState {
        BOOL initial_flag;
        HRESULT status;
    };
    NotificationState notification;
    notification.initial_flag = TRUE;
    while (!done) {
        DWORD result = MsgWaitForMultipleObjects(1, &process_sound.notification, FALSE, INFINITE, QS_ALLINPUT & ~QS_SENDMESSAGE);
        if (!process_sound.stream)
            done = TRUE;
        switch (result) {
        case WAIT_OBJECT_0:
            if (process_sound.stream && process_sound.stream->playing) {
                process_sound.stream->busy = TRUE;
                notification.status = process_sound.stream->handle_notification(TRUE);
                process_sound.stream->busy = FALSE;
            }
            break;
        case WAIT_OBJECT_0 + 1:
            MSG message;
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_QUIT)
                    done = TRUE;
            }
            break;
        }
    }
    ecl_diagnostic_hint("atention : \x83X\x83g\x83\x8a\x81[\x83~\x83\x93\x83O\x97p\x83X\x83\x8c\x83""b\x83h\x82\xcd\x8fI\x97\xb9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81""B\r\n");
    return 0;
}

std::int32_t SoundInf::start_file_stream(const char* path) {
    strcpy_s(music_file, sizeof(music_file), path);
    if (!device_owner)
        return -1;
    if (!direct_sound)
        return -1;
    ecl_diagnostic_hint("Streming BGM Start\r\n");
    stop_stream();
    TrackFormat* track = &track_formats[0];
    DWORD block_align = track->format.nBlockAlign;
    DWORD rate = track->format.nSamplesPerSec;
    DWORD stride = rate * 4 * block_align >> 4;
    stride -= stride % block_align;
    notification = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    notify_thread = CreateThread(nullptr, 0, sound_notification_thread,
        process_graphics.window_handle, 0, &notify_thread_id);
    HRESULT result = device_owner->create_file_stream(&stream, path,
        DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_GETCURRENTPOSITION2, GUID_NULL,
        16, stride, notification, track);
    if (FAILED(result)) {
        ecl_diagnostic_hint("error : \x83X\x83g\x83\x8a\x81[\x83~\x83\x93\x83O\x97p\x83T\x83""E\x83\x93\x83h\x83o\x83""b\x83t\x83@\x82\xf0\x8d\xec\x90\xac\x8fo\x97\x88\x82\xdc\x82\xb9\x82\xf1\x82\xc5\x82\xb5\x82\xbd\r\n");
        return -1;
    }
    return 0;
}

} // namespace th20
