# Title background mesh setup

TitleInf::create_background_mesh at 0x0052C030 now matches its entire
344-byte body. It holds recursive lock 9, releases the old mesh, clears
the pointer and allocates a 64-by-48 mesh on surface 1, view 0. The
native allocation diagnostic and screen extent globals are preserved.
The mesh is initialized from the current screen dimensions, its angle
is reset, and the stateless callback forwards to the current title's
background-wave update. The original starting wave coordinate is -3000.

The 16-byte color subobject consists of four integer BGRA lanes. Its
79-byte packed-word assignment matches the native shifts and masks.
The 26-byte callback and its 20-byte generated entry bridge match
independently. The angle and color members preserve the previous
TitleInf field offsets. All root relocations and the shared 52-byte
unwind code and 44-byte metadata were checked.
