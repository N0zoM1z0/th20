#include "WeaponStoneInfo.hpp"
#include "Weapon.hpp"
#include "RenderMesh.hpp"
#include "DiagnosticAllocator.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
WeaponStoneInf::~WeaponStoneInf() {
    process_allocator->release_object(main_stone);
    main_stone=nullptr;
    process_allocator->release_object(focused_stone);
    focused_stone=nullptr;
    process_allocator->release_object(unfocused_stone);
    unfocused_stone=nullptr;
    process_allocator->release_object(passive_stone);
    passive_stone=nullptr;
    process_allocator->release_object(mesh);
    mesh=nullptr;
    ecl_diagnostic_hint("shitdown WeaponStoneInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    current_animation_pool
        ->release_file_slot(23);
}
}
