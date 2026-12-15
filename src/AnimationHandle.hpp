#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

class SprtInf;
struct FVector;

// The original four-byte animation handle, named SprtID by the allocation
// label effect.cpp:430 and by SprtCtrlInf::getSprt(SprtID). The low 16 bits
// index the pool record; resolve clears a handle whose lookup fails.
struct SprtID {
    std::uint32_t value;

    SprtID() noexcept;
    explicit SprtID(std::uint32_t input);
    // Native word assignment; the shared physical head is audited separately.
    void operator=(std::uint32_t input);
    SprtInf* resolve();
    // Native alternate 56B resolver: non-null result or resident pool SprtInf.
    SprtInf* resolve_or_resident_44cf10();
    // Native 39B wrapper publishes a callback to resolved/resident SprtInf.
    void set_entry_callback_forward_44f100(std::int32_t (*callback)(SprtInf*));
    // Original whole 45-byte native live-handle validity predicate.
    bool is_valid();
    // Original whole 26-byte positional member forwarding wrapper.
    void set_position_forward(const FVector& position);
    SprtInf* find_child(std::int32_t identifier, std::int32_t ordinal);
    void interrupt(std::int32_t event);
    void interrupt_event4();
    // Both views use the resident animation when the handle cannot resolve.
    const FVector& render_position();
    const FVector& script_position();
    FVector& world_position(FVector& output);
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
    std::uint32_t operator&(std::uint32_t mask) const;
    bool operator==(const SprtID& other) const;
    bool operator!=(const SprtID& other) const;
    void apply_previous_file_sprite(std::int32_t script);
    void set_rotation(float value);
    void set_position(const FVector& position);
    void set_scale(float x, float y);
    void set_scale_58(float x, float y);
    // Read base scale through the resident-animation fallback.
    float scale_x();
    float scale_y();
    void set_packed_color(std::uint32_t color);
    void update_descendants_event4();
    // Resolve the handle and set or clear flag zero on its SprtInf subtree.
    void set_flag0_recursively();
    void clear_flag0_recursively();
    void clear_flag_4b4_recursively();
    void set_flag_4b4_recursively();
    void rebind_animation_44bcd0(std::int32_t script);
    SprtID find_child_handle_44c7b0(int identifier, int ordinal);
    void bind_owner_450850(void* owner);
};

static_assert(sizeof(SprtID) == 4);
static_assert(offsetof(SprtID, value) == 0);

} // namespace th20
