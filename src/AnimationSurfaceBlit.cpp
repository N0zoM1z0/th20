// Copy a rectangle of the back buffer into a sprite texture.
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "AnimationFile.hpp"
#include <d3d9.h>
#include <d3dx9tex.h>
#include <array>
#include <cstdint>
namespace th20 {
void SprtCtrlInf::blit_surface_rect(const SurfaceCaptureRequest* command) {
    auto& files=this->files;
    if (files[command->file_index]->textures[command->texture_index].texture == nullptr)
        return;
    flush_draws();
    // The acquired surface lives in a nested scope after the flush; the
    // scope also produces the NOP the original has after the flush call.
    {
        auto& second_files=this->files;
        IDirect3DSurface9* surface;
        if (second_files[command->file_index]->textures[command->texture_index].texture
                ->GetSurfaceLevel(0,&surface)!=D3D_OK)
            return;
        RECT source{command->src_left,command->src_top,
            command->src_left+command->src_width,command->src_top+command->src_height};
        RECT destination{command->dest_left,command->dest_top,
            command->dest_left+command->dest_width,command->dest_top+command->dest_height};
        if (D3DXLoadSurfaceFromSurface(surface,nullptr,&destination,
                static_cast<IDirect3DSurface9*>(process_graphics.back_buffer),nullptr,&source,D3DX_FILTER_POINT,0)!=D3D_OK) {
            surface->Release();
            return;
        }
        auto& third_files=this->files;
        third_files[command->file_index]->textures[command->texture_index].texture->AddDirtyRect(nullptr);
        surface->Release();
    }
}
}
