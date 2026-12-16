#include "GameplayProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
#include "RenderMesh.hpp"

namespace th20 {

std::int32_t WeaponStoneInf::retire_for_transition() {
    current_animation_pool
        ->retire_file_animations(23, 0);
    phase = stone_phase::charging;
    aura.retire();
    aura = 0;
    process_allocator->release_object(mesh);
    mesh = nullptr;
    disable();
    return 0;
}

} // namespace th20
