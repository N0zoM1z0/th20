#pragma once

#include "Viewport.hpp"

namespace th20 {

struct Graphics;

// Non-owning zero-data interface for methods recovered on the native
// Graphics receiver. Graphics inherits this at offset zero; method symbols
// retain the original NativeGraphicsModeAction owner name.
struct NativeGraphicsModeAction {
    void set_mode_44f720(int mode, int variant);
    void set_mode_44f700(int mode, int variant);
    void set_clip(int value);
    void reset_stage();
    void reset_view();
    int set_render_state(int mode, int value);
    void recompute_current(ViewportState* state, NativeViewport* adjusted);
    void prepare_device(ViewportState* state);
    void recompute_view(ViewportState* state);
    void select_view_477520(int index);
};

} // namespace th20
