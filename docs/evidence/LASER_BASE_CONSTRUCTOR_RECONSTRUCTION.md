# `Laser::Laser()` — native common-prefix construction

The base constructor at `0x004C85B0` now reproduces all 522 native body bytes
and five owned INT3 bytes. It initializes the common `Laser` object prefix of
exactly `0x6F8` bytes. The natural C++ implementation is `src/LaserBase.cpp`;
concrete family constructors install their own vtable after this base
constructor returns.

## Recovered object boundaries

- The vptr is at `+0x00`; the native base vtable is `0x005710BC`.
- The intrusive list link starts at `+0x08`.
- The three base timers start at `+0x28`, `+0x38`, and `+0x48`.
- Position and velocity are real three-float `Vector3` subobjects at `+0x58`
  and `+0x64`.
- The scalar motion lanes span `+0x70` through `+0x80`; the floating factors
  at `+0x84` and `+0x88` are independently consumed by Line advance and Curve
  update. The handle occupies `+0x8C`.
- Twenty-four real `ExtendedCommand` objects occupy `+0x90..+0x68F`, each with
  a `0x40` stride. `command_index` is at `+0x690`, the 64-bit active-command
  mask at `+0x698`. Another two-word record starts at `+0x6A0`; its role
  remains unresolved. The trailing timers start at `+0x6AC` and `+0x6BC`.
- The controller/context tail begins at `+0x6CC`; the owned
  `LaserRuntimeState*` is at `+0x6D8`, followed by two neutral words.
  The signed family/type discriminator is at `+0x6E4`, the sentinel word at
  `+0x6E8`, and `Context*` at `+0x6F0`. The last word at `+0x6F4` is also
  covered by the final clear.

The native body first installs its temporary base vtable, constructs the link,
timers, vectors and 24 command records, and writes the observed scalar
initializers. It then calls `memset(this, 0, 0x6F8)` and finally performs the
integer `Timer::operator=(0)` on the age timer at `+0x28`. Thus the pre-clear
`+0x6E8 = -1` write is intentionally overwritten; the final object state has
that word zero. The otherwise-uninitialized `+0x04` and `+0x6F4` words are
also zeroed by the full-prefix clear. The C++ body preserves that ordering.

## Initialization and compiler evidence

The native instruction sequence clears the flag record and each
word-pair with grouped stores. Aggregate initialization reproduces those
operations. It also initializes `+0x84` and `+0x88` as floating values and
leaves `+0x694` untouched until the whole-prefix clear. The two-word record
at `+0x6A0` retains aliases for its existing scalar names.

The preceding live object contained 552 complete contribution bytes. Older
514/556-byte observations predate later shared-input changes and no longer
describe that candidate. The earlier array/EH hypothesis is resolved: the
accepted 24-element `LaserExtendedCommands` constructor supplies the native
call at `0x004C81F0`. Correcting the initialization operations produces the
native body with that existing wrapper and exception protocol.

The locked MSVC 19.44.35211 x86 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc` build supplies a complete 527-byte COFF contribution. All 125
instruction heads agree with the attested Ghidra listing, and all fourteen
relocations replay from existing independent bindings. Five emitted INT3
bytes match at `0x004C87BA..0x004C87BE`; the following alignment byte before
the Controller constructor is outside this contribution.

The emitted `IntrusiveLink<Laser>` constructor matches the complete 63-byte
established DamageRegion specialization at `0x00418A10`. The complete
29-byte noexcept handler folds with the existing handler at `0x00567600`.
Its relocation-free 36-byte FuncInfo is independently located by its whole
contents at `0x005A91B8`. These supporting folds add no authored credit.

## Validation scope

`laser_base_ctor` uses the existing canonical
`build/gpt61-player-state-canonical/LaserBase.obj` and receipt. Its six exact
units pass complete canonical replay after the fresh build. The new word-pair
view in `LaserParameters.hpp` also affects 123 existing units in 57 other
providers, selected from captured include closures. All 129 units passed with
58 fresh objects; the six Base units reused the just-completed canonical
build. Thirteen supporting code/data and vtable proofs also passed. Private
listings, the initial candidate difference, independent proof, source selection and replay
logs are retained under `.analysis/gpt61-laser-base-ctor/`.
