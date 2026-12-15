#include "Vector2.hpp"
#include "Vector3.hpp"
namespace th20 {
void __cdecl normalize_coordinates_438eb0(Vector2* output,const Vector3* input) {
    output->x=input->x/6.4e+02f;
    output->y=input->y/4.8e+02f;
    if(output->x<0.0f) output->x=0.0f;
    if(output->y<0.0f) output->y=0.0f;
}
}
