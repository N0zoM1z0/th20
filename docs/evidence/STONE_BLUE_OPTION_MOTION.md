# Blue stone option orbit motion

The two native 421-byte PlayerOption orbit updates at 0x00530010 and
0x00530E80 have the same structure, with different radii and opposite
angular directions. Reimu uses radii 60 and 32; Marisa uses 40 and 28.
Each obtains the current focus state from its Context, constructs a
Vector3 polar displacement, and converts the two coordinates to fixed
position using the native factor 128. The original focus-dependent
angular step is pi/120 or pi/40; the Angle operators and normalization
retain their native evaluation order.

The 39-byte orbit angle setter at 0x005305C0 matches as well. All three
ordinary locked MSVC strict-floating-point contributions and 59
relocations match. The initial Vector2 hypothesis produced the same
instruction count but a different local layout and constructor target.
The actual Vector3 local and default-first focus selection resolve it.
