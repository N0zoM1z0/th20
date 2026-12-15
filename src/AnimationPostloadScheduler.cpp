#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "NativeWindowFrameClockView.hpp"
#include "LockRegistry.hpp"

namespace th20 {

std::int32_t SprtCtrlInf::service_file_loads() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(17));
    current_fps->reset_time_slot(1);
    for (auto& file : files) {
        if (file) {
            if (file->release_pending) {
                this->release_file_slot(file->id);
                file->release_pending = 0;
            } else if (file->stage) {
                if (!postload_file(file))
                    return -1;
                current_fps->sample_time_slot(1);
                if (current_fps->elapsed_time_slot(1) > 1.0 / 65.0)
                    return 0;
            }
        }
    }
    return 0;
}

void SprtCtrlInf::release_vertex_buffer() {
    if (corner_vertex_buffer) {
        corner_vertex_buffer->Release();
        corner_vertex_buffer = nullptr;
    }
}

} // namespace th20
