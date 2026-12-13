#include "EffectShortLine3.hpp"
#include "Animation.hpp"
#include "Angle.hpp"

namespace th20 {
void polar2(Vector2& destination, float direction, float length);
void __fastcall set_animation_flag_byte_01_zero(Animation* animation);

void ShortLine3Segment::initialize(float direction, float step, float length, PackedColor color) {
    const float decay = length / 30.0f;
    std::int32_t index = 0;
    std::int32_t alpha = 0;
    for (auto& entry : colors) {
        entry.value = color.get();
        if (index < 8) {
            colors[index].channels.alpha = static_cast<std::uint8_t>(alpha);
            alpha += 32;
        } else if (index >= 14) {
            alpha -= 8;
            colors[index].channels.alpha = static_cast<std::uint8_t>(alpha);
        }
        ++index;
    }
    for (auto& point : points) {
        polar2(point, direction, length);
        direction += step;
        length -= decay;
    }
}

std::int32_t EffectShortLineEffect3Inf::configure(const EffectParameters& parameters, std::int32_t) {
    { timer = 1; }
    for (Angle direction(parameters.scalar_18), step(parameters.scalar_1c); auto& segment : segments) {
        { segment.initialize(direction, step, parameters.scalar_24, parameters.color); }
        direction += (3.14159265358979323846f * 2.0f) / static_cast<float>(segments.size());
        step *= -1.0f;
    }
    animation->set_position(parameters.vector_00);
    animation->set_layer(5);
    set_animation_flag_byte_01_zero(animation);
    return 0;
}

} // namespace th20
