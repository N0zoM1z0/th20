#include "FloatConstants.hpp"
#include "Player.hpp"
#include "Session.hpp"
namespace th20 {
void PlayerShotController::initialize(std::int32_t index) {
    select_context(index);
    field_12558=context->player()->shot_data_value();
    auto& active_list=active; active_list.reset(nullptr);
    auto& free_list=free; free_list.reset(nullptr);
    for (auto& shot:pool) {
        shot.initialize_storage(index);
        auto& link=shot.link; link.initialize(&shot);
        auto& destination=free; destination.append(&shot.link);
    }
    set_shot_frame(-1);
    timer_12410=-1;
    timer_12420=0;
    fire_angle=constants::negative_pi/constants::two;
    field_12564=0.0f;
    timer_12568=0;
    field_12460=1;
}
void PlayerShotController::select_context(std::int32_t index) {
    player_index=index;
    context=&session.context(player_index);
}
void ShotInf::initialize_storage(std::int32_t index) { select_player(index); }
void ShotInf::select_player(std::int32_t index) {
    player_index=index;
    context=&session.context(player_index);
    owner=context->player()->shot_controller();
}
ShotInf* PlayerShotPool::begin() { return slots; }
ShotInf* PlayerShotPool::end() { return slots+256; }
} // namespace th20

using namespace th20;

PlayerShotData* PlayerInf::shot_data_value() { return shot_data; }
