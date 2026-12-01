# Bullet initialization and frame callbacks

`BulletController::initialize(index)` at `0x00480FA0` matches its complete
602-byte contribution. The update callback at `0x004849D0` and draw callback
at `0x00485310` match all 65 and 44 bytes. These three game-specific functions
add 711 authored bytes in `src/BulletInitialize.cpp`.

Initialization loads `bullet.anm` into animation-file slot 7 and stores the
result before checking failure. Failure appends the original CP932 diagnostic
through the message logger and returns -1. Success publishes this controller
in the live `session.context(index)`, selects its own Context and the renderer
view, points at the real pool, and marks slot 2000 as the sentinel. It registers
initially disabled update/draw nodes at priorities 38 and 41, resets both lists
and prepends the first 2,000 indexed slots to the free list. Existing Bullet
construction supplies their link initialization; this routine does not repeat
it. The counted range preserves the same ordered construction as stage reset.

Both callbacks return 1 when the existing Game suppression predicate applies.
The update callback increments controller age only after that check and then
returns `rebuild_active_bullets()`. Draw returns `draw_groups()` without changing
age. Both callback addresses are independently located from their complete
bodies and existing Game/Bullet dependencies before binding initialization's
function-pointer relocations.

The compiler is locked MSVC 19.44.35211, x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
All 35 initialization relocations, both complete callback contributions,
instruction heads and local branches compare. Every emitted SDK dependency
also receives complete comparison. The two existing generic list reset/prepend
ModRM differences remain unchanged and receive no helper credit; their prior
investigations are linked from [stage reset](BULLET_STAGE_RESET_EXACT.md).

The initial private trial used the enabled registration APIs. Its ordinary
bytes matched, but complete relocation comparison identified the two wrong
registration roles. The native destinations are `register_update_disabled`
and `register_draw_disabled`; the corrected source matches without changes to
those existing implementations.

## Validation and evidence

The added member declaration's captured include closure contains 162 existing
units in 55 providers. Together with the new source, affected-only replay
passes 165/165 complete units from 56 fresh providers. All 55 existing providers
retain every runtime section byte and relocation role. The target and 1,238
unaffected canonical files retain their hashes. All eight nonexact frontier
source/include closures and receipts are unchanged, so their earlier complete
comparisons are reused. No whole-graph replay was needed.

Evidence is under `.analysis/gpt61-bullet-initialize/`: the attested `native.c`,
`native.asm` and `callbacks.asm`, `private-proof.log`, `canonical-proof.log`,
`replay.log`, `products-check.log` and `runtime-differences.json`.
`prove.py --canonical` checks the full new provider and native control flow.
Canonical products are `build/gpt61-bullet-initialize/Initialize.obj` and its
receipt. Earlier [lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and reset
products retain their complete comparisons.

## Next allocation and enable questions

The separate allocator at `0x0047B5F0` requests `0x286DA8` bytes, checks null,
invokes the native preclear helper and then constructs BulletController.
Its original `.?AVBulletInf@@` descriptor string is at `0x005B47E0`; no
`.?AUBulletInf@@` descriptor occurs. This supports testing a genuine `class`
key, as with [Card allocation](CARD_CREATION_EXACT.md), before implementing
explicit clearing. The maintained struct spelling and neutral RTTI name are
unchanged by this initialization checkpoint.

The remaining enable slot points to the shared 53-byte callback body at
`0x004216A0`, while TaskInfo's virtual wrapper occupies 20 bytes at
`0x00421680`. Preserve one semantic callback implementation when resolving
that distinction. Whole-program RTTI and COMDAT selection remain open.
