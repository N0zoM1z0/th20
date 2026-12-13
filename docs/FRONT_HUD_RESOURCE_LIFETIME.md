# Shared HUD resource lifetime

The original scene initialization wrapper at 0x004B5900 passes a null
argument to the front animation loader and returns zero. Its 17-byte
body matches the ordinary C++ call. The previously accepted loader
retains its 64-byte body but now exposes the unused pointer argument
observed at this call site.

The 30-byte release wrapper at 0x004B6560 joins the resource Worker and
releases renderer file slot five. The 16-byte Worker at 0x005C4A04 has
a native static initializer at 0x0040A9C0, registered by the original
CRT slot at 0x0056C3EC. Its atexit callback at 0x0056B3E0 invokes the
existing Worker destructor. The restored value-initialized global emits
both complete lifetime functions, with the real Worker constructor,
clear helper, destructor and CRT registration. Those compiler-owned
functions are matched separately without authored byte credit.
No background task is invented: the original HUD initialization path
calls the loader directly.
