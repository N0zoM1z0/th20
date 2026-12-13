#pragma once

#include "TaskInfo.hpp"
#include "Worker.hpp"
#include "Animation.hpp"
#include "AnimationHandle.hpp"

namespace th20 {

class AnimationFile;

// Native loading scene. The animation resident at +0x24 is owned by
// the task; the signal animation file at +0x60C belongs to the renderer.
class LoadingInf : public TaskInfo {
public:
    Worker worker;
    std::uint32_t field_20 = 0;
    Animation resident;
    AnimationHandle signal;
    AnimationFile* signal_file = nullptr;
    std::int32_t signal_stage = 0;
    std::int32_t text_stage = 0;
    std::int32_t frame_count = 0;

    LoadingInf() noexcept;
    ~LoadingInf() override;
    std::int32_t initialize();
    std::int32_t update();
    std::int32_t draw();
    std::int32_t elapsed_frames();
    void release_signal_file();
};

extern LoadingInf* current_loading;
TaskInfo* create_title_scene_4d85c0();
std::int32_t loading_thread(LoadingInf* loading);
std::int32_t loading_update(void* loading);
std::int32_t loading_draw(void* loading);

#if defined(_M_IX86)
static_assert(sizeof(LoadingInf) == 0x61c);
static_assert(offsetof(LoadingInf, worker) == 0x10);
static_assert(offsetof(LoadingInf, resident) == 0x24);
static_assert(offsetof(LoadingInf, signal) == 0x608);
static_assert(offsetof(LoadingInf, signal_file) == 0x60c);
static_assert(offsetof(LoadingInf, frame_count) == 0x618);
#endif

} // namespace th20
