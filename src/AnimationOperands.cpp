#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "GameRandom.hpp"
#include "Graphics.hpp"
#include "MotionMath.hpp"
namespace th20 {
extern GameRandom progress_random;
std::int32_t* SprtInf::integer_argument(std::int32_t* value, std::uint16_t mask, std::int32_t index) {
    if (!(mask & (1u << index))) return value;
    switch(value[0]) {
    default: break;
    case 10000:return &base.variables.int_var0;
    case 10001:return &base.variables.int_var1;
    case 10002:return &base.variables.int_var2;
    case 10003:return &base.variables.int_var3;
    case 10008:return &base.variables.int_var4;
    case 10009:return &base.variables.int_var5;
    case 10029:return &base.variables.random_int_bound;
    }
    return value;
}
float* SprtInf::float_argument(float* value, std::uint16_t mask, std::int32_t index) {
    if (!(mask & (1u << index))) return value;
    switch(static_cast<std::int32_t>(value[0])) {
    default:break;
    case 10004:return &base.variables.float_var0;
    case 10005:return &base.variables.float_var1;
    case 10006:return &base.variables.float_var2;
    case 10007:return &base.variables.float_var3;
    case 10013:return &base.position.x;
    case 10014:return &base.position.y;
    case 10015:return &base.position.z;
    case 10023:return &base.rotation.x;
    case 10024:return &base.rotation.y;
    case 10025:return &base.rotation.z;
    case 10033:return &base.variables.float_var4;
    case 10034:return &base.variables.float_var5;
    case 10035:return &base.variables.float_var6;
    case 10027:return &base.variables.random_float_scale;
    case 10028:return &base.variables.random_angle_scale;
    }
    return value;
}
std::int32_t SprtInf::integer_value(std::int32_t value) {
    switch(value) {
    default:break;
    case 10000:return base.variables.int_var0;
    case 10001:return base.variables.int_var1;
    case 10002:return base.variables.int_var2;
    case 10003:return base.variables.int_var3;
    case 10004:return static_cast<std::int32_t>(base.variables.float_var0);
    case 10005:return static_cast<std::int32_t>(base.variables.float_var1);
    case 10006:return static_cast<std::int32_t>(base.variables.float_var2);
    case 10007:return static_cast<std::int32_t>(base.variables.float_var3);
    case 10033:return static_cast<std::int32_t>(base.variables.float_var4);
    case 10034:return static_cast<std::int32_t>(base.variables.float_var5);
    case 10035:return static_cast<std::int32_t>(base.variables.float_var6);
    case 10008:return base.variables.int_var4;
    case 10009:return base.variables.int_var5;
    case 10027:return static_cast<std::int32_t>(base.variables.random_float_scale);
    case 10028:return static_cast<std::int32_t>(base.variables.random_angle_scale);
    case 10029:return base.variables.random_int_bound;
    case 10022:return progress_random.bounded(base.variables.random_int_bound);
    }
    return value;
}
float SprtInf::float_value(float value) {
    switch(static_cast<std::int32_t>(value)) {
    default:break;
    case 10000:return static_cast<float>(base.variables.int_var0);
    case 10001:return static_cast<float>(base.variables.int_var1);
    case 10002:return static_cast<float>(base.variables.int_var2);
    case 10003:return static_cast<float>(base.variables.int_var3);
    case 10004:return base.variables.float_var0;
    case 10005:return base.variables.float_var1;
    case 10006:return base.variables.float_var2;
    case 10007:return base.variables.float_var3;
    case 10033:return base.variables.float_var4;
    case 10034:return base.variables.float_var5;
    case 10035:return base.variables.float_var6;
    case 10008:return static_cast<float>(base.variables.int_var4);
    case 10009:return static_cast<float>(base.variables.int_var5);
    case 10011:return progress_random.range(base.variables.random_float_scale);
    case 10012:return progress_random.signed_range(base.variables.random_float_scale);
    case 10010:return progress_random.signed_range(base.variables.random_angle_scale);
    case 10013:return base.position.x;
    case 10014:return base.position.y;
    case 10015:return base.position.z;
    case 10023:return base.rotation.x;
    case 10024:return base.rotation.y;
    case 10025:return base.rotation.z;
    case 10026:return rotation_sum().z;
    case 10016:return process_graphics.viewports[3].position.x+process_graphics.viewports[3].position_offset.x;
    case 10017:return process_graphics.viewports[3].position.y+process_graphics.viewports[3].position_offset.y;
    case 10018:return process_graphics.viewports[3].position.z+process_graphics.viewports[3].position_offset.z;
    case 10019:return process_graphics.viewports[3].view_direction.x;
    case 10020:return process_graphics.viewports[3].view_direction.y;
    case 10021:return process_graphics.viewports[3].view_direction.z;
    case 10027:return base.variables.random_float_scale;
    case 10028:return base.variables.random_angle_scale;
    case 10029:return static_cast<float>(base.variables.random_int_bound);
    case 10022:return static_cast<float>(progress_random.next());
    case 10031:return progress_random.range(base.variables.random_float_scale);
    case 10032:return progress_random.signed_range(base.variables.random_float_scale);
    case 10030:return progress_random.signed_range(base.variables.random_angle_scale);
    }
    return value;
}
FVector& SprtInf::rotation_sum() {
    accumulated_rotation=base.rotation;
    if(root && !((base.flags.state_flags>>12)&1u)) {
        accumulated_rotation+=root->rotation_sum();
        base.rotation.x=normalize_angle(base.rotation.x);
        base.rotation.y=normalize_angle(base.rotation.y);
        base.rotation.z=normalize_angle(base.rotation.z);
    }
    return accumulated_rotation;
}
FVector& SprtInf::transform_direction(FVector& value, std::int32_t rotate, std::int32_t scale) {
    if(root && !((base.flags.state_flags>>12)&1u)) {
        SprtInf* parent=root;
        parent->transform_direction(value,(base.flags.state_flags>>5)&1u,(base.flags.state_flags>>22)&1u);
    }
    if(rotate) rotate_xy(value,value,rotation_z_value());
    if(scale) {value.x*=scale_x_value();value.y*=scale_y_value();}
    return value;
}
AnmInstruction* SprtGroupInf::script(std::int32_t index) { return scripts[index]; }
} // namespace th20
