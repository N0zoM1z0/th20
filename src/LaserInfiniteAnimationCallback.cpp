#include "Animation.hpp"
#include "BulletStyle.hpp"
#include "LaserParameters.hpp"

namespace th20 {

std::int32_t laser_infinite_animation_script_callback(SprtInf* animation,
                                                       std::int32_t parameter) {
    auto* laser=static_cast<LaserDataInf*>(animation->user_data);
    if (static_cast<std::int32_t>(
            bullet_styles[laser->bullet_type].colors[0].words[BulletColorStyle::first_remap_index])>=0) {
        return static_cast<std::int32_t>(
            bullet_styles[laser->bullet_type].colors[laser->color_index].words[parameter]);
    } else {
        return parameter;
    }
}

} // namespace th20
