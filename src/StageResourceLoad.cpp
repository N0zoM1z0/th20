#include "StageResource.hpp"
#include "GameResourceIo.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticLog.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <cstring>

namespace th20 {

// The resource path is built in the original process-wide 260-byte buffer.
char stage_background_path_buffer[260];

const char* stage_background_path(const char* filename) {
    strcpy_s(stage_background_path_buffer, 260, "");
    strcat_s(stage_background_path_buffer, 260, filename);
    return stage_background_path_buffer;
}

// The native loader calls a two-argument conversion for each
// file-relative table. A type-deducing pointer helper accounts for its ABI;
// all specializations return the address of the serialized table.
template<class T>
T* stage_file_pointer(T*, const void* address) {
    return static_cast<T*>(const_cast<void*>(address));
}

std::int32_t StageResourceOwner::load_background_file(const char* filename) {
    if (!original_data) {
        original_data = reinterpret_cast<const std::byte*>(read_game_resource(
            stage_background_path(filename), reinterpret_cast<std::int32_t*>(&data_size), 0));
        if (!original_data)
            return -1;
    }
    file = static_cast<StageResourceFileHeader*>(process_allocator->allocate_bytes(
        data_size, "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\background.cpp:601 StageFileHeaderInf"));
    std::memmove(const_cast<StageResourceFileHeader*>(file), original_data, data_size);
    AnimationFile* loaded = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)
        ->find_or_load_file_44eb30((stage_id & 1) + 3, file->animation_name);
    animation_file_value = loaded;
    if (!loaded) {
        report_log_message(&diagnostic_log, "ステージデータが見つかりません。データが壊れています\r\n");
        return -1;
    }

    objects = reinterpret_cast<StageResourceObjectTableEntry*>(
        stage_file_pointer(reinterpret_cast<StageResourceObjectRecord**>(objects), &file[1]));
    instances = stage_file_pointer(instances, reinterpret_cast<const void*>(file->instance_offset + reinterpret_cast<std::uintptr_t>(file)));
    instructions = stage_file_pointer(instructions, reinterpret_cast<const void*>(file->script_offset + reinterpret_cast<std::uintptr_t>(file)));
    for (std::int32_t index = 0; index < file->object_count; ++index) {
        objects[index].object = reinterpret_cast<StageResourceObjectRecord*>(
            static_cast<std::uintptr_t>(objects[index].file_offset.value) + reinterpret_cast<std::uintptr_t>(file));
    }

    primitive_animations = static_cast<Animation*>(process_allocator->allocate_bytes(
        file->animation_count * sizeof(Animation), "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\background.cpp"));
    std::memset(primitive_animations, 0, file->animation_count * sizeof(Animation));
    return 0;
}

std::int32_t StageResourceOwner::load_background(const char* filename) {
    if (load_background_file(filename) != 0)
        return -1;
    return 0;
}

} // namespace th20
