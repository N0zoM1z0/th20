#pragma once
#include "TaskInfo.hpp"
#include "Cursor.hpp"
#include "Timer.hpp"
#include "Vector3.hpp"

namespace th20 {
class OptionTaskInf : public TaskInfo {
public:
    std::uint32_t field_10 = 0;
    Cursor cursor;
    Timer timer;
    Vector3 position;
    Timer shake_timer;
    Timer flash_timer;
    std::uint32_t field_9c = 0;
    std::int32_t state = 0;

    OptionTaskInf() noexcept;
    ~OptionTaskInf() override;
    void enable() override;
    std::int32_t initialize(const Vector3* position);
    std::int32_t update();
    std::int32_t draw();
    void change_state(std::int32_t value);
    void apply_volume();
    void set_field_9c(std::int32_t value);
};
extern OptionTaskInf* current_option;
OptionTaskInf* create_option_task(const Vector3* position);

#if defined(_M_IX86)
static_assert(sizeof(OptionTaskInf) == 0xa4);
static_assert(offsetof(OptionTaskInf, cursor) == 0x14);
static_assert(offsetof(OptionTaskInf, timer) == 0x60);
static_assert(offsetof(OptionTaskInf, position) == 0x70);
static_assert(offsetof(OptionTaskInf, shake_timer) == 0x7c);
static_assert(offsetof(OptionTaskInf, flash_timer) == 0x8c);
static_assert(offsetof(OptionTaskInf, field_9c) == 0x9c);
static_assert(offsetof(OptionTaskInf, state) == 0xa0);
#endif
}
