#include "Animation.hpp"

namespace th20 {

void Animation::set_base_position_x(float x) {
    base.vector_2c.x = x;
}

void Animation::set_base_position_y(float y) {
    base.vector_2c.y = y;
}

void Animation::set_sprite_size(float width, float height) {
    base.vector_70.x = width;
    base.vector_70.y = height;
    base.flags.word_04 |= 4u;
}

} // namespace th20
