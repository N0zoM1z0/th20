// CardTextTask, the spell-name payload queued by CardInf::Start.
#include "CardTextTask.hpp"
#include "Card.hpp"
#include "Animation.hpp"
#include <utility>

// The pmr string move calls std::move for its allocator out of line.
template __declspec(noinline) std::pmr::polymorphic_allocator<char>&&
std::move<std::pmr::polymorphic_allocator<char>&>(
    std::pmr::polymorphic_allocator<char>&) noexcept;

namespace th20 {
CardTextTask::CardTextTask(
    CardInf* owner, const std::pmr::string& source, SprtInf* ani)
    : card(owner), text(source), animation(ani) {}
CardTextTask::CardTextTask(const CardTextTask& source)
    : card(source.card), text(source.text), animation(source.animation) {}
CardTextTask::CardTextTask(CardTextTask&& source)
    : card(source.card), text(std::move(source.text)), animation(source.animation) {}
CardTextTask::~CardTextTask() {}
}
