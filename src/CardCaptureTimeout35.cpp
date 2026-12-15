// Original CardInf capture timer threshold predicate at 0x004887D0.
// The receiver aliases actual CardInf storage, with no secondary object.
#include "Card.hpp"
#include "NativeCardCaptureTimeoutView.hpp"
namespace th20 {
std::int32_t CardInf::elapsed_4887d0() const {
    const Timer* timer = &this->age;
    return timer->at_least(60);
}
}
