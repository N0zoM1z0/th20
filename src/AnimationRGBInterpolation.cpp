#include "Animation.hpp"
#include "Color3.hpp"
#include "IntegerTriple.hpp"
namespace th20 {
void SprtInf::interpolate_primary_rgb(
        std::int32_t frames,std::int32_t curve,
        const Color3& start,const Color3& end) {
    const IntegerTriple from(start);
    const IntegerTriple to(end);
    IntegerTripleInterpolation* const interpolation=
        &this->base.color_interpolation;
    interpolation->begin(frames,curve,from,to);
}
}
