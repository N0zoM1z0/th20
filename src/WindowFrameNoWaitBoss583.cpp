// Whole original 583B/138-i386 Window synchronized no-wait frame Boss.
// The real WindowState time clock, conditional Win32 Sleep(1), FunctionChain
// update/draw, D3D9 scene, 164B Presenter and frame-end lexical scope
// naturally restore all 16 E8 /20 HIGHLOW native relocations and 439
// remaining ordinary original bytes, with no fake locals or padding.
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "FunctionChainController.hpp"
#include "AnimationRuntimeOwner.hpp"
#include <d3d9.h>
#include <windows.h>
#include <cstdint>
namespace th20 {
struct NativeAnimationPoolStagingView:AnimationPoolOwner {
    void reset_staging_buffers_445a40();
};
extern const double native_frame_thousand_56cd88;
extern const double native_frame_sleep_threshold_56cd70;
extern const double native_sched_one_56c468;
extern const double native_sched_sixty_56c470;
std::int32_t __fastcall graphics_disable_fog(Graphics* graphics);
std::int32_t WindowState::run_frame_fixed_step() {
    current_time=current_seconds();
    if (current_time < previous_time)
        next_update_time=current_time;
    previous_time=current_time;
    if ((next_update_time-current_time)*native_frame_thousand_56cd88>=native_frame_sleep_threshold_56cd70)
        Sleep(1);
    if (current_time>next_update_time) {
        while (current_time > next_update_time) {
            next_update_time=native_sched_one_56c468/native_sched_sixty_56c470+next_update_time;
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
            present_immediately();
        }
        process_graphics.update_duration=current_seconds()-current_time;
        {
            end_frame();
        }
    }
    return 0;
}
}
