#include "Animation.hpp"
#include "AnimationFile.hpp"

namespace th20 {

// Independently observed identity matrix used by the text atlas path.
extern const Matrix4 native_text_identity_56f308 = Matrix4::identity_value();
extern const float native_item_attraction_radius_56cda0;

void Animation::set_texture_rectangle(std::int32_t x, std::int32_t y,
                                      std::int32_t width, std::int32_t height) {
    SpriteData* sprite = sprite_data();
    base.vectors_378[0].x = base.vectors_378[2].x =
        static_cast<float>(x) / sprite->extent_20;
    base.vectors_378[1].x = base.vectors_378[3].x =
        static_cast<float>(x + width) / sprite->extent_20;
    base.vectors_378[0].y = base.vectors_378[1].y =
        static_cast<float>(y) / sprite->extent_1c;
    base.vectors_378[2].y = base.vectors_378[3].y =
        static_cast<float>(y + height) / sprite->extent_20;
    base.vector_398.x = static_cast<float>(width) / sprite->extent_20;
    base.vector_398.y = static_cast<float>(height) / sprite->extent_1c;
    base.vector_70.x = static_cast<float>(width);
    base.vector_70.y = static_cast<float>(height);
    base.matrix_3b8 = native_text_identity_56f308;
    base.matrix_3f8 = native_text_identity_56f308;
    base.matrix_3b8.elements[0][0] = base.vector_70.x / native_item_attraction_radius_56cda0;
    base.matrix_3b8.elements[1][1] = base.vector_70.y / native_item_attraction_radius_56cda0;
    base.matrix_3f8.elements[0][0] = (base.vector_70.x / sprite->extent_20) * sprite->scale_50;
    base.matrix_3f8.elements[1][1] = (base.vector_70.y / sprite->extent_1c) * sprite->scale_54;
    matrix_57c = base.matrix_3b8;
    base.field_3a8 = x;
    base.field_3ac = y;
    base.field_3b0 = x + width;
    base.field_3b4 = y + height;
}

} // namespace th20
