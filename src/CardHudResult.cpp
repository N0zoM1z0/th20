// HUD spell result display: bonus digits and result banners per mode.
// The score thresholds are >= 1,000,000 and >= 1,000.
#include "MenuProtocol.hpp"
#include "CardFinish.hpp"
#include "HudGauge.hpp"
#include "AnimationFile.hpp"
#include "TextLine.hpp"
#include "AnimationHandle.hpp"
#include <array>
#include <cstdint>
namespace th20 {

void FrontInf::report_spell_result(std::int32_t mode,
                                                    std::int32_t score) {
    // The handle arrays are indexed afresh at each use.
    switch(mode) {
    case result_banner::spell_bonus: {
        result_banner_handles[0].retire();
        result_banner_handles[0] = front_file->spawn("front",0x31,-1,nullptr);
        std::int32_t remaining=score;
        std::int32_t divisor=10000000;
        std::int32_t visible=0;
        for (std::int32_t i=0;i<8;++i) {
            bonus_digit_handles[i].retire();
            bonus_digit_handles[i]=current_ascii->current_animation_file()->spawn(nullptr,i+4,-1,nullptr);
            if(remaining/divisor!=0) visible=1;
            bonus_digit_handles[i].apply_previous_file_sprite(remaining/divisor+0xEF);
            if (!visible) {
                bonus_digit_handles[i].disable_drawing_recursively();
            } else {
                bonus_digit_handles[i].enable_drawing_recursively();
            }
            remaining%=divisor;
            divisor/=10;
        }
        bonus_digit_handles[8].retire();
        if(score>=1000000) {
            bonus_digit_handles[8]=current_ascii->current_animation_file()->spawn(nullptr,0xC,-1,nullptr);
            bonus_digit_handles[8].apply_previous_file_sprite(0xFD);
        }
        bonus_digit_handles[9].retire();
        if(score>=1000) {
            bonus_digit_handles[9]=current_ascii->current_animation_file()->spawn(nullptr,0xD,-1,nullptr);
            bonus_digit_handles[9].apply_previous_file_sprite(0xFD);
        }
        spell_time_visible=1;
        spell_time_handle=
            front_file->spawn("front",0x54,-1,nullptr);
        break;
    }
    case result_banner::spell_bonus_failed:
        result_banner_handles[0].retire();
        result_banner_handles[0]=front_file->spawn("front",0x32,-1,nullptr);
        spell_time_visible=1;
        spell_time_handle=
            front_file->spawn("front",0x54,-1,nullptr);
        break;
    case result_banner::full_power:
        result_banner_handles[1].retire();
        result_banner_handles[1]=front_file->spawn("front",0x33,-1,nullptr);
        break;
    case result_banner::high_score:
        result_banner_handles[1].retire();
        result_banner_handles[1]=front_file->spawn("front",0x34,-1,nullptr);
        break;
    case result_banner::extend:
        result_banner_handles[1].retire();
        result_banner_handles[1]=front_file->spawn("front",0x35,-1,nullptr);
        break;
    case result_banner::spell_banner_other:
        result_banner_handles[0].retire();
        result_banner_handles[0]=front_file->spawn("front",0x36,-1,nullptr);
        break;
    default:
        break;
    }
}
}
