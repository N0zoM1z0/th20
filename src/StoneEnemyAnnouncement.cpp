#include "WeaponStoneInfo.hpp"
#include "StoneEnemyRecord.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include "Session.hpp"
#include "TextLine.hpp"

using namespace th20;

EnemyHandle& StoneEnemyInf::enemy_handle_ref() { return enemy_handle; }

namespace th20 {

void StoneEnemyCtrlInf::draw_announcement() {
    if (stone_active_value() && records.front() && appearance_timer.less_than(200)) {
        auto* record = records.front()->node_value();
        const std::uint32_t colors[4] = {0xffff4040u, 0xff4040ffu, 0xffffff00u, 0xff40ff40u};
        current_ascii->set_alignment(0, 0);
        current_ascii->set_font(12);
        if (appearance_timer % 8 <= 5) {
            current_ascii->set_color(colors[record->stone_class]);
        } else {
            current_ascii->set_color(0xffffffffu);
        }

        FVector position(224.0f, 160.0f, 0.0f);
        FVector enemy_position = enemy_controller(0)->find(record->enemy_handle_ref().get())->position_ref();
        position.x = enemy_position.x < -112.0f ? -112.0f :
            enemy_position.x > 112.0f ? 112.0f : enemy_position.x;
        position.x += 224.0f;
        current_ascii->render_text(position, "Wonder Stone Appeared!");
        position.y += 16.0f;
        current_ascii->render_number(position, "Level ", record->level + 1);
        position.y -= 16.0f;

        float scale = announcement_scale.evaluate();
        current_ascii->set_blend(1);
        current_ascii->set_scale(scale + 1.0f, scale + 1.0f);
        current_ascii->set_alpha(announcement_alpha.evaluate());
        current_ascii->render_text(position, "Wonder Stone Appeared!");
        position.y += 16.0f;
        current_ascii->render_number(position, "Level ", record->level + 1);
        position.y -= 16.0f;

        current_ascii->set_scale(scale * 0.66f + 1.0f, scale * 0.66f + 1.0f);
        current_ascii->render_text(position, "Wonder Stone Appeared!");
        position.y += 16.0f;
        current_ascii->render_number(position, "Level ", record->level + 1);
        position.y -= 16.0f;

        current_ascii->set_scale(scale * 0.33f + 1.0f, scale * 0.33f + 1.0f);
        current_ascii->render_text(position, "Wonder Stone Appeared!");
        position.y += 16.0f;
        current_ascii->render_number(position, "Level ", record->level + 1);
        position.y -= 16.0f;
        current_ascii->reset_style();
    }
}

} // namespace th20
