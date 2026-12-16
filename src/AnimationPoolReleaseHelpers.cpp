// SprtInf geometry storage release, pool-record bounds check, and indexing
// of the 0x600-byte PooledAnimation records.
#include "Animation.hpp"
#include <array>
#include <cstdint>
#include "SprtCtrlInf.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
void SprtInf::release_geometry() {
    if (geometry != nullptr) {
        if (geometry != nullptr) {
            process_allocator->release_bytes(geometry);
            geometry=nullptr;
        }
        geometry_bytes=0;
    }
}
int SprtCtrlInf::belongs_to_pool(SprtInf* animation) {
    return animation >= &this->pool[0].animation &&
           animation <= &this->pool[65535].animation;
}

}
