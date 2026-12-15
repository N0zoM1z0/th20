#include "Animation.hpp"
#include "AnimationFile.hpp"

namespace th20 {

void SprtInf::crop_sprite(float x, float y, float width, float height) {
    auto* sprite = sprite_data(base.sprite_index);
    base.uv_corners[0].x = base.uv_corners[2].x = sprite->u0 + x / sprite->texture_width;
    base.uv_corners[1].x = base.uv_corners[3].x = sprite->u0 + (x + width) / sprite->texture_width;
    base.uv_corners[0].y = base.uv_corners[1].y = sprite->v0 + y / sprite->texture_height;
    base.uv_corners[2].y = base.uv_corners[3].y = sprite->v0 + (y + height) / sprite->texture_height;
    base.uv_size.x = base.uv_corners[1].x - base.uv_corners[0].x;
    base.uv_size.y = base.uv_corners[2].y - base.uv_corners[0].y;
    base.sprite_size.x = width;
    base.sprite_size.y = height;
    base.size_matrix = identity_matrix;
    base.texture_matrix = identity_matrix;
    base.size_matrix.elements[0][0] = base.sprite_size.x / 256.0f;
    base.size_matrix.elements[1][1] = base.sprite_size.y / 256.0f;
    base.texture_matrix.elements[0][0] = (base.sprite_size.x / sprite->texture_width) * sprite->texture_scale_x;
    base.texture_matrix.elements[1][1] = (base.sprite_size.y / sprite->texture_height) * sprite->texture_scale_y;
    transform_matrix = base.size_matrix;
    base.source_left = static_cast<std::int32_t>(sprite->left + x);
    base.source_top = static_cast<std::int32_t>(sprite->top + y);
    base.source_right = static_cast<std::int32_t>(sprite->left + x + width);
    base.source_bottom = static_cast<std::int32_t>(sprite->top + y + height);
}

} // namespace th20
