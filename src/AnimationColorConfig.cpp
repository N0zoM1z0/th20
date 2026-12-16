#include "AnimationProtocol.hpp"
#include "Animation.hpp"
#include "Color3.hpp"
#include "IntegerTriple.hpp"
namespace th20 {
void SprtInf::interpolate_secondary_alpha(
        std::int32_t frames,std::int32_t curve,std::uint8_t start,std::uint8_t end) {
    const std::int32_t from=start;
    const std::int32_t to=end;
    IntegerInterpolation* const interpolation=
        &this->base.secondary_alpha_interpolation;
    interpolation->begin(frames,curve,from,to);
    if (!this->base.flags.script_bits.color_mode)
        this->base.flags.script_bits.color_mode=anm_color_mode::secondary;
}
void SprtInf::interpolate_rgb(
        std::int32_t frames,std::int32_t curve,const Color3& start,const Color3& end) {
    const IntegerTriple from(start);
    const IntegerTriple to(end);
    IntegerTripleInterpolation* const interpolation=
        &this->base.secondary_color_interpolation;
    interpolation->begin(frames,curve,from,to);
    if (!this->base.flags.script_bits.color_mode)
        this->base.flags.script_bits.color_mode=anm_color_mode::secondary;
}
}
