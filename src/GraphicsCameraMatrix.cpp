// Graphics camera matrix setup (0x004DA1F0). The viewport dimensions are
// unsigned 32-bit values, so their conversion to double uses the compiler's
// 0 / 2^32 adjustment table.
#include "Graphics.hpp"
#include <cmath>
#include "Vector3.hpp"
#include <cstdint>
#include <d3dx9math.h>
namespace th20 {
void Graphics::recompute_current(ViewportState* state, ViewportRect* viewport) {
    FVector camera_eye(
        static_cast<float>(viewport->x) + static_cast<float>(viewport->width) / 2.0f,
        static_cast<float>(viewport->y) + static_cast<float>(viewport->height) / 2.0f,
        static_cast<float>(viewport->height >> 1) / tanf(state->field_of_view / 2.0f));
    FVector camera_target(
        static_cast<float>(state->viewport.x) + static_cast<float>(state->viewport.width) / 2.0f,
        static_cast<float>(state->viewport.y) + static_cast<float>(state->viewport.height) / 2.0f,
        0.0f);
    FVector up(0.0f,(-1.0f),0.0f);
    D3DXMatrixLookAtLH(reinterpret_cast<D3DXMATRIX*>(&state->view),
                       reinterpret_cast<const D3DXVECTOR3*>(&camera_eye),
                       reinterpret_cast<const D3DXVECTOR3*>(&camera_target),
                       reinterpret_cast<const D3DXVECTOR3*>(&up));
    D3DXMatrixPerspectiveFovLH(reinterpret_cast<D3DXMATRIX*>(&state->projection),
                               state->field_of_view,
                               static_cast<float>(viewport->width) / static_cast<float>(viewport->height),
                               1.0f, 1e+04f);
}
}
