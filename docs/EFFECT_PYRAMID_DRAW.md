# EffectPyramidInf draw

`EffectPyramidInf::draw` at `0x00461B80` is the 4,238-byte draw slot in the
sprite callback vtable at `0x0056F014`. It matches the locked target across
117 calls and all 154 relocations. The factory requests a `0x1B4`-byte
object. The constructor establishes paired banks of twelve `Vector2` values
and twelve packed colors; the draw copies the model banks before transforming
the work banks. Four groups of three vertices feed the existing fan renderer.

The driver handle supplies base scale through the resident-animation fallback.
The four marker handles use the secondary scale at `Animation` +`0x58`, not
the base scale at +`0x50`. The distinct pool setter no-ops if its lookup fails
and writes both lanes without setting a dirty bit. The RGB helper averages the
three channels independently and leaves alpha unchanged. The draw performs
its two alpha multiplications separately. These five related bodies match
in `src/AnimationHandleScale.cpp` and `src/EffectParameters.cpp`.

Two source details account for most of the private candidate's size gap:
pass addresses of indexed elements of the fan banks, rather than adding to
an already resolved data pointer, and group the central fan radius as
`scale * 112.0f * (window_scale * 0.5f)`. The draw's 0x2A4 stack frame has a
security cookie and no exception handler or tables. The attested draw,
constructor and neighbor traces, binding script and comparisons are under
`.analysis/gpt62-effect-pyramid/`.

## Callback lifecycle and commands

The initializer at `0x00462C80` builds four triangles around the center
at quarter-turn intervals, sets the vertex palette, and spawns the weapon
markers, center and driver from the StoneMenu animation file. It matches 1,528 bytes.
The 691-byte update uses the four WeaponStone predicates, emits marker events
27 and 28 at the original countdown boundaries, and wraps pulse radii
independently. The first age increment is the postfix Timer call; a disabled
GameController update returns before touching the timers.

The interrupt dispatcher at `0x00463310` matches all 3,023 bytes: a 2,932-byte
body, a 16-target pointer table and a 27-byte event-index map. Events 13–16
reload a marker's selection before falling through to events 8–11. Event 17
retires the previous handles and builds the special display. The paired
PlayerRecord accessor at `0x00464420` keeps the same component-to-byte order
as the existing writer: `2c`, `2e`, `2d`, `2f`. Its four-entry table also matches.

The constructor, handle retirement and effect-table factory match. The native
factory slot is `0x005AFC3C`; the factory returns the initializer result and
uses the original `effpyramid.cpp:379` label. The implicit ordinary destructor
shares the existing native head at `0x0045C2A0`. Its deleting wrapper, derived
RTTI and vtable, array constructors, and array/allocation unwind contributions
were checked separately against the target.

The allocation instantiation at `0x00461530` remains nonexact: the C++17 and
C++20 `/sdl` builds emit 143 bytes rather than 156, omitting the native
`__autoclassinit2` preclear. The reconstructed layout has no demonstrated
additional pointer field; keep that allocator gap separate from the matching
constructor and callers.

The direct sources and receipt-confirmed shared-header consumers passed all
2,277 comparisons across 668 providers. Unaffected providers were not rebuilt.
