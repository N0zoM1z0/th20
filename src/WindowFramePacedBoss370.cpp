// Complete original 370B/97-i386 Window paced frame controller Boss.
// Original pinned-MSVC /Od builds an authentic constant-true frame gate,
// followed by real FunctionChain update/draw, D3D9 scene and paced Present.
// Full 15 E8 and 15 PE HIGHLOW sites, plus 250 ordinary bytes are native.
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "FunctionChainController.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <d3d9.h>
#include <cstdint>
namespace th20 {
struct NativeAnimationPoolStagingView:AnimationPoolOwner {
    void reset_staging_buffers_445a40();
};
std::int32_t __fastcall graphics_disable_fog(Graphics* graphics);
std::int32_t WindowState::run_frame_vsync() {
    if (true) {
        current_animation_pool->flush_draws();
        process_graphics.set_clip_41dce0(2);
        int status=process_chain->update();
        if (status==0) {
            process_graphics.bail_out_4d9e30();
            return 1;
        } else {
            if (status==-1) {
                process_graphics.bail_out_4d9e30();
                return 2;
            }
        }
        ++draw_counter;
        if (static_cast<int>(process_graphics.configuration.frame_skip)+1 <= draw_counter) {
            process_graphics.get_device()->BeginScene();
            reinterpret_cast<NativeAnimationPoolStagingView*>(current_animation_pool)->reset_staging_buffers_445a40();
            process_graphics.fog_enable_state=0xff;
            graphics_disable_fog(&process_graphics);
            process_chain->draw();
            current_animation_pool->flush_draws();
            process_graphics.get_device()->SetTexture(0,nullptr);
            process_graphics.get_device()->EndScene();
            draw_counter=0;
            present_paced();
        }
        process_graphics.update_duration=current_seconds()-current_time;
        {
            end_frame();
        }
    }
    return 0;
}
}
