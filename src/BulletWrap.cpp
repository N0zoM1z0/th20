// Whole original 781-byte Bullet screen-wrap boss. Four direction-specific
// mirrors use the real SprtDataInf extents and converge at one native shared
// hit-processing branch. Keep compiler-observed short-circuit/goto structure.
#include "FloatConstants.hpp"
#include "Bullet.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "BulletWrapBounds.hpp"
#include "SoundInf.hpp"
namespace th20 {
std::int32_t Bullet::wrap_screen() {
    std::int32_t hit=0;
    const float height=animation->sprite_data()->height;
    const float width=animation->sprite_data()->width;
    if (bullet_wrap_outside(position,width,height)) {
        if ((commands.at(6).counter_or_edges & 1) && static_cast<double>(position.y)<0.0) {
            float extent=constants::four_hundred_forty_eight + animation->sprite_data()->height;
            float old=position.y;
            position.y=old+extent;
            hit=1;
            goto wrapped;
}
        if ((commands.at(6).counter_or_edges & 2) && position.y>constants::four_hundred_forty_eight) {
            float extent=constants::four_hundred_forty_eight+animation->sprite_data()->height;
            float old=position.y;
            position.y=old-extent;
            hit=1;
            goto wrapped;
}
        if ((commands.at(6).counter_or_edges & 4) && position.x<constants::negative_three_hundred_eighty_four/constants::two) {
            float extent=constants::three_hundred_eighty_four+animation->sprite_data()->width;
            float old=position.x;
            position.x=old+extent;
            hit=1;
            goto wrapped;
}
        if ((commands.at(6).counter_or_edges & 8) && position.x>constants::three_hundred_eighty_four/constants::two) {
            float extent=constants::three_hundred_eighty_four+animation->sprite_data()->width;
            float old=position.x;
            position.x=old-extent;
            hit=1;
            goto wrapped;
        }
        if(hit) {
wrapped:
            ++commands.at(6).duration_or_count;
            if (sound_effect_index>=0) process_sound.request_effect(sound_effect_index,0);
            if (static_cast<std::int32_t>(commands.at(6).duration_or_count)>=static_cast<std::int32_t>(commands.at(6).limit_or_mode)) {
                command_flags.words.low &= ~0x1000u;
                return 1;
            }
        }
    }
    return 0;
}
}
