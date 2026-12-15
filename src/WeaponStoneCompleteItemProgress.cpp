#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "Player.hpp"
#include "AnimationFile.hpp"
#include "SoundInf.hpp"
#include "Weapon.hpp"
#include "Animation.hpp"

namespace th20 {
void __fastcall cancel_animation_handle(const SprtID& handle);

void WeaponStoneInf::complete_item_progress() {
    process_sound.request_effect_at(sound_effect::stone_gauge_complete,player(0)->position_ref().x);
    initialize_progress_effect();
    if (aura!=0)
        cancel_animation_handle(aura);
    aura=animation_file->spawn("aura",0x1d,player(0)->position_ref(),0.0f,-1,nullptr);
    main_stone->start_phase();
    phase=stone_phase::active;
}
}
