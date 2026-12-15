// Original 433B/110-i386 Window frame controller Boss 0x00419C20.
// Real WindowState frame interval, FunctionChain callbacks, D3D9 scene
// transition, 15 E8, 18 genuine data relocations and 301 ordinary bytes.
// The nested frame-end scope naturally generates native original NOP.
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
extern const double native_sched_one_56c468;
extern const double native_sched_sixty_56c470;
std::int32_t __fastcall graphics_disable_fog(Graphics* graphics);
std::int32_t WindowState::run_frame_scheduled() {
    if ((window_state.flags.word >> 2) & 1) {
        while (current_time > next_update_time) {
            next_update_time = native_sched_one_56c468/native_sched_sixty_56c470+next_update_time;
        }
    }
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
        present_scheduled();
    }
    process_graphics.update_duration=current_seconds()-current_time;
    {
        end_frame();
    }
    return 0;
}
}
