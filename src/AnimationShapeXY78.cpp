// Rotate (x, y) by the given sine/cosine and translate by (tx, ty).
// 0x00445AD0; used by the anchored shape renderers.
#include "Vector3.hpp"
namespace th20 {
void __cdecl animation_shape_xy(FVector& output, float x, float y,
                                float sine, float cosine, float tx, float ty) {
    output.x = x*cosine-y*sine+tx;
    output.y = x*sine+y*cosine+ty;
}
}
