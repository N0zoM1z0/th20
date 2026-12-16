// Renderer SprtGroupInf find-or-preload, then wait for loading to complete.
#include "SprtCtrlInf.hpp"
#include "AnmGroupHeader.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"
#include "Win32FileApi.hpp"
#include <atomic>
#include <cstdint>
namespace th20 {
SprtGroupInf* SprtCtrlInf::find_or_load_file(
        std::int32_t index, const char* filename) {
    if (file_by_index(index) != nullptr) {
        ecl_diagnostic_hint("::preloadAnim already : %s\n", filename);
        return file_by_index(index);
    }
    SprtGroupInf* file=preload_anm(index,filename);
    if (file==nullptr) return nullptr;
    file->stage=1;
    // The completion poll uses std::atomic<uint32_t>::operator bool; .load()
    // would call a different STL helper.
    while (static_cast<bool>(file->stage) && process_graphics.flags.shutdown_request==0) {
        Sleep(1);
    }
    ecl_diagnostic_hint("::preloadAnimEnd : %s\n",filename);
    return file;
}
}
