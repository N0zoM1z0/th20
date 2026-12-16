#include "Animation.hpp"
namespace th20 {
void SprtInf::interpolate_secondary_scale(
        std::int32_t frames, std::int32_t curve,
        const Vector2& from, const Vector2& to) {
    Vector2Interpolation* interpolation=
        &this->base.secondary_scale_interpolation;
    interpolation->begin(frames,curve,from,to);
}
void SprtInf::interpolate_scale_range(
        std::int32_t frames, std::int32_t curve,
        const Vector2& from, const Vector2& to) {
    Vector2Interpolation* interpolation=
        &base.scale_interpolation;
    interpolation->begin(frames,curve,from,to);
}
void SprtInf::interpolate_uv_scale(
        std::int32_t frames, std::int32_t curve,
        const Vector2& from, const Vector2& to) {
    Vector2Interpolation* interpolation=
        &this->base.uv_scale_interpolation;
    interpolation->begin(frames,curve,from,to);
}
}
