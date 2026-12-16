# Context player and popup lifetime

The remaining Game player/popup calls now use actual Context ownership methods.
Popup construction independently establishes a TaskInfo base and two arrays
of eighteen ScoreEntry records. The maintained queue model now expresses that
complete `0xF98` layout instead of an opaque prefix and ten-record slice.

| Entry | Address | Body | Full contribution |
| --- | --- | ---: | ---: |
| Context player release | `0x004BD330` | 48 | 48 |
| Context popup release | `0x004BD360` | 48 | 48 |
| Indexed player destruction | `0x004FEFF0` | 39 | 39 |
| Indexed popup destruction | `0x00510830` | 27 | 27 |
| Popup construction | `0x0050FDD0` | 201 | 206 |
| Popup destruction | `0x0050FEA0` | 132 | 137 |
| Generated popup scalar deletion | `0x0050FF30` | 49 | 49 |
| Popup enable | `0x004A0A70` | 34 | 34 |

## Ownership order

The player wrapper first destroys the selected Context's hit controller, even
when its player slot is empty. It then releases slot `+0x04`. The popup wrapper
releases slot `+0x1C`. Each Context method checks its owning pointer, destroys
the actual TaskInfo-derived object through the shared allocator and clears the
slot after destruction. The complete 97-byte allocator and 27-byte virtual
destroy_at folds agree independently.

Both APIs live in ContextRelease.hpp/ContextRelease.cpp with the earlier Context
release methods. Game uses those shared declarations rather than local
address-named interfaces. The popup lookup now calls the existing actual
Context accessor; its old Player reinterpret-cast is removed. The accessor's
complete 17-byte `+0x1C` getter fold remains shared with Player's file accessor and
receives no duplicate credit.

## Complete popup model

The original constructor calls TaskInfo construction first, initializes the
words at `+0x10`, `+0x14` and `+0x18`, and constructs Animation at `+0x1C`.
It then constructs eighteen 68-byte ScoreEntry values at `+0x600` and another
eighteen at `+0xAC8`. The view index and Context pointer occupy `+0xF90` and
`+0xF94`. Generated scalar deletion independently confirms size `0xF98`.
The native diagnostic names this owner SmallScoreInf.

ItemRewardPopupEntry is now an alias of the existing ScoreEntry. Its complete
127-byte constructor and single default-value implementation are reused.
Enqueue still wraps at ten and writes the same first-array fields and offsets;
the two additional digit bytes and second array are not new producer slots.
The old clock, timer and digit-count field views now use ScoreEntry's existing
speed, age and length members.

Destruction announces shutdown, unregisters both callback nodes, then lets C++
destroy the embedded Animation and TaskInfo base. Enable directly enables
both registered nodes, preserving the native unconditional calls. Its shared
34-byte physical head remains origin-pending; generated scalar deletion is
compiler code. Neither adds authored coverage.

The complete three-slot vtable is independently located through original
SmallScoreInf RTTI. Its deleting alias, unchecked enable and inherited disable
slots agree. Constructor/destructor noexcept handlers and their shared 36-byte
FuncInfo agree, as do both five-byte compiler-owned padding tails.

## Scope and evidence

The Context, release API and popup header closures select 535 existing units
in 153 providers. Eight new units select 543 units in 154 final providers.
All 543 fresh complete canonical comparisons pass after serial low-priority
builds. Full new-source proofs, 45 consumer EH graphs, and complete Game and
Graphics code, table and metadata proofs pass. Of the existing providers, 113
retain their entire COFF contents except timestamps. The target and 978
unaffected canonical objects/receipts retain their hashes.

Six fresh frontier probes retain their complete candidate bytes and relocation
records: Line/Infinite rectangles 1,808/1,606, Animation VM 39,764, Particle
Update 2,888, and WeaponStone phase/progress 580/466 bytes. Their nonexact
status is unchanged. ScoreEntry's existing constructor provider is unchanged
and its passing evidence is reused.

Native listings, private
layout probes, independent `accept_context.py`/`accept_popup.py`, captured
include selections, replay and protected hashes are retained under
`.analysis/gpt61-game-final-retirement/`, including `context-replay.log`,
`context-canonical-proof.log`, `popup-canonical-proof.log`,
`context-consumer-eh-proof.log` and `context-frontier-proof.log`.
Popup's canonical object is
`build/gpt61-game-final-retirement/Popup.obj`; Context methods share the
existing `build/gpt61-context-release/Release.obj` provider.
