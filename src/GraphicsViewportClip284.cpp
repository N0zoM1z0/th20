// Original complete 284B Graphics viewport clip switch at 0x0041DCE0.
// The receiver shares the genuine previously proven 280B mode switch ABI,
// but its native preparation uses the unadjusted viewport and point index 2.
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include "Viewport.hpp"
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void Graphics::set_clip(int index) {
    this->current_viewport=&this->viewports[index];
    recompute_current(this->current_viewport,&this->current_viewport->viewport);
    prepare_device(this->current_viewport);
    this->device->SetViewport(reinterpret_cast<const D3DVIEWPORT9*>(&this->current_viewport->adjusted_viewport));
    current_animation_pool->viewport_offset_x=static_cast<float>(this->current_viewport->offset_x);
    current_animation_pool->viewport_offset_y=static_cast<float>(this->current_viewport->offset_y);
    reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_x)=
        *reinterpret_cast<std::uint32_t*>(&this->current_viewport->points[2].x);
    reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_y)=
        *reinterpret_cast<std::uint32_t*>(&this->current_viewport->points[2].y);
    this->unread_viewport_word=0;
}
}
