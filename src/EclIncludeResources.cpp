#include "EclFileLoader.hpp"
#include "EnemyController.hpp"
#include "Context.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "FourCC.hpp"
#include <cstring>

using namespace th20;

SprtGroupInf* EnemyCtrlInf::set_animation_file(std::uint32_t index, SprtGroupInf* file) {
    animation_files.at(index) = file;
    return file;
}

namespace th20 {

SprtGroupInf* SprtCtrlInf::find_file(std::string_view filename) {
    for (auto& file : files) {
        if (file && filename == static_cast<std::string_view>(file->filename)) return file;
    }
    return nullptr;
}

extern const char corrupt_data_message[];

struct EclIncludeHeader {
    std::uint32_t magic, count;
};

// The ANM and ECL include lists that follow the ECL file header.
constexpr std::uint32_t anim_include_magic = four_cc('A', 'N', 'I', 'M');
constexpr std::uint32_t ecl_include_magic = four_cc('E', 'C', 'L', 'I');

std::int32_t EclResourceInf::include_resources(std::uint8_t* block) {
    auto* header = reinterpret_cast<EclIncludeHeader*>(block);
    if (header->magic != anim_include_magic) return 0;
    auto* name = reinterpret_cast<char*>(&header[1]);
    for (std::uint32_t index = 0; index < header->count; ++index) {
        const auto file_index = player_index + index * 2;
        if (!context->enemy_controller()->animation_file(index + 2)) {
            auto* file = current_animation_pool->find_file(name);
            if (file) {
                context->enemy_controller()->set_animation_file(index + 2, file);
                ecl_diagnostic_hint("%s is skiped\n", name);
            } else {
                if (!context->enemy_controller()->set_animation_file(index + 2,
                    current_animation_pool->find_or_load_file(file_index + 25, name))) {
                    report_log_message(&diagnostic_log, corrupt_data_message);
                    return -1;
                }
            }
        }
        name += std::strlen(name) + 1;
    }
    if ((name - reinterpret_cast<char*>(block)) % 4)
        name += 4 - (name - reinterpret_cast<char*>(block)) % 4;
    auto* includes = reinterpret_cast<EclIncludeHeader*>(name);
    if (includes->magic != ecl_include_magic) return 0;
    name = reinterpret_cast<char*>(&includes[1]);
    for (std::uint32_t index = 0; index < includes->count; ++index) {
        load(name);
        name += std::strlen(name) + 1;
    }
    return 0;
}

} // namespace th20
