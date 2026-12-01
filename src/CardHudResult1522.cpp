// Whole original 1,522-byte Card result HUD Boss with its genuine 7-entry
// switch-pointer table. Each live Front/AnimationFile owner is re-read at
// its real callsite, preserving native observer lifetimes and 51 real E8s.
// The two score thresholds are >= 1,000,000 and >= 1,000: correct inclusive
// comparisons are necessary even when alternate inequalities are equivalent.
#include "NativeCardFinishViews.hpp"
#include "HudGauge.hpp"
#include "AnimationFile.hpp"
#include "TextLine.hpp"
#include "AnimationHandle.hpp"
#include <array>
#include <cstdint>
namespace th20 {
// Narrow non-owning receiver for script/digit display; the original full
// resource owner and original method spellings are not inferred here.
struct NativeCardGlyphView {
    void set_digit_44bd70(std::int32_t script);
    void hide_leading_450120();
    void show_digit_44fa30();
};
void FrontInf::report_spell_result_4b90e0(std::int32_t mode,
                                                    std::int32_t score) {
    // Retain original case sharing and source-order evaluations of the
    // handle arrays instead of caching their bases.
    switch(mode) {
    case 0: {
        handles_bc[0].retire();
        handles_bc[0] = front_file->spawn("front",0x31,-1,nullptr);
        std::int32_t remaining=score;
        std::int32_t divisor=10000000;
        std::int32_t visible=0;
        for (std::int32_t i=0;i<8;++i) {
            handles_94[i].retire();
            handles_94[i]=current_ascii->current_animation_file()->spawn(nullptr,i+4,-1,nullptr);
            if(remaining/divisor!=0) visible=1;
            reinterpret_cast<NativeCardGlyphView*>(&handles_94[i])->set_digit_44bd70(remaining/divisor+0xEF);
            if (!visible) {
                reinterpret_cast<NativeCardGlyphView*>(&handles_94[i])->hide_leading_450120();
            } else {
                reinterpret_cast<NativeCardGlyphView*>(&handles_94[i])->show_digit_44fa30();
            }
            remaining%=divisor;
            divisor/=10;
        }
        handles_94[8].retire();
        if(score>=1000000) {
            handles_94[8]=current_ascii->current_animation_file()->spawn(nullptr,0xC,-1,nullptr);
            reinterpret_cast<NativeCardGlyphView*>(&handles_94[8])->set_digit_44bd70(0xFD);
        }
        handles_94[9].retire();
        if(score>=1000) {
            handles_94[9]=current_ascii->current_animation_file()->spawn(nullptr,0xD,-1,nullptr);
            reinterpret_cast<NativeCardGlyphView*>(&handles_94[9])->set_digit_44bd70(0xFD);
        }
        field_138=1;
        handle_114=
            front_file->spawn("front",0x54,-1,nullptr);
        break;
    }
    case 1:
        handles_bc[0].retire();
        handles_bc[0]=front_file->spawn("front",0x32,-1,nullptr);
        field_138=1;
        handle_114=
            front_file->spawn("front",0x54,-1,nullptr);
        break;
    case 2:
        handles_bc[1].retire();
        handles_bc[1]=front_file->spawn("front",0x33,-1,nullptr);
        break;
    case 3:
        handles_bc[1].retire();
        handles_bc[1]=front_file->spawn("front",0x34,-1,nullptr);
        break;
    case 4:
        handles_bc[1].retire();
        handles_bc[1]=front_file->spawn("front",0x35,-1,nullptr);
        break;
    case 6:
        handles_bc[0].retire();
        handles_bc[0]=front_file->spawn("front",0x36,-1,nullptr);
        break;
    default:
        break;
    }
}
}
