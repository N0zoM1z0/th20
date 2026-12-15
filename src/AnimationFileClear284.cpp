#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
#include <cstdint>
namespace th20 {
void SprtGroupInf::clear() {
    if (bytes != nullptr) {
        current_animation_pool->detach_file(this,0);
        for (std::int32_t index=0;index<texture_count;++index) {
            current_animation_pool->cleanup_texture(&textures[index]);
        }
        process_allocator->release_array(reinterpret_cast<std::uint8_t*>(textures));
        textures=nullptr;
        process_allocator->release_array(reinterpret_cast<std::uint8_t*>(sprites));
        sprites=nullptr;
        process_allocator->release_array(reinterpret_cast<std::uint8_t*>(scripts));
        scripts=nullptr;
        if (auxiliary_allocation!=0) {
            process_allocator->release_bytes(reinterpret_cast<void*>(auxiliary_allocation));
            auxiliary_allocation=0;
        }
        if (bytes!=nullptr) {
            process_allocator->release_bytes(bytes);
            bytes=nullptr;
        }
        process_allocator->release_array(templates);
        templates=nullptr;
    }
}
}
