#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {

class SprtInf;
struct FVector;

// Four-byte animation handle, named SprtID by the allocation label
// effect.cpp:430 and by SprtCtrlInf::getSprt(SprtID). The low 16 bits
// index the pool record; resolve clears a handle whose lookup fails.
struct SprtID {
    std::uint32_t value;

    SprtID() noexcept;
    explicit SprtID(std::uint32_t input);
    // Word assignment.
    void operator=(std::uint32_t input);
    SprtInf* resolve();
    // Alternate resolver: the resolved SprtInf, or the resident pool SprtInf.
    SprtInf* resolve_or_resident();
    // Sets the entry callback on the resolved or resident SprtInf.
    void set_entry_callback_forward(std::int32_t (*callback)(SprtInf*));
    // True while the handle resolves to a live animation.
    bool is_valid();
    // Forwards to set_position.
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
    // Bridge to the descendant event/VM pass.
    void update_descendants_event(std::int32_t event);
    void interrupt_offset_7(std::int32_t event);
    void retire();
    bool operator!=(std::uint32_t input) const;
    // Word equality, used by Player. The body is identical to the
    // EffectAnimationHandle equality (possibly folded by the linker).
    bool operator==(std::uint32_t input) const;
    std::uint32_t operator&(std::uint32_t mask) const;
    bool operator==(const SprtID& other) const;
    bool operator!=(const SprtID& other) const;
    void apply_previous_file_sprite(std::int32_t script);
    void set_rotation(float value);
    void set_position(const FVector& position);
    void set_scale(float x, float y);
    void set_secondary_scale(float x, float y);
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
    void rebind_animation(std::int32_t script);
    SprtID resolve_child_handle(int identifier, int ordinal);
    void bind_owner(void* owner);
};

static_assert(sizeof(SprtID) == 4);
static_assert(offsetof(SprtID, value) == 0);

} // namespace th20
