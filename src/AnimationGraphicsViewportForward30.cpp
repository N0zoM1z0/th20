// Complete original 30B viewport mode forwarder: actual 806B category
// Boss calls this method twice, which calls our strict-exact 280B setter.
#include "Graphics.hpp"
namespace th20 {
void Graphics::forward_select_screen_viewport(int mode,int variant) {
    this->select_screen_viewport(mode,variant);
}
}
