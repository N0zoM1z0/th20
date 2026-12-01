#include "Animation.hpp"
#include "AnimationFile.hpp"

namespace th20 {

std::int32_t AnimationFile::initialize_sprite(Animation* animation, std::int32_t index) {
    animation->reset();
    animation->clear_pending_fields();
    animation->base.field_1c = id;
    return apply_sprite(animation, index);
}

void Animation::select_sprite(std::int32_t index) {
    SpriteData* sprite = sprite_data(index);
    base.field_20 = index;
    base.vectors_378[0].x = base.vectors_378[2].x = sprite->u0;
    base.vectors_378[1].x = base.vectors_378[3].x = sprite->u1;
    base.vectors_378[0].y = base.vectors_378[1].y = sprite->v0;
    base.vectors_378[2].y = base.vectors_378[3].y = sprite->v1;
    base.vector_398.x = base.vectors_378[1].x - base.vectors_378[0].x;
    base.vector_398.y = base.vectors_378[2].y - base.vectors_378[0].y;
}

void Animation::set_width(float value) {
    base.vector_70.x = value;
    base.flags.word_04 |= 4u;
}

void Animation::set_position_x(float x) { vector_5bc.x = x; }
void Animation::set_position_y(float y) { vector_5bc.y = y; }

} // namespace th20
