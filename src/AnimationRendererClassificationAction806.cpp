// CORE/RECON-985: original complete 806B Renderer classification/action Boss.
// Real 22 E8 /28 PE HIGHLOW original physical roles and genuine category
// transitions. Source uses actual Graphics/AnimationPoolOwner globals and
// reads the owner's +0x6C0 state member independently on each native access.
// The larger Graphics lifetime and the distinct Graphics child routines
// remain separate original code, not inferred exact by this match.
#include "AnimationRendererStorage.hpp"
#include "Graphics.hpp"
#include "NativeGraphicsModeAction.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <cstdint>
namespace th20 {
std::int32_t __fastcall graphics_disable_fog(Graphics*);
std::int32_t __fastcall graphics_disable_depth_writes(Graphics*);

void AnimationPoolOwner::select_draw_layer(int identifier,int view_index) {
    if(identifier==0x29) {
        process_graphics.set_mode_44f720(3,view_index);
        graphics_disable_fog(&process_graphics);
        static_cast<AnimationRendererStorage*>(this)->selected_view=view_index+1;
    } else if(identifier==0x2b || identifier==0x2c) {
        process_graphics.set_clip_41dce0(3);
        graphics_disable_fog(&process_graphics);
        static_cast<AnimationRendererStorage*>(this)->selected_view=13;
    } else if(identifier<=2 || (identifier>=0x27 && identifier<=0x2a)) {
        static_cast<AnimationRendererStorage*>(this)->selected_view=0;
    } else if(identifier<=5) {
        if(static_cast<AnimationRendererStorage*>(this)->selected_view!=view_index+1) {
            process_graphics.set_mode_44f720(0,view_index);
            graphics_disable_fog(&process_graphics);
            static_cast<AnimationRendererStorage*>(this)->selected_view=view_index+1;
        }
    } else if(identifier<=0xb) {
        if(static_cast<AnimationRendererStorage*>(this)->selected_view!=view_index+3) {
            process_graphics.set_mode_44f720(0,view_index);
            graphics_disable_fog(&process_graphics);
            static_cast<AnimationRendererStorage*>(this)->selected_view=view_index+3;
        }
    } else if(identifier<=0x13) {
        if(static_cast<AnimationRendererStorage*>(this)->selected_view!=view_index+5) {
            process_graphics.set_mode_44f720(0,view_index);
            graphics_disable_fog(&process_graphics);
            static_cast<AnimationRendererStorage*>(this)->selected_view=view_index+5;
        }
    } else if(identifier<=0x17) {
        if(static_cast<AnimationRendererStorage*>(this)->selected_view!=view_index+7) {
            process_graphics.set_mode_44f700(1,view_index);
            graphics_disable_depth_writes(&process_graphics);
            process_graphics.set_render_state_4d9db0(0x17,8);
        }
    } else if(identifier<=0x19) {
        if(static_cast<AnimationRendererStorage*>(this)->selected_view!=9) {
            process_graphics.set_clip_41dce0(4);
            graphics_disable_depth_writes(&process_graphics);
            process_graphics.set_render_state_4d9db0(0x17,8);
            static_cast<AnimationRendererStorage*>(current_animation_pool)->field_c8=0.0f;
            static_cast<AnimationRendererStorage*>(current_animation_pool)->field_cc=0.0f;
            static_cast<AnimationRendererStorage*>(this)->selected_view=9;
        }
    } else if(identifier<=0x1f || (identifier>=0x22 && identifier<=0x24) ||
              (identifier>=0x2d && identifier<=0x30) || (identifier>=0x33 && identifier<=0x35)) {
        if(static_cast<AnimationRendererStorage*>(this)->selected_view!=10) {
            process_graphics.set_clip_41dce0(2);
            graphics_disable_depth_writes(&process_graphics);
            process_graphics.set_render_state_4d9db0(0x17,8);
            static_cast<AnimationRendererStorage*>(current_animation_pool)->field_c8=0.0f;
            static_cast<AnimationRendererStorage*>(current_animation_pool)->field_cc=0.0f;
            static_cast<AnimationRendererStorage*>(this)->selected_view=10;
        }
    } else if(((identifier>=0x20 && identifier<=0x21) || (identifier>=0x31 && identifier<=0x32)) && static_cast<AnimationRendererStorage*>(this)->selected_view!=view_index+11) {
        process_graphics.set_mode_44f700(5,view_index);
        graphics_disable_depth_writes(&process_graphics);
        process_graphics.set_render_state_4d9db0(0x17,8);
        static_cast<AnimationRendererStorage*>(current_animation_pool)->field_c8=0.0f;
        static_cast<AnimationRendererStorage*>(current_animation_pool)->field_cc=0.0f;
        static_cast<AnimationRendererStorage*>(this)->selected_view=view_index+11;
    }
}
}
