// Clear the top surface level of a Direct3D9 texture. The null-surface
// branch is intentionally empty.
#include <d3d9.h>
#include <cstring>
namespace th20 {
void __fastcall clear_texture_surface(IDirect3DTexture9** texture_slot) {
    IDirect3DSurface9* surface;
    (*texture_slot)->GetSurfaceLevel(0, &surface);
    if(surface == nullptr) { } else {
        D3DSURFACE_DESC desc;
        D3DLOCKED_RECT rect;
        surface->GetDesc(&desc);
        surface->LockRect(&rect, nullptr, 0);
        std::memset(rect.pBits,0,rect.Pitch*desc.Height);
        surface->UnlockRect();
        if (surface) { surface->Release(); surface=nullptr; }
    }
}
}
