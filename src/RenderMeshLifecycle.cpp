#include "AnimationProtocol.hpp"
#include "RenderMesh.hpp"
#include "Animation.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "DiagnosticAllocator.hpp"
#include <cstring>
namespace th20 {
RenderMeshInf::RenderMeshInf(std::int32_t num_columns,std::int32_t num_rows,
                       std::int32_t surface,std::int32_t view)
    :columns(0),rows(0),root(),strip_handles(nullptr),strips(nullptr),
     vertices(nullptr),positions(nullptr),view_index(0),context(nullptr) {
    if (!process_graphics.scene_target) {
        std::memset(static_cast<void*>(this),0,sizeof(*this));
        return;
    }
    select_context(view);
    columns=num_columns;rows=num_rows;
    strip_handles=static_cast<SprtID*>(process_allocator->allocate_bytes(
        sizeof(SprtID)*num_columns-1,"D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\effect.cpp:430 SprtID"));
    strips=static_cast<SprtInf**>(process_allocator->allocate_bytes(
        sizeof(SprtInf*)*num_columns-1,"D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\effect.cpp:431 SprtInf*"));
    vertices=static_cast<sprtVERTEXC*>(process_allocator->allocate_bytes(
        sizeof(sprtVERTEXC)*num_columns*num_rows,"D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\effect.cpp:432 sprtVERTEXC"));
    positions=static_cast<FVector*>(process_allocator->allocate_bytes(
        sizeof(FVector)*num_columns*num_rows,"D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\effect.cpp:433 FVector"));
    if (!surface) {
        root=process_graphics.create_grid_strip(2,0);
        SprtInf* animation=root.resolve();
        animation->user_data=this;
        animation->disable_drawing_recursively();
        for (std::int32_t column=0;column<columns-1;++column) {
            SprtInf* animation=(strip_handles[column]=process_graphics.create_grid_strip(num_rows,0)).resolve();
            strips[column]=animation;
            strips[column]->base.flags.modes.blend_mode=anm_blend_mode::normal;
            strips[column]->base.flags.placement_bits.viewport_placement_mode=anm_viewport_placement::window;
        }
    } else {
        std::int32_t script=window_state.scaled_width==640?13:
            window_state.scaled_width==960?14:15;
        root=process_graphics.create_surface_strip(2,script);
        SprtInf* animation=root.resolve();
        animation->user_data=this;
        animation->disable_drawing_recursively();
        animation->set_layer(27);
        for (std::int32_t column=0;column<columns-1;++column) {
            SprtInf* animation=(strip_handles[column]=process_graphics.create_surface_strip(num_rows,script)).resolve();
            strips[column]=animation;
            strips[column]->base.flags.modes.blend_mode=anm_blend_mode::normal;
            strips[column]->base.flags.placement_bits.viewport_placement_mode=anm_viewport_placement::window;
            SprtInf* strip=strips[column];
            strip->set_layer(27);
        }
    }
}
RenderMeshInf::~RenderMeshInf() {
    root.retire();
    TH20_RELEASE_BYTES_AND_RESET(vertices);
    TH20_RELEASE_BYTES_AND_RESET(positions);
    for (std::int32_t column=0;column<columns-1;++column) strip_handles[column].retire();
    TH20_RELEASE_BYTES_AND_RESET(strip_handles);
    TH20_RELEASE_BYTES_AND_RESET(strips);
}
} // namespace th20
