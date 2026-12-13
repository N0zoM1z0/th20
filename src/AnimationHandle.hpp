#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

class Animation;
struct Vector3;

// REF-017: four-byte values constructed in Notice's seven-element array and
// secondary member. Native resolve clears a value when its lookup fails.
struct AnimationHandle {
    std::uint32_t value;

    AnimationHandle() noexcept;
    explicit AnimationHandle(std::uint32_t input);
    // Native word assignment; the shared physical head is audited separately.
    void operator=(std::uint32_t input);
    Animation* resolve();
    // Native alternate 56B resolver: non-null result or resident pool Animation.
    Animation* resolve_or_resident_44cf10();
    // Native 39B wrapper publishes a callback to resolved/resident Animation.
    void set_entry_callback_forward_44f100(std::int32_t (*callback)(Animation*));
    // Original whole 45-byte native live-handle validity predicate.
    bool is_valid();
    // Original whole 26-byte positional member forwarding wrapper.
    void set_position_forward(const Vector3& position);
    Animation* find_child(std::int32_t identifier, std::int32_t ordinal);
    void interrupt(std::int32_t event);
    void interrupt_event4();
    // Both views use the resident animation when the handle cannot resolve.
    const Vector3& render_position();
    const Vector3& script_position();
    Vector3& world_position(Vector3& output);
    // Interrupts with EVENT + 7 (0x0051C6B0).
    void interrupt_plus_7(std::int32_t event);
    // Genuine distinct original 35B bridge to the 261B child-event/VM pass.
    void update_descendants_event_44f0d0(std::int32_t event);
    void interrupt_offset_7(std::int32_t event);
    void retire();
    bool operator!=(std::uint32_t input) const;
    // Native Player caller observes genuine word equality. The complete
    // 45-byte body is byte-identical to the independently accepted
    // EffectAnimationHandle equality (possible original COMDAT folding);
    // no second physical original body is credited.
    bool operator==(std::uint32_t input) const;
    void apply_previous_file_sprite(std::int32_t script);
    void set_rotation(float value);
    void set_position(const Vector3& position);
    void set_scale(float x, float y);
    void set_scale_58(float x, float y);
    // Read base scale through the resident-animation fallback.
    float scale_x();
    float scale_y();
    void set_packed_color(std::uint32_t color);
    void update_descendants_event4();
    // Set or clear Animation flag bit 0 on the resolved Animation and its
    // children. The bodies are owned by set_animation_handle_flag0_recursively
    // (0x0044FA30) and EnemyAnimationLink::clear_flag0_recursively (0x00450120);
    // callers that use a temporary handle bind these declarations by address.
    void set_flag0_recursively();
    void clear_flag0_recursively();
    void clear_flag_4b4_recursively();
    void set_flag_4b4_recursively();
};

static_assert(sizeof(AnimationHandle) == 4);
static_assert(offsetof(AnimationHandle, value) == 0);

} // namespace th20
