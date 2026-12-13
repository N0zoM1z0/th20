# EffectScreenSwitchInf

`EffectScreenSwitchInf::draw` at `0x004648E0` matches all 3,816 bytes and 146
relocations. Mode 2 writes alpha over a fixed `(128,16)–(512,464)` rectangle.
Mode 0 uses the renderer origin and screen extents only when the back buffer
is `D3DFMT_A8R8G8B8`. Both paths flush pending draws, submit a four-vertex
triangle strip, and restore texture-stage and alpha-blend state. They then
submit the four panels and, on the same mode/format condition, the cover.
Keep the separate D3D9 calls and device reloads; merging the source branches
would erase the native state sequence.

The callback owns a four-element `Animation` array at +`0x08`, a fifth
Animation at +`0x1798`, and three words at the end of its `0x1D88` extent.
The 159-byte update retires once all panels finish, or after the 60-frame
completion timeout. Initialization binds the panels and cover from effect
file slot 2. Interrupts 1 and 7–10 reload panel scripts or change their mode,
position, and layer. The 743-byte interrupt body also matches its one NOP
and ten-entry jump table.

The constructor, destructor, allocation instantiation and effect-table
factory match. The factory is referenced from `0x005AFABC`; it preserves
layer 52 and returns the initializer result. The allocator emits the native
preclear with the real embedded Animation objects under `/sdl`. Derived RTTI
has a private base: the descriptor at `0x005A39E4` uses `0x4D`, unlike the
public Pyramid base descriptor's `0x40`. The full derived type graph, deleting
wrapper and 123 bytes of EH code plus 124 bytes of EH metadata match separately.

Only `src/EffectScreenSwitch.cpp` was added. The scoped replay passed all eight
comparisons from one cold object. The target-attested traces and independent
bindings are in `.analysis/gpt62-effect-screen-switch/`.
