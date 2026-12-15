#include "EclProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PlayerRecord.hpp"
#include "HudGauge.hpp"
#include "CardFinish.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include <cstdint>
namespace th20 {
extern const std::int32_t life_piece_thresholds[31];
extern const std::int32_t extra_life_piece_thresholds[10];

void PlayerRecord::add_bombs(std::int32_t amount) {
    bombs+=amount;
    if (bombs>=clamped_max_bombs())
        bomb_pieces=0;
    if (bombs>clamped_max_bombs())
        bombs=clamped_max_bombs();
    else
        process_sound.request_effect(sound_effect::card_get,0);
    if (current_front!=nullptr)
        current_front->update_bomb_icons(
            clamped_bombs(),clamped_bomb_pieces(),clamped_max_bombs());
}

void PlayerRecord::add_bomb_pieces(std::int32_t amount) {
    if (bombs>=clamped_max_bombs()) {
        bomb_pieces=0;
    } else {
        bomb_pieces+=amount;
        if (bomb_pieces>=3) {
            bomb_pieces=0;
            add_bombs(1);
        }
        if (current_front!=nullptr)
            current_front->update_bomb_icons(
                clamped_bombs(),clamped_bomb_pieces(),clamped_max_bombs());
    }
}

std::int32_t PlayerRecord::add_lives(std::int32_t amount) {
    if (lives>=clamped_max_lives())
        life_pieces=0;
    lives+=amount;
    if (lives>clamped_max_lives()) {
        lives=clamped_max_lives();
        life_pieces=0;
    }
    if (current_front!=nullptr)
        current_front->update_life_icons(
            clamped_lives(),clamped_life_pieces(),clamped_max_lives());
    return 1;
}

void PlayerRecord::add_life_pieces(std::int32_t amount) {
    if (lives>=clamped_max_lives()) {
        life_pieces=0;
        return;
    }
    life_pieces+=amount;
    std::int32_t threshold;
    if (session.mode()==difficulty::extra)
        threshold=extra_life_piece_thresholds[extend_count];
    else
        threshold=life_piece_thresholds[extend_count];
    std::int32_t loop_threshold=threshold;
    while (static_cast<volatile std::int32_t&>(life_pieces)>=loop_threshold) {
        life_pieces-=loop_threshold;
        award_extend();
    }
    if (current_front!=nullptr) {
        std::int32_t progress_max=clamped_max_lives();
        std::int32_t progress_accumulator=clamped_life_pieces();
        std::int32_t progress_count=clamped_lives();
        current_front->update_life_icons(
            progress_count,progress_accumulator,progress_max);
    }
}

void PlayerRecord::award_extend() {
    if (add_lives(1)!=0) {
        process_sound.request_effect(sound_effect::extend,0);
        if (current_front!=nullptr)
            current_front->report_spell_result(4,0);
    }
    ++extend_count;
}

extern const std::int32_t life_piece_thresholds[31] = {
    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,3,3,3,99999999
};
extern const std::int32_t extra_life_piece_thresholds[10] = {
    3,3,3,3,3,3,3,3,3,99999999
};
}
