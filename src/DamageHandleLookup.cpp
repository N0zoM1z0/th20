#include "DamageHandle.hpp"
#include "HitCtrlInf.hpp"
namespace th20 {
HitInf* DamageHandle::resolve() {
    auto* owner=hit_controller(0);
    DamageHandle id=*this;
    auto* region=owner->find(id);
    if (!region) value=0;
    return region;
}
}
