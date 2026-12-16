// Library support: std::shared_ptr<EtamaArgInf> move assignment
// (0x0047C530) and the out-of-line std::move it calls, in the older STL style.
#include "ShotMetadata.hpp"
#include <memory>
#include <utility>

namespace std {
template <>
__declspec(noinline)
shared_ptr<EtamaArgInf>&& move<shared_ptr<EtamaArgInf>&>(shared_ptr<EtamaArgInf>& other) noexcept {
    return static_cast<shared_ptr<EtamaArgInf>&&>(other);
}

template <>
shared_ptr<EtamaArgInf>&
shared_ptr<EtamaArgInf>::operator=(shared_ptr<EtamaArgInf>&& other) noexcept {
    // Move into an anonymous temporary, then swap.
    shared_ptr<EtamaArgInf>(std::move(other)).swap(*this);
    return *this;
}

// Move constructor used by Bullet and by the move assignment above.
template shared_ptr<EtamaArgInf>::shared_ptr(shared_ptr<EtamaArgInf>&&) noexcept;
}
