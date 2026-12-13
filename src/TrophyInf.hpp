#pragma once
#include "TaskInfo.hpp"
#include "AnimationHandle.hpp"
#include "Timer.hpp"
#include <deque>
#include <memory_resource>

namespace th20 {
class AnimationFile;
struct TrophyQueue {
    std::pmr::deque<std::int32_t> values;
    TrophyQueue() noexcept {}
    void enqueue(std::int32_t value);
    std::uint32_t count() const;
    std::uint32_t count_forward() const;
    std::int32_t take(std::uint32_t index);
};
}

class TrophyInf : public th20::TaskInfo {
public:
    th20::AnimationFile* file;
    th20::TrophyQueue queue;
    std::int32_t previous_mode, mode, substate;
    th20::Timer timer;
    th20::AnimationHandle panel, title, caption;
    TrophyInf() noexcept;
    ~TrophyInf() override;
    void enable() override;
    std::int32_t draw();
    void enqueue(std::int32_t id);
    void set_mode(std::int32_t next);
    std::int32_t initialize(std::int32_t id);
    std::int32_t update();
};

namespace th20 {
using TrophyInf = ::TrophyInf;
extern TrophyInf* current_trophy;
TrophyInf* show_ending_trophy(std::int32_t id);
}

#if defined(_M_IX86)
static_assert(sizeof(TrophyInf)==0x54);
static_assert(offsetof(TrophyInf,queue)==0x14);
static_assert(offsetof(TrophyInf,mode)==0x30);
static_assert(offsetof(TrophyInf,timer)==0x38);
#endif
