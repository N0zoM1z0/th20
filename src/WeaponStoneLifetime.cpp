#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
#include "RenderMesh.hpp"
#include "DiagnosticAllocator.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
WeaponStoneInfo::~WeaponStoneInfo() {
    process_allocator->release_object(weapon_28);
    weapon_28=nullptr;
    process_allocator->release_object(weapon_2c);
    weapon_2c=nullptr;
    process_allocator->release_object(weapon_30);
    weapon_30=nullptr;
    process_allocator->release_object(weapon_34);
    weapon_34=nullptr;
    process_allocator->release_object(mesh);
    mesh=nullptr;
    ecl_diagnostic_hint("shitdown WeaponStoneInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)
        ->release_file_slot_44c430(23);
}
}
