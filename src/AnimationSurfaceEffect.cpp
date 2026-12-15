// Copy a surface rectangle into a sprite texture, optionally darkening
// each pixel's color channels by a random amount.
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "GameRandom.hpp"
#include "EffectParameters.hpp"
#include <d3d9.h>
#include <d3dx9tex.h>
#include <array>
#include <cstdint>
namespace th20 {
extern GameRandom progress_random;
void SprtCtrlInf::blit_surface_effect(
        std::int32_t file_index,std::int32_t texture_index,
        IDirect3DSurface9* source,const RECT* dest_rect,
        const RECT* source_rect,std::int32_t effect) {
    auto& files=this->files;
    if (files[file_index]->textures[texture_index].texture==nullptr)
        return;
    flush_draws();
    // The acquired surface and its locked pixels live in a nested scope
    // after the flush; the scope also produces the NOP after the flush call.
    {
        auto& second_files=this->files;
        IDirect3DSurface9* dest_surface;
        if (second_files[file_index]->textures[texture_index].texture
                ->GetSurfaceLevel(0,&dest_surface)!=D3D_OK)
            return;
        if (D3DXLoadSurfaceFromSurface(dest_surface,nullptr,dest_rect,source,
                nullptr,source_rect,D3DX_FILTER_POINT,0)!=D3D_OK) {
            dest_surface->Release();
            return;
        }
        if (effect==1) {
            D3DLOCKED_RECT locked;
            const HRESULT locked_status=dest_surface->LockRect(&locked,dest_rect,0);
            if (locked_status!=D3D_OK) {
                dest_surface->Release();
                return;
            }
            auto* row=static_cast<PackedColor*>(locked.pBits);
            for (std::int32_t x=0;x<dest_rect->right-dest_rect->left;++x) {
                auto* pixel=row;
                PackedColor staging;
                for (std::int32_t y=0;y<dest_rect->bottom-dest_rect->top;++y) {
                    staging.value=pixel->value;
                    // Channels promote to signed int before the division.
                    pixel->channels.green=static_cast<std::uint8_t>(
                        staging.channels.green-(staging.channels.green*progress_random.random_byte())/0x300);
                    pixel->channels.blue=static_cast<std::uint8_t>(
                        staging.channels.blue-(staging.channels.blue*progress_random.random_byte())/0x300);
                    pixel->channels.red=static_cast<std::uint8_t>(
                        staging.channels.red-(staging.channels.red*progress_random.random_byte())/0x500);
                    pixel->channels.alpha=0xff;
                    ++pixel;
                }
                // Advance by the pitch in 32-bit pixels (unsigned shift).
                row+=static_cast<std::uint32_t>(locked.Pitch)>>2;
            }
            dest_surface->UnlockRect();
        }
        dest_surface->Release();
    }
}
}
