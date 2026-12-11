#include "Context.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"
#include "BulletStyle.hpp"
#include "LaserRuntimeState.hpp"
#include "DiagnosticAllocator.hpp"
#include "MotionMath.hpp"
#include "SoundInf.hpp"

namespace th20 {

extern const float native_zero_56e0e8;
extern const float native_0_01;
extern const float native_one;

std::int32_t laser_infinite_animation_script_callback(Animation*, std::int32_t);
void __fastcall set_animation_flag_byte_01_one(Animation*);

std::int32_t LaserLineInf::initialize_laser(const void* input) {
    parameters = *static_cast<const LaserType0Parameters*>(input);
    state = 2;
    field_24 = 0;
    field_6e4 = static_cast<std::int32_t>(parameters.type);
    field_6e8 = parameters.color;
    select_context(parameters.view_index);

    field_6d0 = 0xffd08080u;
    switch (bullet_style(field_6e4)->cancel_type) {
    case BulletCancelBehavior::color_entry_script: {
        BulletColorStyle* colors = bullet_style(field_6e4)->colors;
        const std::uint32_t color_offset = field_6e8 * sizeof(BulletColorStyle);
        field_6d0 = reinterpret_cast<const BulletColorStyle*>(
            reinterpret_cast<const unsigned char*>(colors) + color_offset)->words[BulletColorStyle::graze_color_index];
        break;
    }
    }

    animation_0.reset();
    animation_0.set_field_5e0(&laser_infinite_animation_script_callback);
    animation_0.user_data = this;
    context->laser_controller()->file->load_script(&animation_0, type_to_script(field_6e4));
    animation_0.interrupt(2);
    animation_0.update();
    set_animation_flag_byte_01_one(&animation_0);
    animation_0.base.flags.bytes_00.animation_mode = 1;
    animation_0.base.flags.horizontal_anchor = 0;
    animation_0.base.flags.vertical_anchor = 2;
    animation_0.base.flags.bits_0b.viewport_placement_mode = 1;

    context->laser_controller()->file->bind_animation(&animation_1, parameters.color + 0x3a);
    animation_1.interrupt(2);
    animation_1.update();
    set_animation_flag_byte_01_one(&animation_1);
    animation_1.base.flags.bytes_00.animation_mode = 1;
    animation_1.base.flags.bits_0b.viewport_placement_mode = 1;

    if (field_6e4 <= 0x11 || field_6e4 == 0x26) {
        context->laser_controller()->file->bind_animation(&animation_2, parameters.color+0x5d);
        set_animation_flag_byte_01_one(&animation_2);
    } else {
        context->laser_controller()->file->bind_animation(&animation_2, parameters.color+0x55);
    }
    animation_2.base.flags.bits_0b.viewport_placement_mode = 1;

    timer_6ac = 30;
    timer_6bc = 3;
    if (parameters.initial_sound >= 0)
        process_sound.request_effect_at(parameters.initial_sound, 0.0f);

    timer_38 = 0;
    timer_48 = 0;
    position = parameters.position;
    if (parameters.radial_offset != native_zero_56e0e8) {
        Vector3 offset;
        polar(offset, parameters.angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
    }
    field_74 = parameters.initial_length;
    speed = parameters.width;
    field_7c = parameters.speed;
    angle = parameters.angle;
    if (field_74 > parameters.length)
        field_80 = native_0_01;
    else
        field_80 = 0.0f;
    polar(velocity, angle, field_7c);
    command_index = parameters.command_index;
    field_88_real = native_one;
    field_84_real = native_one;
    runtime_state_6d8 = process_allocator->allocate_object<LaserRuntimeState>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:551 LaserHitDataInf");
    field_6dc = 1;
    return 0;
}

} // namespace th20
