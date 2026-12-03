# EffectMenuWindowInf reconstruction

`EffectMenuWindowInf` (`effmenuwindow.cpp`, vtable `0x56EFA0`) is now
reconstructed in `src/EffectMenuWindow.cpp`, `src/EffectMenuWindowFactory150.cpp`
and `src/EffectMenuWindow.hpp`. It is the first complete class in the
`SprtFuncBaseInf` effect family. Six functions replay exactly (1,081 bytes):

| Address | Size | Function |
| --- | ---: | --- |
| `0x00461000` | 103 | constructor |
| `0x004610D0` | 111 | `update()` (vtable +0x04) |
| `0x00461140` | 462 | `draw()` (vtable +0x08) |
| `0x004613D0` | 208 | `interrupt(event)` (vtable +0x10) |
| `0x004613A0` | 47 | `spawn_menu_window_effect`, the effect-table factory |
| `0x00460F60` | 150 | `DiagnosticAllocator::allocate_object<EffectMenuWindowInf, Animation*>` |
| `0x00461310` | 133 | `configure(parameters, int)` (CLAUDE/BIG-01) |

`configure` copies the parameter position, size and color, restarts the frame
timer, and sets the owner Animation's layer to 0x23 and scale mode to 2. The
scale-mode setter `0x004614E0` writes `flags.scale_mode` at Animation +0x4A4.

## Layout and behaviour

The object is 0x48 bytes. After the eight-byte callback base it holds a position
and a size (`Vector3` at +0x08 and +0x14), a `PackedColor` at +0x20, a pointer at
+0x24, and two Timers at +0x28 and +0x38. `configure` copies the position, size
and color from `EffectParameters` (+0x00, +0x0C, +0x20). It then sets the
Animation layer to 0x23. `draw` scales the size by the Animation scale and half the
window scale. It draws a filled rounded rectangle in the stored color, then a
32-segment frame 8 units inside it, colored 0xFF808080/0xFFC0C0C0. Interrupt
event 1 shrinks the Animation and moves it back to the stored position over 20
frames. It also starts the 20-frame close timer, and `update` returns -1 when that
timer expires.

The effect table in `.data` uses 32-byte records with the factory at +0x1C. The
MenuWindow record starts at `0x5AFC40`, so its factory slot is `0x5AFC5C`. The ribbon, polygon,
LineStone, ShortLine, Pyramid and StoneGaugeLine factories share this table.

## Compiler findings

- **Braced-list arguments are materialized at a known address.** Passing
  `{x, y}` to a `const Vector2&` parameter makes MSVC push `lea [temp]`, as the
  native code does. `Vector2(x, y)` and `Vector2{x, y}` prvalues instead save the
  constructor's returned pointer to another stack slot (+6 bytes here). Named
  locals also use `lea`, but /sdl's strict GS then adds a cookie the native code
  lacks.
- **`__autoclassinit2` requires a pointer member in the class itself.** The
  150-byte allocation emits `__autoclassinit2` only when the derived class has its
  own pointer member. The base's `Animation*` is not enough. This identifies +0x24
  as pointer-typed even though no reviewed method reads it.
- **Empty constructor EH frames depend on member `noexcept`.** A member whose
  default constructor is not `noexcept` gives the constructor an EH frame. The
  native code has none, so `PackedColor()` is now `noexcept`, like the
  `AnimationHandle()` body it folds with at `0x00425CC0`. `PackedColor::get()` is
  declared for the folded 16-byte getter at `0x0040C300`.
- The draw multiplications are written `size.x * animation->scale_x_value()`. The
  native code loads `this` before reloading the call result, which matches the
  member operand appearing first.
- **C++20 is correct for the methods.** C++14 evaluates the interrupt's call
  arguments without pre-evaluation and gives a 184-byte body. The allocation
  needs the C++17 profile, as the ribbon allocation does.

## Relocation evidence

The new identities are bound from evidence independent of the compared fields:

- The vtable at `0x56EFA0` has COL `0x5A3B30`, whose type descriptor `0x5B44C8`
  names `.?AVEffectMenuWindowInf@@`.
- The label literal is the unique copy of
  `...src\effect\effmenuwindow.cpp:93 EffectMenuWindowInf` at `0x56EFB8`.
- The allocation's EH handler `0x568A54` loads FuncInfo `0x5AA194`. Its single
  unwind entry, funclet `0x568A40`, deletes 0x48 bytes at `[ebp-0x10]`.
- `0x00460F60` is the 150-byte allocation body. It allocates 0x48 bytes, runs the
  folded `__autoclassinit2` at `0x0040C080`, and calls the constructor at
  `0x00461000`. Its only caller is the factory, which passes the effmenuwindow
  label at `0x004613A8`. This is the same origin evidence used for the other
  game allocation templates in [the allocator review](ORIGIN_GAME_ALLOCATOR_TEMPLATE_REVIEW.md).
- `configure` at `0x00461310` is the 133-byte body that writes the fields listed
  above.
- All other symbols already have manifest bindings.

## Replay scope

The `EffectParameters.hpp` change (`PackedColor() noexcept` and `get()`) made 40
sources stale: the 38 existing includers plus the two new sources. All 180 units
in those sources were cold-built and replayed with
`replay-exact-units.py --source ...`.

## ShortLine3

`EffectShortLineEffect3Inf` (0x2D18 bytes, `src/EffectShortLine3.cpp`) holds a
`std::array<ShortLine3Segment, 32>` at +0x08 and a Timer at +0x2D08. Each
0x168-byte segment is a `std::array<Vector2, 30>` followed by a
`std::array<PackedColor, 30>`. CLAUDE/BIG-01 replays its constructor
(`0x00466990`), update (`0x00466A90`), draw (`0x00466AE0`), segment draw
(`0x00466C10`) and factory (`0x00466F80`) exactly. The draw is a natural range-for;
MSVC 19.44 calls `std::array::_Unchecked_begin/_Unchecked_end`, which are
`0x0040BDA0` (folded `return this`) and `0x00466FD0`. Each segment draws
`timer < 30 ? 0 : timer.minus(30)` as its start and
`timer < 30 ? timer : 60 - timer` as its count.

The allocation `0x00466890` is still open: the native calls `__autoclassinit2(0x2D18)`
and the candidate compiles to 143 of 156 bytes. Probes under
`.analysis/claude-aci/` (MSVC 19.44, the factory profile) narrow the trigger. The
call appears only for a `class`-key type with a direct pointer data member,
initialized or not. A `struct` with the same member, pointers nested in member
aggregates or classes, float/array members and default member initializers do not
trigger it. ShortLine3's bytes are fully accounted for by the segments and the
Timer, and the base constructor stores the owner pointer. The trigger for this
class is therefore still unknown.

The base vtable at `0x56E1AC` has a sixth slot, `0x00414B50`, a one-argument
default returning 0. BIG-01 adds it to `AnimationCallback` as `slot_14`.
