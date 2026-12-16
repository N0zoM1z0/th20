#include "SystemProtocol.hpp"
#include "Item.hpp"
#include "GameController.hpp"
namespace th20 {
extern GameInf* current_game_controller;
std::int32_t ItemInf::update_callback(void* owner) {
    if (current_game_controller!=nullptr && current_game_controller->update_suppressed()!=0)
        return chain_action::continue_chain;
    if (current_game_controller!=nullptr &&
        ((current_game_controller->game_flags.bits>>game_flag::object_updates_frozen_bit)&1u)!=0)
        return chain_action::continue_chain;
    return static_cast<ItemInf*>(owner)->update_main();
}
}
