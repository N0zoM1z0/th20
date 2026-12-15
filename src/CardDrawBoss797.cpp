// Complete 797-byte CardInf Draw Boss at 0x00487590. This naturally compiled
// source preserves all 30 native E8 and 28 original PE HIGHLOW positions.
// The real CardInf, SprtInf, spell records and AsciiInf owners are borrowed.
// Original native source exactness is established by the independent strict
// verifier, not inferred from source presence or a call count.
#include "Card.hpp"
#include "Animation.hpp"
#include "Session.hpp"
#include "TextLine.hpp"
#include "NativeCardFinishViews.hpp"
#include "ProgressSaveManager.hpp"
#include "NativeParticleAnimationAccess.hpp"
#include "NativeCardTickViews.hpp"
#include <cstdint>
#include <string_view>
namespace th20 {
#define CARD_RECORD() (progress_save_manager_5c6108->primary_profile()->spells[reinterpret_cast<CardInf*>(this)->spell_index])
#define CARD_CAPTURE() CARD_RECORD().captures[which]
#define CARD_ATTEMPT() CARD_RECORD().attempts[which]

std::int32_t NativeCardDrawView::draw_487590() {
    if ((reinterpret_cast<CardInf*>(this)->spell_flags.bits&1u)!=0) {
        SprtInf* animation=reinterpret_cast<CardInf*>(this)->info_handles[2].resolve();
        if (animation!=nullptr) {
            current_ascii->set_font(2);
            current_ascii->set_layer(2);
            std::uint8_t alpha=reinterpret_cast<AnimationColorChannels*>(
                &reinterpret_cast<NativeParticleAnimationAccess*>(animation)->color_ref_45d0e0())->alpha;
            current_ascii->set_alpha(alpha);
            if ((reinterpret_cast<CardInf*>(this)->spell_flags.bits>>1)&1u) {
                FVector count_position(266.0f,37.0f,0.0f);
                current_ascii->render_number(count_position,static_cast<std::uint32_t>(reinterpret_cast<CardInf*>(this)->bonus),8,' ');
            } else {
                FVector dollar_position(282.0f,37.0f,0.0f);
                current_ascii->render_text(dollar_position,"$");
            }
            FVector score_position(3.6e+02f,37.0f,0.0f);
            std::int32_t which=session.field_70_is_two()?1:0;
            if (CARD_CAPTURE()>=100) {
                current_ascii->render_text(score_position,"MASTER");
            } else if (CARD_ATTEMPT()>=100) {
                current_ascii->render_format(score_position,"%.2d/99+",CARD_CAPTURE());
            } else {
                current_ascii->render_format(score_position,"%.2d/%.2d",CARD_CAPTURE(),CARD_ATTEMPT());
            }
            current_ascii->set_font(0);
            current_ascii->set_layer(0);
            current_ascii->set_alpha(0xFF);
        }
    }
    return 1;
}
#undef CARD_RECORD
#undef CARD_CAPTURE
#undef CARD_ATTEMPT
}
