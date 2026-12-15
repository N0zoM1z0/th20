// Ribbon segment constructor (0x0045D610). The 60 Vector2 positions and 60
// color cells are default-constructed before the 60 float radii are zeroed.
// Only radius is value-initialized; the constructor uses no EH.
#include "RibbonPolygonGroup.hpp"
namespace th20 {
RibbonSegment::RibbonSegment() noexcept : radii{} {}
}
