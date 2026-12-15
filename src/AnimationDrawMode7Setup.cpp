// Whole original 1,996B SprtInf mode7 transform/quad-corner setup.
// Two real 64B TransformMatrix values, original D3DX XYZ rotations and
// multiply, one native SprtInf rotation-sum, true parent / window
// position accumulation, four native FVector corner objects and the
// original renderer matrix write. The final return is EAX=0 / RET 4.
// The original corner constructors and assignments are real native
// operations, not compiler padding or a fabricated ABI shape.
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "Viewport.hpp"
#include "WindowState.hpp"
#include <d3dx9math.h>
#include <cstdint>

namespace th20 {
std::int32_t SprtCtrlInf::prepare_simple_mode7(SprtInf* animation) {
    // Original order constructs the projection value at [ebp-0x80]
    // before the 64B rotation matrix at [ebp-0xC0].
    TransformMatrix transformed;
    TransformMatrix rotation;
    if (!((animation->base.flags.state_flags >> 26) & 1u)) {
        animation->transform_matrix = animation->base.size_matrix;
        animation->transform_matrix.elements[0][0] *= animation->base.scale.x * animation->base.secondary_scale.x;
        animation->transform_matrix.elements[1][1] *= animation->base.scale.y * animation->base.secondary_scale.y;
        animation->base.flags.state_flags &= ~4u;
        const FVector angles=animation->rotation_sum();
        if (static_cast<double>(angles.x) != 0.0) {
            D3DXMatrixRotationX(reinterpret_cast<D3DXMATRIX*>(&rotation),angles.x);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&animation->transform_matrix),
                reinterpret_cast<const D3DXMATRIX*>(&animation->transform_matrix),reinterpret_cast<D3DXMATRIX*>(&rotation));
        }
        if (static_cast<double>(angles.y) != 0.0) {
            D3DXMatrixRotationY(reinterpret_cast<D3DXMATRIX*>(&rotation),angles.y);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&animation->transform_matrix),
                reinterpret_cast<const D3DXMATRIX*>(&animation->transform_matrix),reinterpret_cast<D3DXMATRIX*>(&rotation));
        }
        if (static_cast<double>(angles.z) != 0.0) {
            D3DXMatrixRotationZ(reinterpret_cast<D3DXMATRIX*>(&rotation),angles.z);
            D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(&animation->transform_matrix),
                reinterpret_cast<const D3DXMATRIX*>(&animation->transform_matrix),reinterpret_cast<D3DXMATRIX*>(&rotation));
        }
        animation->base.flags.state_flags &= ~2u;
    }
    transformed = *reinterpret_cast<TransformMatrix*>(&animation->transform_matrix);
    transformed.elements[3][0] += animation->entity_position.x + animation->base.position.x + animation->base.position_offset.x;
    if (animation->base.flags.placement_bits.viewport_placement_mode && !animation->parent) {
        transformed.elements[3][0] += static_cast<float>(window_state.scaled_width)/2.0f;
        transformed.elements[3][1] += (static_cast<float>(window_state.scaled_height)-constants::four_hundred_forty_eight)/2.0f;
    }
    transformed.elements[3][1] += animation->entity_position.y + animation->base.position.y + animation->base.position_offset.y;
    transformed.elements[3][2] = animation->base.position.z + animation->entity_position.z + animation->base.position_offset.z;
    if (animation->parent && !((animation->base.flags.state_flags >> 12) & 1u)) {
        transformed.elements[3][0] += animation->parent->entity_position.x + animation->parent->base.position.x + animation->parent->base.position_offset.x;
        transformed.elements[3][1] += animation->parent->entity_position.y + animation->parent->base.position.y + animation->parent->base.position_offset.y;
        transformed.elements[3][2] += animation->parent->entity_position.z + animation->parent->base.position.z + animation->parent->base.position_offset.z;
    }
    // Original code really constructs all four 12B local corner vectors,
    // assigns fixed anchor coordinates for each state and clears all Z
    // lanes even though no later PE read of these locals is observed.
    FVector corners[4];
    switch (animation->base.flags.horizontal_anchor) {
    default:
    case 1:
        corners[2].x=0.0f; corners[0].x=0.0f;
        corners[3].x=256.0f; corners[1].x=256.0f;
        break;
    case 0:
        corners[2].x=(-128.0f); corners[0].x=(-128.0f);
        corners[3].x=128.0f; corners[1].x=128.0f;
        break;
    case 2:
        corners[2].x=(-256.0f); corners[0].x=(-256.0f);
        corners[3].x=0.0f; corners[1].x=0.0f;
        break;
    }
    switch (animation->base.flags.vertical_anchor) {
    default:
    case 1:
        corners[1].y=0.0f; corners[0].y=0.0f;
        corners[3].y=256.0f; corners[2].y=256.0f;
        break;
    case 0:
        corners[1].y=(-128.0f); corners[0].y=(-128.0f);
        corners[3].y=128.0f; corners[2].y=128.0f;
        break;
    case 2:
        corners[1].y=(-256.0f); corners[0].y=(-256.0f);
        corners[3].y=0.0f; corners[2].y=0.0f;
        break;
    }
    corners[3].z=0.0f; corners[2].z=0.0f; corners[1].z=0.0f; corners[0].z=0.0f;
    reinterpret_cast<TransformMatrix&>(matrix)=transformed;
    return 0;
}
}
