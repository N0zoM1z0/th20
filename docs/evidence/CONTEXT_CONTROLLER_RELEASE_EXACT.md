# Context controller release protocol

Eight Context releases and their eight indexed wrappers reproduce 597 native
bytes in fresh pinned canonical builds. The protocol covers the existing
Bullet, Card, Effect, Enemy, Hit, Item, Laser and WeaponStone
slots without changing Context storage or any controller layout.

| Slot | Context release | Bytes | Indexed wrapper | Bytes |
| --- | --- | ---: | --- | ---: |
| Bullet +0x00 | `0x004BD1E0` | 45 | `0x00485340` | 27 |
| Card +0x10 | `0x004BD210` | 48 | `0x00488690` | 27 |
| Effect +0x20 | `0x004BD240` | 48 | `0x0049DEB0` | 27 |
| Enemy +0x08 | `0x004BD270` | 48 | `0x004AA940` | 27 |
| Hit +0x28 | `0x004BD2A0` | 48 | `0x004C0CC0` | 27 |
| Item +0x0C | `0x004BD2D0` | 48 | `0x004C47A0` | 27 |
| Laser +0x14 | `0x004BD300` | 48 | `0x004D5BE0` | 27 |
| WeaponStone +0x2C | `0x004BD390` | 48 | `0x00534110` | 27 |

## Ownership and virtual destruction

Each method checks its actual slot, passes the current pointer to the shared
allocator release and clears the slot only after that call returns. It does
not preserve a pointer installed by destruction in the same slot: the native
final store unconditionally clears it. A null slot causes no allocator call.
The indexed wrappers pass their signed index to the existing Session Context
selector and call the corresponding release without extra validation.

All eight native methods reach the same 97-byte allocator release and 27-byte
virtual destruction helper. The maintained source expresses this common
ownership boundary as `release_object<TaskInfo>`. Every selected controller
has the established TaskInfo base at offset zero. WeaponStone remains stored
through the existing TaskInfo pointer; its typed getter and scene consumers
supply the specific role. The two unresolved `void*` slots remain unchanged.

An initial concrete-type candidate matches the Context entry itself, but its
Bullet and Card `final` types emit 16-byte helpers calling destructors directly.
Those helpers do not reproduce the native virtual path. The complete typed
control is retained; public finalness, fields and virtual declarations remain
unchanged. The common base protocol instead matches both complete helper folds
and preserves their original indirect destruction and lock order. These folded
helpers add no duplicate coverage. No new EH metadata is emitted by the roots.

## Canonical ownership and independent evidence

The implementations belong to `src/ContextRelease.cpp`. Six public indexed
wrappers are declared in `ContextRelease.hpp`; the Effect and WeaponStone
wrappers implement the existing `scene_resources` interfaces. Graphics scene
release now calls those same owners instead of private unresolved aliases.

Existing allocator, Session and helper roles bind the external fields. Full
masked code searches followed by known relocation replay locate each Context
method uniquely; only then are the wrapper calls bound.
All 224 instruction heads, branch destinations, complete contributions and
40 relocation fields are included. Ghidra's bounded listings and incoming
references independently corroborate the paired entries. The helper folds are
compared in full before admitting their new source references.

## Validation scope and retained evidence

The Context header's captured include closure selects 501 existing units in
149 sources. The existing scene-resource consumer adds two units and one
provider. Sixteen new units add one provider, selecting 519 units in 151 sources.
All 519 complete canonical comparisons pass after serial low-priority builds
with explicit source filters. The dependency-ordered proof independently
rechecks the new roots and complete helper folds. All seven existing scene
consumer units pass a further complete comparison, including the full switch
tables. Graphics scene EH also matches its complete 13-byte cleanup with owned
padding, 39-byte handler and 44-byte unwind/FuncInfo graph at `0x00569D70` and
`0x005AADD8`. Twenty-one supporting code/data, dispatch, lifetime and EH proofs
pass. The target and 962 unaffected canonical objects/receipts retain their
hashes. The known nonexact rectangle candidates retain their complete
1,808/1,606-byte code and relocation records after separate builds.

Attested listings, the private include overlay and typed control, complete
proof in `accept_protocol.py`, captured selections, hashes and replay logs are
in `.analysis/gpt61-context-release/`. The canonical provider is
`build/gpt61-context-release/Release.obj` with its adjacent compiler receipt.
