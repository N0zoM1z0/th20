#pragma once
#include <cstddef>
#include <memory_resource>
#include <string>
namespace th20 {
class CardInf;
class SprtInf;
// 36-byte payload captured by CardInf::start's deferred text task. The PMR
// string occupies bytes 4..31.
struct CardTextTask {
    CardInf* card;
    std::pmr::string text;
    SprtInf* animation;
    CardTextTask(CardInf* card, const std::pmr::string& text,
                          SprtInf* animation);
    // std::function requires a copyable target.
    CardTextTask(const CardTextTask& source);
    // Moves the PMR string instead of copying it.
    CardTextTask(CardTextTask&& source);
    ~CardTextTask();
    // Runs the deferred text task.
    void operator()() const;
};
#if defined(_M_IX86)
static_assert(sizeof(CardTextTask)==0x24);
static_assert(offsetof(CardTextTask, card)==0);
static_assert(offsetof(CardTextTask, text)==4);
static_assert(offsetof(CardTextTask, animation)==0x20);
#endif
}
