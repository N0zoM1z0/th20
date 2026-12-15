// Draw-chain callbacks registered by the SprtCtrlInf constructor at
// 0x00447E00. Each one classifies one renderer group; the groups listed with
// a view reset first clear the owner view selection at +0x6C0.
#include "NativeAnimationRendererUpdate.hpp"
#include "SprtCtrlInf.hpp"

#include <cstdint>

namespace th20 {

void SprtCtrlInf::clear_view_selection() {
    selected_view = -1;
}

int __cdecl update_secondary_renderers(SprtCtrlInf* pool) {
    return animation_renderer_update_secondary(pool);
}

int __cdecl draw_renderer_group_0(SprtCtrlInf* owner) {
    return owner->select_renderer_group(0);
}

int __cdecl draw_renderer_group_1(SprtCtrlInf* owner) {
    return owner->select_renderer_group(1);
}

int __cdecl draw_renderer_group_4(SprtCtrlInf* owner) {
    return owner->select_renderer_group(4);
}

int __cdecl draw_renderer_group_15(SprtCtrlInf* owner) {
    return owner->select_renderer_group(15);
}

int __cdecl draw_renderer_group_2(SprtCtrlInf* owner) {
    return owner->select_renderer_group(2);
}

int __cdecl draw_renderer_group_18(SprtCtrlInf* owner) {
    return owner->select_renderer_group(18);
}

int __cdecl draw_renderer_group_7(SprtCtrlInf* owner) {
    return owner->select_renderer_group(7);
}

int __cdecl draw_renderer_group_8(SprtCtrlInf* owner) {
    return owner->select_renderer_group(8);
}

int __cdecl draw_renderer_group_9(SprtCtrlInf* owner) {
    return owner->select_renderer_group(9);
}

int __cdecl draw_renderer_group_10(SprtCtrlInf* owner) {
    return owner->select_renderer_group(10);
}

int __cdecl draw_renderer_group_16(SprtCtrlInf* owner) {
    return owner->select_renderer_group(16);
}

int __cdecl draw_renderer_group_17(SprtCtrlInf* owner) {
    return owner->select_renderer_group(17);
}

int __cdecl draw_renderer_group_32(SprtCtrlInf* owner) {
    return owner->select_renderer_group(32);
}

int __cdecl draw_renderer_group_33(SprtCtrlInf* owner) {
    return owner->select_renderer_group(33);
}

int __cdecl draw_renderer_group_37(SprtCtrlInf* owner) {
    return owner->select_renderer_group(37);
}

int __cdecl draw_renderer_group_38(SprtCtrlInf* owner) {
    return owner->select_renderer_group(38);
}

int __cdecl draw_renderer_group_34(SprtCtrlInf* owner) {
    return owner->select_renderer_group(34);
}

int __cdecl draw_renderer_group_35(SprtCtrlInf* owner) {
    return owner->select_renderer_group(35);
}

int __cdecl draw_renderer_group_36(SprtCtrlInf* owner) {
    return owner->select_renderer_group(36);
}

int __cdecl draw_renderer_group_29(SprtCtrlInf* owner) {
    return owner->select_renderer_group(29);
}

int __cdecl draw_renderer_group_26(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(26);
}

int __cdecl draw_renderer_group_30(SprtCtrlInf* owner) {
    return owner->select_renderer_group(30);
}

int __cdecl draw_renderer_group_31(SprtCtrlInf* owner) {
    return owner->select_renderer_group(31);
}

int __cdecl draw_renderer_group_3(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(3);
}

int __cdecl draw_renderer_group_5(SprtCtrlInf* owner) {
    return owner->select_renderer_group(5);
}

int __cdecl draw_renderer_group_11(SprtCtrlInf* owner) {
    return owner->select_renderer_group(11);
}

int __cdecl draw_renderer_group_6(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(6);
}

int __cdecl draw_renderer_group_19(SprtCtrlInf* owner) {
    return owner->select_renderer_group(19);
}

int __cdecl draw_renderer_group_12(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(12);
}

int __cdecl draw_renderer_group_25(SprtCtrlInf* owner) {
    return owner->select_renderer_group(25);
}

int __cdecl draw_renderer_group_24(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(24);
}

int __cdecl draw_renderer_group_22(SprtCtrlInf* owner) {
    return owner->select_renderer_group(22);
}

int __cdecl draw_renderer_group_23(SprtCtrlInf* owner) {
    return owner->select_renderer_group(23);
}

int __cdecl draw_renderer_group_21(SprtCtrlInf* owner) {
    return owner->select_renderer_group(21);
}

int __cdecl draw_renderer_group_20(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(20);
}

int __cdecl draw_renderer_group_28(SprtCtrlInf* owner) {
    return owner->select_renderer_group(28);
}

int __cdecl draw_renderer_group_27(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(27);
}

int __cdecl draw_renderer_group_49(SprtCtrlInf* owner) {
    return owner->select_renderer_group(49);
}

int __cdecl draw_renderer_group_50(SprtCtrlInf* owner) {
    return owner->select_renderer_group(50);
}

int __cdecl draw_renderer_group_54(SprtCtrlInf* owner) {
    return owner->select_renderer_group(54);
}

int __cdecl draw_renderer_group_55(SprtCtrlInf* owner) {
    return owner->select_renderer_group(55);
}

int __cdecl draw_renderer_group_51(SprtCtrlInf* owner) {
    return owner->select_renderer_group(51);
}

int __cdecl draw_renderer_group_52(SprtCtrlInf* owner) {
    return owner->select_renderer_group(52);
}

int __cdecl draw_renderer_group_53(SprtCtrlInf* owner) {
    return owner->select_renderer_group(53);
}

int __cdecl draw_renderer_group_46(SprtCtrlInf* owner) {
    return owner->select_renderer_group(46);
}

int __cdecl draw_renderer_group_45(SprtCtrlInf* owner) {
    current_animation_pool->clear_view_selection();
    return owner->select_renderer_group(45);
}

int __cdecl draw_renderer_group_47(SprtCtrlInf* owner) {
    return owner->select_renderer_group(47);
}

int __cdecl draw_renderer_group_48(SprtCtrlInf* owner) {
    return owner->select_renderer_group(48);
}

int __cdecl draw_renderer_group_14(SprtCtrlInf* owner) {
    return owner->select_renderer_group(14);
}

int __cdecl draw_renderer_group_13(SprtCtrlInf* owner) {
    return owner->select_renderer_group(13);
}

} // namespace th20
