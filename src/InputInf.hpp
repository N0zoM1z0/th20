// InputInf (RTTI .?AVInputInf@@, vtable 0x0056D4D0): owns 12 InputDevice
// records and four InputBindings records.
#pragma once
#include "TaskInfo.hpp"
#include "InputState.hpp"
#include "Configuration.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
struct IDirectInput8W;
namespace th20 {
class InputInf : public TaskInf {
public:
    InputInf() noexcept;
    // Loads the input configuration and publishes the bindings.
    std::int32_t start();
    std::int32_t initialize_devices();
    IDirectInputDevice8W* keyboard_device();
    std::int32_t discover_directinput_devices();
    std::int32_t discover_xinput_devices();
    ~InputInf() override;
    std::int32_t shutdown();
    void release_direct_input();
    std::uint32_t poll_count;
    // Number of discovered devices; compared as signed.
    std::int32_t num_devices;
    std::uint32_t last_input_kind;
    // Shares its body with an interpolation setter.
    void set_last_input_kind(std::int32_t kind);
    // DirectInput interface, released by release_direct_input.
    IDirectInput8W* direct_input;
    // 0x3D4 bytes each, built by the vector constructor.
    InputDevice devices[12];
    // Keyboard device at +0x2E10 and four pad devices at +0x2E14.
    IDirectInputDevice8W* keyboard_input_device;
    IDirectInputDevice8W* pad_devices[4];
    std::int32_t view_devices[3];
    // Signed indices into process_input_views[].
    std::int32_t logical_views[2];
    InputBindings bindings[4];
    // Returns a view index, not a pointer.
    std::int32_t for_view(std::int32_t logical_index);
    std::int32_t poll_frame();
    InputButtonState* device_buttons(std::int32_t index);
    // Used by InputDevice::poll.
    std::int32_t routing_for_view(std::int32_t view) const;
    InputBindings* bindings_for_view(std::int32_t view);
    InputDevice* selected_device(std::int32_t view);
    void set_routing(std::int32_t view, std::int32_t device);
    void reset_bindings(std::int32_t view);
    std::int32_t device_count();
    IDirectInputDevice8W* pad_device(std::int32_t index) const;
    IDirectInputDevice8W** pad_device_slot(std::int32_t index);
    // DirectInput interface accessors for +0x1C.
    IDirectInput8W* direct_input_handle() const;
    IDirectInput8W** direct_input_handle_slot();
    void set_direct_input_handle(IDirectInput8W* value);
};
#if defined(_M_IX86)
static_assert(sizeof(TaskInf) == 0x10);
static_assert(sizeof(InputDevice) == 0x3d4);
static_assert(sizeof(InputBindings) == 0x30);
static_assert(offsetof(InputInf, devices) == 0x20);
static_assert(offsetof(InputInf, direct_input) == 0x1c);
static_assert(offsetof(InputInf, keyboard_input_device) == 0x2e10);
static_assert(offsetof(InputInf, pad_devices) == 0x2e14);
static_assert(offsetof(InputInf, view_devices) == 0x2e24);
static_assert(offsetof(InputInf, logical_views) == 0x2e30);
static_assert(offsetof(InputInf, bindings) == 0x2e38);
// The constructor initializes members up to +0x2EF8; later fields, if any,
// are unknown.
static_assert(sizeof(InputInf) >= 0x2ef8);
#endif
} // namespace th20
