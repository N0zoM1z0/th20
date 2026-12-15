// Vsync frame runner: function-chain update/draw, the D3D9 scene and a paced
// Present. The frame gate is a constant-true test.
#include "SystemProtocol.hpp"
#include "WindowState.hpp"
#include "Graphics.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include <d3d9.h>
#include <cstdint>
namespace th20 {
std::int32_t __fastcall graphics_disable_fog(Graphics* graphics);
std::int32_t WindowState::run_frame_vsync() {
    if (true) {
        current_animation_pool->flush_draws();
        process_graphics.set_clip(2);
        int status=process_chain->update();
        if (status==0) {
            process_graphics.bail_out();
            return 1;
        } else {
            if (status==-1) {
                process_graphics.bail_out();
                return 2;
            }
        }
        ++draw_counter;
        if (static_cast<int>(process_graphics.configuration.frame_skip)+1 <= draw_counter) {
            process_graphics.get_device()->BeginScene();
            current_animation_pool->reset_staging_buffers();
            process_graphics.fog_enable_state=graphics_state_cache::unknown;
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
