// Outlined rectangle: a half-alpha rectangle one pixel larger, then the
// rectangle itself on top.
#include "SprtCtrlInf.hpp"
#include <cstdint>

namespace th20 {

std::int32_t SprtCtrlInf::draw_outlined_rect(
    float x, float y, float width, float height, float angle,
    std::uint32_t color_first, std::uint32_t color_second,
    std::int32_t horizontal_anchor, std::int32_t vertical_anchor) {
    const std::uint32_t outline_first=(color_first & 0x00FFFFFFu)
        | (((color_first >> 24) >> 1) << 24);
    const std::uint32_t outline_second=(color_second & 0x00FFFFFFu)
        | (((color_second >> 24) >> 1) << 24);
    draw_rect(x,y,width+1.0f,height+1.0f,angle,
                     outline_first,outline_second,horizontal_anchor,vertical_anchor);
    draw_rect(x,y,width,height,angle,
                     color_first,color_second,horizontal_anchor,vertical_anchor);
    return 0;
}
}
