// Complete original 30B viewport mode forwarder: actual 806B category
// Boss calls this method twice, which calls our strict-exact 280B setter.
#include "NativeGraphicsModeAction.hpp"
namespace th20 {
void NativeGraphicsModeAction::forward_select_screen_viewport(int mode,int variant) {
    this->select_screen_viewport(mode,variant);
}
}
