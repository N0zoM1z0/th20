# Popup allocation and update reconstruction

The SmallScoreInf queue updates thirteen moving number records followed by five
fading bonus-text records in its first eighteen-element array. Both loops share
one advancing pointer. Its second eighteen-element array is not read by this
update. `src/ItemRewardPopupRuntime.cpp` reconstructs that protocol together with
the typed allocator, indexed creator, Context selection and update callback.

| Native address | Operation | Complete bytes |
| --- | --- | ---: |
| `0x0050FD00` | Typed allocation | 73 |
| `0x0050FF70` | Update | 413 |
| `0x00510810` | Update callback | 13 |
| `0x00510890` | Select Context | 54 |
| `0x005108D0` | Create and initialize | 92 |

The four game-specific routines contribute 572 authored bytes. The allocator's
origin remains under review. Each unit compares its complete COFF contribution,
including every relocation. The creator includes an unreachable two-byte jump
at `0x00510903` that Ghidra omits from its inferred body. Independent decoding includes it, and the
natural error-cleanup label emits the same complete 92 bytes.

## Native type and behavior

Original RTTI spells the owner `.?AVSmallScoreInf@@`. The allocator calls the
shared 31-byte `/sdl` class initializer with size `0xF98` before construction.
The maintained declaration therefore uses `class` with public TaskInfo
inheritance and public members. Using the original class tag makes the
locked compiler emit that preclear from the shared `new T` template body.
Field `+0x10` is an AnimationFile pointer: the native initializer loads it
directly from AsciiInf's animation-file member.
The existing constructor still compares completely after that type correction.

Moving numbers subtract `speed * float(default_timer_clock)` from Y, multiply
speed by the native 0.95 float at `0x0057178C`, increment the Timer, and retire
after frame 60. Bonus text increments its Timer and, after frame 60, subtracts
four from packed alpha until retirement. The multiply's operand order matters
under locked MSVC 19.44 /Od: reversing it changes only a load ordering, while
expanding the Y compound assignment produces 397 rather than 413 bytes.

Creation preserves the native null and initialization-failure branches. Failed
initialization releases through TaskInfo's virtual destruction protocol and
clears the local pointer. The original source diagnostic independently identifies
`game/smallscore.cpp:57 SmallScoreInf`.

## Scoped validation

The Context/queue header changes and lifetime source select 543 existing units
in 154 providers. Adding five units in the runtime provider gives 548/548
passing canonical comparisons from 155 fresh locked-compiler objects. All jobs
run serially at reduced scheduling priority; no whole-graph replay is used.

Of the old providers, 150 retain their complete COFF contents except timestamps.
The four changed providers are Popup, Context, queue lookup and Item reward
helpers. Full popup construction/destruction, vtable and both EH graphs agree,
as do the typed allocation support and actual Context class-pointer getter.
Unchanged Game/Graphics objects retain their existing full support proofs.
Six separately rebuilt nonexact candidates retain their complete bytes and
relocation records: both rectangle counters, VM, Particle, and WeaponStone
phase/progress. The target and 978 unaffected canonical products retain their
hashes.

Evidence logs are `runtime-replay.log`, `runtime-canonical-proof.log`,
`lifetime-proof.log`, `consumer-proof.log`, `frontier-recheck.log` and
`products-check.log` under `.analysis/gpt61-popup-runtime/`.

## Evidence and next work

Private evidence is under `.analysis/gpt61-popup-runtime/`: attested Ghidra
`runtime.asm`, `runtime-support.asm`, `runtime.c`, and `render-callees.c`;
`accept_runtime.py` checks complete instruction coverage, canonical relocation
roles and PE HIGHLOW fields. Existing native owners independently establish the
shared 31-byte initializer, 97-byte allocator release and 27-byte virtual
destroy-at bodies, which are also checked in the new object.

The [initialization and draw reconstruction](ITEM_REWARD_POPUP_DRAW_EXACT.md)
now supplies the 200-byte initializer, 1,326-byte draw, draw callback and their
native rendering helpers. That note records disabled registration, the direct
quad call, shared Ascii interface and complete current validation. The nearby
73-byte allocator at `0x00510930` creates StageClearInf and remains a separate
owner.
