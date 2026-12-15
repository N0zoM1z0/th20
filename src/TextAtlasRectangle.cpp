#include "Animation.hpp"
#include "AnimationFile.hpp"

namespace th20 {

// Independently observed identity matrix used by the text atlas path.
extern const Matrix4 text_atlas_identity_matrix = Matrix4::identity_value();

void SprtInf::set_texture_rectangle(std::int32_t x, std::int32_t y,
                                      std::int32_t width, std::int32_t height) {
    SprtDataInf* sprite = sprite_data();
    base.uv_corners[0].x = base.uv_corners[2].x =
        static_cast<float>(x) / sprite->texture_width;
    base.uv_corners[1].x = base.uv_corners[3].x =
        static_cast<float>(x + width) / sprite->texture_width;
    base.uv_corners[0].y = base.uv_corners[1].y =
        static_cast<float>(y) / sprite->texture_height;
    base.uv_corners[2].y = base.uv_corners[3].y =
        static_cast<float>(y + height) / sprite->texture_width;
    base.uv_size.x = static_cast<float>(width) / sprite->texture_width;
    base.uv_size.y = static_cast<float>(height) / sprite->texture_height;
    base.sprite_size.x = static_cast<float>(width);
    base.sprite_size.y = static_cast<float>(height);
    base.size_matrix = text_atlas_identity_matrix;
    base.texture_matrix = text_atlas_identity_matrix;
    base.size_matrix.elements[0][0] = base.sprite_size.x / 256.0f;
    base.size_matrix.elements[1][1] = base.sprite_size.y / 256.0f;
    base.texture_matrix.elements[0][0] = (base.sprite_size.x / sprite->texture_width) * sprite->texture_scale_x;
    base.texture_matrix.elements[1][1] = (base.sprite_size.y / sprite->texture_height) * sprite->texture_scale_y;
    transform_matrix = base.size_matrix;
    base.source_left = x;
    base.source_top = y;
    base.source_right = x + width;
    base.source_bottom = y + height;
}

} // namespace th20
