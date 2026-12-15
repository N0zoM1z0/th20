#include "NativeGraphicsModeAction.hpp"
#include "SprtCtrlInf.hpp"
#include "Vector3.hpp"

#include <d3dx9math.h>
#include <cstdint>
#include <cstring>

namespace th20 {
void normalize_vector3(FVector& output, const FVector& input);

void cross_vector3(FVector& output, const FVector& left, const FVector& right) {
    output.x = left.y * right.z - left.z * right.y;
    output.y = left.z * right.x - left.x * right.z;
    output.z = left.x * right.y - left.y * right.x;
}

void NativeGraphicsModeAction::recompute_view(ViewportState* state) {
    if (current_animation_pool)
        current_animation_pool->flush_draws();

    const FVector direction = state->view_direction;
    const FVector eye = state->position_offset + state->position;
    const FVector target = direction + eye;
    D3DXMatrixLookAtLH(reinterpret_cast<D3DXMATRIX*>(&state->view),
                       reinterpret_cast<const D3DXVECTOR3*>(&eye),
                       reinterpret_cast<const D3DXVECTOR3*>(&target),
                       reinterpret_cast<const D3DXVECTOR3*>(&state->up));
    D3DXMatrixPerspectiveFovLH(
        reinterpret_cast<D3DXMATRIX*>(&state->projection), state->field_of_view,
        static_cast<float>(state->viewport.width) /
            static_cast<float>(state->viewport.height),
        3e+01f, 8e+03f);

    process_graphics.get_device()->SetTransform(D3DTS_VIEW,
        reinterpret_cast<const D3DMATRIX*>(&state->view));
    process_graphics.get_device()->SetTransform(D3DTS_PROJECTION,
        reinterpret_cast<const D3DMATRIX*>(&state->projection));

    cross_vector3(state->right, direction, state->up);
    normalize_vector3(state->right, state->right);
}

void NativeGraphicsModeAction::select_camera_viewport(int index) {
    static_cast<Graphics*>(this)->current_viewport = &static_cast<Graphics*>(this)->viewports[index];
    recompute_current(static_cast<Graphics*>(this)->current_viewport, &static_cast<Graphics*>(this)->current_viewport->viewport);
    recompute_view(static_cast<Graphics*>(this)->current_viewport);
    static_cast<Graphics*>(this)->device->SetViewport(
        reinterpret_cast<const D3DVIEWPORT9*>(&static_cast<Graphics*>(this)->current_viewport->adjusted_viewport));

    current_animation_pool->viewport_offset_x =
        static_cast<float>(static_cast<Graphics*>(this)->current_viewport->offset_x);
    current_animation_pool->viewport_offset_y =
        static_cast<float>(static_cast<Graphics*>(this)->current_viewport->offset_y);
    static_cast<Graphics*>(this)->unread_viewport_word = 0;
    reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_x) =
        *reinterpret_cast<const std::uint32_t*>(&static_cast<Graphics*>(this)->current_viewport->points[2].x);
    reinterpret_cast<std::uint32_t&>(current_animation_pool->viewport_origin_y) =
        *reinterpret_cast<const std::uint32_t*>(&static_cast<Graphics*>(this)->current_viewport->points[2].y);
}

} // namespace th20
