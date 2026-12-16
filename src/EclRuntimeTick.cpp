#include "EclProtocol.hpp"
#include "EclRuntime.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"

namespace th20 {
#define ECL_INTEGER_ARGUMENT(ins, index) (reinterpret_cast<std::int32_t*>((ins)+1)[index])
// Each stack expression owns its tagged operands and bypasses instruction-level
// dropping; arithmetic explicitly clears the shared instruction's drop count.
#define ECL_ARITHMETIC(type, tag, operation) { \
    type b,a; stack.pop(4,&b,tag); stack.pop(4,&a,tag); \
    a operation b; stack.push(4,&a,tag); ins->stack_drop=0; goto advance; \
}
#define ECL_COMPARISON(type, tag, operation) { \
    type b,a; stack.pop(4,&b,tag); stack.pop(4,&a,tag); \
    std::int32_t result=a operation b ? 1 : 0;stack.push(4,&result,'i');goto advance; \
}
#define ECL_LOGICAL(operation) { \
    std::int32_t b,a;stack.pop(4,&b,'i');stack.pop(4,&a,'i'); \
    std::int32_t result=a operation b;stack.push(4,&result,'i');goto advance; \
}
#define ECL_LOGICAL_NOT(type, tag) { \
    type a;stack.pop(4,&a,tag);std::int32_t result=a==0?1:0;stack.push(4,&result,'i');goto advance; \
}
#define ECL_UNARY(type, tag, operation) { \
    type value;stack.pop(4,&value,tag);value=operation value; \
    stack.push(4,&value,tag);goto advance; \
}
#define ECL_POST_DECREMENT() { \
    std::int32_t value=integer_argument(0);*integer_destination(0)=value-1; \
    stack.push(4,&value,'i');goto advance; \
}
int EclRuntime::tick(float delta) {
    if(position.offset==-1) return -1;
    if(position.subroutine==-1) return -1;
    EclInstruction* ins=current();
check_time:
    while(ins->time<=time) {
        if(!(ins->rank & rank)) goto advance;
        {
            switch(ins->opcode) {
            case ecl_opcode::no_op: break;
            case ecl_opcode::end_script: goto ended;
            case ecl_opcode::return_from_subroutine: {
                stack.leave_frame();
                if(!stack.pointer_value()) goto ended;
                {
                    stack.pop(4,&position.subroutine,0);
                    stack.pop(4,&position.offset,0);
                    stack.pop(4,&time,0);
                }
                {
                    std::int32_t pointer;
                    stack.pop(4,&pointer,0);
                    stack.set_pointer(pointer);
                }
                ins=current();
                if(position.offset<0) goto ended;
                break;
            }
            case ecl_opcode::call_async: manager->spawn(-1,0); goto advance;
            case ecl_opcode::kill_all_async: manager->invalidate_async(); goto advance;
            case ecl_opcode::call_async_with_id:
                manager->spawn(consuming_integer_value(1,ECL_INTEGER_ARGUMENT(ins,(ECL_INTEGER_ARGUMENT(ins,0)+4u)/4)),1);
                goto advance;
            case ecl_opcode::kill_async: {
                auto* link=manager->find_runtime(integer_argument(0));
                if(link) link->node_value()->position.offset=-1;
                break;
            }
            case ecl_opcode::pause_async: {
                auto* link=manager->find_runtime(integer_argument(0));
                if(link) link->node_value()->flags.bits |= ecl_runtime_flag::paused;
                break;
            }
            case ecl_opcode::resume_async: {
                auto* link=manager->find_runtime(integer_argument(0));
                if(link) link->node_value()->flags.bits &= ~ecl_runtime_flag::paused;
                break;
            }
            case ecl_opcode::set_async_signal: {
                auto* link=manager->find_runtime(integer_argument(0));
                if(link) link->node_value()->signal=integer_argument(1);
                break;
            }
            case ecl_opcode::call_subroutine:
                ins->stack_drop=0;
                if(call_into(this,0,0)) goto ended;
                ins=current();
                goto check_time;
            case ecl_opcode::debug_no_op: break;
            case ecl_opcode::jump_if_nonzero: {
                std::int32_t value;
                stack.pop(4,&value,'i');
                if(value) goto jump;
                break;
            }
            case ecl_opcode::jump_if_zero: {
                std::int32_t value;
                stack.pop(4,&value,'i');
                if(value) break;
            }
                [[fallthrough]];
            case ecl_opcode::jump:
            jump:
                time=static_cast<float>(ECL_INTEGER_ARGUMENT(ins,1));
                position.offset+=ECL_INTEGER_ARGUMENT(ins,0);
                ins=reinterpret_cast<EclInstruction*>(reinterpret_cast<std::uint8_t*>(ins)+ECL_INTEGER_ARGUMENT(ins,0));
                goto check_time;
            case ecl_opcode::wait_frames: time-=integer_argument(0); break;
            case ecl_opcode::wait_frames_float: time-=float_argument(0); break;
            case ecl_opcode::enter_stack_frame: stack.enter_frame(integer_argument(0)); break;
            case ecl_opcode::leave_stack_frame: stack.leave_frame(); break;
            case ecl_opcode::push_int: {std::int32_t value=consuming_integer(0);stack.push(4,&value,'i');goto advance;}
            case ecl_opcode::push_float: {float value=consuming_float(0);stack.push(4,&value,'f');goto advance;}
            case ecl_opcode::pop_int_to_variable: stack.pop(4,integer_destination(0),'i');goto advance;
            case ecl_opcode::pop_float_to_variable: stack.pop(4,float_destination(0),'f');goto advance;
            case ecl_opcode::add_int:ECL_ARITHMETIC(std::int32_t,'i',+=);break;
            case ecl_opcode::subtract_int:ECL_ARITHMETIC(std::int32_t,'i',-=);break;
            case ecl_opcode::multiply_int:ECL_ARITHMETIC(std::int32_t,'i',*=);break;
            case ecl_opcode::divide_int:ECL_ARITHMETIC(std::int32_t,'i',/=);break;
            case ecl_opcode::modulo_int:ECL_ARITHMETIC(std::int32_t,'i',%=);break;
            case ecl_opcode::add_float:ECL_ARITHMETIC(float,'f',+=);break;
            case ecl_opcode::subtract_float:ECL_ARITHMETIC(float,'f',-=);break;
            case ecl_opcode::multiply_float:ECL_ARITHMETIC(float,'f',*=);break;
            case ecl_opcode::divide_float:ECL_ARITHMETIC(float,'f',/=);break;
            case ecl_opcode::equal_int:ECL_COMPARISON(std::int32_t,'i',==);break;
            case ecl_opcode::not_equal_int:ECL_COMPARISON(std::int32_t,'i',!=);break;
            case ecl_opcode::less_int:ECL_COMPARISON(std::int32_t,'i',<);break;
            case ecl_opcode::less_equal_int:ECL_COMPARISON(std::int32_t,'i',<=);break;
            case ecl_opcode::greater_int:ECL_COMPARISON(std::int32_t,'i',>);break;
            case ecl_opcode::greater_equal_int:ECL_COMPARISON(std::int32_t,'i',>=);break;
            case ecl_opcode::logical_not_int:ECL_LOGICAL_NOT(std::int32_t,'i');break;
            case ecl_opcode::equal_float:ECL_COMPARISON(float,'f',==);break;
            case ecl_opcode::not_equal_float:ECL_COMPARISON(float,'f',!=);break;
            case ecl_opcode::less_float:ECL_COMPARISON(float,'f',<);break;
            case ecl_opcode::less_equal_float:ECL_COMPARISON(float,'f',<=);break;
            case ecl_opcode::greater_float:ECL_COMPARISON(float,'f',>);break;
            case ecl_opcode::greater_equal_float:ECL_COMPARISON(float,'f',>=);break;
            case ecl_opcode::logical_not_float:ECL_LOGICAL_NOT(float,'f');break;
            case ecl_opcode::logical_or:ECL_LOGICAL(||);break;
            case ecl_opcode::logical_and:ECL_LOGICAL(&&);break;
            case ecl_opcode::bitwise_xor:ECL_LOGICAL(^);break;
            case ecl_opcode::bitwise_or:ECL_LOGICAL(|);break;
            case ecl_opcode::bitwise_and:ECL_LOGICAL(&);break;
            case ecl_opcode::negate_int:ECL_UNARY(std::int32_t,'i',-);break;
            case ecl_opcode::negate_float:ECL_UNARY(float,'f',-);break;
            case ecl_opcode::post_decrement_int:ECL_POST_DECREMENT();break;
            case ecl_opcode::sine_of_stack: {float value;stack.pop(4,&value,'f');float result=scalar_math::sine(value);stack.push(4,&result,'f');goto advance;}
            case ecl_opcode::square_root_of_stack: {float value;stack.pop(4,&value,'f');float result=scalar_math::square_root(value);stack.push(4,&result,'f');goto advance;}
            case ecl_opcode::cosine_of_stack: {float value;stack.pop(4,&value,'f');float result=scalar_math::cosine(value);stack.push(4,&result,'f');goto advance;}
            case ecl_opcode::polar_to_cartesian: {FVector result;const float direction=normalize_angle(float_argument(2));const float length=float_argument(3);polar(result,direction,length);*float_destination(0)=result.x;*float_destination(1)=result.y;break;}
            case ecl_opcode::squared_length: {float x=float_argument(1),y=float_argument(2);*float_destination(0)=x*x+y*y;break;}
            case ecl_opcode::vector_length: {float x=float_argument(1),y=float_argument(2);*float_destination(0)=scalar_math::square_root(x*x+y*y);break;}
            case ecl_opcode::normalize_angle_variable: *float_destination(0)=normalize_angle(float_argument(0));break;
            case ecl_opcode::angle_between_points: {
                float x0=float_argument(1),y0=float_argument(2),x1=float_argument(3),y1=float_argument(4);
                *float_destination(0)=scalar_math::arctangent(y1-y0,x1-x0);break;
            }
            case ecl_opcode::angle_difference_between: {
                float first=float_argument(1),second=float_argument(2);
                *float_destination(0)=angle_difference(second,first);break;
            }
            case ecl_opcode::rotate_vector: {
                FVector input,result;input.x=float_argument(2);input.y=float_argument(3);
                float rotation=float_argument(4);
                rotate_xy(result,input,normalize_angle(rotation));
                *float_destination(0)=result.x;*float_destination(1)=result.y;break;
            }
            case ecl_opcode::interpolate_float: {
                std::int32_t index=integer_argument(0);
                if(interpolators.size()<index+1) interpolators.resize(index+1);
                if(integer_argument(2)<=0) {
                    interpolators[index].stop();
                    if(interpolators.size()==index+1)interpolators.pop_back();
                } else {
                    interpolators[index].position=position;
                    interpolators[index].sample();
                    interpolators[index].set_duration(integer_argument(2));
                    interpolators[index].set_mode(integer_argument(3));
                    float from=float_argument(4),to=float_argument(5);
                    interpolators[index].set_start(from);interpolators[index].set_end(to);
                    *float_destination(1)=from;
                    from=0;to=0;
                    interpolators[index].set_tangent_start(from);interpolators[index].set_tangent_end(to);
                    interpolators[index].reset_timer();
                    interpolators[index].frame_base=stack.frame_value();
                }
                break;
            }
            case ecl_opcode::interpolate_float_with_tangents: {
                std::int32_t index=integer_argument(0);
                if(interpolators.size()<index+1) interpolators.resize(index+1);
                interpolators[index].position=position;
                interpolators[index].sample();
                interpolators[index].set_duration(integer_argument(2));
                interpolators[index].set_mode(integer_argument(3));
                float from=float_argument(4),to=float_argument(5);
                interpolators[index].set_start(from);interpolators[index].set_end(to);
                *float_destination(1)=from;
                from=float_argument(6);to=float_argument(7);
                interpolators[index].set_tangent_start(from);interpolators[index].set_tangent_end(to);
                interpolators[index].reset_timer();
                interpolators[index].frame_base=stack.frame_value();break;
            }
            case ecl_opcode::random_polar_vector: {
                FVector result;
                float low=float_argument(2);
                polar(result,script_random.radians(),(float_argument(3)-low)*script_random.signed_unit()+low);
                *float_destination(0)=result.x;*float_destination(1)=result.y;break;
            }
            case ecl_opcode::point_on_ellipse: {
                FVector input,result;
                float direction=float_argument(2),rotation=float_argument(4),length=float_argument(3);
                float direction_relative=normalize_angle(direction-rotation);
                polar(input,direction_relative,length);
                input.x=float_argument(5)*input.x;rotate_xy(result,input,rotation);result.z=0;
                *float_destination(0)=result.x;*float_destination(1)=result.y;break;
            }
            case ecl_opcode::reflect_angle: {Angle a(float_argument(1)),b(float_argument(2));*float_destination(0)=static_cast<float>(b)*2.0f-static_cast<float>(a);break;}
            case ecl_opcode::angle_above_half_pi_sign: {Angle value(float_argument(1));*float_destination(0)=static_cast<float>(value)>-3.1415927410125732421875f/2.0f && static_cast<float>(value)>3.1415927410125732421875f/2.0f?1.0f:-1.0f;break;}
            case ecl_opcode::angle_sign: {Angle value(float_argument(1));*float_destination(0)=static_cast<float>(value)<0?-1.0f:1.0f;break;}
            case ecl_opcode::select_int_by_index: *integer_destination(0)=integer_argument(2+integer_argument(1)*2);break;
            case ecl_opcode::select_float_by_index: *float_destination(0)=float_argument(2+integer_argument(1)*2);break;
            case ecl_opcode::debug_no_op_second:break;
            case ecl_opcode::debug_no_op_third:break;
            default: {
                switch(manager->execute_opcode()) {
                case ecl_step_result::continue_script:goto drop;case ecl_step_result::yield_frame:goto interpolate;case ecl_step_result::redispatch:goto check_time;
                }
                break;
            }
            }
        drop:
            if(ins->stack_drop) stack.set_pointer(stack.pointer_value()-ins->stack_drop);
        }
    advance:
        position.offset+=ins->length;
        ins=reinterpret_cast<EclInstruction*>(reinterpret_cast<std::uint8_t*>(ins)+ins->length);
    }
    time+=delta;
interpolate:
    for(auto& item:interpolators) {
        if(item.duration_value()) {
            auto* origin=manager->loader->instruction(item.position.subroutine,item.position.offset);
            *float_destination_at(origin,item.frame_base,1)=item.sample();
        }
    }
    return 0;
ended:
    position.offset=-1;position.subroutine=-1;return -1;
}
}
