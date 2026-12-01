#include "WeaponStoneInfo.hpp"
#include "NativeFileClearPoolView.hpp"
#include "DiagnosticAllocator.hpp"
#include "RenderMesh.hpp"

namespace th20 {

std::int32_t WeaponStoneInfo::retire_for_transition() {
    static_cast<NativeFileClearPoolView*>(current_animation_pool)
        ->retire_file_animations(23, 0);
    phase = 0;
    handle_20.retire();
    handle_20 = 0;
    process_allocator->release_object(mesh);
    mesh = nullptr;
    disable();
    return 0;
}

} // namespace th20
