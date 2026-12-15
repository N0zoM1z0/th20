// Original full 94B IDirect3DTexture9 Release and buffer cleanup.
#include "AnimationFile.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
#include <d3d9.h>
namespace th20 {
void SprtCtrlInf::cleanup_texture_44c510(SprtGroupTexInf* record) {
    if(record->texture){
        record->texture->Release();
        record->texture=nullptr;
    }
    if(record->external_bytes){
        if(record->external_bytes){
            process_allocator->release_bytes(record->external_bytes);
            record->external_bytes=nullptr;
        }
    }
}
}
