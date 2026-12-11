#include "NativeGraphicsModeAction.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Vector3.hpp"

#include <d3dx9math.h>
#include <cstdint>
#include <cstring>

namespace th20 {
extern const float native_viewport_near_56f280;
extern const float native_viewport_far_571e9c;
void normalize_vector3_45cf10(Vector3& output, const Vector3& input);

void cross_vector3(Vector3& output, const Vector3& left, const Vector3& right) {
    output.x = left.y * right.z - left.z * right.y;
    output.y = left.z * right.x - left.x * right.z;
    output.z = left.x * right.y - left.y * right.x;
}

void NativeGraphicsModeAction::recompute_view_4d9f60(ViewportState* state) {
    if (current_animation_pool)
        current_animation_pool->flush_draws();

    const Vector3 direction = state->vector_24;
    const Vector3 eye = state->vector_3c + state->vector_00;
    const Vector3 target = direction + eye;
    D3DXMatrixLookAtLH(reinterpret_cast<D3DXMATRIX*>(&state->view),
                       reinterpret_cast<const D3DXVECTOR3*>(&eye),
                       reinterpret_cast<const D3DXVECTOR3*>(&target),
                       reinterpret_cast<const D3DXVECTOR3*>(&state->vector_18));
    D3DXMatrixPerspectiveFovLH(
        reinterpret_cast<D3DXMATRIX*>(&state->projection), state->field_of_view,
        static_cast<float>(state->viewport.width) /
            static_cast<float>(state->viewport.height),
        native_viewport_near_56f280, native_viewport_far_571e9c);

    process_graphics.get_device()->SetTransform(D3DTS_VIEW,
        reinterpret_cast<const D3DMATRIX*>(&state->view));
    process_graphics.get_device()->SetTransform(D3DTS_PROJECTION,
        reinterpret_cast<const D3DMATRIX*>(&state->projection));

    cross_vector3(state->vector_30, direction, state->vector_18);
    normalize_vector3_45cf10(state->vector_30, state->vector_30);
}

void NativeGraphicsModeAction::select_view_477520(int index) {
    static_cast<Graphics*>(this)->current_viewport = &static_cast<Graphics*>(this)->viewports[index];
    recompute_current_4da1f0(static_cast<Graphics*>(this)->current_viewport, &static_cast<Graphics*>(this)->current_viewport->viewport);
    recompute_view_4d9f60(static_cast<Graphics*>(this)->current_viewport);
    static_cast<Graphics*>(this)->device->SetViewport(
        reinterpret_cast<const D3DVIEWPORT9*>(&static_cast<Graphics*>(this)->current_viewport->adjusted_viewport));

    *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(current_animation_pool) + 0xD0) =
        static_cast<float>(static_cast<Graphics*>(this)->current_viewport->offset_x);
    *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(current_animation_pool) + 0xD4) =
        static_cast<float>(static_cast<Graphics*>(this)->current_viewport->offset_y);
    static_cast<Graphics*>(this)->field_b04 = 0;
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(current_animation_pool) + 0xC8) =
        *reinterpret_cast<const std::uint32_t*>(&static_cast<Graphics*>(this)->current_viewport->points[2].x);
    *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(current_animation_pool) + 0xCC) =
        *reinterpret_cast<const std::uint32_t*>(&static_cast<Graphics*>(this)->current_viewport->points[2].y);
}

} // namespace th20
