#include "AnimationRendererStorage.hpp"
#include "AnimationDrawModeOwner.hpp"
#include "NativeRendererClassificationOwner.hpp"
#include "NativeAnimationRendererUpdate.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"

namespace th20 {

// Native quad templates: their reciprocal/depth and UV lanes are initialized
// by the renderer constructor, before the first draw.
struct UncoloredTexturedVertex { Vector3 position; float reciprocal_w, u, v; };
static_assert(sizeof(UncoloredTexturedVertex)==24);
UncoloredTexturedVertex native_world_quad_vertices[4];
SpriteTexturedVertex native_quad_vertices[4];

int __cdecl update_secondary_renderers_4508c0(AnimationPoolOwner*);
int __cdecl draw_renderer_group_0_4508d0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_1_4508e0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_4_4508f0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_15_450900(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_2_450910(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_18_450920(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_7_450930(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_8_450940(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_9_450950(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_10_450960(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_16_450970(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_17_450980(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_32_450990(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_33_4509a0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_37_4509b0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_38_4509c0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_34_4509d0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_35_4509e0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_36_4509f0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_29_450a00(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_26_450a10(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_30_450a30(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_31_450a40(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_3_450a50(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_5_450a70(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_11_450a80(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_6_450a90(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_19_450ab0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_12_450ac0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_25_450ae0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_24_450af0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_22_450b10(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_23_450b20(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_21_450b30(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_20_450b40(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_28_450b60(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_27_450b70(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_49_450b90(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_50_450ba0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_54_450bb0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_55_450bc0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_51_450bd0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_52_450be0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_53_450bf0(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_46_450c00(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_45_450c10(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_47_450c30(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_48_450c40(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_14_450c50(NativeRendererClassificationOwner*);
int __cdecl draw_renderer_group_13_450c60(NativeRendererClassificationOwner*);

AnimationRendererStorage::AnimationRendererStorage() noexcept : records_18() {
    native_world_quad_vertices[3].reciprocal_w = 1.0f;
    native_world_quad_vertices[2].reciprocal_w = 1.0f;
    native_world_quad_vertices[1].reciprocal_w = 1.0f;
    native_world_quad_vertices[0].reciprocal_w = 1.0f;
    native_world_quad_vertices[0].u = 0.0f;
    native_world_quad_vertices[0].v = 0.0f;
    native_world_quad_vertices[1].u = 1.0f;
    native_world_quad_vertices[1].v = 0.0f;
    native_world_quad_vertices[2].u = 0.0f;
    native_world_quad_vertices[2].v = 1.0f;
    native_world_quad_vertices[3].u = 1.0f;
    native_world_quad_vertices[3].v = 1.0f;
    native_quad_vertices[3].reciprocal_w = 1.0f;
    native_quad_vertices[2].reciprocal_w = 1.0f;
    native_quad_vertices[1].reciprocal_w = 1.0f;
    native_quad_vertices[0].reciprocal_w = 1.0f;
    native_quad_vertices[0].u = 0.0f;
    native_quad_vertices[0].v = 0.0f;
    native_quad_vertices[1].u = 1.0f;
    native_quad_vertices[1].v = 0.0f;
    native_quad_vertices[2].u = 0.0f;
    native_quad_vertices[2].v = 1.0f;
    native_quad_vertices[3].u = 1.0f;
    native_quad_vertices[3].v = 1.0f;

    corner_vertex_buffer = nullptr;
    texture_id = -1;
    field_6000e0c = 0;
    field_6000e0d = 0;
    field_6000e04 = 1;
    field_6000e0e = 0;
    field_6000e10 = 0xff;
    field_6000e0f = 0;
    for (int i = 0; i < 4; ++i)
        records_18[i].field_00 = 0xffffffff;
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
    field_6000710 = 0;
    register_update(44, reinterpret_cast<FunctionChainCallback>(animation_renderer_update_if_running_450880), this);
    register_update(14, reinterpret_cast<FunctionChainCallback>(update_secondary_renderers_4508c0), this);
    register_draw(5, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_0_4508d0), this);
    register_draw(7, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_1_4508e0), this);
    register_draw(9, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_2_450910), this);
    register_draw(11, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_4_4508f0), this);
    register_draw(10, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_3_450a50), this);
    register_draw(13, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_5_450a70), this);
    register_draw(16, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_6_450a90), this);
    register_draw(18, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_7_450930), this);
    register_draw(20, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_8_450940), this);
    register_draw(21, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_9_450950), this);
    register_draw(22, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_10_450960), this);
    register_draw(24, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_11_450a80), this);
    register_draw(27, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_12_450ac0), this);
    register_draw(28, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_13_450c60), this);
    register_draw(33, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_14_450c50), this);
    register_draw(34, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_15_450900), this);
    register_draw(37, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_16_450970), this);
    register_draw(40, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_17_450980), this);
    register_draw(43, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_18_450920), this);
    register_draw(46, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_19_450ab0), this);
    register_draw(49, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_20_450b40), this);
    register_draw(50, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_21_450b30), this);
    register_draw(60, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_22_450b10), this);
    register_draw(62, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_23_450b20), this);
    register_draw(64, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_24_450af0), this);
    register_draw(65, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_25_450ae0), this);
    register_draw(68, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_27_450b70), this);
    register_draw(69, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_28_450b60), this);
    register_draw(76, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_30_450a30), this);
    register_draw(78, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_31_450a40), this);
    register_draw(98, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_34_4509d0), this);
    register_draw(100, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_35_4509e0), this);
    register_draw(103, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_36_4509f0), this);
    register_draw(105, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_37_4509b0), this);
    register_draw(107, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_38_4509c0), this);
    register_draw(73, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_29_450a00), this);
    register_draw(72, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_26_450a10), this);
    register_draw(81, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_32_450990), this);
    register_draw(83, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_33_4509a0), this);
    register_draw(63, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_45_450c10), this);
    register_draw(74, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_46_450c00), this);
    register_draw(77, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_47_450c30), this);
    register_draw(79, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_48_450c40), this);
    register_draw(80, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_49_450b90), this);
    register_draw(82, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_50_450ba0), this);
    register_draw(99, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_51_450bd0), this);
    register_draw(101, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_52_450be0), this);
    register_draw(104, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_53_450bf0), this);
    register_draw(106, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_54_450bb0), this);
    register_draw(108, reinterpret_cast<FunctionChainCallback>(draw_renderer_group_55_450bc0), this);
    process_graphics.get_device()->SetVertexShader(nullptr);
    field_6000714 = 0;
}

} // namespace th20
