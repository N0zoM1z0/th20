// Viewport mode forwarder; the category action calls it twice.
#include "Graphics.hpp"
namespace th20 {
void Graphics::forward_select_screen_viewport(int mode,int variant) {
    this->select_screen_viewport(mode,variant);
}
}
