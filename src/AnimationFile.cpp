#include "AnimationFile.hpp"
#include "DiagnosticObjectFactories.hpp"
namespace th20 {
SprtGroupTexInf::SprtGroupTexInf() noexcept : texture(nullptr), external_bytes(nullptr), external_size(0),
    bytes_per_pixel(0), header(nullptr), flags{} {}
SprtDataInf::SprtDataInf() noexcept : file_id(0),texture_index(0),texture_id(0),left(0),top(0),right(0),bottom(0),
    texture_height(0),texture_width(0),pivot_x(0),pivot_y(0),scale_x(0),scale_y(0),rotation(0),
    u0(0),v0(0),u1(0),v1(0),height(0),width(0),texture_scale_x(0),texture_scale_y(0) {}
SprtGroupInf::SprtGroupInf()
    : id(0), bytes(nullptr), templates(nullptr), texture_count(0), script_count(0),
      sprite_count(0), sprites(nullptr), scripts(nullptr), textures(nullptr), stage(0),
      release_pending(0), texture_bytes(0), spawn_count(0), auxiliary_allocation(0) {}
void SprtGroupInf::bind_animation(SprtInf* animation,std::int32_t script) {
    bind_animation(animation,script,nullptr);
}
std::uint32_t SprtGroupInf::texture_id(std::uint32_t index) { return (id<<8)|index; }
void SprtGroupInf::store_sprite(std::int32_t index,const SprtDataInf& source) {
    sprites[index] = source;
    sprites[index].u0 = sprites[index].left / sprites[index].texture_width;
    sprites[index].u1 = sprites[index].right / sprites[index].texture_width;
    sprites[index].v0 = sprites[index].top / sprites[index].texture_height;
    sprites[index].v1 = sprites[index].bottom / sprites[index].texture_height;
    sprites[index].width = (sprites[index].right - sprites[index].left) / source.texture_scale_x;
    sprites[index].height = (sprites[index].bottom - sprites[index].top) / source.texture_scale_y;
}
template SprtGroupInf* DiagnosticAllocator::allocate_object<SprtGroupInf>(const char*);
}
