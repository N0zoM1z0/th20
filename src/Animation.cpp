#include "AnimationProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
#include "AnimationCallback.hpp"
#include "AnimationFile.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
AnimationBase::AnimationBase() noexcept : timer(), interrupt_return_offset(0), layer(0),
    script_file_id(0), sprite_file_id(0), sprite_index(0), script_index(0), instruction_offset(0), position(),
    rotation(), rotation_speed(), scale(), secondary_scale(), scale_speed(), uv_scale(),
    sprite_size(), texture_offset_u(0.0f), texture_offset_v(0.0f), anchor_offset(), position_interpolation(),
    color_interpolation(), alpha_interpolation(), rotation_interpolation(), rotation_z_interpolation(),
    scale_interpolation(), secondary_scale_interpolation(), uv_scale_interpolation(), secondary_color_interpolation(),
    secondary_alpha_interpolation(), u_scroll_speed_interpolation(), v_scroll_speed_interpolation(), uv_corners(),
    uv_size(), u_scroll_speed(0.0f), v_scroll_speed(0.0f), source_left(0), source_top(0),
    source_right(0), source_bottom(0), size_matrix(), texture_matrix(), pending_interrupt(0), sprite_change_time(0),
    script_id(0), variables(), position_offset(), color(0), secondary_color(0), flags{},
    camera_fade_start(0.0f), camera_fade_end(0.0f) {}
SprtInf::SprtInf() noexcept : base(), handle(), index(0), script_time(), age(),
    renderer_group(0), renderer_link(this), staging_link(this), child_links{{IntrusiveLink<SprtInf>(this), IntrusiveLink<SprtInf>(this)}},
    retirement_link(this), release_guard(0), unread_cleared_word(0), root(nullptr), parent(nullptr), local_slowdown(0.0f),
    geometry(nullptr), callback(nullptr), geometry_bytes(0), retirement_state(0), spawn_flags(0), unread_text_setting(0),
    unread_text_setting_pair(0), transform_matrix(), entity_position(), user_data(nullptr), effective_color(0), accumulated_rotation(),
    update_callback(0), sprite_remap_callback(0) {}
SprtInf::~SprtInf() noexcept { release_resources(); }
SprtGroupInf::~SprtGroupInf() { clear(); }
PooledAnimation::PooledAnimation() : animation(), free_link(), active(0), index(0) {}
AnimationPool::AnimationPool() noexcept : records() {}
AnimationPool::~AnimationPool() noexcept = default;
void SprtInf::reset() {
    base.scale.x = 1.0f;
    base.scale.y = 1.0f;
    base.secondary_scale.x = 1.0f;
    base.secondary_scale.y = 1.0f;
    base.uv_scale.x = 1.0f;
    base.uv_scale.y = 1.0f;
    base.color = 0xffffffffu;
    base.size_matrix = identity_matrix;
    base.flags = {};
    base.flags.visibility_bits.visible = 1;
    base.flags.state_flags |= anm_state_flag::drawing_enabled;
    base.flags.render_bits.mode = anm_update_mode::freezes_with_game;
    script_time.reset();
    age.reset();
    base.variables.random_float_scale = 1.0f;
    base.variables.random_angle_scale = 3.1415927410125732f;
    base.variables.random_int_bound = 0x10000;
    root = nullptr;
    parent = nullptr;
    base.position = {0.0f, 0.0f, 0.0f};
    base.position_offset = {0.0f, 0.0f, 0.0f};
    base.rotation = {0.0f, 0.0f, 0.0f};
    base.rotation_speed = {0.0f, 0.0f, 0.0f};
    base.scale = {1.0f, 1.0f};
    base.secondary_scale = {1.0f, 1.0f};
    base.scale_speed = {0.0f, 0.0f};
    base.uv_scale = {1.0f, 1.0f};
    base.sprite_size = {0.0f, 0.0f};
    base.texture_offset_v = 0.0f;
    base.texture_offset_u = 0.0f;
    base.anchor_offset = {0.0f, 0.0f, 0.0f};
    base.position_interpolation.stop();
    base.color_interpolation.stop();
    base.alpha_interpolation.stop();
    base.rotation_interpolation.stop();
    base.rotation_z_interpolation.stop();
    base.scale_interpolation.stop();
    base.secondary_scale_interpolation.stop();
    base.uv_scale_interpolation.stop();
    base.secondary_color_interpolation.stop();
    base.secondary_alpha_interpolation.stop();
    base.u_scroll_speed_interpolation.stop();
    base.v_scroll_speed_interpolation.stop();
    retirement_state = anm_retirement_state::alive;
}
FVector& SprtInf::position_ref() { return base.position; }
float SprtInf::inherited_scale_y() {
    float parent_scale = 1.0f;
    if (root && !((base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u))
        parent_scale = root->inherited_scale_y();
    return base.scale.y * parent_scale;
}
float SprtInf::inherited_scale_x() {
    float parent_scale = 1.0f;
    if (root && !((base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u))
        parent_scale = root->inherited_scale_x();
    return base.scale.x * parent_scale;
}
float SprtInf::height() { return base.sprite_size.y * inherited_scale_y(); }
float SprtInf::width() { return base.sprite_size.x * inherited_scale_x(); }
}

namespace th20 {
void SprtInf::release_resources() {
    if (geometry) process_allocator->release_bytes(geometry);
    geometry = nullptr;
    geometry_bytes = 0;
    process_allocator->release_object(callback);
    callback = nullptr;
    handle = 0;
    base.instruction_offset = -1;
    // Preserve the observed nonreturning path rather than inventing recovery.
    if (release_guard) {
        while (true) { handle = 0; }
    }
}
template void DiagnosticAllocator::release_object<SprtGroupInf>(SprtGroupInf*);
template SprtInf* DiagnosticAllocator::allocate_array<SprtInf>(const char*, std::int32_t);
template void DiagnosticAllocator::release_array<SprtInf>(SprtInf*);
template SprtGroupTexInf* DiagnosticAllocator::allocate_array<SprtGroupTexInf>(const char*,std::int32_t);
template SprtDataInf* DiagnosticAllocator::allocate_array<SprtDataInf>(const char*,std::int32_t);
template AnmInstruction** DiagnosticAllocator::allocate_array<AnmInstruction*>(const char*,std::int32_t);
template void DiagnosticAllocator::release_array<SprtGroupTexInf>(SprtGroupTexInf*);
template void DiagnosticAllocator::release_array<SprtDataInf>(SprtDataInf*);
template void DiagnosticAllocator::release_array<AnmInstruction*>(AnmInstruction**);
}
