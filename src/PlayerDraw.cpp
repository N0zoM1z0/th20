#include "Player.hpp"
#include "AnimationRuntimeOwner.hpp"

using namespace th20;

std::int32_t PlayerInf::draw() {
    if (state_value() == 2) return 1;
    current_animation_pool->select_draw_layer(12, view_index);
    animation.vector_5bc = position_ref();
    animation.base.flags.bits_0b.viewport_placement_mode = 1;
    current_animation_pool->draw(&animation);
    current_animation_pool->flush_draws();
    return 1;
}
