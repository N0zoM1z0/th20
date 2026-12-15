#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "ItemRewardHelpers.hpp"
#include "ItemRewardPopupQueue.hpp"
#include "Player.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
namespace th20 {
void __fastcall item_award_life_reward(Item* item) {
    if (player_record(0)->clamped_option_units()>=player_record(0)->clamped_option_cap()) {
        auto amount=player_record(0)->clamped_point_item_value();
        amount-=amount%10;
        if (amount<=0) amount=10;
        item_reward_popup_queue(0)->enqueue(&item->position,amount,0xff40ff40u);
        session.add_score(static_cast<std::uint32_t>(amount));
    }
    auto* record=player_record(0);
    const auto threshold=player_record(0)->clamped_option_cap();
    const std::int32_t threshold_crossed=record->add_power_and_check_level(threshold);
    if (threshold_crossed!=0) {
        player(0)->rebuild_option_animations(-1);
        item_reward_popup_queue(0)->enqueue(&item->position,-1,0xffffff40u);
        process_sound.request_effect_at(sound_effect::power_level_up,item->position.x);
    }
}
void __fastcall item_award_reward_type_1(Item* item) {
    std::int32_t popup_amount;
    const std::int32_t base_amount=player_record(0)->clamped_point_item_value()/2+
        (player_record(0)->clamped_point_value_bonus()*player_record(0)->clamped_point_item_value())/
            player_record(0)->clamped_point_value_bonus_scale();
    const float item_y=item->position.y;
    if (player(0)->collection_line_y_value()>=item_y || item->state==item_state::collecting) {
        popup_amount=base_amount;
        popup_amount-=popup_amount%10;
        if (popup_amount<=0) popup_amount=10;
        item_reward_popup_queue(0)->enqueue(&item->position,popup_amount,0xffffff00u);
    } else {
        popup_amount = (base_amount * 9) / 10 -
            (((base_amount * 9) / 10) * static_cast<std::int32_t>(item_y - player(0)->collection_line_y_value())) / 450;
        popup_amount-=popup_amount%10;
        if (popup_amount<=0) popup_amount=10;
        item_reward_popup_queue(0)->enqueue(&item->position,popup_amount,0xffffffffu);
    }
    player_record(0)->add_score(static_cast<std::uint64_t>(popup_amount));
    player_record(0)->add_point_items_collected(1);
}
void __fastcall item_award_reward_type_0(Item* item) {
    const float player_y=player(0)->position_ref().y;
    std::int32_t amount;
    if (player_record(0)->clamped_option_units()>=player_record(0)->clamped_option_cap()) {
        if (player_y<=player(0)->collection_line_y_value() || item->state==item_state::collecting) {
            amount=player_record(0)->clamped_point_item_value();
            amount-=amount%10;
            if (amount<=0) amount=10;
        } else {
            amount = (player_record(0)->clamped_point_item_value() * 9) / 10 -
                (((player_record(0)->clamped_point_item_value() * 9) / 10) *
                    (static_cast<std::int32_t>(player_y) - static_cast<std::int32_t>(player(0)->collection_line_y_value()))) / 450;
            amount-=amount%10;
            if (amount<=0) amount=10;
        }
        item_reward_popup_queue(0)->enqueue(&item->position,amount,0xffffffffu);
    } else {
        amount=100;
        const auto threshold_crossed = player_record(0)->add_power_and_check_level(1);
        if (threshold_crossed != 0) {
            player(0)->rebuild_option_animations(-1);
            item_reward_popup_queue(0)->enqueue(&item->position,-1,0xffffff40u);
            process_sound.request_effect_at(sound_effect::power_level_up,item->position.x);
        }
    }
    { session.add_score(static_cast<std::uint32_t>(amount)); }
}
void __fastcall item_award_reward_type_2(Item* item) {
    std::int32_t amount;
    if (item->context->player_record()->clamped_option_units()>=item->context->player_record()->clamped_option_cap()) {
        amount=20000;
        session.add_score(static_cast<std::uint32_t>(amount));
        auto* queue=reinterpret_cast<SmallScoreInf*>(
            reinterpret_cast<Player*>(item->context)->animation_file_ref());
        queue->enqueue(&item->position,amount,0xff808080u);
        process_sound.request_effect_at(sound_effect::power_level_up,item->position.x);
    } else {
        amount=100;
        auto* record=item->context->player_record();
        const auto starting=item->context->player_record()->starting_power();
        const std::int32_t threshold_crossed=record->add_power_and_check_level(starting);
        if (threshold_crossed!=0) {
            item->context->player()->rebuild_option_animations(-1);
            process_sound.request_effect_at(sound_effect::power_level_up,item->position.x);
            auto* queue=reinterpret_cast<SmallScoreInf*>(
                reinterpret_cast<Player*>(item->context)->animation_file_ref());
            queue->enqueue(&item->position,-1,0xffffff40u);
        }
    }
    session.add_score(static_cast<std::uint32_t>(amount));
}
}
