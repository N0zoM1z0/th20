#include "EclFileLoader.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
#include "AnimationRendererStorage.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include <cstring>

using namespace th20;

AnimationFile* EnemyCtrlInf::set_animation_file(std::uint32_t index, AnimationFile* file) {
    animation_files.at(index) = file;
    return file;
}

namespace th20 {

AnimationFile* AnimationRendererStorage::find_file(std::string_view filename) {
    for (auto& file : files) {
        if (file && filename == static_cast<std::string_view>(file->filename)) return file;
    }
    return nullptr;
}

extern const char native_front_resource_error_56f610[];

struct EclIncludeHeader {
    std::uint32_t magic, count;
};

std::int32_t EclFileLoader::include_resources(std::uint8_t* block) {
    auto* header = reinterpret_cast<EclIncludeHeader*>(block);
    if (header->magic != 0x4d494e41) return 0;
    auto* name = reinterpret_cast<char*>(&header[1]);
    for (std::uint32_t index = 0; index < header->count; ++index) {
        const auto file_index = player_index + index * 2;
        if (!context->enemy_controller()->animation_file(index + 2)) {
            auto* file = static_cast<AnimationRendererStorage*>(current_animation_pool)->find_file(name);
            if (file) {
                context->enemy_controller()->set_animation_file(index + 2, file);
                ecl_diagnostic_hint("%s is skiped\n", name);
            } else {
                if (!context->enemy_controller()->set_animation_file(index + 2,
                    static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(file_index + 25, name))) {
                    report_log_message(&diagnostic_log, native_front_resource_error_56f610);
                    return -1;
                }
            }
        }
        name += std::strlen(name) + 1;
    }
    if ((name - reinterpret_cast<char*>(block)) % 4)
        name += 4 - (name - reinterpret_cast<char*>(block)) % 4;
    auto* includes = reinterpret_cast<EclIncludeHeader*>(name);
    if (includes->magic != 0x494c4345) return 0;
    name = reinterpret_cast<char*>(&includes[1]);
    for (std::uint32_t index = 0; index < includes->count; ++index) {
        load(name);
        name += std::strlen(name) + 1;
    }
    return 0;
}

} // namespace th20
