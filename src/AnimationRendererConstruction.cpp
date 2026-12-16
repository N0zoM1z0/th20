#include "SystemProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationRendererUpdates.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"

namespace th20 {

// Quad vertex templates: the renderer constructor initializes their
// reciprocal/depth and UV lanes before the first draw.
struct UncoloredTexturedVertex { FVector position; float reciprocal_w, u, v; };
static_assert(sizeof(UncoloredTexturedVertex)==24);
UncoloredTexturedVertex uncolored_quad_vertices[4];
sprtVERTEXC screen_quad_vertices[4];

int __cdecl update_secondary_renderers(SprtCtrlInf*);
int __cdecl draw_renderer_group_0(SprtCtrlInf*);
int __cdecl draw_renderer_group_1(SprtCtrlInf*);
int __cdecl draw_renderer_group_4(SprtCtrlInf*);
int __cdecl draw_renderer_group_15(SprtCtrlInf*);
int __cdecl draw_renderer_group_2(SprtCtrlInf*);
int __cdecl draw_renderer_group_18(SprtCtrlInf*);
int __cdecl draw_renderer_group_7(SprtCtrlInf*);
int __cdecl draw_renderer_group_8(SprtCtrlInf*);
int __cdecl draw_renderer_group_9(SprtCtrlInf*);
int __cdecl draw_renderer_group_10(SprtCtrlInf*);
int __cdecl draw_renderer_group_16(SprtCtrlInf*);
int __cdecl draw_renderer_group_17(SprtCtrlInf*);
int __cdecl draw_renderer_group_32(SprtCtrlInf*);
int __cdecl draw_renderer_group_33(SprtCtrlInf*);
int __cdecl draw_renderer_group_37(SprtCtrlInf*);
int __cdecl draw_renderer_group_38(SprtCtrlInf*);
int __cdecl draw_renderer_group_34(SprtCtrlInf*);
int __cdecl draw_renderer_group_35(SprtCtrlInf*);
int __cdecl draw_renderer_group_36(SprtCtrlInf*);
int __cdecl draw_renderer_group_29(SprtCtrlInf*);
int __cdecl draw_renderer_group_26(SprtCtrlInf*);
int __cdecl draw_renderer_group_30(SprtCtrlInf*);
int __cdecl draw_renderer_group_31(SprtCtrlInf*);
int __cdecl draw_renderer_group_3(SprtCtrlInf*);
int __cdecl draw_renderer_group_5(SprtCtrlInf*);
int __cdecl draw_renderer_group_11(SprtCtrlInf*);
int __cdecl draw_renderer_group_6(SprtCtrlInf*);
int __cdecl draw_renderer_group_19(SprtCtrlInf*);
int __cdecl draw_renderer_group_12(SprtCtrlInf*);
int __cdecl draw_renderer_group_25(SprtCtrlInf*);
int __cdecl draw_renderer_group_24(SprtCtrlInf*);
int __cdecl draw_renderer_group_22(SprtCtrlInf*);
int __cdecl draw_renderer_group_23(SprtCtrlInf*);
int __cdecl draw_renderer_group_21(SprtCtrlInf*);
int __cdecl draw_renderer_group_20(SprtCtrlInf*);
int __cdecl draw_renderer_group_28(SprtCtrlInf*);
int __cdecl draw_renderer_group_27(SprtCtrlInf*);
int __cdecl draw_renderer_group_49(SprtCtrlInf*);
int __cdecl draw_renderer_group_50(SprtCtrlInf*);
int __cdecl draw_renderer_group_54(SprtCtrlInf*);
int __cdecl draw_renderer_group_55(SprtCtrlInf*);
int __cdecl draw_renderer_group_51(SprtCtrlInf*);
int __cdecl draw_renderer_group_52(SprtCtrlInf*);
int __cdecl draw_renderer_group_53(SprtCtrlInf*);
int __cdecl draw_renderer_group_46(SprtCtrlInf*);
int __cdecl draw_renderer_group_45(SprtCtrlInf*);
int __cdecl draw_renderer_group_47(SprtCtrlInf*);
int __cdecl draw_renderer_group_48(SprtCtrlInf*);
int __cdecl draw_renderer_group_14(SprtCtrlInf*);
int __cdecl draw_renderer_group_13(SprtCtrlInf*);

SprtCtrlInf::SprtCtrlInf() noexcept : capture_requests() {
    uncolored_quad_vertices[3].reciprocal_w = 1.0f;
    uncolored_quad_vertices[2].reciprocal_w = 1.0f;
    uncolored_quad_vertices[1].reciprocal_w = 1.0f;
    uncolored_quad_vertices[0].reciprocal_w = 1.0f;
    uncolored_quad_vertices[0].u = 0.0f;
    uncolored_quad_vertices[0].v = 0.0f;
    uncolored_quad_vertices[1].u = 1.0f;
    uncolored_quad_vertices[1].v = 0.0f;
    uncolored_quad_vertices[2].u = 0.0f;
    uncolored_quad_vertices[2].v = 1.0f;
    uncolored_quad_vertices[3].u = 1.0f;
    uncolored_quad_vertices[3].v = 1.0f;
    screen_quad_vertices[3].reciprocal_w = 1.0f;
    screen_quad_vertices[2].reciprocal_w = 1.0f;
    screen_quad_vertices[1].reciprocal_w = 1.0f;
    screen_quad_vertices[0].reciprocal_w = 1.0f;
    screen_quad_vertices[0].u = 0.0f;
    screen_quad_vertices[0].v = 0.0f;
    screen_quad_vertices[1].u = 1.0f;
    screen_quad_vertices[1].v = 0.0f;
    screen_quad_vertices[2].u = 0.0f;
    screen_quad_vertices[2].v = 1.0f;
    screen_quad_vertices[3].u = 1.0f;
    screen_quad_vertices[3].v = 1.0f;

    corner_vertex_buffer = nullptr;
    texture_id = -1;
    blend_mode_cache = 0;
    unread_state_cache = 0;
    texture_factor_cache = 1;
    vertex_stream_cache = 0;
    unread_draw_mode = 0xff;
    unread_color_cache = 0;
    for (int i = 0; i < 4; ++i)
        capture_requests[i].file_index = -1;
    free_head.initialize(nullptr);
    for (auto& record : pool) {
        if (&record - &(pool)[0] < 0xffff) {
            record.animation.reset();
            record.animation.clear_pending_fields();
            record.animation.index = &record - &(pool)[0];
            record.active = 0;
            record.index = &record - &(pool)[0];
            record.free_link.initialize(&record.animation);
            free_head.insert_after(&record.free_link);
        }
    }
    unread_pool_reset_word = 0;
    register_update(update_priority::animation_renderer, reinterpret_cast<FunctionChainCallback>(animation_renderer_update_if_running), this);
    register_update(update_priority::secondary_renderers, reinterpret_cast<FunctionChainCallback>(update_secondary_renderers), this);
    register_draw(draw_priority::renderer_group_0, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_0), this);
    register_draw(draw_priority::renderer_group_1, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_1), this);
    register_draw(draw_priority::renderer_group_2, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_2), this);
    register_draw(draw_priority::renderer_group_4, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_4), this);
    register_draw(draw_priority::renderer_group_3, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_3), this);
    register_draw(draw_priority::renderer_group_5, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_5), this);
    register_draw(draw_priority::renderer_group_6, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_6), this);
    register_draw(draw_priority::renderer_group_7, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_7), this);
    register_draw(draw_priority::renderer_group_8, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_8), this);
    register_draw(draw_priority::renderer_group_9, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_9), this);
    register_draw(draw_priority::renderer_group_10, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_10), this);
    register_draw(draw_priority::renderer_group_11, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_11), this);
    register_draw(draw_priority::renderer_group_12, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_12), this);
    register_draw(draw_priority::renderer_group_13, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_13), this);
    register_draw(draw_priority::renderer_group_14, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_14), this);
    register_draw(draw_priority::renderer_group_15, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_15), this);
    register_draw(draw_priority::renderer_group_16, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_16), this);
    register_draw(draw_priority::renderer_group_17, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_17), this);
    register_draw(draw_priority::renderer_group_18, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_18), this);
    register_draw(draw_priority::renderer_group_19, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_19), this);
    register_draw(draw_priority::renderer_group_20, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_20), this);
    register_draw(draw_priority::renderer_group_21, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_21), this);
    register_draw(draw_priority::renderer_group_22, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_22), this);
    register_draw(draw_priority::renderer_group_23, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_23), this);
    register_draw(draw_priority::renderer_group_24, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_24), this);
    register_draw(draw_priority::renderer_group_25, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_25), this);
    register_draw(draw_priority::renderer_group_27, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_27), this);
    register_draw(draw_priority::renderer_group_28, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_28), this);
    register_draw(draw_priority::renderer_group_30, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_30), this);
    register_draw(draw_priority::renderer_group_31, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_31), this);
    register_draw(draw_priority::renderer_group_34, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_34), this);
    register_draw(draw_priority::renderer_group_35, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_35), this);
    register_draw(draw_priority::renderer_group_36, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_36), this);
    register_draw(draw_priority::renderer_group_37, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_37), this);
    register_draw(draw_priority::renderer_group_38, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_38), this);
    register_draw(draw_priority::renderer_group_29, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_29), this);
    register_draw(draw_priority::renderer_group_26, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_26), this);
    register_draw(draw_priority::renderer_group_32, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_32), this);
    register_draw(draw_priority::renderer_group_33, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_33), this);
    register_draw(draw_priority::renderer_group_45, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_45), this);
    register_draw(draw_priority::renderer_group_46, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_46), this);
    register_draw(draw_priority::renderer_group_47, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_47), this);
    register_draw(draw_priority::renderer_group_48, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_48), this);
    register_draw(draw_priority::renderer_group_49, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_49), this);
    register_draw(draw_priority::renderer_group_50, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_50), this);
    register_draw(draw_priority::renderer_group_51, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_51), this);
    register_draw(draw_priority::renderer_group_52, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_52), this);
    register_draw(draw_priority::renderer_group_53, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_53), this);
    register_draw(draw_priority::renderer_group_54, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_54), this);
    register_draw(draw_priority::renderer_group_55, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_55), this);
    process_graphics.get_device()->SetVertexShader(nullptr);
    unread_device_setup_word = 0;
}

} // namespace th20
