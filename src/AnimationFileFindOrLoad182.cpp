// Original 182B Renderer SprtGroupInf find/preload and completion wait.
// Source-present: genuine game-owned file lookup, 269B preload, and stage
// atomic operations. This borrowed class has no separate Renderer storage.
#include "SprtCtrlInf.hpp"
#include "NativeAnimationFileLoadView.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"
#include "Win32FileApi.hpp"
#include <atomic>
#include <cstdint>
namespace th20 {
SprtGroupInf* SprtCtrlInf::find_or_load_file_44eb30(
        std::int32_t index, const char* filename) {
    if (file_by_index(index) != nullptr) {
        ecl_diagnostic_hint("::preloadAnim already : %s\n", filename);
        return file_by_index(index);
    }
    NativeAnimationFileLoadView* file=preload_anm_44ed40(index,filename);
    if (file==nullptr) return nullptr;
    file->stage=1;
    // The original uses std::atomic<uint32_t>::operator bool for the
    // completion poll. Calling .load() returns a different STL thunk and
    // omits the native boolean conversion/local life-time sequence.
    while (static_cast<bool>(file->stage) && process_graphics.flags.shutdown_request==0) {
        Sleep(1);
    }
    ecl_diagnostic_hint("::preloadAnimEnd : %s\n",filename);
    return file;
}
}
