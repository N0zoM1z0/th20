// Complete original 520B/149-i386 64-point trail ribbon SprtFuncBaseInf
// update Boss. Real Timer<64 gate, alpha fade of previous colors, RNG
// radial point generation, cumulative Vector2 position and bounded angle.
// Lexical if/else state paths naturally emit the original final branches.
#include "NativeRibbonTrailGroup.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include "Vector3.hpp"
#include "Cursor.hpp"
#include "Angle.hpp"
#include <cstdint>
namespace th20 {
void polar2(Vector2& destination, float direction, float length);
extern GameRandom progress_random;
std::int32_t EffectLineEffectInf::update() {
    if (age.less_than(64)) {
        if (age.changed()) {
            std::int32_t count = static_cast<std::int32_t>(age);
            for (std::int32_t index=0;index<count;++index) {
                if (colors[index].channels.alpha >= 16) {
                    std::uint8_t* const alpha = &colors[index].channels.alpha;
                    *alpha-=16;
                } else {
                    colors[index].channels.alpha=0;
                }
            }
            float radius = progress_random.unit()*5.0f + 4.0f;
            float heading=direction;
            Vector2* const point = &points[count];
            polar2(*point, heading, radius);
            if (count>0) {
                (void)(points[count] += points[count-1]);
            }
            direction=add_angles(direction,progress_random.radians()/5.0f);
        }
    } else {
        return 1;
    }
    age++;
    return 0;
}
}
