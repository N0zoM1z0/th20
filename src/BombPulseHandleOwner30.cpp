// Original 0x00450850 live animation-handle owner forwarding wrapper.
#include "NativeBombPulseViews.hpp"
#include "Animation.hpp"
namespace th20 {
void SprtID::bind_owner(void* owner) {
    resolve_or_resident()->user_data=owner;
}
}
