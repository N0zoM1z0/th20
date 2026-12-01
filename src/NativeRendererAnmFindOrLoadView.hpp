#pragma once
#include "NativeAnimationFileLoadView.hpp"

namespace th20 {
struct NativeRendererAnmPreloadView : NativeRendererAnmGroupView {
    NativeAnimationFileLoadView* preload_anm_44ed40(std::uint32_t index, const char* filename);
};
struct NativeRendererAnmFindOrLoadView : NativeRendererAnmPreloadView {
    AnimationFile* load_file(std::int32_t index, const char* filename);
    AnimationFile* find_or_load_file_44eb30(std::int32_t index, const char* filename);
};
} // namespace th20
