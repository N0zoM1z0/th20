// Whole original 164B/46-i386 Renderer update of secondary list.
// Original 511B Renderer child is now separately WHOLE STRICT EXACT;
// native list construction emits the real 10B MSVC /sdl preclear.
#include "LockRegistry.hpp"
#include "SprtCtrlInf.hpp"
#include "NativeAnimationRendererUpdate.hpp"
#include "IntrusiveLink.hpp"
#include "Animation.hpp"
#include <mutex>
#include <cstdint>
namespace th20 {

int __fastcall animation_renderer_update_secondary(SprtCtrlInf* pool) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    static_cast<SprtCtrlInf*>(pool)->staged_draw_count=0;
    animation_list_update_secondary(&static_cast<SprtCtrlInf*>(pool)->renderers[0]);
    return 1;
}
}
