// SprtGroupInf spawn wrapper that returns the SprtID by value; special == 1
// selects spawn flag 16.
#include "AnmGroupHeader.hpp"
#include <cstdint>
namespace th20 {
SprtID SprtGroupInf::spawn_with_renderer_choice(
    const char* expected_stem,std::int32_t script,const FVector* position,
    float rotation,std::int32_t special) {
    std::int32_t flag;
    if (special == 1) flag=16;
    else flag=0;
    return SprtGroupInf::spawn(expected_stem,script,position,rotation,-1,flag,nullptr);
}
}
