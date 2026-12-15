#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "RenderMesh.hpp"
namespace th20 {
template RenderMeshInf* DiagnosticAllocator::allocate_object<RenderMeshInf,int,int,int,int>(const char*,int,int,int,int);
void* SprtInf::allocate_geometry(std::int32_t bytes) {
    geometry_bytes=bytes;
    geometry=process_allocator->allocate_bytes(bytes,"D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sprtlib.h:911 void");
    return geometry;
}
AnmVariables& SprtInf::variables() {return base.variables;}
AnimationHandle SprtGroupInf::spawn(const char* expected,std::int32_t script,
                                    std::int32_t layer,SprtInf** output) {
    return spawn(expected,script,nullptr,0.0f,layer,0,output);
}
AnimationHandle SprtGroupInf::spawn(const char* expected,std::int32_t script,
                                    const FVector& position,float rotation,
                                    std::int32_t layer,SprtInf** output) {
    return spawn(expected,script,&position,rotation,layer,0,output);
}
AnimationHandle SprtGroupInf::spawn_flag4(const char* expected, std::int32_t script,
                                     SprtInf** output) {
    return spawn(expected,script,nullptr,0.0f,-1,4,output);
}
AnimationHandle SprtGroupInf::spawn_flag2(const char* expected,std::int32_t script,
                                    std::int32_t layer,SprtInf** output) {
    return spawn(expected,script,nullptr,0.0f,layer,2,output);
}
AnimationHandle SprtGroupInf::spawn_flag8(const char* expected,std::int32_t script,
                                    const FVector& position,float rotation,
                                    std::int32_t layer,SprtInf** output) {
    return spawn(expected,script,&position,rotation,layer,8,output);
}
} // namespace th20
