#pragma once
// Provisional non-owning original Renderer/File teardown ABI. The actual
// 284B SprtGroupInf::clear and 94B texture cleanup share these declarations.
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
namespace th20 {
struct NativeFileClearPoolView : AnimationPoolOwner {
    void detach_file_44fd30(SprtGroupInf* file,char flag);
    void cleanup_texture_44c510(SprtGroupTexInf* record);
    void release_file_slot_44c430(std::int32_t index);
    void retire_file_animations(std::int32_t index, char preserve_flag1);
};
}
