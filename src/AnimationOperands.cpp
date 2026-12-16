#include "AnimationProtocol.hpp"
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
    case anm_variable::int_var0:return &base.variables.int_var0;
    case anm_variable::int_var1:return &base.variables.int_var1;
    case anm_variable::int_var2:return &base.variables.int_var2;
    case anm_variable::int_var3:return &base.variables.int_var3;
    case anm_variable::int_var4:return &base.variables.int_var4;
    case anm_variable::int_var5:return &base.variables.int_var5;
    case anm_variable::random_int_bound:return &base.variables.random_int_bound;
    }
    return value;
}
float* SprtInf::float_argument(float* value, std::uint16_t mask, std::int32_t index) {
    if (!(mask & (1u << index))) return value;
    switch(static_cast<std::int32_t>(value[0])) {
    default:break;
    case anm_variable::float_var0:return &base.variables.float_var0;
    case anm_variable::float_var1:return &base.variables.float_var1;
    case anm_variable::float_var2:return &base.variables.float_var2;
    case anm_variable::float_var3:return &base.variables.float_var3;
    case anm_variable::position_x:return &base.position.x;
    case anm_variable::position_y:return &base.position.y;
    case anm_variable::position_z:return &base.position.z;
    case anm_variable::rotation_x:return &base.rotation.x;
    case anm_variable::rotation_y:return &base.rotation.y;
    case anm_variable::rotation_z:return &base.rotation.z;
    case anm_variable::float_var4:return &base.variables.float_var4;
    case anm_variable::float_var5:return &base.variables.float_var5;
    case anm_variable::float_var6:return &base.variables.float_var6;
    case anm_variable::random_float_scale:return &base.variables.random_float_scale;
    case anm_variable::random_angle_scale:return &base.variables.random_angle_scale;
    }
    return value;
}
std::int32_t SprtInf::integer_value(std::int32_t value) {
    switch(value) {
    default:break;
    case anm_variable::int_var0:return base.variables.int_var0;
    case anm_variable::int_var1:return base.variables.int_var1;
    case anm_variable::int_var2:return base.variables.int_var2;
    case anm_variable::int_var3:return base.variables.int_var3;
    case anm_variable::float_var0:return static_cast<std::int32_t>(base.variables.float_var0);
    case anm_variable::float_var1:return static_cast<std::int32_t>(base.variables.float_var1);
    case anm_variable::float_var2:return static_cast<std::int32_t>(base.variables.float_var2);
    case anm_variable::float_var3:return static_cast<std::int32_t>(base.variables.float_var3);
    case anm_variable::float_var4:return static_cast<std::int32_t>(base.variables.float_var4);
    case anm_variable::float_var5:return static_cast<std::int32_t>(base.variables.float_var5);
    case anm_variable::float_var6:return static_cast<std::int32_t>(base.variables.float_var6);
    case anm_variable::int_var4:return base.variables.int_var4;
    case anm_variable::int_var5:return base.variables.int_var5;
    case anm_variable::random_float_scale:return static_cast<std::int32_t>(base.variables.random_float_scale);
    case anm_variable::random_angle_scale:return static_cast<std::int32_t>(base.variables.random_angle_scale);
    case anm_variable::random_int_bound:return base.variables.random_int_bound;
    case anm_variable::random_int:return progress_random.bounded(base.variables.random_int_bound);
    }
    return value;
}
float SprtInf::float_value(float value) {
    switch(static_cast<std::int32_t>(value)) {
    default:break;
    case anm_variable::int_var0:return static_cast<float>(base.variables.int_var0);
    case anm_variable::int_var1:return static_cast<float>(base.variables.int_var1);
    case anm_variable::int_var2:return static_cast<float>(base.variables.int_var2);
    case anm_variable::int_var3:return static_cast<float>(base.variables.int_var3);
    case anm_variable::float_var0:return base.variables.float_var0;
    case anm_variable::float_var1:return base.variables.float_var1;
    case anm_variable::float_var2:return base.variables.float_var2;
    case anm_variable::float_var3:return base.variables.float_var3;
    case anm_variable::float_var4:return base.variables.float_var4;
    case anm_variable::float_var5:return base.variables.float_var5;
    case anm_variable::float_var6:return base.variables.float_var6;
    case anm_variable::int_var4:return static_cast<float>(base.variables.int_var4);
    case anm_variable::int_var5:return static_cast<float>(base.variables.int_var5);
    case anm_variable::random_float:return progress_random.range(base.variables.random_float_scale);
    case anm_variable::random_float_signed:return progress_random.signed_range(base.variables.random_float_scale);
    case anm_variable::random_angle:return progress_random.signed_range(base.variables.random_angle_scale);
    case anm_variable::position_x:return base.position.x;
    case anm_variable::position_y:return base.position.y;
    case anm_variable::position_z:return base.position.z;
    case anm_variable::rotation_x:return base.rotation.x;
    case anm_variable::rotation_y:return base.rotation.y;
    case anm_variable::rotation_z:return base.rotation.z;
    case anm_variable::total_rotation_z:return rotation_sum().z;
    case anm_variable::camera_x:return process_graphics.viewports[3].position.x+process_graphics.viewports[3].position_offset.x;
    case anm_variable::camera_y:return process_graphics.viewports[3].position.y+process_graphics.viewports[3].position_offset.y;
    case anm_variable::camera_z:return process_graphics.viewports[3].position.z+process_graphics.viewports[3].position_offset.z;
    case anm_variable::camera_direction_x:return process_graphics.viewports[3].view_direction.x;
    case anm_variable::camera_direction_y:return process_graphics.viewports[3].view_direction.y;
    case anm_variable::camera_direction_z:return process_graphics.viewports[3].view_direction.z;
    case anm_variable::random_float_scale:return base.variables.random_float_scale;
    case anm_variable::random_angle_scale:return base.variables.random_angle_scale;
    case anm_variable::random_int_bound:return static_cast<float>(base.variables.random_int_bound);
    case anm_variable::random_int:return static_cast<float>(progress_random.next());
    case anm_variable::random_float_alt:return progress_random.range(base.variables.random_float_scale);
    case anm_variable::random_float_signed_alt:return progress_random.signed_range(base.variables.random_float_scale);
    case anm_variable::random_angle_alt:return progress_random.signed_range(base.variables.random_angle_scale);
    }
    return value;
}
FVector& SprtInf::rotation_sum() {
    accumulated_rotation=base.rotation;
    if(root && !((base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1u)) {
        accumulated_rotation+=root->rotation_sum();
        base.rotation.x=normalize_angle(base.rotation.x);
        base.rotation.y=normalize_angle(base.rotation.y);
        base.rotation.z=normalize_angle(base.rotation.z);
    }
    return accumulated_rotation;
}
FVector& SprtInf::transform_direction(FVector& value, std::int32_t rotate, std::int32_t scale) {
    if(root && !((base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1u)) {
        SprtInf* parent=root;
        parent->transform_direction(value,(base.flags.state_flags>>anm_state_flag::inherit_root_rotation_bit)&1u,(base.flags.state_flags>>anm_state_flag::inherit_root_scale_bit)&1u);
    }
    if(rotate) rotate_xy(value,value,rotation_z_value());
    if(scale) {value.x*=scale_x_value();value.y*=scale_y_value();}
    return value;
}
AnmInstruction* SprtGroupInf::script(std::int32_t index) { return scripts[index]; }
} // namespace th20
