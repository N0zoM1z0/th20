#include "AnimationRendererStorage.hpp"
#include "Graphics.hpp"
#include "NativeWindowFrameClockView.hpp"
#include "NativeFileClearPoolView.hpp"
#include "LockRegistry.hpp"

namespace th20 {

std::int32_t AnimationRendererStorage::update_44dfb0() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(17));
    native_frame_device_5c4a00->reset_time_slot(1);
    for (auto& file : files) {
        if (file) {
            if (file->field_60) {
                reinterpret_cast<NativeFileClearPoolView*>(this)->release_file_slot_44c430(file->id);
                file->field_60 = 0;
            } else if (file->stage) {
                if (!postload_file(file))
                    return -1;
                native_frame_device_5c4a00->sample_time_slot(1);
                if (native_frame_device_5c4a00->elapsed_time_slot(1) > 1.0 / 65.0)
                    return 0;
            }
        }
    }
    return 0;
}

void AnimationRendererStorage::release_vertex_buffer_4dab40() {
    if (corner_vertex_buffer) {
        corner_vertex_buffer->Release();
        corner_vertex_buffer = nullptr;
    }
}

} // namespace th20
