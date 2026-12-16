#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "SprtCtrlInf.hpp"

using namespace th20;

std::int32_t PlayerInf::draw() {
    if (state_value() == player_state::dying) return chain_action::continue_chain;
    current_animation_pool->select_draw_layer(12, view_index);
    animation.entity_position = position_ref();
    animation.base.flags.placement_bits.viewport_placement_mode = anm_viewport_placement::centered_playfield;
    current_animation_pool->draw(&animation);
    current_animation_pool->flush_draws();
    return chain_action::continue_chain;
}
