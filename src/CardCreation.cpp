#include "CardCreation.hpp"
#include "Card.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

CardInf* create_card(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<CardInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\card.cpp:641 CardInf");
    if (!owner) return nullptr;
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInf>(owner);
        owner = nullptr;
    }
    return nullptr;
}

} // namespace th20
