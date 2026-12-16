#include "AnimationProtocol.hpp"
#include "Easing.hpp"
#include "ScalarMath.hpp"
namespace th20 {
namespace {
constexpr float pi = 3.1415927410125732f;
constexpr float back_a = 0.25f, back_b = 0.30f, back_c = 0.35f,
                back_d = 0.38f, back_e = 0.40f;
}
// Normalize the shifted square against its values at zero and one. Repeated
// endpoint terms retain float evaluation rather than algebraically cancelling.
#define TH20_NORMALIZED_BACK(t, a) \
    (((t-a)*(t-a)/((1.0f-a)*(1.0f-a)) - \
      a*a/((1.0f-a)*(1.0f-a))) / \
     (1.0f-a*a/((1.0f-a)*(1.0f-a))))
float easing(std::int32_t mode, float elapsed, float duration) {
    if (duration == 0.0f) return 1.0f;
    float t = elapsed / duration;
    switch (mode) {
    case easing_mode::ease_in_quad: return t*t;
    case easing_mode::ease_out_quad: return 1.0f-(1.0f-t)*(1.0f-t);
    case easing_mode::ease_in_cubic: return t*t*t;
    case easing_mode::ease_out_cubic: return 1.0f-(1.0f-t)*(1.0f-t)*(1.0f-t);
    case easing_mode::ease_in_quart: return t*t*t*t;
    case easing_mode::ease_out_quart: return 1.0f-(1.0f-t)*(1.0f-t)*(1.0f-t)*(1.0f-t);
    case easing_mode::ease_in_out_quad:
        t *= 2.0f;
        return t < 1.0f ? t*t/2.0f : (2.0f-(2.0f-t)*(2.0f-t))/2.0f;
    case easing_mode::ease_out_in_quad:
        t *= 2.0f;
        return t < 1.0f ? 0.5f-(1.0f-t)*(1.0f-t)/2.0f
                        : (t-1.0f)*(t-1.0f)/2.0f+0.5f;
    case easing_mode::ease_in_out_cubic:
        t *= 2.0f;
        return t < 1.0f ? t*t*t/2.0f : (2.0f-(2.0f-t)*(2.0f-t)*(2.0f-t))/2.0f;
    case easing_mode::ease_out_in_cubic:
        t *= 2.0f;
        return t < 1.0f ? 0.5f-(1.0f-t)*(1.0f-t)*(1.0f-t)/2.0f
                        : (t-1.0f)*(t-1.0f)*(t-1.0f)/2.0f+0.5f;
    case easing_mode::ease_in_out_quart:
        t *= 2.0f;
        return t < 1.0f ? t*t*t*t/2.0f : (2.0f-(2.0f-t)*(2.0f-t)*(2.0f-t)*(2.0f-t))/2.0f;
    case easing_mode::ease_out_in_quart:
        t *= 2.0f;
        return t < 1.0f ? 0.5f-(1.0f-t)*(1.0f-t)*(1.0f-t)*(1.0f-t)/2.0f
                        : (t-1.0f)*(t-1.0f)*(t-1.0f)*(t-1.0f)/2.0f+0.5f;
    case easing_mode::hold_start: return 0.0f;
    case easing_mode::hold_end: return 1.0f;
    case easing_mode::ease_out_sine: return scalar_math::sine(t*pi/2.0f);
    case easing_mode::ease_in_sine: return 1.0f-scalar_math::sine(t*pi/2.0f+pi/2.0f);
    case easing_mode::ease_out_in_sine:
        t *= 2.0f;
        return t < 1.0f ? scalar_math::sine(t*pi/2.0f)/2.0f
                        : (1.0f-scalar_math::sine(t*pi/2.0f))/2.0f+0.5f;
    case easing_mode::ease_in_out_sine:
        t *= 2.0f;
        return t < 1.0f ? (1.0f-scalar_math::sine(t*pi/2.0f+pi/2.0f))/2.0f
                        : scalar_math::sine((t-1.0f)*pi/2.0f)/2.0f+0.5f;
    case easing_mode::ease_in_back_2_5: t = TH20_NORMALIZED_BACK(t, back_a); return t;
    case easing_mode::ease_in_back_3_0: t = TH20_NORMALIZED_BACK(t, back_b); return t;
    case easing_mode::ease_in_back_3_5: t = TH20_NORMALIZED_BACK(t, back_c); return t;
    case easing_mode::ease_in_back_3_8: t = TH20_NORMALIZED_BACK(t, back_d); return t;
    case easing_mode::ease_in_back_4_0: t = TH20_NORMALIZED_BACK(t, back_e); return t;
    case easing_mode::ease_out_back_2_5: t = 1.0f-t; t = 1.0f-TH20_NORMALIZED_BACK(t, back_a); return t;
    case easing_mode::ease_out_back_3_0: t = 1.0f-t; t = 1.0f-TH20_NORMALIZED_BACK(t, back_b); return t;
    case easing_mode::ease_out_back_3_5: t = 1.0f-t; t = 1.0f-TH20_NORMALIZED_BACK(t, back_c); return t;
    case easing_mode::ease_out_back_3_8: t = 1.0f-t; t = 1.0f-TH20_NORMALIZED_BACK(t, back_d); return t;
    case easing_mode::ease_out_back_4_0: t = 1.0f-t; t = 1.0f-TH20_NORMALIZED_BACK(t, back_e); return t;
    case easing_mode::linear:
    case easing_mode::constant_velocity:
    case easing_mode::hermite:
    case easing_mode::constant_acceleration:
    default: return t;
    }
}
#undef TH20_NORMALIZED_BACK
}
