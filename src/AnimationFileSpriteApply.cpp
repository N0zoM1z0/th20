#include "AnimationFile.hpp"
#include "Animation.hpp"

namespace th20 {


// Native SprtGroupInf+0x3C is the loaded byte-buffer sentinel. A loaded
// file's SpriteData record is copied into the Animation's four UV corners,
// extents, scale matrices and integer source rectangle.
std::int32_t SprtGroupInf::apply_sprite(SprtInf* animation,std::int32_t sprite_index) {
    if(bytes==nullptr) return -1;
    animation->base.sprite_index=sprite_index;
    SprtDataInf* const sprite=this->sprite(sprite_index);
    animation->base.uv_corners[2].x=sprite->u0;
    animation->base.uv_corners[0].x=animation->base.uv_corners[2].x;
    animation->base.uv_corners[3].x=sprite->u1;
    animation->base.uv_corners[1].x=animation->base.uv_corners[3].x;
    animation->base.uv_corners[1].y=sprite->v0;
    animation->base.uv_corners[0].y=animation->base.uv_corners[1].y;
    animation->base.uv_corners[3].y=sprite->v1;
    animation->base.uv_corners[2].y=animation->base.uv_corners[3].y;
    animation->base.uv_size.x=sprite->u1-sprite->u0;
    animation->base.uv_size.y=sprite->v1-sprite->v0;
    animation->base.sprite_size.x=sprite->width;
    animation->base.sprite_size.y=sprite->height;
    animation->base.size_matrix=identity_matrix;
    animation->base.texture_matrix=identity_matrix;
    animation->base.size_matrix.elements[0][0]=animation->base.sprite_size.x/256.0f;
    animation->base.size_matrix.elements[1][1]=animation->base.sprite_size.y/256.0f;
    animation->base.texture_matrix.elements[0][0]=
        (animation->base.sprite_size.x/sprite->texture_width)*sprite->texture_scale_x;
    animation->base.texture_matrix.elements[1][1]=
        (animation->base.sprite_size.y/sprite->texture_height)*sprite->texture_scale_y;
    animation->transform_matrix=animation->base.size_matrix;
    animation->base.source_left=static_cast<std::int32_t>(sprite->left);
    animation->base.source_top=static_cast<std::int32_t>(sprite->top);
    animation->base.source_right=static_cast<std::int32_t>(sprite->right);
    animation->base.source_bottom=static_cast<std::int32_t>(sprite->bottom);
    return 0;
}

} // namespace th20
