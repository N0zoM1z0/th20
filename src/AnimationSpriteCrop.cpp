#include "Animation.hpp"
#include "AnimationFile.hpp"

namespace th20 {
extern const float native_256;

void Animation::crop_sprite(float x, float y, float width, float height) {
    auto* sprite = sprite_data(base.field_20);
    base.vectors_378[0].x = base.vectors_378[2].x = sprite->u0 + x / sprite->extent_20;
    base.vectors_378[1].x = base.vectors_378[3].x = sprite->u0 + (x + width) / sprite->extent_20;
    base.vectors_378[0].y = base.vectors_378[1].y = sprite->v0 + y / sprite->extent_1c;
    base.vectors_378[2].y = base.vectors_378[3].y = sprite->v0 + (y + height) / sprite->extent_1c;
    base.vector_398.x = base.vectors_378[1].x - base.vectors_378[0].x;
    base.vector_398.y = base.vectors_378[2].y - base.vectors_378[0].y;
    base.vector_70.x = width;
    base.vector_70.y = height;
    base.matrix_3b8 = identity_matrix;
    base.matrix_3f8 = identity_matrix;
    base.matrix_3b8.elements[0][0] = base.vector_70.x / native_256;
    base.matrix_3b8.elements[1][1] = base.vector_70.y / native_256;
    base.matrix_3f8.elements[0][0] = (base.vector_70.x / sprite->extent_20) * sprite->scale_50;
    base.matrix_3f8.elements[1][1] = (base.vector_70.y / sprite->extent_1c) * sprite->scale_54;
    matrix_57c = base.matrix_3b8;
    base.field_3a8 = static_cast<std::int32_t>(sprite->left + x);
    base.field_3ac = static_cast<std::int32_t>(sprite->top + y);
    base.field_3b0 = static_cast<std::int32_t>(sprite->left + x + width);
    base.field_3b4 = static_cast<std::int32_t>(sprite->top + y + height);
}

} // namespace th20
