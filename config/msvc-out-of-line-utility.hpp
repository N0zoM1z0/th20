#pragma once

// The reviewed native STL calls forward and move out of line. Preserve the
// installed template bodies while disabling the newer intrinsic annotation
// for this explicitly selected translation unit. The compiler/SDK are pinned
// by the repository; this header does not change the shared installation.
#include <yvals_core.h>
#undef _MSVC_INTRINSIC
#define _MSVC_INTRINSIC
