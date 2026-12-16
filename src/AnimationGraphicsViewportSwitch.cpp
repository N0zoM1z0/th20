// Graphics screen viewport switch: selects one of the 0x16C-byte
// ViewportState entries in viewports, applies it to the device and copies its
// offsets and origin into the animation pool.
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include "Viewport.hpp"
#include <cstdint>
#include <d3d9.h>
namespace th20 {
void Graphics::select_screen_viewport(int index,int unused) {
    this->current_viewport=&this->viewports[index];
    unused=0;
    recompute_current(this->current_viewport,&this->current_viewport->adjusted_viewport);
    prepare_device(this->current_viewport);
    this->device->SetViewport(reinterpret_cast<const D3DVIEWPORT9*>(&this->current_viewport->adjusted_viewport));
    current_animation_pool->viewport_offset_x=static_cast<float>(this->current_viewport->offset_x);
    current_animation_pool->viewport_offset_y=static_cast<float>(this->current_viewport->offset_y);
    reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_x)=
        *reinterpret_cast<std::uint32_t*>(&this->current_viewport->points[0].x);
    reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_y)=
        *reinterpret_cast<std::uint32_t*>(&this->current_viewport->points[0].y);
}
}
