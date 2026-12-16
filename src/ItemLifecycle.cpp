#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Item.hpp"
#include "ItemResourceOwners.hpp"
#include "GameRandom.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern GameRandom script_random;

void Item::retire() {
    state=item_state::inactive;
    attachment.retire();
    link.detach();
    auto& available=*free_list;
    available.prepend(&link);
}

std::int32_t Item::spawn_effect() {
    if(type==item_type::life_piece || type==item_type::bomb_piece || type==item_type::spawned_bomb_piece || type==item_type::extend || type==item_type::bomb) {
        auto* effects=context->effect_info();
        auto* file=effects->animation_file(0);
        file->spawn("effect",94,position,0.0f,-1,0);
        if(type==item_type::life_piece || type==item_type::extend) process_sound.request_effect(sound_effect::life_item_appear,0);
        else process_sound.request_effect(sound_effect::bomb_item_appear,0);
    } else if(type==item_type::power || type==item_type::point) {
        auto* effects=context->effect_info();
        auto* file=effects->animation_file(0);
        file->spawn("effect",94,position,0.0f,-1,0);
        if(sound>=0) process_sound.request_effect(sound,0);
    }
    return 0;
}

std::int32_t Item::activate() {
    state=item_state::launched;
    if(type==item_type::random_stone) {
        if(script_random.next()%8<=4) {
            auto* record=player_record(0);
            auto index=script_random.next()%4;
            type=record->starting_configuration(index)/2+9;
        } else {
            type=script_random.next()%4+9;
        }
    }
    switch(type) {
    case item_type::red_stone: {
        auto* file=stone_menu_info()->animation_file();
        file->bind_animation(&animation,37);
        break;
    }
    case item_type::blue_stone: {
        auto* file=stone_menu_info()->animation_file();
        file->bind_animation(&animation,38);
        break;
    }
    case item_type::yellow_stone: {
        auto* file=stone_menu_info()->animation_file();
        file->bind_animation(&animation,39);
        break;
    }
    case item_type::green_stone: {
        auto* file=stone_menu_info()->animation_file();
        file->bind_animation(&animation,40);
        break;
    }
    }
    auto& visible_animation=animation;
    visible_animation.set_position(position);
    secondary_animation.stop();
    return 0;
}
}
