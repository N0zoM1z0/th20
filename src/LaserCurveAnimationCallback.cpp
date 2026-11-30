#include "LaserCurveInf.hpp"

namespace th20 {

std::int32_t LaserCurveInf::animation_script_callback(Animation* animation,
                                                       std::int32_t script) {
    auto* laser = static_cast<LaserCurveInf*>(animation->user_data);
    script = laser->field_6e8 + 0x20c;
    return script;
}

} // namespace th20
