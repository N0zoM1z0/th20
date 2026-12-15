#include "HudGauge.hpp"
#include "Animation.hpp"
namespace th20 {
extern const std::int32_t life_icon_piece_interrupts[3];
extern const std::int32_t bomb_icon_piece_interrupts[3];
void __fastcall interrupt_animation_mode2(SprtInf* animation);
void __fastcall interrupt_animation_mode3(SprtInf* animation);
void __fastcall interrupt_animation_mode5(SprtInf* animation) {
    animation->interrupt(5);
}
void SprtInf::interrupt_offset_7(std::int32_t event) {
    interrupt(event+7);
}
void FrontInf::update_life_icons(std::int32_t active_count,
                                          std::int32_t script_index,
                                          std::int32_t filled_count) {
    if (*life_icons.slot(0)==nullptr) return;
    FVector offset(0.0f,0.0f,0.0f);
    offset.x=static_cast<float>(7-filled_count)*28.0f;
    std::uint32_t i=0;
    for (;i<7;++i)
        (*life_icons.slot(static_cast<std::int32_t>(i)))->set_position(offset);
    i=0;
    for (;static_cast<std::int32_t>(i)<active_count;++i)
        interrupt_animation_mode2(*life_icons.slot(static_cast<std::int32_t>(i)));
    if (static_cast<std::int32_t>(i)<filled_count) {
        (*life_icons.slot(static_cast<std::int32_t>(i)))->interrupt_offset_7(
            life_icon_piece_interrupts[script_index]);
        ++i;
    }
    for (;static_cast<std::int32_t>(i)<filled_count;++i)
        interrupt_animation_mode3(*life_icons.slot(static_cast<std::int32_t>(i)));
    for (;i<7;++i)
        interrupt_animation_mode5(*life_icons.slot(static_cast<std::int32_t>(i)));
}
void FrontInf::update_bomb_icons(std::int32_t active_count,
                                          std::int32_t script_index,
                                          std::int32_t filled_count) {
    if (*bomb_icons.slot(0)==nullptr) return;
    FVector offset(0.0f,0.0f,0.0f);
    offset.x=static_cast<float>(7-filled_count)*28.0f;
    std::uint32_t i=0;
    for (;i<7;++i)
        (*bomb_icons.slot(static_cast<std::int32_t>(i)))->set_position(offset);
    i=0;
    for (;static_cast<std::int32_t>(i)<active_count;++i)
        interrupt_animation_mode2(*bomb_icons.slot(static_cast<std::int32_t>(i)));
    if (static_cast<std::int32_t>(i)<filled_count) {
        (*bomb_icons.slot(static_cast<std::int32_t>(i)))->interrupt_offset_7(
            bomb_icon_piece_interrupts[script_index]);
        ++i;
    }
    for (;static_cast<std::int32_t>(i)<filled_count;++i)
        interrupt_animation_mode3(*bomb_icons.slot(static_cast<std::int32_t>(i)));
    for (;i<7;++i)
        interrupt_animation_mode5(*bomb_icons.slot(static_cast<std::int32_t>(i)));
}
}
