#include "SprtCtrlInf.hpp"
#include "NativeAnimationRendererUpdate.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"

namespace th20 {

// Native quad templates: their reciprocal/depth and UV lanes are initialized
// by the renderer constructor, before the first draw.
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
    register_update(44, reinterpret_cast<FunctionChainCallback>(animation_renderer_update_if_running), this);
    register_update(14, reinterpret_cast<FunctionChainCallback>(update_secondary_renderers), this);
    register_draw(5, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_0), this);
    register_draw(7, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_1), this);
    register_draw(9, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_2), this);
    register_draw(11, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_4), this);
    register_draw(10, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_3), this);
    register_draw(13, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_5), this);
    register_draw(16, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_6), this);
    register_draw(18, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_7), this);
    register_draw(20, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_8), this);
    register_draw(21, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_9), this);
    register_draw(22, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_10), this);
    register_draw(24, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_11), this);
    register_draw(27, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_12), this);
    register_draw(28, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_13), this);
    register_draw(33, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_14), this);
    register_draw(34, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_15), this);
    register_draw(37, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_16), this);
    register_draw(40, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_17), this);
    register_draw(43, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_18), this);
    register_draw(46, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_19), this);
    register_draw(49, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_20), this);
    register_draw(50, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_21), this);
    register_draw(60, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_22), this);
    register_draw(62, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_23), this);
    register_draw(64, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_24), this);
    register_draw(65, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_25), this);
    register_draw(68, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_27), this);
    register_draw(69, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_28), this);
    register_draw(76, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_30), this);
    register_draw(78, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_31), this);
    register_draw(98, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_34), this);
    register_draw(100, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_35), this);
    register_draw(103, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_36), this);
    register_draw(105, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_37), this);
    register_draw(107, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_38), this);
    register_draw(73, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_29), this);
    register_draw(72, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_26), this);
    register_draw(81, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_32), this);
    register_draw(83, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_33), this);
    register_draw(63, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_45), this);
    register_draw(74, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_46), this);
    register_draw(77, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_47), this);
    register_draw(79, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_48), this);
    register_draw(80, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_49), this);
    register_draw(82, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_50), this);
    register_draw(99, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_51), this);
    register_draw(101, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_52), this);
    register_draw(104, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_53), this);
    register_draw(106, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_54), this);
    register_draw(108, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_55), this);
    process_graphics.get_device()->SetVertexShader(nullptr);
    unread_device_setup_word = 0;
}

} // namespace th20
