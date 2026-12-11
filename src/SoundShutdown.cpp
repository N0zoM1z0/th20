#include "SoundInf.hpp"
#include "SoundDeviceOwner.hpp"
#include "SoundStream.hpp"
#include "DiagnosticAllocator.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {

void SoundInf::stop_stream() {
    if (stream) {
        ecl_diagnostic_hint("Streming BGM stop\r\n");
        stream->stop(1);
        if (notify_thread) {
            PostThreadMessageW(notify_thread_id, WM_QUIT, 0, 0);
            ecl_diagnostic_hint("stop m_dwNotifyThreadID\r\n");
            while (WaitForSingleObject(notify_thread, 256) != WAIT_OBJECT_0)
                PostThreadMessageW(notify_thread_id, WM_QUIT, 0, 0);
            ecl_diagnostic_hint("stop comp\r\n");
            CloseHandle(notify_thread);
            CloseHandle(notification);
            notify_thread = nullptr;
        }
        if (stream) {
            process_allocator->release_object(stream);
            stream = nullptr;
        }
    }
}

std::int32_t SoundInf::shutdown() {
    if (track_formats)
        TH20_RELEASE_BYTES_AND_RESET(track_formats);
    DWORD index;
    for (index = 0; index < 90; ++index) {
        auto& channels = effects;
        channels[index].release();
    }
    if (!device_owner)
        return 0;
    KillTimer(window, 1);
    stop_stream();
    direct_sound = nullptr;
    silent_buffer->Stop();
    if (silent_buffer) {
        silent_buffer->Release();
        silent_buffer = nullptr;
    }
    if (stream) {
        process_allocator->release_object(stream);
        stream = nullptr;
    }
    if (device_owner) {
        process_allocator->release_object(device_owner);
        device_owner = nullptr;
    }
    for (index = 0; index < preloaded.size(); ++index)
        free_preload(index);
    return 0;
}

} // namespace th20
