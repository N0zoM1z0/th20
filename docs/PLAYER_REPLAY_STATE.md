# Player replay state restoration

The playback activation path restores the Player's fixed coordinates at
0x0050A430 (107 bytes), converts each axis to world coordinates using
the native 128 scale, and refreshes the option delay with argument 1.
The focus setter at 0x0050A410 (29 bytes) stores and returns the actual
boolean in the byte at +0x204C. The 114-byte history reset at 0x0050A340
copies the current fixed point to all 33 history entries using the
existing native PlayerValues accessor.

These three members match the complete ordinary COFF contributions.
Their five relocations use previously verified position, scale and
option/history accessor identities. They are shared by replay activation;
the initial-state reset and option rebuild remain separate existing bodies.
