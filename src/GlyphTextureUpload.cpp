// GlyphRenderJob::operator(): copies a glyph canvas bitmap into a D3D9
// texture, releases the canvas and signals completion.
#include "GlyphRenderJob.hpp"
#include "AflDIB.hpp"
#include "AflDIB.hpp"
#include "DiagnosticAllocator.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
namespace th20 {
void GlyphRenderJob::operator()() const {
    IDirect3DSurface9* surface;
    reinterpret_cast<IDirect3DTexture9*>(target_texture)->GetSurfaceLevel(0,&surface);
    D3DLOCKED_RECT mapped;
    surface->LockRect(&mapped,reinterpret_cast<const RECT*>(&geometry),0);
    auto* destination=static_cast<std::uint8_t*>(mapped.pBits);
    auto* source=canvas->bitmap_pixels();
    source+=canvas->pixel_stride()*texture_region.top;
    for (std::int32_t row=0;row<geometry.bottom-geometry.top;++row) {
        std::memcpy(destination,source+texture_region.left,
                    static_cast<std::size_t>((texture_region.right-texture_region.left)*4));
        destination+=mapped.Pitch;
        source+=canvas->pixel_stride();
    }
    surface->UnlockRect();
    if(surface){surface->Release();surface=nullptr;}
    canvas->release_gdi_surface();
    process_allocator->release_object(canvas);
    if (completion_flag) *completion_flag=1;
    if (callback) callback();
}
}
