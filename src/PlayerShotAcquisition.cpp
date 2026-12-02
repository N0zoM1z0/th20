#include "PlayerStorage.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
extern template PlayerShot* DiagnosticAllocator::allocate_object<PlayerShot>(const char*);
void PlayerShotController::advance_identifier() {
    auto identifier = (field_12460 + 1u) & 0xffffu;
    identifier &= 0xffffu;
    if (!identifier) identifier = 1;
    field_12460 = (static_cast<std::uint32_t>(player_index) << 16) | identifier;
}
PlayerShot* PlayerShotController::acquire() {
    auto* link = free.front();
    if (link) {
        link->detach();
        auto& list = active;
        list.prepend(link);
        auto identifier = field_12460;
        link->node_value()->state_14 = identifier;
        advance_identifier();
        return link->node_value();
    }
    {
        auto* shot = process_allocator->allocate_object<PlayerShot>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\plyshot.cpp:184 ShotInf");
        auto& link = shot->link;
        link.initialize(shot);
        auto& list = active;
        list.prepend(&shot->link);
        shot->state_14 = field_12460 | 0x01000000u;
        shot->select_player(0);
        advance_identifier();
        return shot;
    }
}
}
