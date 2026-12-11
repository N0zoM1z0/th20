#include "Bullet.hpp"

namespace th20 {

// The cancellation handle array belongs to the controller, indexed by the
// same bullet pool index used by the cancellation path.
void BulletController::store_cancel_handle(std::int32_t index, std::uint32_t value) {
    auto& cancel_handles = handles;
    cancel_handles[index].value = value;
}

AnimationHandle BulletController::get_cancel_handle(std::int32_t index) {
    auto& cancel_handles = handles;
    return cancel_handles[index];
}

} // namespace th20
