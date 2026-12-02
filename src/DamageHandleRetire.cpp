#include "PlayerStorage.hpp"
#include "DamageRegion.hpp"
namespace th20 {
void DamageHandle::retire() {
    if (resolve()!=nullptr)
        resolve()->retire();
}
}
