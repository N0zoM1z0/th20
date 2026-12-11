#include "Graphics.hpp"
#include "SoundInf.hpp"
#include "DiagnosticAllocator.hpp"
#include "TaskInfo.hpp"
#include <cstring>

namespace th20 {

void Graphics::set_next_scene_4be250(std::int32_t scene) {
    field_b0c = scene;
}

std::int32_t Graphics::preload_stage_music(std::int32_t index, const char* filename) {
    char path[256];
    strcpy_s(path, sizeof(path), filename);
    {
        char* extension = path + std::strlen(path);
        extension[0] = '.';
        extension[1] = 'w';
        extension[2] = 'a';
        extension[3] = 'v';
        extension[4] = '\0';
        process_sound.enqueue(1,index,path);
    }
    return 1;
}

void release_scene_task_4217c0(void* task) {
    auto* owner = static_cast<TaskInfo*>(task);
    if (owner) {
        process_allocator->release_object(owner);
        owner = nullptr;
    }
}

} // namespace th20
