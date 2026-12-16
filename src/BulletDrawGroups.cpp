#include "SystemProtocol.hpp"
#include "Bullet.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {
// Draw the six bullet draw groups.
std::int32_t BulletInf::draw_groups() {
    current_animation_pool->select_draw_layer(12, view_index);
    for (std::int32_t group = 0; group < 6; ++group) draw_group(group);
    return chain_action::continue_chain;
}
} // namespace th20
