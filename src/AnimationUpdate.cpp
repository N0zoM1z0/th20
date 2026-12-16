#include "AnimationProtocol.hpp"
#include "FloatConstants.hpp"
#include "Animation.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "TextLine.hpp"
#include "ItemResourceOwners.hpp"
#include "Vector2.hpp"
#include "AnimationVector2CoordinateNormalize.hpp"
#include "Color3.hpp"
#include "AnimationCallback.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"
#include <cmath>
#include "GameController.hpp"
#include "Graphics.hpp"
#include "GameRandom.hpp"
#include "AnimationCornerProjectionOwner.hpp"
#include "AnimationHandle.hpp"
#include "Motion.hpp"
#include "Interpolation.hpp"
#include "ClockScalar.hpp"
#include "Timer.hpp"
#include "AnimationFile.hpp"
#include "SpriteVertices.hpp"
#include <cstdint>

namespace th20 {

extern "C" {

}

extern GameInf* current_game_controller;
extern GameRandom progress_random;
extern const FVector animation_zero_tangent;

// ANM script interpreter: runs the current animation's instructions.

std::int32_t SprtInf::update() {

  float initial_clock_value;

  if ((base.flags.suspend_flags & anm_suspend_flag::suspended) != 0) {
    return 0;
  }
  initial_clock_value = static_cast<float>(default_timer_clock);
  if ((base.flags.state_flags >> anm_state_flag::ignore_game_speed_bit & 1) != 0) {
    default_timer_clock.set(constants::one);
  }
  if (constants::zero < this->slowdown()) {
    const float slowdown = this->slowdown();
    default_timer_clock.set(initial_clock_value - slowdown * initial_clock_value);
    if (static_cast<float>(default_timer_clock) < 0.0f) {
      default_timer_clock.set(0);
    }
  }
  if (this->callback && this->callback->update() != 0) {
    goto return_finished;
  }
  if (update_callback != nullptr && this->update_callback(this) != 0) {
    goto return_finished;
  }
  // Two separate early-out tests: no script, or state flag bit 25 set.
  if (base.instruction_offset < 0) goto return_alive;
  if ((base.flags.state_flags >> anm_state_flag::script_disabled_bit & 1) != 0) goto return_alive;
  {
    age++;
    AnmInstruction *instruction;
    if (base.pending_interrupt != 0) {
      SprtGroupInf* interrupt_file;
      int interrupt_script_index;
      interrupt_file = this->previous_file();
      interrupt_script_index = base.script_index;
      instruction = reinterpret_cast<AnmInstruction*>(
          reinterpret_cast<std::uintptr_t>(interrupt_file->script(interrupt_script_index)) + base.instruction_offset);
      goto run_interrupt;
    }
    if (base.flags.render_bits.mode == anm_update_mode::freezes_with_game && current_game_controller != nullptr &&
        current_game_controller->animation_frozen() != 0) goto return_alive;
    {
      SprtGroupInf* fetch_file;
      int fetch_script_index;
fetch_instruction:
      fetch_file = this->previous_file();
      fetch_script_index = base.script_index;
      instruction = reinterpret_cast<AnmInstruction*>(
          reinterpret_cast<std::uintptr_t>(fetch_file->script(fetch_script_index)) + base.instruction_offset);
      if (instruction->frame <= static_cast<std::int32_t>(script_time)) {
      switch (instruction->opcode) {
      default: break;
      case anm_opcode::end_of_script:
      case anm_opcode::delete_vm: {
        base.flags.visibility_bits.visible = 0;
        base.instruction_offset = 0xffffffff;
        goto return_finished;
      }
      case anm_opcode::halt: {
        base.instruction_offset = 0xffffffff;
        goto return_alive;
      }
      case anm_opcode::set_ignore_game_speed: {
        std::uint32_t ignore_game_speed_value;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          ignore_game_speed_value = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          ignore_game_speed_value = (&instruction->first_operand)[0];
        }
        base.flags.state_bits.ignore_game_speed = static_cast<std::uint8_t>(ignore_game_speed_value);
        break;
      }
      case anm_opcode::spawn_child: {
        SprtGroupInf* child_file;
        SprtInf* child_parent;
        std::uint32_t child_script;
        child_file = this->previous_file();
        child_parent = this;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          child_script = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          child_script = (&instruction->first_operand)[0];
        }
        child_file->spawn_child(child_script,child_parent,0);
        break;
      }
      case anm_opcode::spawn_child_at: {
        SprtID local_handle =
            this->previous_file()->spawn_child(
                (instruction->operand_flags & anm_variable_operand::first) != 0
                    ? this->integer_value((&instruction->first_operand)[0])
                    : (&instruction->first_operand)[0],
                this, (base.flags.state_flags >> anm_state_flag::spawned_in_secondary_list_bit & 1) != 0 ? anm_spawn_flag::secondary_list : 0);
        SprtInf* positioned_child = local_handle.resolve();
        positioned_child->base.position_offset.x = (instruction->operand_flags & anm_variable_operand::second) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1])
            : reinterpret_cast<float*>(&instruction->first_operand)[1];
        positioned_child->base.position_offset.y = (instruction->operand_flags & anm_variable_operand::third) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
            : reinterpret_cast<float*>(&instruction->first_operand)[2];
        break;
      }
      case anm_opcode::spawn_child_front_at: {
        SprtID local_handle =
            this->previous_file()->spawn_child(
                (instruction->operand_flags & anm_variable_operand::first) != 0
                    ? this->integer_value((&instruction->first_operand)[0])
                    : (&instruction->first_operand)[0],
                this, (base.flags.state_flags >> anm_state_flag::spawned_in_secondary_list_bit & 1) != 0 ? (anm_spawn_flag::in_front | anm_spawn_flag::secondary_list) : anm_spawn_flag::in_front);
        SprtInf* positioned_front_child = local_handle.resolve();
        positioned_front_child->base.position_offset.x = (instruction->operand_flags & anm_variable_operand::second) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1])
            : (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        positioned_front_child->base.position_offset.y = (instruction->operand_flags & anm_variable_operand::third) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
            : (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        break;
      }
      case anm_opcode::spawn_child_front: {
        SprtGroupInf* front_child_file;
        SprtInf* front_child_parent;
        std::uint32_t front_child_script;
        front_child_file = this->previous_file();
        front_child_parent = this;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          front_child_script = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          front_child_script = (&instruction->first_operand)[0];
        }
        front_child_file->spawn_child(front_child_script,front_child_parent,2);
        break;
      }
      case anm_opcode::spawn_child_secondary: {
        SprtGroupInf* secondary_child_file;
        SprtInf* secondary_child_parent;
        std::uint32_t secondary_child_script;
        secondary_child_file = this->previous_file();
        secondary_child_parent = this;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          secondary_child_script = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          secondary_child_script = (&instruction->first_operand)[0];
        }
        secondary_child_file->spawn_child(secondary_child_script,secondary_child_parent,4);
        break;
      }
      case anm_opcode::spawn_child_secondary_front: {
        SprtGroupInf* secondary_front_child_file;
        SprtInf* secondary_front_child_parent;
        std::uint32_t secondary_front_child_script;
        secondary_front_child_file = this->previous_file();
        secondary_front_child_parent = this;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          secondary_front_child_script = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          secondary_front_child_script = (&instruction->first_operand)[0];
        }
        secondary_front_child_file->spawn_child(secondary_front_child_script,secondary_front_child_parent,6);
        break;
      }
      case anm_opcode::copy_parent_variables: {
        std::uint32_t *puVar5;
        std::uint32_t *puVar10;
        if (parent != nullptr) {
          base.variables = parent->base.variables;
        }
        break;
      }
      case anm_opcode::spawn_child_and_update_at: {
        SprtID local_handle = this->previous_file()->spawn_child_and_update(
            (instruction->operand_flags & anm_variable_operand::first) != 0
                ? this->integer_value((&instruction->first_operand)[0])
                : (&instruction->first_operand)[0], this, 0);
        SprtInf* updated_positioned_child = local_handle.resolve();
        FVector transformed_child_offset{
            (instruction->operand_flags & anm_variable_operand::second) != 0 ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]) : (reinterpret_cast<float*>(&instruction->first_operand)[1]),
            (instruction->operand_flags & anm_variable_operand::third) != 0 ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]) : (reinterpret_cast<float*>(&instruction->first_operand)[2]),
            0.0f};
        this->transform_direction(transformed_child_offset,1,1);
        updated_positioned_child->base.position_offset.x = transformed_child_offset.x;
        updated_positioned_child->base.position_offset.y = transformed_child_offset.y;
        break;
      }
      case anm_opcode::spawn_child_and_update: {
        SprtGroupInf* updated_child_file;
        SprtInf* updated_child_parent;
        std::uint32_t updated_child_script;
        updated_child_file = this->previous_file();
        updated_child_parent = this;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          updated_child_script = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          updated_child_script = (&instruction->first_operand)[0];
        }
        updated_child_file->spawn_child_and_update(updated_child_script,updated_child_parent,0);
        break;
      }
      case anm_opcode::spawn_effect: {
        std::uint32_t effect_index;
        EffectInf* const effect_info=particle_effect_info_for_session(0);
        SprtInf* const effect_parameter_owner = this;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          effect_index = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          effect_index = (&instruction->first_operand)[0];
        }
        // The animation itself is passed both as the effect parameters and
        // as the owner animation.
        effect_info->spawn_effect(
            effect_index,*reinterpret_cast<const EffectParameters*>(effect_parameter_owner),this);
        break;
      }
      case anm_opcode::set_sprite_by_direction: {
        SprtGroupInf* directional_sprite_file;
        float up_range_angle_low;
        float up_range_angle_high;
        float down_range_angle_high;
        float down_range_angle_low;
        float right_range_angle_high;
        float right_range_angle_low;
        std::uint32_t left_sprite_operand;
        std::uint32_t up_sprite_operand;
        std::uint32_t down_sprite_operand;
        std::uint32_t right_sprite_operand;
        std::uint32_t directional_sprite_index;
        base.flags.visibility_bits.visible = 1;
        // Ordered angle intervals; each getter is evaluated only if needed.
        if ((static_cast<float>((right_range_angle_low = this->rotation_z_value())) > -(constants::pi / constants::four)) &&
            (constants::pi / constants::four > (right_range_angle_high = this->rotation_z_value()))) {
            if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
              right_sprite_operand = this->integer_value((&instruction->first_operand)[0]);
            }
            else {
              right_sprite_operand = (&instruction->first_operand)[0];
            }
            directional_sprite_index = right_sprite_operand;
        }
        else if ((constants::pi / constants::four <= static_cast<float>((down_range_angle_low = this->rotation_z_value()))) &&
            ((down_range_angle_high = this->rotation_z_value()) < constants::pi / constants::two + constants::pi / constants::four)) {
            if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
              down_sprite_operand = this->integer_value((&instruction->first_operand)[3]);
            }
            else {
              down_sprite_operand = (&instruction->first_operand)[3];
            }
            directional_sprite_index = down_sprite_operand;
        }
        else if (((up_range_angle_high = this->rotation_z_value()) <= -(constants::pi / constants::four)) &&
            (static_cast<float>((up_range_angle_low = this->rotation_z_value())) > -(constants::pi / constants::two) - constants::pi / constants::four)) {
            if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
              up_sprite_operand = this->integer_value((&instruction->first_operand)[2]);
            }
            else {
              up_sprite_operand = (&instruction->first_operand)[2];
            }
            directional_sprite_index = up_sprite_operand;
        }
        else {
          if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
            left_sprite_operand = this->integer_value((&instruction->first_operand)[1]);
          }
          else {
            left_sprite_operand = (&instruction->first_operand)[1];
          }
          directional_sprite_index = left_sprite_operand;
        }
        if (sprite_remap_callback != nullptr) {
          directional_sprite_index = this->sprite_remap_callback(this,directional_sprite_index);
        }
        if ((int)directional_sprite_index < 0) {
          reinterpret_cast<SprtGroupInf*>(current_ascii->current_animation_file())->apply_sprite(this, 0x120);
        }
        else {
          directional_sprite_file = this->previous_file();
          directional_sprite_file->apply_sprite(this, directional_sprite_index);
        }
        base.sprite_change_time = static_cast<std::int32_t>(script_time);
        break;
      }
      case anm_opcode::set_sprite: {
        int sprite_index;
        base.flags.visibility_bits.visible = 1;
        if (sprite_remap_callback != nullptr) {
          sprite_index = sprite_remap_callback(this,
              (instruction->operand_flags & anm_variable_operand::first) != 0
              ? this->integer_value((&instruction->first_operand)[0])
              : (&instruction->first_operand)[0]);
        }
        else {
          sprite_index = (instruction->operand_flags & anm_variable_operand::first) != 0
              ? this->integer_value((&instruction->first_operand)[0])
              : (&instruction->first_operand)[0];
        }
        if (sprite_index < 0) {
          reinterpret_cast<SprtGroupInf*>(current_ascii->current_animation_file())->apply_sprite(this, 0x120);
        }
        else {
          auto* file = this->previous_file();
          file->apply_sprite(this, sprite_index);
        }
        base.sprite_change_time = static_cast<std::int32_t>(script_time);
        break;
      }
      case anm_opcode::set_sprite_random: {
        int sprite_index;
        base.flags.visibility_bits.visible = 1;
        if (sprite_remap_callback != nullptr) {
          sprite_index = sprite_remap_callback(this,
              ((instruction->operand_flags & anm_variable_operand::first) != 0
              ? this->integer_value((&instruction->first_operand)[0])
              : (&instruction->first_operand)[0]) +
              progress_random.next() % ((instruction->operand_flags & anm_variable_operand::second) != 0
              ? this->integer_value((&instruction->first_operand)[1])
              : (&instruction->first_operand)[1]));
        }
        else {
          sprite_index = ((instruction->operand_flags & anm_variable_operand::first) != 0
              ? this->integer_value((&instruction->first_operand)[0])
              : (&instruction->first_operand)[0]) +
              progress_random.next() % ((instruction->operand_flags & anm_variable_operand::second) != 0
              ? this->integer_value((&instruction->first_operand)[1])
              : (&instruction->first_operand)[1]);
        }
        if (sprite_index < 0) {
          reinterpret_cast<SprtGroupInf*>(current_ascii->current_animation_file())->apply_sprite(this, 0x120);
        }
        else {
          auto* file = this->previous_file();
          file->apply_sprite(this, sprite_index);
        }
        base.sprite_change_time = static_cast<std::int32_t>(script_time);
        break;
      }
      case anm_opcode::set_scale: {
        float new_scale_y;
        float new_scale_x;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_scale_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_scale_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.scale.x = new_scale_x;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_scale_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          new_scale_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.scale.y = new_scale_y;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::set_secondary_scale: {
        float new_secondary_scale_y;
        float new_secondary_scale_x;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_secondary_scale_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_secondary_scale_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.secondary_scale.x = new_secondary_scale_x;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_secondary_scale_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          new_secondary_scale_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.secondary_scale.y = new_secondary_scale_y;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::set_uv_scale: {
        float new_uv_scale_y;
        float new_uv_scale_x;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_uv_scale_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_uv_scale_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.uv_scale.x = new_uv_scale_x;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_uv_scale_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          new_uv_scale_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.uv_scale.y = new_uv_scale_y;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::uv_scale_dirty;
        break;
      }
      case anm_opcode::set_alpha: {
        std::uint32_t new_alpha;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_alpha = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          new_alpha = (&instruction->first_operand)[0];
        }
        base.color_channels.alpha = (std::uint8_t)new_alpha;
        break;
      }
      case anm_opcode::set_color: {
        std::uint32_t new_blue;
        std::uint32_t new_green;
        std::uint32_t new_red;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_red = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          new_red = (&instruction->first_operand)[0];
        }
        base.color_channels.red = (std::uint8_t)new_red;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_green = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          new_green = (&instruction->first_operand)[1];
        }
        base.color_channels.green = (std::uint8_t)new_green;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          new_blue = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          new_blue = (&instruction->first_operand)[2];
        }
        base.color_channels.blue = (std::uint8_t)new_blue;
        break;
      }
      case anm_opcode::set_secondary_alpha: {
        std::uint32_t new_secondary_alpha;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_secondary_alpha = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          new_secondary_alpha = (&instruction->first_operand)[0];
        }
        base.secondary_color_channels.alpha = (std::uint8_t)new_secondary_alpha;
        break;
      }
      case anm_opcode::set_secondary_color: {
        std::uint32_t new_secondary_blue;
        std::uint32_t new_secondary_green;
        std::uint32_t new_secondary_red;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_secondary_red = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          new_secondary_red = (&instruction->first_operand)[0];
        }
        base.secondary_color_channels.red = (std::uint8_t)new_secondary_red;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_secondary_green = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          new_secondary_green = (&instruction->first_operand)[1];
        }
        base.secondary_color_channels.green = (std::uint8_t)new_secondary_green;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          new_secondary_blue = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          new_secondary_blue = (&instruction->first_operand)[2];
        }
        base.secondary_color_channels.blue = (std::uint8_t)new_secondary_blue;
        break;
      }
      case anm_opcode::jump: {
        (script_time=static_cast<std::int32_t>((reinterpret_cast<std::int32_t*>(&instruction->first_operand)[1])));
        base.instruction_offset = (&instruction->first_operand)[0];
        goto fetch_instruction;
      }
      case anm_opcode::decrement_jump: {
        int *loop_counter_slot;
        std::uint32_t remaining_loop_count;
        loop_counter_slot = this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *loop_counter_slot = *loop_counter_slot + -1;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          remaining_loop_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          remaining_loop_count = (&instruction->first_operand)[0];
        }
        if (0 < (int)remaining_loop_count) {
          (script_time=static_cast<std::int32_t>((reinterpret_cast<std::int32_t*>(&instruction->first_operand)[2])));
          base.instruction_offset = (&instruction->first_operand)[1];
          goto fetch_instruction;
        }
        break;
      }
      case anm_opcode::flip_x: {
        base.flags.render_bits.flip_bits ^= anm_flip_flag::flipped_x;
        base.scale.x = base.scale.x * constants::negative_one;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::flip_y: {
        base.flags.render_bits.flip_bits ^= anm_flip_flag::flipped_y;
        base.scale.y = base.scale.y * constants::negative_one;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::reset_flip: {
        if ((base.flags.render_bits.flip_bits & anm_flip_flag::flipped_x) != 0) {
          base.scale.x = base.scale.x * constants::negative_one;
        }
        if ((base.flags.render_bits.flip_bits & anm_flip_flag::flipped_y) != 0) {
          base.scale.y = base.scale.y * constants::negative_one;
        }
        base.flags.render_bits.flip_bits = 0;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::set_inherit_parent_color: {
        base.flags.state_bits.inherit_parent_color = reinterpret_cast<const std::uint8_t*>(&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::enable: {
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::drawing_enabled;
        break;
      }
      case anm_opcode::disable: {
        base.flags.state_flags = base.flags.state_flags & ~anm_state_flag::drawing_enabled;
        break;
      }
      case anm_opcode::set_camera_fade: {
        base.flags.state_bits.camera_fade_enabled = static_cast<std::uint8_t>((&instruction->first_operand)[0]);
        base.camera_fade_start = (reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        base.camera_fade_end = (reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        break;
      }
      case anm_opcode::set_rotation: {
        float new_rotation_z;
        float new_rotation_y;
        float new_rotation_x;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_rotation_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_rotation_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.rotation.x = new_rotation_x;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_rotation_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          new_rotation_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.rotation.y = new_rotation_y;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          new_rotation_z = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          new_rotation_z = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        base.rotation.z = new_rotation_z;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::rotation_dirty;
        break;
      }
      case anm_opcode::set_rotation_speed: {
        float rotation_speed_x;
        float rotation_speed_y;
        float rotation_speed_z;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          rotation_speed_z = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          rotation_speed_z = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          rotation_speed_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          rotation_speed_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rotation_speed_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          rotation_speed_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        this->set_rotation_speed(rotation_speed_x, rotation_speed_y, rotation_speed_z);
        break;
      }
      case anm_opcode::set_scale_speed: {
        float scale_speed_x;
        float scale_speed_y;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          scale_speed_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          scale_speed_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          scale_speed_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          scale_speed_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        this->set_scale_speed(scale_speed_x, scale_speed_y);
        break;
      }
      case anm_opcode::interpolate_alpha_linear: {
        std::uint32_t linear_fade_duration;
        std::uint8_t linear_fade_start_alpha;
        std::uint8_t linear_fade_target_alpha;
        linear_fade_target_alpha = (reinterpret_cast<std::uint8_t*>(&instruction->first_operand)[0]);
        linear_fade_start_alpha = base.color_channels.alpha;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          linear_fade_duration = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          linear_fade_duration = (&instruction->first_operand)[1];
        }
        this->fade_alpha(linear_fade_duration, 0, linear_fade_start_alpha, linear_fade_target_alpha);
        break;
      }
      case anm_opcode::set_blend_mode: {
        base.flags.modes.blend_mode = static_cast<std::uint8_t>((&instruction->first_operand)[0]);
        break;
      }
      case anm_opcode::set_position: {
        if ((base.flags.state_flags >> anm_state_flag::position_writes_offset_bit & 1) == 0) {
          base.position = FVector(
              (instruction->operand_flags & anm_variable_operand::first) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[0]),
              (instruction->operand_flags & anm_variable_operand::second) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[1]),
              (instruction->operand_flags & anm_variable_operand::third) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[2]));
        }
        else {
          base.position_offset = FVector(
              (instruction->operand_flags & anm_variable_operand::first) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[0]),
              (instruction->operand_flags & anm_variable_operand::second) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[1]),
              (instruction->operand_flags & anm_variable_operand::third) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[2]));
        }
        break;
      }
      case anm_opcode::set_position_offset: {
        float new_offset_x;
        float new_offset_y;
        float new_offset_z;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          new_offset_z = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          new_offset_z = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_offset_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          new_offset_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_offset_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_offset_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.position_offset = FVector(new_offset_x,new_offset_y,new_offset_z);
        break;
      }
      case anm_opcode::set_anchor_offset: {
        float new_anchor_offset_y;
        float new_anchor_offset_x;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_anchor_offset_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_anchor_offset_x = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.anchor_offset.x = new_anchor_offset_x;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          new_anchor_offset_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          new_anchor_offset_y = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.anchor_offset.y = new_anchor_offset_y;
        break;
      }
      case anm_opcode::set_rotation_order: {
        std::uint32_t new_rotation_order;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_rotation_order = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          new_rotation_order = (&instruction->first_operand)[0];
        }
        base.flags.orientation_bits.rotation_order = static_cast<std::uint8_t>(new_rotation_order);
        break;
      }
      case anm_opcode::wait: {
        Timer& target_timer = script_time;
        std::uint32_t wait_frames;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          wait_frames = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          wait_frames = (&instruction->first_operand)[0];
        }
        target_timer.add_unscaled(static_cast<float>(-static_cast<std::int32_t>(wait_frames)));
        break;
      }
      case anm_opcode::stop_hidden:
        base.flags.visibility_bits.visible = 0;
        [[fallthrough]];
      case anm_opcode::stop: {
        AnmInstruction *fallback_interrupt_label;
        AnmInstruction *scan_instruction;
        SprtGroupInf* interrupt_scan_file;
        int interrupt_scan_script_index;
        int fallback_interrupt_offset;
        int interrupt_scan_offset;
        if (base.pending_interrupt == 0) {
          base.flags.script_bits.waiting_for_interrupt = 1;
          script_time--;
          goto finish_script_step;
        }
        else {
run_interrupt:
          interrupt_scan_offset = 0;
          fallback_interrupt_offset = 0;
          fallback_interrupt_label = nullptr;
          interrupt_scan_file = this->previous_file();
          interrupt_scan_script_index = base.script_index;
          scan_instruction = interrupt_scan_file->script(interrupt_scan_script_index);
          while ((scan_instruction->opcode != anm_opcode::interrupt_label || (base.pending_interrupt != scan_instruction->first_operand)) &&
                 (scan_instruction->opcode != anm_opcode::end_of_script)) {
            if ((scan_instruction->opcode == anm_opcode::interrupt_label) && scan_instruction->first_operand == 0xffffffffU) {
              fallback_interrupt_label = scan_instruction;
              fallback_interrupt_offset = interrupt_scan_offset;
            }
            interrupt_scan_offset = (std::uint32_t)(std::uint16_t)scan_instruction->byte_advance + interrupt_scan_offset;
            scan_instruction = reinterpret_cast<AnmInstruction*>(
                reinterpret_cast<std::uintptr_t>(scan_instruction) + scan_instruction->byte_advance);
          }
          base.pending_interrupt = 0;
          base.flags.script_bits.waiting_for_interrupt = 0;
          if (scan_instruction->opcode != anm_opcode::interrupt_label) {
            if (fallback_interrupt_label == nullptr) {
              if (instruction->opcode == anm_opcode::stop) {
                script_time--;
                goto finish_script_step;
              }
              else {
                goto fetch_instruction;
              }
            }
            scan_instruction = fallback_interrupt_label;
            interrupt_scan_offset = fallback_interrupt_offset;
          }
enter_interrupt_label:
          base.timer = script_time;
          base.interrupt_return_offset = base.instruction_offset;
          interrupt_scan_offset = (std::uint32_t)(std::uint16_t)scan_instruction->byte_advance + interrupt_scan_offset;
          (script_time=static_cast<std::int32_t>((int)scan_instruction->frame));
          scan_instruction = reinterpret_cast<AnmInstruction*>(
                reinterpret_cast<std::uintptr_t>(scan_instruction) + scan_instruction->byte_advance);
          base.instruction_offset = interrupt_scan_offset;
          base.flags.visibility_bits.visible = 1;
          goto fetch_instruction;
        }
      }
      case anm_opcode::interrupt_return: {
        script_time = base.timer;
        base.instruction_offset = base.interrupt_return_offset;
        goto fetch_instruction;
      }
      case anm_opcode::set_visible: {
        base.flags.visibility_bits.visible =
            static_cast<bool>(*reinterpret_cast<const std::uint8_t*>(&instruction->first_operand));
        break;
      }
      case anm_opcode::set_anchor: {
        // The two packed 16-bit operands update the horizontal/vertical
        // corner-anchor indices used when drawing.
        base.flags.horizontal_anchor = (std::uint32_t)(std::uint16_t)reinterpret_cast<std::uint16_t*>(&instruction->first_operand)[0];
        base.flags.vertical_anchor = (std::uint32_t)(std::uint16_t)reinterpret_cast<std::uint16_t*>(&instruction->first_operand)[1];
        break;
      }
      case anm_opcode::set_u_scroll_speed: {
        float new_u_scroll_speed;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_u_scroll_speed = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_u_scroll_speed = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.u_scroll_speed = new_u_scroll_speed;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::motion_enabled;
        break;
      }
      case anm_opcode::set_v_scroll_speed: {
        float new_v_scroll_speed;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_v_scroll_speed = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          new_v_scroll_speed = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.v_scroll_speed = new_v_scroll_speed;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::motion_enabled;
        break;
      }
      case anm_opcode::set_depth_write_disabled: {
        base.flags.state_bits.depth_write_disabled =
            *reinterpret_cast<const std::uint8_t*>(&instruction->first_operand);
        break;
      }
      case anm_opcode::set_follow_stage_camera: {
        base.flags.script_bits.follow_stage_camera =
            *reinterpret_cast<const std::uint8_t*>(&instruction->first_operand);
        break;
      }
      case anm_opcode::set_filter_mode: {
        base.flags.render_bits.filter_mode =
            *reinterpret_cast<const std::uint8_t*>(&instruction->first_operand);
        break;
      }
      case anm_opcode::interpolate_position: {
        // The end position is constructed as a temporary for the setter.

        std::uint32_t move_duration;

        auto* local_duration_owner = &base.position_interpolation;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          move_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          move_duration = (&instruction->first_operand)[0];
        }
        local_duration_owner->set_duration(move_duration);

        auto* local_tangent_start_owner = &base.position_interpolation;
        local_tangent_start_owner->set_tangent_start(animation_zero_tangent);

        auto* local_tangent_end_owner = &base.position_interpolation;
        local_tangent_end_owner->set_tangent_end(animation_zero_tangent);

        auto* local_mode_owner = &base.position_interpolation;
        local_mode_owner->set_mode((&instruction->first_operand)[1]);
        if ((base.flags.state_flags >> anm_state_flag::position_writes_offset_bit & 1) == 0) {

          Motion* local_start_owner = reinterpret_cast<Motion*>(&base.position_interpolation);
          local_start_owner->set_position(base.position);
        }
        else {

          Motion* local_start_owner_alt = reinterpret_cast<Motion*>(&base.position_interpolation);
          local_start_owner_alt->set_position(base.position_offset);
        }

        {
          base.position_interpolation.set_end({
              (instruction->operand_flags & anm_variable_operand::third) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
                    : reinterpret_cast<float*>(&instruction->first_operand)[2],
              (instruction->operand_flags & anm_variable_operand::fourth) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3])
                    : reinterpret_cast<float*>(&instruction->first_operand)[3],
              (instruction->operand_flags & anm_variable_operand::fifth) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[4])
                    : reinterpret_cast<float*>(&instruction->first_operand)[4]});
        }
        base.position_interpolation.reset_timer();
        break;
      }
      case anm_opcode::interpolate_position_polar: {

        std::uint32_t polar_move_duration;
        auto* local_duration_owner = &base.position_interpolation;

        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          polar_move_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          polar_move_duration = (&instruction->first_operand)[0];
        }
        local_duration_owner->set_duration(polar_move_duration);

        auto* local_tangent_start_owner = &base.position_interpolation;
        local_tangent_start_owner->set_tangent_start(animation_zero_tangent);

        auto* local_tangent_end_owner = &base.position_interpolation;
        local_tangent_end_owner->set_tangent_end(animation_zero_tangent);

        auto* local_mode_owner = &base.position_interpolation;
        local_mode_owner->set_mode((&instruction->first_operand)[1]);
        if ((base.flags.state_flags >> anm_state_flag::position_writes_offset_bit & 1) == 0) {
          Motion* local_start_owner = reinterpret_cast<Motion*>(&base.position_interpolation);
          local_start_owner->set_position(base.position);
        }
        else {
          Motion* local_start_owner_alt = reinterpret_cast<Motion*>(&base.position_interpolation);
          local_start_owner_alt->set_position(base.position_offset);
        }
        FVector polar_move_end;
        polar(polar_move_end,
              (instruction->operand_flags & anm_variable_operand::third) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[2]),
              (instruction->operand_flags & anm_variable_operand::fourth) != 0
                  ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3])
                  : (reinterpret_cast<float*>(&instruction->first_operand)[3]));

        polar_move_end.z = 0.0f;
        auto* local_end_owner = &base.position_interpolation;
        local_end_owner->set_end(*reinterpret_cast<const FVector*>(&polar_move_end));
        base.position_interpolation.reset_timer();
        break;
      }
      case anm_opcode::interpolate_position_hermite: {
        float bezier_end_tangent_z;
        FVector bezier_start_tangent;
        FVector bezier_end_tangent;

        float bezier_end_tangent_y;
        float bezier_end_tangent_x;
        float bezier_start_tangent_z;
        float bezier_start_tangent_y;
        bezier_start_tangent.x = (instruction->operand_flags & anm_variable_operand::second) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1])
            : (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          bezier_start_tangent_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          bezier_start_tangent_y = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        bezier_start_tangent.y = bezier_start_tangent_y;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          bezier_start_tangent_z = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          bezier_start_tangent_z = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        bezier_start_tangent.z = bezier_start_tangent_z;
        if ((instruction->operand_flags & anm_variable_operand::eighth) != 0) {
          bezier_end_tangent_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[7]);
        }
        else {
          bezier_end_tangent_x = (reinterpret_cast<float*>(&instruction->first_operand)[7]);
        }
        bezier_end_tangent.x = bezier_end_tangent_x;
        if ((instruction->operand_flags & anm_variable_operand::ninth) != 0) {
          bezier_end_tangent_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[8]);
        }
        else {
          bezier_end_tangent_y = (reinterpret_cast<float*>(&instruction->first_operand)[8]);
        }
        bezier_end_tangent.y = bezier_end_tangent_y;
        if ((instruction->operand_flags & anm_variable_operand::tenth) != 0) {
          bezier_end_tangent_z = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[9]);
        }
        else {
          bezier_end_tangent_z = (reinterpret_cast<float*>(&instruction->first_operand)[9]);
        }
        bezier_end_tangent.z = bezier_end_tangent_z;

        base.position_interpolation.set_duration(
            (instruction->operand_flags & anm_variable_operand::first) != 0
                ? this->integer_value((&instruction->first_operand)[0])
                : (&instruction->first_operand)[0]);

        base.position_interpolation.set_tangent_start(*reinterpret_cast<const FVector*>(&bezier_start_tangent));

        base.position_interpolation.set_tangent_end(*reinterpret_cast<const FVector*>(&bezier_end_tangent));

        base.position_interpolation.set_mode(easing_mode::hermite);
        if ((base.flags.state_flags >> anm_state_flag::position_writes_offset_bit & 1) == 0) {

          reinterpret_cast<Motion*>(&base.position_interpolation.start)->set_position(base.position);
        }
        else {

          reinterpret_cast<Motion*>(&base.position_interpolation.start)->set_position(base.position_offset);
        }

        {
          base.position_interpolation.set_end({
              (instruction->operand_flags & anm_variable_operand::fifth) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[4])
                    : reinterpret_cast<float*>(&instruction->first_operand)[4],
              (instruction->operand_flags & anm_variable_operand::sixth) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[5])
                    : reinterpret_cast<float*>(&instruction->first_operand)[5],
              (instruction->operand_flags & anm_variable_operand::seventh) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[6])
                    : reinterpret_cast<float*>(&instruction->first_operand)[6]});
        }
        base.position_interpolation.reset_timer();
        break;
      }
      case anm_opcode::interpolate_color: {
        std::uint32_t rgb_fade_mode;
        std::uint32_t rgb_fade_duration;
        Color3 current_color(base.color_channels.red,base.color_channels.green,base.color_channels.blue);
        Color3 target_color(
            static_cast<std::uint8_t>((instruction->operand_flags & anm_variable_operand::third) != 0
                ? this->integer_value((&instruction->first_operand)[2])
                : (&instruction->first_operand)[2]),
            static_cast<std::uint8_t>((instruction->operand_flags & anm_variable_operand::fourth) != 0
                ? this->integer_value((&instruction->first_operand)[3])
                : (&instruction->first_operand)[3]),
            static_cast<std::uint8_t>((instruction->operand_flags & anm_variable_operand::fifth) != 0
                ? this->integer_value((&instruction->first_operand)[4])
                : (&instruction->first_operand)[4]));
        rgb_fade_mode = static_cast<std::uint8_t>((&instruction->first_operand)[1]);
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rgb_fade_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          rgb_fade_duration = (&instruction->first_operand)[0];
        }
        this->interpolate_primary_rgb(
            rgb_fade_duration,rgb_fade_mode,current_color,target_color);
        break;
      }
      case anm_opcode::interpolate_alpha: {
        std::uint32_t alpha_fade_mode;
        std::uint32_t alpha_fade_duration;
        std::uint32_t alpha_fade_target;
        std::uint8_t alpha_fade_start;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          alpha_fade_target = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          alpha_fade_target = (&instruction->first_operand)[2];
        }
        alpha_fade_start = base.color_channels.alpha;
        alpha_fade_mode = static_cast<std::uint8_t>((&instruction->first_operand)[1]);
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          alpha_fade_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          alpha_fade_duration = (&instruction->first_operand)[0];
        }
        this->fade_alpha(alpha_fade_duration, alpha_fade_mode, alpha_fade_start, (std::uint8_t)alpha_fade_target);
        break;
      }
      case anm_opcode::interpolate_secondary_color: {
        std::uint32_t secondary_rgb_fade_mode;
        std::uint32_t secondary_rgb_fade_duration;
        Color3 current_color(base.secondary_color_channels.red,base.secondary_color_channels.green,base.secondary_color_channels.blue);
        Color3 target_color(
            static_cast<std::uint8_t>((instruction->operand_flags & anm_variable_operand::third) != 0
                ? this->integer_value((&instruction->first_operand)[2])
                : (&instruction->first_operand)[2]),
            static_cast<std::uint8_t>((instruction->operand_flags & anm_variable_operand::fourth) != 0
                ? this->integer_value((&instruction->first_operand)[3])
                : (&instruction->first_operand)[3]),
            static_cast<std::uint8_t>((instruction->operand_flags & anm_variable_operand::fifth) != 0
                ? this->integer_value((&instruction->first_operand)[4])
                : (&instruction->first_operand)[4]));
        secondary_rgb_fade_mode = static_cast<std::uint8_t>((&instruction->first_operand)[1]);
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          secondary_rgb_fade_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          secondary_rgb_fade_duration = (&instruction->first_operand)[0];
        }
        this->interpolate_rgb(
            secondary_rgb_fade_duration,secondary_rgb_fade_mode,current_color,target_color);
        break;
      }
      case anm_opcode::interpolate_secondary_alpha: {
        std::uint32_t secondary_alpha_fade_mode;
        std::uint32_t secondary_alpha_fade_duration;
        std::uint32_t secondary_alpha_fade_target;
        std::uint8_t secondary_alpha_fade_start;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          secondary_alpha_fade_target = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          secondary_alpha_fade_target = (&instruction->first_operand)[2];
        }
        secondary_alpha_fade_start = base.secondary_color_channels.alpha;
        secondary_alpha_fade_mode = static_cast<std::uint8_t>((&instruction->first_operand)[1]);
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          secondary_alpha_fade_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          secondary_alpha_fade_duration = (&instruction->first_operand)[0];
        }
        this->interpolate_secondary_alpha(secondary_alpha_fade_duration, secondary_alpha_fade_mode, secondary_alpha_fade_start, (std::uint8_t)secondary_alpha_fade_target);
        break;
      }
      case anm_opcode::interpolate_rotation: {

        {
          base.rotation_interpolation.set_duration(
              (instruction->operand_flags & anm_variable_operand::first) != 0
                  ? this->integer_value((&instruction->first_operand)[0])
                  : (&instruction->first_operand)[0]);

          auto* local_tangent_start_owner = &base.rotation_interpolation;
          local_tangent_start_owner->set_tangent_start(animation_zero_tangent);

          auto* local_tangent_end_owner = &base.rotation_interpolation;
          local_tangent_end_owner->set_tangent_end(animation_zero_tangent);

          auto* local_mode_owner = &base.rotation_interpolation;
          local_mode_owner->set_mode((&instruction->first_operand)[1]);
          Motion* local_start_owner = reinterpret_cast<Motion*>(&base.rotation_interpolation.start);
          local_start_owner->set_position(base.rotation);
        }
        {
          base.rotation_interpolation.set_end({
              (instruction->operand_flags & anm_variable_operand::third) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
                    : reinterpret_cast<float*>(&instruction->first_operand)[2],
              (instruction->operand_flags & anm_variable_operand::fourth) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3])
                    : reinterpret_cast<float*>(&instruction->first_operand)[3],
              (instruction->operand_flags & anm_variable_operand::fifth) != 0
                    ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[4])
                    : reinterpret_cast<float*>(&instruction->first_operand)[4]});
        }
        base.rotation_interpolation.reset_timer();
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::rotation_dirty;
        break;
      }
      case anm_opcode::interpolate_rotation_z: {

        auto* local_duration_owner = &base.rotation_z_interpolation;

        local_duration_owner->set_duration(
            (instruction->operand_flags & anm_variable_operand::first) != 0
                ? this->integer_value((&instruction->first_operand)[0])
                : (&instruction->first_operand)[0]);

        base.rotation_z_interpolation.set_tangent_start(Angle(0.0f));
        base.rotation_z_interpolation.set_tangent_end(Angle(0.0f));

        reinterpret_cast<FloatInterpolation*>(&base.rotation_z_interpolation)->set_mode((&instruction->first_operand)[1]);

        base.rotation_z_interpolation.set_start(Angle(base.rotation.z));

        base.rotation_z_interpolation.set_end(Angle(
            (instruction->operand_flags & anm_variable_operand::third) != 0
                ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
                : reinterpret_cast<float*>(&instruction->first_operand)[2]));
        reinterpret_cast<FloatInterpolation*>(&base.rotation_z_interpolation)->reset_timer();
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::rotation_dirty;
        break;
      }
      case anm_opcode::interpolate_scale: {
        // The target scale is a temporary bound to the final reference argument.

        float target_scale_x;
        float target_scale_y;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          target_scale_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          target_scale_x = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          target_scale_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          target_scale_y = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        {
          this->interpolate_scale_range(
              (instruction->operand_flags & anm_variable_operand::first) != 0
                  ? this->integer_value((&instruction->first_operand)[0])
                  : (&instruction->first_operand)[0],
              static_cast<std::uint8_t>((&instruction->first_operand)[1]),
              base.scale,
              {target_scale_x,target_scale_y});
        }
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::interpolate_secondary_scale: {

        float target_secondary_scale_x;
        float target_secondary_scale_y;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          target_secondary_scale_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          target_secondary_scale_x = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          target_secondary_scale_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          target_secondary_scale_y = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        {
          this->interpolate_secondary_scale(
              (instruction->operand_flags & anm_variable_operand::first) != 0
                  ? this->integer_value((&instruction->first_operand)[0])
                  : (&instruction->first_operand)[0],
              static_cast<std::uint8_t>((&instruction->first_operand)[1]),
              base.secondary_scale,
              {target_secondary_scale_x,target_secondary_scale_y});
        }
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_dirty;
        break;
      }
      case anm_opcode::interpolate_uv_scale: {

        float target_uv_scale_x;
        float target_uv_scale_y;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          target_uv_scale_x = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          target_uv_scale_x = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          target_uv_scale_y = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          target_uv_scale_y = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        {
          this->interpolate_uv_scale(
              (instruction->operand_flags & anm_variable_operand::first) != 0
                  ? this->integer_value((&instruction->first_operand)[0])
                  : (&instruction->first_operand)[0],
              static_cast<std::uint8_t>((&instruction->first_operand)[1]),
              base.uv_scale,
              {target_uv_scale_x,target_uv_scale_y});
        }
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::uv_scale_dirty;
        break;
      }
      case anm_opcode::interpolate_u_scroll_speed: {

        std::uint32_t u_scroll_fade_duration;

        auto* local_duration_owner = &base.u_scroll_speed_interpolation;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          u_scroll_fade_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          u_scroll_fade_duration = (&instruction->first_operand)[0];
        }
        { local_duration_owner->set_duration(u_scroll_fade_duration); }

        auto* local_tangent_start_owner = &base.u_scroll_speed_interpolation;
        { local_tangent_start_owner->set_tangent_start(0.0f); }

        auto* local_tangent_end_owner = &base.u_scroll_speed_interpolation;
        { local_tangent_end_owner->set_tangent_end(0.0f); }

        auto* local_mode_owner = &base.u_scroll_speed_interpolation;
        local_mode_owner->set_mode((&instruction->first_operand)[1]);

        auto* local_start_owner = &base.u_scroll_speed_interpolation;
        { local_start_owner->set_start(*&base.u_scroll_speed); }

        auto* local_end_owner = &base.u_scroll_speed_interpolation;
        // set_end takes const T&; the conditional produces a temporary that
        // binds to it.
        { local_end_owner->set_end((instruction->operand_flags & anm_variable_operand::third) != 0
              ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
              : (reinterpret_cast<float*>(&instruction->first_operand)[2])); }
        base.u_scroll_speed_interpolation.reset_timer();
        break;
      }
      case anm_opcode::interpolate_v_scroll_speed: {

        auto* v_scroll_interpolation = &base.v_scroll_speed_interpolation;
        std::uint32_t v_scroll_fade_duration;

        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          v_scroll_fade_duration = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          v_scroll_fade_duration = (&instruction->first_operand)[0];
        }
        { v_scroll_interpolation->set_duration(v_scroll_fade_duration); }

        auto* local_tangent_start_owner = &base.v_scroll_speed_interpolation;
        { local_tangent_start_owner->set_tangent_start(0.0f); }

        auto* local_tangent_end_owner = &base.v_scroll_speed_interpolation;
        { local_tangent_end_owner->set_tangent_end(0.0f); }

        auto* local_mode_owner = &base.v_scroll_speed_interpolation;
        local_mode_owner->set_mode((&instruction->first_operand)[1]);

        auto* local_start_owner = &base.v_scroll_speed_interpolation;
        { local_start_owner->set_start(*&base.v_scroll_speed); }

        auto* local_end_owner = &base.v_scroll_speed_interpolation;
        // Same const-reference temporary as above.
        { local_end_owner->set_end((instruction->operand_flags & anm_variable_operand::third) != 0
              ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
              : (reinterpret_cast<float*>(&instruction->first_operand)[2])); }
        base.v_scroll_speed_interpolation.reset_timer();
        break;
      }
      case anm_opcode::set_draw_mode: {
        base.flags.modes.animation_mode = static_cast<std::uint8_t>((&instruction->first_operand)[0]);
        base.flags.render_bits.texture_combine_mode = anm_texture_combine_mode::modulate;
        break;
      }
      case anm_opcode::adopt_entity_position: {
        base.position = entity_position;
        entity_position.x = 0.0f;
        entity_position.y = 0.0f;
        entity_position.z = 0.0f;
        break;
      }
      case anm_opcode::set_textured_circle: {
        std::uint32_t texture_circle_segment_count;
        base.flags.modes.animation_mode = anm_draw_mode::textured_circle;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          texture_circle_segment_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          texture_circle_segment_count = (&instruction->first_operand)[0];
        }
        this->allocate_geometry(texture_circle_segment_count * sizeof(sprtVERTEXC) * 2);
        break;
      }
      case anm_opcode::set_textured_ring_mesh: {
        std::uint32_t textured_mesh_segment_count;
        base.flags.modes.animation_mode = anm_draw_mode::textured_ring_mesh;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          textured_mesh_segment_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          textured_mesh_segment_count = (&instruction->first_operand)[0];
        }
        this->allocate_geometry(textured_mesh_segment_count * sizeof(sprtVERTEXC) * 2);
        base.variables.int_var0 = (instruction->operand_flags & anm_variable_operand::first) != 0
            ? this->integer_value((&instruction->first_operand)[0])
            : (&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::set_textured_triangle_3d: {
        base.flags.modes.animation_mode = anm_draw_mode::textured_triangle_3d_fog;
        this->allocate_geometry(0x54);
        base.variables.float_var0 = (instruction->operand_flags & anm_variable_operand::first) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0])
            : (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        break;
      }
      case anm_opcode::set_textured_arc_even: {
        std::uint32_t texture_arc_even_segment_count;
        base.flags.modes.animation_mode = anm_draw_mode::textured_arc_even;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          texture_arc_even_segment_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          texture_arc_even_segment_count = (&instruction->first_operand)[0];
        }
        this->allocate_geometry(texture_arc_even_segment_count * sizeof(sprtVERTEXC) * 2);
        break;
      }
      case anm_opcode::set_textured_arc: {
        std::uint32_t texture_arc_segment_count;
        base.flags.modes.animation_mode = anm_draw_mode::textured_arc;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          texture_arc_segment_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          texture_arc_segment_count = (&instruction->first_operand)[0];
        }
        this->allocate_geometry(texture_arc_segment_count * sizeof(sprtVERTEXC) * 2);
        break;
      }
      case anm_opcode::set_textured_cylinder: {
        std::uint32_t texture_cylinder_segment_count;
        base.flags.modes.animation_mode = anm_draw_mode::textured_cylinder;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          texture_cylinder_segment_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          texture_cylinder_segment_count = (&instruction->first_operand)[0];
        }
        this->allocate_geometry(texture_cylinder_segment_count * sizeof(SpriteWorldTexturedVertex) * 2);
        break;
      }
      case anm_opcode::set_textured_ring_3d: {
        std::uint32_t texture_ring_segment_count;
        base.flags.modes.animation_mode = anm_draw_mode::textured_ring_3d;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          texture_ring_segment_count = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          texture_ring_segment_count = (&instruction->first_operand)[0];
        }
        this->allocate_geometry(texture_ring_segment_count * sizeof(SpriteWorldTexturedVertex) * 2);
        break;
      }
      case anm_opcode::capture_screen_uv: {
        FVector corners[4];
        this->project_corners(corners);
        normalize_coordinates(&base.uv_corners[0],&corners[0]);
        normalize_coordinates(&base.uv_corners[1],&corners[1]);
        normalize_coordinates(&base.uv_corners[2],&corners[2]);
        normalize_coordinates(&base.uv_corners[3],&corners[3]);
        base.uv_size.x=base.uv_corners[1].x-base.uv_corners[0].x;
        base.uv_size.y=base.uv_corners[2].y-base.uv_corners[0].y;
        break;
      }
      case anm_opcode::set_continuous_screen_uv: {
        std::uint32_t continuous_screen_uv_value;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          continuous_screen_uv_value = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          continuous_screen_uv_value = (&instruction->first_operand)[0];
        }
        base.flags.state_bits.continuous_screen_uv = static_cast<std::uint8_t>(continuous_screen_uv_value);
        break;
      }
      case anm_opcode::set_shape_rect: {
        float rect_height;
        float rect_width;
        base.flags.modes.animation_mode = anm_draw_mode::rect;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rect_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          rect_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = rect_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          rect_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          rect_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = rect_height;
        break;
      }
      case anm_opcode::set_shape_rect_gradient: {
        float gradient_rect_height;
        float gradient_rect_width;
        base.flags.modes.animation_mode = anm_draw_mode::rect_gradient;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          gradient_rect_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          gradient_rect_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = gradient_rect_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          gradient_rect_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          gradient_rect_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = gradient_rect_height;
        break;
      }
      case anm_opcode::set_shape_rect_outline: {
        float outlined_rect_height;
        float outlined_rect_width;
        base.flags.modes.animation_mode = anm_draw_mode::rect_outline;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          outlined_rect_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          outlined_rect_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = outlined_rect_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          outlined_rect_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          outlined_rect_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = outlined_rect_height;
        break;
      }
      case anm_opcode::set_shape_rect_outline_gradient: {
        float gradient_outlined_rect_height;
        float gradient_outlined_rect_width;
        base.flags.modes.animation_mode = anm_draw_mode::rect_outline_gradient;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          gradient_outlined_rect_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          gradient_outlined_rect_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = gradient_outlined_rect_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          gradient_outlined_rect_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          gradient_outlined_rect_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = gradient_outlined_rect_height;
        break;
      }
      case anm_opcode::set_shape_line: {
        float line_height;
        float line_length;
        base.flags.modes.animation_mode = anm_draw_mode::line;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          line_length = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          line_length = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = line_length;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          line_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          line_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = line_height;
        break;
      }
      case anm_opcode::set_shape_rect_closed_strip: {
        float closed_strip_rect_height;
        float closed_strip_rect_width;
        base.flags.modes.animation_mode = anm_draw_mode::rect_closed_strip;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          closed_strip_rect_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          closed_strip_rect_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = closed_strip_rect_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          closed_strip_rect_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          closed_strip_rect_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = closed_strip_rect_height;
        break;
      }
      case anm_opcode::set_shape_polygon: {
        std::uint32_t polygon_segment_count;
        float polygon_radius;
        base.flags.modes.animation_mode = anm_draw_mode::polygon;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          polygon_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          polygon_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = polygon_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          polygon_segment_count = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          polygon_segment_count = (&instruction->first_operand)[1];
        }
        base.variables.int_var0 = polygon_segment_count;
        break;
      }
      case anm_opcode::set_shape_rounded_fan: {
        std::uint32_t rounded_fan_segment_count;
        float rounded_fan_corner_radius;
        float rounded_fan_height;
        float rounded_fan_width;
        base.flags.modes.animation_mode = anm_draw_mode::rounded_fan;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rounded_fan_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          rounded_fan_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = rounded_fan_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          rounded_fan_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          rounded_fan_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = rounded_fan_height;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          rounded_fan_corner_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          rounded_fan_corner_radius = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        base.variables.float_var0 = rounded_fan_corner_radius;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          rounded_fan_segment_count = this->integer_value((&instruction->first_operand)[3]);
        }
        else {
          rounded_fan_segment_count = (&instruction->first_operand)[3];
        }
        base.variables.int_var0 = rounded_fan_segment_count;
        break;
      }
      case anm_opcode::set_shape_rounded_outline: {
        std::uint32_t rounded_line_segment_count;
        float rounded_line_corner_radius;
        float rounded_line_height;
        float rounded_line_width;
        base.flags.modes.animation_mode = anm_draw_mode::rounded_outline;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rounded_line_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          rounded_line_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = rounded_line_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          rounded_line_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          rounded_line_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = rounded_line_height;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          rounded_line_corner_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          rounded_line_corner_radius = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        base.variables.float_var0 = rounded_line_corner_radius;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          rounded_line_segment_count = this->integer_value((&instruction->first_operand)[3]);
        }
        else {
          rounded_line_segment_count = (&instruction->first_operand)[3];
        }
        base.variables.int_var0 = rounded_line_segment_count;
        break;
      }
      case anm_opcode::set_shape_rounded_ring: {
        std::uint32_t rounded_ring_segment_count;
        float rounded_ring_band_width;
        float rounded_ring_corner_radius;
        float rounded_ring_height;
        float rounded_ring_width;
        base.flags.modes.animation_mode = anm_draw_mode::rounded_ring;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rounded_ring_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          rounded_ring_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = rounded_ring_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          rounded_ring_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          rounded_ring_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = rounded_ring_height;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          rounded_ring_corner_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          rounded_ring_corner_radius = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        base.variables.float_var0 = rounded_ring_corner_radius;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          rounded_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          rounded_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        base.variables.float_var1 = rounded_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::fifth) != 0) {
          rounded_ring_segment_count = this->integer_value((&instruction->first_operand)[4]);
        }
        else {
          rounded_ring_segment_count = (&instruction->first_operand)[4];
        }
        base.variables.int_var0 = rounded_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_rounded_ring_outer: {
        std::uint32_t outer_rounded_ring_segment_count;
        float outer_rounded_ring_band_width;
        float outer_rounded_ring_corner_radius;
        float outer_rounded_ring_height;
        float outer_rounded_ring_width;
        base.flags.modes.animation_mode = anm_draw_mode::rounded_ring_outer;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          outer_rounded_ring_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          outer_rounded_ring_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = outer_rounded_ring_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          outer_rounded_ring_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          outer_rounded_ring_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = outer_rounded_ring_height;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          outer_rounded_ring_corner_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          outer_rounded_ring_corner_radius = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        base.variables.float_var0 = outer_rounded_ring_corner_radius;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          outer_rounded_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          outer_rounded_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        base.variables.float_var1 = outer_rounded_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::fifth) != 0) {
          outer_rounded_ring_segment_count = this->integer_value((&instruction->first_operand)[4]);
        }
        else {
          outer_rounded_ring_segment_count = (&instruction->first_operand)[4];
        }
        base.variables.int_var0 = outer_rounded_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_rounded_ring_inner: {
        std::uint32_t inner_rounded_ring_segment_count;
        float inner_rounded_ring_band_width;
        float inner_rounded_ring_corner_radius;
        float inner_rounded_ring_height;
        float inner_rounded_ring_width;
        base.flags.modes.animation_mode = anm_draw_mode::rounded_ring_inner;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          inner_rounded_ring_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          inner_rounded_ring_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = inner_rounded_ring_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          inner_rounded_ring_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          inner_rounded_ring_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = inner_rounded_ring_height;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          inner_rounded_ring_corner_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          inner_rounded_ring_corner_radius = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        base.variables.float_var0 = inner_rounded_ring_corner_radius;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          inner_rounded_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          inner_rounded_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        base.variables.float_var1 = inner_rounded_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::fifth) != 0) {
          inner_rounded_ring_segment_count = this->integer_value((&instruction->first_operand)[4]);
        }
        else {
          inner_rounded_ring_segment_count = (&instruction->first_operand)[4];
        }
        base.variables.int_var0 = inner_rounded_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_polygon_outline: {
        std::uint32_t polygon_outline_segment_count;
        float polygon_outline_radius;
        base.flags.modes.animation_mode = anm_draw_mode::polygon_outline;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          polygon_outline_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          polygon_outline_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = polygon_outline_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          polygon_outline_segment_count = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          polygon_outline_segment_count = (&instruction->first_operand)[1];
        }
        base.variables.int_var0 = polygon_outline_segment_count;
        break;
      }
      case anm_opcode::set_shape_ring: {
        std::uint32_t ring_segment_count;
        float ring_band_width;
        float ring_radius;
        base.flags.modes.animation_mode = anm_draw_mode::ring;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          ring_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          ring_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = ring_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          ring_segment_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          ring_segment_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_ring_outer: {
        std::uint32_t outer_ring_segment_count;
        float outer_ring_band_width;
        float outer_ring_radius;
        base.flags.modes.animation_mode = anm_draw_mode::ring_outer;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          outer_ring_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          outer_ring_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = outer_ring_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          outer_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          outer_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = outer_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          outer_ring_segment_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          outer_ring_segment_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = outer_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_ring_inner: {
        std::uint32_t inner_ring_segment_count;
        float inner_ring_band_width;
        float inner_ring_radius;
        base.flags.modes.animation_mode = anm_draw_mode::ring_inner;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          inner_ring_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          inner_ring_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = inner_ring_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          inner_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          inner_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = inner_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          inner_ring_segment_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          inner_ring_segment_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = inner_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_ellipse_fan: {
        std::uint32_t elliptic_fan_segment_count;
        float elliptic_fan_radius;
        base.flags.modes.animation_mode = anm_draw_mode::ellipse_fan;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          elliptic_fan_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          elliptic_fan_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = elliptic_fan_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          elliptic_fan_segment_count = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          elliptic_fan_segment_count = (&instruction->first_operand)[1];
        }
        base.variables.int_var0 = elliptic_fan_segment_count;
        break;
      }
      case anm_opcode::set_shape_ellipse_outline: {
        std::uint32_t elliptic_line_segment_count;
        float elliptic_line_radius;
        base.flags.modes.animation_mode = anm_draw_mode::ellipse_outline;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          elliptic_line_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          elliptic_line_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = elliptic_line_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          elliptic_line_segment_count = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          elliptic_line_segment_count = (&instruction->first_operand)[1];
        }
        base.variables.int_var0 = elliptic_line_segment_count;
        break;
      }
      case anm_opcode::set_shape_rotated_ring: {
        std::uint32_t rotated_ring_segment_count;
        float rotated_ring_band_width;
        float rotated_ring_radius;
        base.flags.modes.animation_mode = anm_draw_mode::rotated_ring;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          rotated_ring_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          rotated_ring_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = rotated_ring_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          rotated_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          rotated_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = rotated_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          rotated_ring_segment_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          rotated_ring_segment_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = rotated_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_rotated_ring_outer: {
        std::uint32_t outer_rotated_ring_segment_count;
        float outer_rotated_ring_band_width;
        float outer_rotated_ring_radius;
        base.flags.modes.animation_mode = anm_draw_mode::rotated_ring_outer;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          outer_rotated_ring_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          outer_rotated_ring_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = outer_rotated_ring_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          outer_rotated_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          outer_rotated_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = outer_rotated_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          outer_rotated_ring_segment_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          outer_rotated_ring_segment_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = outer_rotated_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_rotated_ring_inner: {
        std::uint32_t inner_rotated_ring_segment_count;
        float inner_rotated_ring_band_width;
        float inner_rotated_ring_radius;
        base.flags.modes.animation_mode = anm_draw_mode::rotated_ring_inner;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          inner_rotated_ring_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          inner_rotated_ring_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = inner_rotated_ring_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          inner_rotated_ring_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          inner_rotated_ring_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = inner_rotated_ring_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          inner_rotated_ring_segment_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          inner_rotated_ring_segment_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = inner_rotated_ring_segment_count;
        break;
      }
      case anm_opcode::set_shape_alternating_fan: {
        std::uint32_t alternating_fan_point_count;
        float alternating_fan_radius;
        base.flags.modes.animation_mode = anm_draw_mode::alternating_fan;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          alternating_fan_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          alternating_fan_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = alternating_fan_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          alternating_fan_point_count = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          alternating_fan_point_count = (&instruction->first_operand)[1];
        }
        base.variables.int_var0 = alternating_fan_point_count << 1;
        break;
      }
      case anm_opcode::set_shape_alternating_outline: {
        std::uint32_t alternating_line_point_count;
        float alternating_line_radius;
        base.flags.modes.animation_mode = anm_draw_mode::alternating_outline;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          alternating_line_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          alternating_line_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = alternating_line_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          alternating_line_point_count = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          alternating_line_point_count = (&instruction->first_operand)[1];
        }
        base.variables.int_var0 = alternating_line_point_count << 1;
        break;
      }
      case anm_opcode::set_shape_alternating_strip: {
        std::uint32_t alternating_strip_point_count;
        float alternating_strip_band_width;
        float alternating_strip_radius;
        base.flags.modes.animation_mode = anm_draw_mode::alternating_strip;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          alternating_strip_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          alternating_strip_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = alternating_strip_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          alternating_strip_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          alternating_strip_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = alternating_strip_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          alternating_strip_point_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          alternating_strip_point_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = alternating_strip_point_count << 1;
        break;
      }
      case anm_opcode::set_shape_alternating_strip_outer: {
        std::uint32_t outer_alternating_strip_point_count;
        float outer_alternating_strip_band_width;
        float outer_alternating_strip_radius;
        base.flags.modes.animation_mode = anm_draw_mode::alternating_strip_outer;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          outer_alternating_strip_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          outer_alternating_strip_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = outer_alternating_strip_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          outer_alternating_strip_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          outer_alternating_strip_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = outer_alternating_strip_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          outer_alternating_strip_point_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          outer_alternating_strip_point_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = outer_alternating_strip_point_count << 1;
        break;
      }
      case anm_opcode::set_shape_alternating_strip_inner: {
        std::uint32_t inner_alternating_strip_point_count;
        float inner_alternating_strip_band_width;
        float inner_alternating_strip_radius;
        base.flags.modes.animation_mode = anm_draw_mode::alternating_strip_inner;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          inner_alternating_strip_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          inner_alternating_strip_radius = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = inner_alternating_strip_radius;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          inner_alternating_strip_band_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          inner_alternating_strip_band_width = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = inner_alternating_strip_band_width;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          inner_alternating_strip_point_count = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          inner_alternating_strip_point_count = (&instruction->first_operand)[2];
        }
        base.variables.int_var0 = inner_alternating_strip_point_count << 1;
        break;
      }
      case anm_opcode::set_shape_triangle: {
        float triangle_height;
        float triangle_width;
        base.flags.modes.animation_mode = anm_draw_mode::triangle;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          triangle_width = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          triangle_width = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        base.sprite_size.x = triangle_width;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          triangle_height = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          triangle_height = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        base.sprite_size.y = triangle_height;
        break;
      }
      case anm_opcode::set_shape_point: {
        base.flags.modes.animation_mode = anm_draw_mode::point;
        break;
      }
      case anm_opcode::set_detached_from_root: {
        std::uint32_t detached_from_root_value;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          detached_from_root_value = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          detached_from_root_value = (&instruction->first_operand)[0];
        }
        base.flags.state_bits.detached_from_root = static_cast<std::uint8_t>(detached_from_root_value);
        break;
      }
      case anm_opcode::set_texture_address_modes: {
        std::uint32_t address_mode_v_value;
        std::uint32_t address_mode_u_value;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          address_mode_u_value = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          address_mode_u_value = (&instruction->first_operand)[0];
        }
        base.flags.orientation_bits.address_mode_u = static_cast<std::uint8_t>(address_mode_u_value);
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          address_mode_v_value = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          address_mode_v_value = (&instruction->first_operand)[1];
        }
        base.flags.script_bits.address_mode_v = static_cast<std::uint8_t>(address_mode_v_value);
        break;
      }
      case anm_opcode::set_scale_mode: {
        std::uint32_t new_scale_mode;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          new_scale_mode = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          new_scale_mode = (&instruction->first_operand)[0];
        }
        base.flags.scale_mode = (std::uint8_t)new_scale_mode;
        base.flags.state_flags = base.flags.state_flags | anm_state_flag::scale_mode_explicit;
        break;
      }
      case anm_opcode::set_inherit_root_rotation: {
        std::uint32_t inherit_root_rotation_value;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          inherit_root_rotation_value = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          inherit_root_rotation_value = (&instruction->first_operand)[0];
        }
        base.flags.state_bits.inherit_root_rotation = static_cast<std::uint8_t>(inherit_root_rotation_value);
        break;
      }
      case anm_opcode::set_inherit_root_scale: {
        std::uint32_t inherit_root_scale_value;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          inherit_root_scale_value = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          inherit_root_scale_value = (&instruction->first_operand)[0];
        }
        base.flags.state_bits.inherit_root_scale = static_cast<std::uint8_t>(inherit_root_scale_value);
        break;
      }
      case anm_opcode::set_int: {
        std::uint32_t int_set_value;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_set_value = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_set_value = (&instruction->first_operand)[1];
        }
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = int_set_value;
        break;
      }
      case anm_opcode::set_float: {
        float float_set_value;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_set_value = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_set_value = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_set_value;
        break;
      }
      case anm_opcode::set_int_sum: {
        std::uint32_t int_sum_rhs;
        std::uint32_t int_sum_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_sum_lhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_sum_lhs = (&instruction->first_operand)[1];
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          int_sum_rhs = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          int_sum_rhs = (&instruction->first_operand)[2];
        }
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = int_sum_lhs + int_sum_rhs;
        break;
      }
      case anm_opcode::set_float_sum: {
        float float_sum_rhs;
        float float_sum_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_sum_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_sum_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          float_sum_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          float_sum_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_sum_lhs + float_sum_rhs;
        break;
      }
      case anm_opcode::set_int_difference: {
        std::uint32_t int_difference_rhs;
        std::uint32_t int_difference_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_difference_lhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_difference_lhs = (&instruction->first_operand)[1];
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          int_difference_rhs = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          int_difference_rhs = (&instruction->first_operand)[2];
        }
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = int_difference_lhs - int_difference_rhs;
        break;
      }
      case anm_opcode::set_float_difference: {
        float float_difference_rhs;
        float float_difference_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_difference_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_difference_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          float_difference_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          float_difference_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_difference_lhs - float_difference_rhs;
        break;
      }
      case anm_opcode::set_int_product: {
        std::uint32_t int_product_rhs;
        std::uint32_t int_product_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_product_lhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_product_lhs = (&instruction->first_operand)[1];
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          int_product_rhs = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          int_product_rhs = (&instruction->first_operand)[2];
        }
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = int_product_lhs * int_product_rhs;
        break;
      }
      case anm_opcode::set_float_product: {
        float float_product_rhs;
        float float_product_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_product_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_product_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          float_product_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          float_product_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_product_lhs * float_product_rhs;
        break;
      }
      case anm_opcode::set_int_quotient: {
        std::uint32_t int_quotient_rhs;
        std::uint32_t int_quotient_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_quotient_lhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_quotient_lhs = (&instruction->first_operand)[1];
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          int_quotient_rhs = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          int_quotient_rhs = (&instruction->first_operand)[2];
        }
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = (int)int_quotient_lhs / (int)int_quotient_rhs;
        break;
      }
      case anm_opcode::set_float_quotient: {
        float float_quotient_rhs;
        float float_quotient_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_quotient_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_quotient_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          float_quotient_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          float_quotient_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_quotient_lhs / float_quotient_rhs;
        break;
      }
      case anm_opcode::set_int_remainder: {
        std::uint32_t int_remainder_rhs;
        std::uint32_t int_remainder_lhs;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_remainder_lhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_remainder_lhs = (&instruction->first_operand)[1];
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          int_remainder_rhs = this->integer_value((&instruction->first_operand)[2]);
        }
        else {
          int_remainder_rhs = (&instruction->first_operand)[2];
        }
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = (int)int_remainder_lhs % (int)int_remainder_rhs;
        break;
      }
      case anm_opcode::set_float_remainder: {
        float float_remainder_result;
        float float_remainder_lhs;
        float float_remainder_rhs;
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          float_remainder_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          float_remainder_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_remainder_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_remainder_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        float_remainder_result = scalar_math::floating_remainder(float_remainder_lhs,float_remainder_rhs);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_remainder_result;
        break;
      }
      case anm_opcode::add_int: {
        int *int_add_target;
        std::uint32_t int_add_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_add_operand = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_add_operand = (&instruction->first_operand)[1];
        }
        int_add_target = this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *int_add_target = *int_add_target + int_add_operand;
        break;
      }
      case anm_opcode::add_float: {
        float *float_add_target;
        float float_add_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_add_operand = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_add_operand = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        float_add_target = this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *float_add_target = *float_add_target + float_add_operand;
        break;
      }
      case anm_opcode::subtract_int: {
        int *int_subtract_target;
        std::uint32_t int_subtract_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_subtract_operand = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_subtract_operand = (&instruction->first_operand)[1];
        }
        int_subtract_target = this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *int_subtract_target = *int_subtract_target - int_subtract_operand;
        break;
      }
      case anm_opcode::subtract_float: {
        float *float_subtract_target;
        float float_subtract_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_subtract_operand = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_subtract_operand = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        float_subtract_target = this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *float_subtract_target = *float_subtract_target - float_subtract_operand;
        break;
      }
      case anm_opcode::multiply_int: {
        int *int_multiply_target;
        std::uint32_t int_multiply_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_multiply_operand = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_multiply_operand = (&instruction->first_operand)[1];
        }
        int_multiply_target = this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *int_multiply_target = *int_multiply_target * int_multiply_operand;
        break;
      }
      case anm_opcode::multiply_float: {
        float *float_multiply_target;
        float float_multiply_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_multiply_operand = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_multiply_operand = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        float_multiply_target = this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *float_multiply_target = *float_multiply_target * float_multiply_operand;
        break;
      }
      case anm_opcode::divide_int: {
        int *int_divide_target;
        std::uint32_t int_divide_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_divide_operand = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_divide_operand = (&instruction->first_operand)[1];
        }
        int_divide_target = this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *int_divide_target = *int_divide_target / (int)int_divide_operand;
        break;
      }
      case anm_opcode::divide_float: {
        float *float_divide_target;
        float float_divide_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_divide_operand = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_divide_operand = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        float_divide_target = this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *float_divide_target = *float_divide_target / float_divide_operand;
        break;
      }
      case anm_opcode::modulo_int: {
        int *int_modulo_target;
        std::uint32_t int_modulo_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_modulo_operand = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_modulo_operand = (&instruction->first_operand)[1];
        }
        int_modulo_target = this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0);
        *int_modulo_target = *int_modulo_target % (int)int_modulo_operand;
        break;
      }
      case anm_opcode::modulo_float: {
        float float_modulo_result;
        float float_modulo_current;
        float float_modulo_operand;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_modulo_operand = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_modulo_operand = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_modulo_current = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_modulo_current = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        float_modulo_result = scalar_math::floating_remainder(float_modulo_current,float_modulo_operand);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = float_modulo_result;
        break;
      }
      case anm_opcode::set_int_random: {
        std::uint32_t random_int_result;
        std::uint32_t random_int_limit;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          random_int_limit = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          random_int_limit = (&instruction->first_operand)[1];
        }
        random_int_result = progress_random.bounded(random_int_limit);
        *this->integer_argument(&reinterpret_cast<std::int32_t*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = random_int_result;
        break;
      }
      case anm_opcode::set_float_random: {
        float random_float_result;
        float random_float_range;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          random_float_range = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          random_float_range = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        random_float_result = progress_random.range(random_float_range);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = random_float_result;
        break;
      }
      case anm_opcode::set_sine: {
        float sine_result;
        float sine_input;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          sine_input = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          sine_input = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        sine_result = scalar_math::sine(sine_input);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = sine_result;
        break;
      }
      case anm_opcode::set_cosine: {
        float cosine_result;
        float cosine_input;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          cosine_input = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          cosine_input = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        cosine_result = scalar_math::cosine(cosine_input);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = cosine_result;
        break;
      }
      case anm_opcode::set_tangent: {
        float tangent_result;
        float tangent_input;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          tangent_input = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          tangent_input = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        tangent_result = tanf(tangent_input);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = tangent_result;
        break;
      }
      case anm_opcode::set_arccosine: {
        float arccosine_result;
        float arccosine_input;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          arccosine_input = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          arccosine_input = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        arccosine_result = scalar_math::arccosine(arccosine_input);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = arccosine_result;
        break;
      }
      case anm_opcode::set_arctangent: {
        float arctangent_result;
        float arctangent_input;
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          arctangent_input = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          arctangent_input = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        arctangent_result = scalar_math::arctangent_single(arctangent_input);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = arctangent_result;
        break;
      }
      case anm_opcode::normalize_angle: {
        float normalized_angle;
        float angle_to_normalize;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          angle_to_normalize = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          angle_to_normalize = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        normalized_angle = (float)add_angles(angle_to_normalize, 0.0f);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = normalized_angle;
        break;
      }
      case anm_opcode::set_polar_components: {
        float *polar_x_target;
        float *polar_y_target;
        float polar_angle;
        float polar_radius;
        if ((instruction->operand_flags & anm_variable_operand::fourth) != 0) {
          polar_radius = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3]);
        }
        else {
          polar_radius = (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        }
        if ((instruction->operand_flags & anm_variable_operand::third) != 0) {
          polar_angle = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2]);
        }
        else {
          polar_angle = (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        }
        polar_y_target = this->float_argument(
            &reinterpret_cast<float*>(&instruction->first_operand)[1],
            static_cast<std::uint16_t>(instruction->operand_flags),1);
        polar_x_target = this->float_argument(
            &reinterpret_cast<float*>(&instruction->first_operand)[0],
            static_cast<std::uint16_t>(instruction->operand_flags),0);
        polar_components(polar_x_target,polar_y_target,polar_angle,polar_radius);
        break;
      }
      case anm_opcode::set_random_circle_point: {
        float random_angle;
        float random_radius;
        float random_inner_radius;
        FVector random_circle_point;
        random_inner_radius = (instruction->operand_flags & anm_variable_operand::third) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[2])
            : (reinterpret_cast<float*>(&instruction->first_operand)[2]);
        float sampled_outer_radius = (instruction->operand_flags & anm_variable_operand::fourth) != 0
            ? this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[3])
            : (reinterpret_cast<float*>(&instruction->first_operand)[3]);
        random_radius = (sampled_outer_radius - random_inner_radius) * progress_random.signed_unit() + random_inner_radius;
        random_angle = progress_random.radians();
        polar(random_circle_point,random_angle,random_radius);
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[0],static_cast<std::uint16_t>(instruction->operand_flags),0) = random_circle_point.x;
        *this->float_argument(&reinterpret_cast<float*>(&instruction->first_operand)[1],static_cast<std::uint16_t>(instruction->operand_flags),1) = random_circle_point.y;
        break;
      }
      case anm_opcode::set_viewport_placement: {
        base.flags.placement_bits.viewport_placement_mode =
            reinterpret_cast<const std::uint8_t*>(&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::set_unread_script_toggle: {
        base.flags.state_bits.unread_script_toggle = reinterpret_cast<const std::uint8_t*>(&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::set_layer: {
        this->set_layer((std::uint32_t)(reinterpret_cast<std::uint8_t*>(&instruction->first_operand)[0]));
        break;
      }
      case anm_opcode::set_color_mode: {
        base.flags.script_bits.color_mode =
            reinterpret_cast<const std::uint8_t*>(&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::set_auto_rotate_mode: {
        base.flags.orientation_bits.auto_rotate_mode = reinterpret_cast<const std::uint8_t*>(&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::set_random_mode: {
        base.flags.state_bits.random_mode = reinterpret_cast<const std::uint8_t*>(&instruction->first_operand)[0];
        break;
      }
      case anm_opcode::jump_if_int_equal: {
        std::uint32_t int_equal_rhs;
        std::uint32_t int_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          int_equal_lhs = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          int_equal_lhs = (&instruction->first_operand)[0];
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_equal_rhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_equal_rhs = (&instruction->first_operand)[1];
        }
        if (int_equal_lhs == int_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_float_equal: {
        float float_equal_rhs;
        float float_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_equal_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_equal_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_equal_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_equal_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if (float_equal_lhs == float_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_int_not_equal: {
        std::uint32_t int_not_equal_rhs;
        std::uint32_t int_not_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          int_not_equal_lhs = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          int_not_equal_lhs = (&instruction->first_operand)[0];
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_not_equal_rhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_not_equal_rhs = (&instruction->first_operand)[1];
        }
        if (int_not_equal_lhs != int_not_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_float_not_equal: {
        float float_not_equal_rhs;
        float float_not_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_not_equal_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_not_equal_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_not_equal_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_not_equal_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if (float_not_equal_lhs != float_not_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_int_less: {
        std::uint32_t int_less_rhs;
        std::uint32_t int_less_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          int_less_lhs = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          int_less_lhs = (&instruction->first_operand)[0];
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_less_rhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_less_rhs = (&instruction->first_operand)[1];
        }
        if ((int)int_less_lhs < (int)int_less_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_float_less: {
        float float_less_lhs;
        float float_less_rhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_less_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_less_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_less_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_less_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if (float_less_lhs < float_less_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_int_less_equal: {
        std::uint32_t int_less_equal_rhs;
        std::uint32_t int_less_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          int_less_equal_lhs = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          int_less_equal_lhs = (&instruction->first_operand)[0];
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_less_equal_rhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_less_equal_rhs = (&instruction->first_operand)[1];
        }
        if ((int)int_less_equal_lhs <= (int)int_less_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_float_less_equal: {
        float float_less_equal_lhs;
        float float_less_equal_rhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_less_equal_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_less_equal_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_less_equal_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_less_equal_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if (float_less_equal_lhs <= float_less_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_int_greater: {
        std::uint32_t int_greater_rhs;
        std::uint32_t int_greater_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          int_greater_lhs = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          int_greater_lhs = (&instruction->first_operand)[0];
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_greater_rhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_greater_rhs = (&instruction->first_operand)[1];
        }
        if ((int)int_greater_lhs > (int)int_greater_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_float_greater: {
        float float_greater_rhs;
        float float_greater_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_greater_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_greater_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_greater_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_greater_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if (float_greater_rhs < float_greater_lhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_int_greater_equal: {
        std::uint32_t int_greater_equal_rhs;
        std::uint32_t int_greater_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          int_greater_equal_lhs = this->integer_value((&instruction->first_operand)[0]);
        }
        else {
          int_greater_equal_lhs = (&instruction->first_operand)[0];
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          int_greater_equal_rhs = this->integer_value((&instruction->first_operand)[1]);
        }
        else {
          int_greater_equal_rhs = (&instruction->first_operand)[1];
        }
        if ((int)int_greater_equal_lhs >= (int)int_greater_equal_rhs) goto take_conditional_jump;
        break;
      }
      case anm_opcode::jump_if_float_greater_equal: {
        float float_greater_equal_rhs;
        float float_greater_equal_lhs;
        if ((instruction->operand_flags & anm_variable_operand::first) != 0) {
          float_greater_equal_lhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[0]);
        }
        else {
          float_greater_equal_lhs = (reinterpret_cast<float*>(&instruction->first_operand)[0]);
        }
        if ((instruction->operand_flags & anm_variable_operand::second) != 0) {
          float_greater_equal_rhs = this->float_value(reinterpret_cast<const float*>(&instruction->first_operand)[1]);
        }
        else {
          float_greater_equal_rhs = (reinterpret_cast<float*>(&instruction->first_operand)[1]);
        }
        if (float_greater_equal_rhs <= float_greater_equal_lhs) goto take_conditional_jump;
        break;
take_conditional_jump:
        script_time = static_cast<std::int32_t>((reinterpret_cast<std::int32_t*>(&instruction->first_operand)[3]));
        base.instruction_offset = (&instruction->first_operand)[2];
        goto fetch_instruction;
      }
      }
advance_instruction:
      base.instruction_offset = (std::uint32_t)(std::uint16_t)instruction->byte_advance + base.instruction_offset;
      goto fetch_instruction;
      }
    }
  }
finish_script_step:
  if ((base.flags.state_flags >> anm_state_flag::motion_enabled_bit & 1) != 0) {
    this->update_motion();
  }
  if (base.flags.script_bits.follow_stage_camera != 0) {
    entity_position += process_graphics.viewports[3].final_vector;
  }
  if ((base.flags.state_flags >> anm_state_flag::continuous_screen_uv_bit & 1) != 0) {
    FVector corners[4];
    this->project_corners(corners);
    normalize_coordinates(&base.uv_corners[0],&corners[0]);
    normalize_coordinates(&base.uv_corners[1],&corners[1]);
    normalize_coordinates(&base.uv_corners[2],&corners[2]);
    normalize_coordinates(&base.uv_corners[3],&corners[3]);
    base.uv_size.x=base.uv_corners[1].x-base.uv_corners[0].x;
    base.uv_size.y=base.uv_corners[2].y-base.uv_corners[0].y;
  }
  this->update_interpolations();
  this->update_geometry();
  script_time++;
return_alive:
  default_timer_clock.set(initial_clock_value);
  return 0;
return_finished:
  default_timer_clock.set(initial_clock_value);
  return 1;
}

} // namespace th20
