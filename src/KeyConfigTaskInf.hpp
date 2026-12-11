#pragma once
#include "TaskInfo.hpp"
#include "Cursor.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"

namespace th20 {
class KeyConfigTaskInf : public TaskInfo {
public:
    std::uint32_t field_10 = 0;
    Cursor cursor;
    std::int16_t pad[16]{};
    std::int16_t alternate_pad[16]{};
    std::int16_t keyboard[16]{};
    Timer timer, transition_timer;
    Vector3 position;
    Timer shake_timer;
    std::int32_t mode = 0;
    std::int32_t substate = 0;
    std::int32_t routing[2]{};
    std::int32_t selected_view = 0;
    std::int32_t refresh_devices = 0;

    KeyConfigTaskInf() noexcept;
    ~KeyConfigTaskInf() override;
    void enable() override;
    std::int32_t initialize(const Vector3* position);
    std::int32_t update();
    std::int32_t draw();
    std::int32_t update_devices();
    std::int32_t update_bindings();
    std::int32_t draw_devices();
    std::int32_t draw_bindings();
    void change_mode(std::int32_t value);
    void change_substate(std::int32_t value);
    void assign_binding(std::int32_t slot, std::int32_t value);
};
extern KeyConfigTaskInf* current_keyconfig;
KeyConfigTaskInf* create_keyconfig_task(const Vector3* position);
#if defined(_M_IX86)
static_assert(sizeof(KeyConfigTaskInf)==0x114);
static_assert(offsetof(KeyConfigTaskInf,pad)==0x60);
static_assert(offsetof(KeyConfigTaskInf,alternate_pad)==0x80);
static_assert(offsetof(KeyConfigTaskInf,keyboard)==0xa0);
static_assert(offsetof(KeyConfigTaskInf,timer)==0xc0);
static_assert(offsetof(KeyConfigTaskInf,position)==0xe0);
static_assert(offsetof(KeyConfigTaskInf,mode)==0xfc);
static_assert(offsetof(KeyConfigTaskInf,selected_view)==0x10c);
#endif
}
