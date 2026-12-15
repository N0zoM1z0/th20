#include "Graphics.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "SpriteVertices.hpp"
namespace th20 {
SprtID Graphics::create_grid_strip(std::int32_t rows,std::int32_t script) {
    SprtID handle=process_graphics.text_anm->spawn(nullptr,script,41,nullptr);
    SprtInf* animation=handle.resolve();
    animation->allocate_geometry(sizeof(sprtVERTEXC)*rows*2);
    if (rows>2) {
        animation->base.flags.modes.animation_mode=12;
        animation->base.flags.render_bits.texture_combine_mode=3;
        animation->variables().int_var0=rows;
        auto* vertex=animation->mesh_vertices();
        for (std::int32_t i=0;i<rows*2;++i) {
            vertex->position.z=0.0f;vertex->reciprocal_w=1.0f;
            vertex->color=0xffffffffu;++vertex;
        }
    } else animation->base.flags.modes.animation_mode=0;
    return handle;
}
SprtID Graphics::create_surface_strip(std::int32_t rows,std::int32_t script) {
    SprtID handle=process_graphics.text_anm->spawn(nullptr,script,42,nullptr);
    SprtInf* animation=handle.resolve();
    animation->allocate_geometry(sizeof(sprtVERTEXC)*rows*2);
    if (rows>2) {
        animation->base.flags.modes.animation_mode=12;
        animation->variables().int_var0=rows;
        auto* vertex=animation->mesh_vertices();
        for (std::int32_t i=0;i<rows*2;++i) {
            vertex->position.z=0.0f;vertex->reciprocal_w=1.0f;
            vertex->color=0xffffffffu;++vertex;
        }
    } else animation->base.flags.modes.animation_mode=0;
    return handle;
}
} // namespace th20
