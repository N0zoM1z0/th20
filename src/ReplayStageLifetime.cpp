#include "ReplayRecords.hpp"

namespace th20 {

ReplayStageSlot::ReplayStageSlot()
    : buttons(nullptr), button_cursor(nullptr), auxiliary(nullptr),
      auxiliary_cursor(nullptr), state(nullptr), frame_index(0) {
    link.initialize(this);
}

ReplayStageSlot::~ReplayStageSlot() {
    link.detach();
}

} // namespace th20
