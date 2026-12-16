#include "PlayerStorage.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
extern template ShotInf* DiagnosticAllocator::allocate_object<ShotInf>(const char*);
void PlayerShotController::advance_identifier() {
    auto identifier = (last_shot_identifier + 1u) & 0xffffu;
    identifier &= 0xffffu;
    if (!identifier) identifier = 1;
    last_shot_identifier = (static_cast<std::uint32_t>(player_index) << 16) | identifier;
}
ShotInf* PlayerShotController::acquire() {
    auto* link = free.front();
    if (link) {
        link->detach();
        auto& list = active;
        list.prepend(link);
        auto identifier = last_shot_identifier;
        link->node_value()->identifier = identifier;
        advance_identifier();
        return link->node_value();
    }
    {
        auto* shot = process_allocator->allocate_object<ShotInf>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\plyshot.cpp:184 ShotInf");
        auto& link = shot->link;
        link.initialize(shot);
        auto& list = active;
        list.prepend(&shot->link);
        shot->identifier = last_shot_identifier | 0x01000000u;
        shot->select_player(0);
        advance_identifier();
        return shot;
    }
}
}
