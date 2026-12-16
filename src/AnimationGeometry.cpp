#include "AnimationProtocol.hpp"
#include "Animation.hpp"
#include "SpriteVertices.hpp"
#include "WindowState.hpp"
#include "MotionMath.hpp"
namespace th20 {
namespace { constexpr float pi = 3.1415927410125732f; }
float SprtInf::rotation_z_value() { return base.rotation.z; }
float SprtInf::scale_x_value() { return base.scale.x; }
float SprtInf::scale_y_value() { return base.scale.y; }
FVector& SprtInf::position(FVector& output) {
    output = entity_position + base.position + base.position_offset;
    transform_position(output);
    return output;
}
FVector& SprtInf::transform_position(FVector& value) {
    if (base.flags.scale_mode == anm_scale_mode::window || base.flags.scale_mode == anm_scale_mode::position_window) value *= window_state.scale_value();
    else if (base.flags.scale_mode == anm_scale_mode::half_window || base.flags.scale_mode == anm_scale_mode::position_half_window) value *= window_state.scale_value() * 0.5f;
    if (root && !((base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u)) {
        if ((base.flags.state_flags >> anm_state_flag::inherit_root_rotation_bit) & 1u) rotate_xy(value, value, root->rotation_z_value());
        if ((base.flags.state_flags >> anm_state_flag::inherit_root_scale_bit) & 1u) {
            value.x *= root->scale_x_value();
            value.y *= root->scale_y_value();
        }
        FVector parent_position;
        root->position(parent_position);
        value += parent_position;
    } else {
        if (base.flags.placement_bits.viewport_placement_mode) {
            if (base.flags.placement_bits.viewport_placement_mode == anm_viewport_placement::centered_playfield) {
                value.x += float(window_state.centered_playfield_origin_x_value());
                value.y += float(window_state.centered_playfield_origin_y_value());
            } else {
                value.x += float(window_state.scaled_playfield_origin_x_value());
                value.y += float(window_state.scaled_playfield_origin_y_value());
            }
        }
    }
    return value;
}
void SprtInf::update_geometry() {
    switch (base.flags.modes.animation_mode) {
    default: return;
    case anm_draw_mode::textured_circle: {
        std::int32_t count = base.variables.geometry_vertex_count;
        float angle = base.rotation.z;
        float step = (pi * 2.0f) / float(count - 1);
        auto* vertex = static_cast<sprtVERTEXC*>(geometry);
        float uv = 0.0f;
        float uv_step = float(base.variables.geometry_uv_v_span) / float(count - 1);
        FVector center;
        if (base.flags.modes.animation_mode == anm_draw_mode::textured_circle) position(center);
        else center = {0,0,0};
        base.flags.state_flags &= ~anm_state_flag::strip_offset_applied;
        std::uint32_t first_color = base.color;
        std::uint32_t second_color = base.flags.script_bits.color_mode ? base.secondary_color : base.color;
        float first_radius = base.scale.x * 0.5f + base.scale.y;
        float second_radius = base.scale.y - base.scale.x * 0.5f;
        if (parent && !((base.flags.state_flags >> anm_state_flag::detached_from_root_bit) & 1u)) {
            first_radius = parent->scale_x_value() * first_radius;
            second_radius = parent->scale_y_value() * second_radius;
        }
        if (base.flags.scale_mode == anm_scale_mode::window) { first_radius *= window_state.scale; second_radius *= window_state.scale; }
        else if (base.flags.scale_mode == anm_scale_mode::half_window) { first_radius = (window_state.scale * 0.5f) * first_radius; second_radius = (window_state.scale * 0.5f) * second_radius; }
        for (std::int32_t i=0;i<count-1;++i) {
            vertex->reciprocal_w=1.0f;vertex->color=first_color;
            vertex->u=base.uv_corners[0].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            polar(vertex->position,angle,first_radius);vertex->position.z=0.0f;vertex->position+=center;++vertex;
            vertex->reciprocal_w=1.0f;vertex->color=second_color;
            vertex->u=base.uv_corners[1].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            polar(vertex->position,angle,second_radius);vertex->position.z=0.0f;vertex->position+=center;++vertex;
            uv+=uv_step;angle=add_angles(angle,step);
        }
        vertex[0]=static_cast<sprtVERTEXC*>(geometry)[0];vertex[0].v=uv+base.texture_offset_v;
        vertex[1]=static_cast<sprtVERTEXC*>(geometry)[1];vertex[1].v=uv+base.texture_offset_v;
        break;
    }
    case anm_draw_mode::textured_ring_mesh: {
        std::int32_t count=base.variables.geometry_vertex_count;
        float angle=base.rotation.z;
        float step=(pi*2.0f)/float(count-1);
        auto* vertex=static_cast<SpriteWorldTexturedVertex*>(geometry);
        float uv=0.0f;
        float uv_step=float(base.variables.geometry_uv_v_span)/float(count-1);
        FVector center;
        center={0,0,0};
        base.flags.state_flags&=~anm_state_flag::strip_offset_applied;
        std::uint32_t first_color=base.color;
        std::uint32_t second_color=base.flags.script_bits.color_mode?base.secondary_color:base.color;
        float first_radius=base.variables.mode47_ring_thickness*0.5f+base.variables.mode47_ring_center_radius;
        float second_radius=base.variables.mode47_ring_center_radius-base.variables.mode47_ring_thickness*0.5f;
        if(parent && !((base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1u)) {
            first_radius=parent->scale_x_value()*first_radius;
            second_radius=parent->scale_y_value()*second_radius;
        }
        if(base.flags.scale_mode==anm_scale_mode::window) {first_radius*=window_state.scale;second_radius*=window_state.scale;}
        else if(base.flags.scale_mode==anm_scale_mode::half_window) {first_radius=(window_state.scale*0.5f)*first_radius;second_radius=(window_state.scale*0.5f)*second_radius;}
        for(std::int32_t i=0;i<count-1;++i) {
            vertex->color=first_color;vertex->u=base.uv_corners[0].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            polar(vertex->position,angle,first_radius);vertex->position.z=0;vertex->position+=center;++vertex;
            vertex->color=second_color;vertex->u=base.uv_corners[1].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            polar(vertex->position,angle,second_radius);vertex->position.z=0;vertex->position+=center;++vertex;
            uv+=uv_step;angle=add_angles(angle,step);
        }
        vertex[0]=static_cast<SpriteWorldTexturedVertex*>(geometry)[0];vertex[0].v=uv+base.texture_offset_v;
        vertex[1]=static_cast<SpriteWorldTexturedVertex*>(geometry)[1];vertex[1].v=uv+base.texture_offset_v;
        break;
    }
    case anm_draw_mode::textured_triangle_3d_fog: {
        auto* vertices=static_cast<SpriteWorldTexturedVertex*>(geometry);
        base.flags.state_flags&=~anm_state_flag::strip_offset_applied;
        std::uint32_t first_color=base.color;
        std::uint32_t second_color=base.flags.script_bits.color_mode?base.secondary_color:base.color;
        float radius=base.variables.mode48_triangle_radius;
        if(parent && !((base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1u)) radius=parent->scale_x_value()*radius;
        if(base.flags.scale_mode==anm_scale_mode::window)radius*=window_state.scale;
        else if(base.flags.scale_mode==anm_scale_mode::half_window)radius=(window_state.scale*0.5f)*radius;
        vertices[0].color=first_color;vertices[1].color=second_color;vertices[2].color=second_color;
        vertices[0].u=(base.uv_corners[1].x-base.uv_corners[0].x)/2.0f+base.uv_corners[0].x+base.texture_offset_u;
        vertices[0].v=base.uv_corners[0].y+base.texture_offset_v;
        vertices[1].u=base.uv_corners[2].x+base.texture_offset_u;vertices[1].v=base.uv_corners[2].y+base.texture_offset_v;
        vertices[2].u=base.uv_corners[3].x+base.texture_offset_u;vertices[2].v=base.uv_corners[3].y+base.texture_offset_v;
        polar(vertices[0].position,-pi/2.0f,radius);
        polar(vertices[1].position,-pi/2.0f+(pi*2.0f)/3.0f*2.0f,radius);
        polar(vertices[2].position,-pi/2.0f+(pi*2.0f)/3.0f,radius);
        vertices[0].position.z=0;vertices[1].position.z=0;vertices[2].position.z=0;
        vertices[1].position-=vertices[0].position;vertices[2].position-=vertices[0].position;
        vertices[0].position=FVector(0,0,0);
        break;
    }
    case anm_draw_mode::textured_arc_even:
    case anm_draw_mode::textured_arc: {
        std::int32_t count=base.variables.geometry_vertex_count;
        float angle=normalize_angle(base.rotation.z-base.rotation.x/2.0f);
        float step=base.rotation.x/float(count-1);
        auto* vertex=static_cast<sprtVERTEXC*>(geometry);
        float uv=0.0f;
        float uv_step=float(base.variables.geometry_uv_v_span)/float(count-1);
        FVector center;
        position(center);
        base.flags.state_flags&=~anm_state_flag::strip_offset_applied;
        if(base.flags.modes.animation_mode==anm_draw_mode::textured_arc)angle=normalize_angle(base.rotation.z);
        std::uint32_t color=base.flags.script_bits.color_mode?base.secondary_color:base.color;
        float first_radius=base.scale.x*0.5f+base.scale.y;
        float second_radius=base.scale.y-base.scale.x*0.5f;
        if(parent && !((base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1u)) {
            first_radius=parent->scale_x_value()*first_radius;
            second_radius=parent->scale_y_value()*second_radius;
        }
        if(base.flags.scale_mode==anm_scale_mode::window) {first_radius*=window_state.scale;second_radius*=window_state.scale;}
        else if(base.flags.scale_mode==anm_scale_mode::half_window) {first_radius=(window_state.scale*0.5f)*first_radius;second_radius=(window_state.scale*0.5f)*second_radius;}
        for(std::int32_t i=0;i<count;++i) {
            vertex->reciprocal_w=1.0f;vertex->color=color;
            vertex->u=base.uv_corners[0].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            polar(vertex->position,angle,first_radius);vertex->position.z=0;vertex->position+=center;++vertex;
            vertex->reciprocal_w=1.0f;vertex->color=color;
            vertex->u=base.uv_corners[1].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            polar(vertex->position,angle,second_radius);vertex->position.z=0;vertex->position+=center;++vertex;
            uv+=uv_step;angle=add_angles(angle,step);
        }
        break;
    }
    case anm_draw_mode::textured_cylinder:
    case anm_draw_mode::textured_ring_3d: {
        std::int32_t count=base.variables.geometry_vertex_count;
        float angle=normalize_angle(base.variables.mode24_25_center_angle-base.variables.mode24_25_angular_span/2.0f);
        float step=base.variables.mode24_25_angular_span/float(count-1);
        auto* vertex=static_cast<SpriteWorldTexturedVertex*>(geometry);
        float uv=0.0f;
        float uv_step=float(base.variables.geometry_uv_v_span)/float(count-1);
        base.flags.state_flags&=~anm_state_flag::strip_offset_applied;
        std::uint32_t color=base.flags.script_bits.color_mode?base.secondary_color:base.color;
        FVector point;
        float half_height=base.variables.mode24_25_half_height/2.0f;
        float first_radius=base.variables.mode24_25_base_radius;
        float second_radius=base.variables.mode24_25_base_radius;
        if(base.flags.modes.animation_mode==anm_draw_mode::textured_ring_3d) {
            half_height=0;first_radius-=base.variables.mode24_25_half_height/2.0f;second_radius+=base.variables.mode24_25_half_height/2.0f;
        }
        for(std::int32_t i=0;i<count;++i) {
            polar(point,angle,first_radius);
            vertex->color=color;vertex->u=base.uv_corners[0].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            vertex->position.x=point.x;vertex->position.y=half_height;vertex->position.z=point.y;++vertex;
            polar(point,angle,second_radius);
            vertex->color=color;vertex->u=base.uv_corners[1].x+base.texture_offset_u;vertex->v=uv+base.texture_offset_v;
            vertex->position.x=point.x;vertex->position.y=-half_height;vertex->position.z=point.y;++vertex;
            uv+=uv_step;angle=add_angles(angle,step);
        }
        break;
    }
    }
}
}
