// Complete 797-byte Card Draw Boss at 0x00487590. This naturally compiled
// source preserves all 30 native E8 and 28 original PE HIGHLOW positions.
// The real Card, Animation, spell records and AsciiInf owners are borrowed.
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
extern const float native_card_x_266_56fe80;
extern const float native_card_x_282_56fe84;
extern const float native_card_x_360_56fe88;
extern const float native_card_y_37_56fe78;
#define CARD_RECORD() reinterpret_cast<NativeSpellRecordArrayView*>(reinterpret_cast<std::uint8_t*>(progress_save_manager_5c6108->primary_profile())+0xB08)->record_486e10(reinterpret_cast<Card*>(this)->spell_index)
#define CARD_CAPTURE() reinterpret_cast<std::int32_t*>(reinterpret_cast<std::uint8_t*>(CARD_RECORD())+0xC0)[which]
#define CARD_ATTEMPT() reinterpret_cast<std::int32_t*>(reinterpret_cast<std::uint8_t*>(CARD_RECORD())+0xC8)[which]

std::int32_t NativeCardDrawView::draw_487590() {
    if ((reinterpret_cast<Card*>(this)->spell_flags.bits&1u)!=0) {
        Animation* animation=reinterpret_cast<Card*>(this)->info_handles[2].resolve();
        if (animation!=nullptr) {
            current_ascii->set_font(2);
            current_ascii->set_layer(2);
            std::uint8_t alpha=reinterpret_cast<AnimationColorChannels*>(
                &reinterpret_cast<NativeParticleAnimationAccess*>(animation)->color_ref_45d0e0())->alpha;
            current_ascii->set_alpha(alpha);
            if ((reinterpret_cast<Card*>(this)->spell_flags.bits>>1)&1u) {
                Vector3 count_position(native_card_x_266_56fe80,native_card_y_37_56fe78,0.0f);
                current_ascii->render_number(count_position,static_cast<std::uint32_t>(reinterpret_cast<Card*>(this)->bonus),8,' ');
            } else {
                Vector3 dollar_position(native_card_x_282_56fe84,native_card_y_37_56fe78,0.0f);
                current_ascii->render_text(dollar_position,"$");
            }
            Vector3 score_position(native_card_x_360_56fe88,native_card_y_37_56fe78,0.0f);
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
